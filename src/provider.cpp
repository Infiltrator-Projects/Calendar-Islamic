// SPDX-License-Identifier: GPL-3.0-or-later
/* Independently installed calendar. No Calendar application ABI is exported. */
#include <infiltratr/core.h>
#include <infiltratr/temporal_calendar.h>
#ifndef _WIN32
#include <langinfo.h>
#endif
#include <glib.h>
#include <string.h>
#include "catalogue.h"
// The argument is a continuous day count, with midnight at the
// integer civil JDN. Angles are in degrees except at trig boundaries.
#include <math.h>
static const double radians_per_degree = 0.01745329251994329577;
static const double civil_year = 365.242191;
static const double mean_lunation = 360.0 / (13.1763966 - 360.0 / 365.242191);
static const double reference_moon = 2451550.76;

static double sine_deg(double angle)
{
    return sin(remainder(angle, 360.0) * radians_per_degree);
}

static double sun_longitude(double day, double *anomaly)
{
    const double eccentricity = 0.016713;
    const double mean = remainder((day - 2447892.0) * (360.0 / civil_year)
                                  + 279.403303 - 282.768422, 360.0);
    const double m = mean * radians_per_degree;
    if (anomaly) *anomaly = mean;
    // Solve Kepler's equation for the eccentric anomaly.
    double e = m;
    for (int iter = 0; iter != 5; ++iter)
        e -= (e - eccentricity * sin(e) - m) / (1.0 - eccentricity * cos(e));
    const double y = sqrt(1.0 - eccentricity * eccentricity) * sin(e);
    return 282.768422 + atan2(y, cos(e) - eccentricity) / radians_per_degree;
}

static double elongation(double day)
{
    const double d = day - 2447892.0;
    double solar_anomaly;
    const double sun = sun_longitude(day, &solar_anomaly);
    const double mean = remainder(318.351648 + 13.1763966 * d, 360.0);
    const double perigee = remainder(36.340410 + 0.1114041 * d, 360.0);
    const double twice = 2.0 * (mean - sun);
    const double annual = sine_deg(solar_anomaly);
    const double evection = 1.2739 * sine_deg(twice - (mean - perigee));
    const double anomaly = mean - perigee + evection - (0.1858 + 0.37) * annual;
    const double centre = 6.2886 * sine_deg(anomaly) + 0.214 * sine_deg(2.0 * anomaly);
    const double orbit = mean + evection + centre - 0.1858 * annual;
    const double longitude = orbit + 0.6583 * sine_deg(2.0 * (orbit - sun));
    const double node = remainder(318.510107 - 0.0529539 * d - 0.16 * annual, 360.0);
    const double arg = (longitude - node) * radians_per_degree;
    const double projected = atan2(sin(arg) * cos(5.145366 * radians_per_degree),
                                   cos(arg)) / radians_per_degree;
    return remainder(projected + node - sun, 360.0);
}

static int64_t lunation_near(int64_t jdn)
{
    return (int64_t)floor(((double)jdn - reference_moon) / mean_lunation);
}

static bool in_domain(int64_t jdn)
{
    return jdn >= INT64_C(-97559412) && jdn <= INT64_C(102440587);
}

// A month starts on the first UTC midnight following conjunction.
// Bracket only the rising crossing around the mean phase. Never treat
// the opposite discontinuity at full moon as the start of a month.
static int64_t month_start(int64_t serial)
{
    const int64_t middle = (int64_t)floor(reference_moon + (double)serial * mean_lunation);
    int64_t before = middle - 4, after = middle + 4;
    while (before + 1 < after) {
        const int64_t probe = before + (after - before) / 2;
        if (elongation((double)probe) >= 0.0) after = probe;
        else before = probe;
    }
    return after;
}

// The January 2000 conjunction opens Shawwal 1420.
static const int64_t origin = (1420 - 1) * 12 + 9;
static bool fields(const InfiltratrTemporalCalendarProvider *self,
                   int64_t jdn, InfiltratrTemporalCalendarFields *out)
{
    (void)self;
    if (!out || !in_domain(jdn)) return false;
    int64_t serial = lunation_near(jdn);
    if (month_start(serial) > jdn) --serial;
    else if (month_start(serial + 1) <= jdn) ++serial;
    const int64_t first = month_start(serial);
    const int64_t offset = serial + origin;
    const int32_t month = (int32_t)((offset % 12 + 12) % 12);
    if (jdn < first || jdn - first >= 30) return false;
    *out = InfiltratrTemporalCalendarFields{(offset - month) / 12 + 1,
        month + 1, (int32_t)(jdn - first + 1), 0, false};
    return true;
}

static bool start(const InfiltratrTemporalCalendarProvider *self,
                  int64_t jdn, int64_t *result)
{
    InfiltratrTemporalCalendarFields date;
    if (!result || !fields(self, jdn, &date) || !in_domain(jdn - date.day + 1)) return false;
    *result = jdn - date.day + 1;
    return true;
}

static bool shift_date(const InfiltratrTemporalCalendarProvider *self,
                       int64_t jdn, int64_t months, int64_t *result)
{
    InfiltratrTemporalCalendarFields date;
    if (!result || !fields(self, jdn, &date)) return false;
    const int64_t target = (date.year - 1) * 12 + date.month - 1 - origin + months;
    if (target < -3400000 || target > 3400000) return false;
    const int64_t first = month_start(target);
    const int64_t size = month_start(target + 1) - first;
    if (size < 29 || size > 30) return false;
    const int64_t candidate = first + MIN(size, (int64_t)date.day) - 1;
    if (!in_domain(candidate)) return false;
    *result = candidate;
    return true;
}

static bool periods(const InfiltratrTemporalCalendarProvider *self, int64_t jdn,
                    int32_t amount, int64_t *result)
{
    return shift_date(self, jdn, amount, result);
}
static bool years(const InfiltratrTemporalCalendarProvider *self, int64_t jdn,
                  int32_t amount, int64_t *result)
{
    return shift_date(self, jdn, (int64_t)amount * 12, result);
}
static bool format(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn, InfiltratrTemporalCalendarDatePart part,
    char *buffer, size_t capacity, size_t *length)
{
    // Format the very same fields used for conversion and navigation.
    InfiltratrTemporalCalendarFields date;
    if (!buffer || capacity == 0U || part < INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY ||
        part > INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL ||
        !fields(self, jdn, &date)) return false;
    static const char *const months[] = {"Muharram", "Safar", "Rabiʻ I", "Rabiʻ II", "Jumada I", "Jumada II", "Rajab", "Shaʻban", "Ramadan", "Shawwal", "Dhuʻl-Qiʻdah", "Dhuʻl-Hijjah"};
    if (date.month < 1 || (size_t)date.month > G_N_ELEMENTS(months)) return false;
    const int w = (int)((jdn % 7 + 7) % 7);
    static const char *const days[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    const char *weekday = days[w];
    const char *month = months[date.month - 1];
#ifndef _WIN32
    const char *day_name = nl_langinfo((nl_item)(DAY_1 + ((w + 1) % 7)));
    if (day_name && *day_name && g_utf8_validate(day_name, -1, NULL)) weekday = day_name;
#endif
    const char *language = g_get_language_names()[0];
    const gboolean local = language && strncmp(language, "ar", 2U) == 0;
    if (local) {
        static const char *const translated[] = {"محرم", "صفر", "ربيع الأول", "ربيع الآخر", "جمادى الأولى", "جمادى الآخرة", "رجب", "شعبان", "رمضان", "شوال", "ذو القعدة", "ذو الحجة"};
        static const char *const names[] = {"الاثنين", "الثلاثاء", "الأربعاء", "الخميس", "الجمعة", "السبت", "الأحد"};
        weekday = names[w];
        month = translated[date.month - 1];
    }
    char year[96];
    const char *prefix = "";
    g_snprintf(year, sizeof year, "%s%s%" G_GINT64_FORMAT, prefix, "", (gint64)date.year);
    gchar *result = NULL;
    switch (part) {
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY: result = g_strdup_printf("%d", date.day); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_MONTH: result = g_strdup(month); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_YEAR: result = g_strdup(year); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_SHORT:
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL: {
        const gboolean full = part == INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL;
        result = g_strdup_printf("%s%s%d %s %s%s", full ? weekday : "", full ? ", " : "",
                                 date.day, month, year, (local ? " هـ" : " AH"));
        break;
    }
    default: return false;
    }
    if (local) {
        static const char *const digits[] = {"٠", "١", "٢", "٣", "٤", "٥", "٦", "٧", "٨", "٩"};
        GString *text = g_string_new(NULL);
        for (const char *p = result; *p; ++p) {
            if (*p >= '0' && *p <= '9') g_string_append(text, digits[*p - '0']);
            else g_string_append_c(text, *p);
        }
        g_free(result);
        result = g_string_free(text, FALSE);
    }
    const size_t size = strlen(result);
    if (size >= capacity) { g_free(result); return false; }
    memcpy(buffer, result, size + 1U);
    if (length) *length = size;
    g_free(result);
    return true;
}
static const InfiltratrTemporalResourceMetadata metadata = {
    sizeof(InfiltratrTemporalResourceMetadata),
    INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    INFILTRATR_TEMPORAL_RESOURCE_CALENDAR,RESOURCE_ID,INFILTRATR_TEMPORAL_DISPLAY_NAME,false,false,false
};
static const InfiltratrTemporalCalendarProvider provider = {
    sizeof(InfiltratrTemporalCalendarProvider),
    INFILTRATR_TEMPORAL_CALENDAR_PROVIDER_ABI,RESOURCE_ID,
    fields,format,start,periods,years
};
#if defined(_WIN32)
#define RESOURCE_EXPORT __declspec(dllexport)
#else
#define RESOURCE_EXPORT __attribute__((visibility("default")))
#endif
extern "C" RESOURCE_EXPORT const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1(void);
extern "C" RESOURCE_EXPORT const InfiltratrTemporalCalendarProvider *infiltratr_temporal_calendar_provider_v1(void);
extern "C" RESOURCE_EXPORT const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1(void) { return &metadata; }
extern "C" RESOURCE_EXPORT const InfiltratrTemporalCalendarProvider *infiltratr_temporal_calendar_provider_v1(void) { return &provider; }
