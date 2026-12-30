# Islamic Computational Calendar · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

This projecting lunar calendar chooses the first UTC midnight following a calculated conjunction. The crescent can remain invisible after conjunction. An authority can therefore assign a different date. A lunar month here depends on a solar and lunar orbit approximation, separate from the alternating civil calendar.

## Construction and inverse conversion

Use the conjunction chapter and select the midnight after each rising zero in lunar elongation. Lunation k=0 opens Shawwal 1420. Let r=17037+k. Return year 1+floor(r/12), month 1+(r mod 12), day J−start(k)+1. For inverse conversion set k=12(Y−1)+M−1−17037. Adjacent starts give the legal length. Advance k by periods or by twelve times the year displacement.

## Worked example

The conjunction of 6 January 2000 is followed by midnight 7 January, JDN 2451551. Serial 17037 gives quotient 1419, remainder 9. The result is 1 Shawwal 1420. The January 2001 conjunction was on the 24th UT. The following midnight gives 1 Dhuʻl-Qiʻdah 1421.

## Scope and uncertainty

The extended solver is a mathematical projection. An ephemeris with more terms can cross midnight on the other side. Keep the time standard and model version with any historical analysis.

## Display conventions

Append AH or هـ. Arabic display uses Eastern Arabic digits starting at U+0660.

### Ordered vocabulary and tables

| Set | Values in calendar order |
| --- | --- |
| Months | Muharram, Safar, Rabiʻ I, Rabiʻ II, Jumada I, Jumada II, Rajab, Shaʻban, Ramadan, Shawwal, Dhuʻl-Qiʻdah, Dhuʻl-Hijjah |
| Weekdays | Monday, Tuesday, Wednesday, Thursday, Friday, Saturday, Sunday |
| Local month names | محرم, صفر, ربيع الأول, ربيع الآخر, جمادى الأولى, جمادى الآخرة, رجب, شعبان, رمضان, شوال, ذو القعدة, ذو الحجة |
| Local weekdays | الاثنين, الثلاثاء, الأربعاء, الخميس, الجمعة, السبت, الأحد |

Language tags recognised by the embedded selector include ar, en.

## Day numbers and arithmetic

Use J for the integral Julian day number of the local civil date. Astronomical JD changes its integer at noon. On an already selected civil time axis J=floor(JD+0.5). At UTC midnight on 1 January 1970 JD=2440587.5, so J=2440588. A different civil offset can select a neighbouring date. The provider receives J after this choice. It never changes the underlying event instant.

For positive divisor b define div(a,b)=floor(a/b) and mod(a,b)=a−b×div(a,b). Thus div(−1,7)=−1 and mod(−1,7)=6. Correct a negative machine remainder before using it as an array index. The seven-day civil weekday index is J mod 7, where Monday is zero. Check the alignment at J=2451545, Saturday 1 January 2000. A proposal with days outside the week needs its own weekday rule.

### Gregorian and Julian coordinates

For astronomical year Y, count t=Y−1 complete years from the start of year 1. Year 0 means 1 BCE. Define the two January starts below.

```text
Gregorian = 1721426 + 365t + div(t,4) − div(t,100) + div(t,400)
Julian    = 1721424 + 365t + div(t,4)
```

Gregorian intercalation keeps multiples of four except centuries indivisible by 400. Julian keeps every multiple of four. A common year uses month lengths 31,28,31,30,31,30,31,31,30,31,30,31. Its month offsets are 0,31,59,90,120,151,181,212,243,273,304,334. Add one after February in a long year, then add day minus one. Validate month and day before doing the addition. The same formulas work on either side of the era with floor division.

### Inverting a monotone sequence

For a start function A, find y with A(y)≤J<A(y+1). Bracket the solution by doubling a signed interval about a known epoch or use whole cycles. Bisect until adjacent. Then subtract the selected start and walk the lengths in chronological order. If the remainder equals a period length, move to the next period. For nonuniform year labels, solve in the underlying coordinate and apply the era or cyclical transformation last.

```text
while upper − lower > 1
    middle ← lower + floor((upper − lower) / 2)
    if A(middle) ≤ J then lower ← middle else upper ← middle
remainder ← J − A(lower)
for each existing period in chronological order
    if remainder < length then return period, remainder + first_day
    remainder ← remainder − length
reject inconsistent evidence
```

Compute in checked arithmetic. On wide year domains avoid forming a product before range checks. In particular guard subtraction from the minimum signed day and shifting past the last representable period. Results outside the stated domain do not wrap.

### Navigation

For a fixed number N of chronological periods, let k be the zero-based chronological position. For a move of a periods compute z=k+a, carry div(z,N) years and select mod(z,N). For variable calendars step a serial month index or look up the adjoining year. Keep the source ordinal day, capped at the target length. A zero displacement preserves the original J exactly. A year move preserves the named period except where the profile specifies a missing period. A clamped move can lose information, so a round trip is guaranteed only if no day was clipped and no leap identity was lost.

Public fields are year, month, day, auxiliary and special in that order. Unless the chapter overrides them, months and days start at one, auxiliary is zero and special is false. Find the period start by subtracting day minus its origin. A week, festival or unnumbered interval can change the interpretation. The ABI directly exposes J to fields, formatting, period start, period movement and year movement. The inverse algorithm above is also useful for constructing test evidence.

## Extended orbital calculation

Use the midnight coordinate t=JD+0.5, whose integer part represents the UTC civil day. In this section all trig inputs and outputs are degrees. Define wrap(a)=a−360floor(a/360+0.5), giving [−180°,180°). Let P=365.242191, u=t−2447892 and e=0.016713.

1. Calculate M=wrap(360u/P+279.403303−282.768422). Starting with E=M, apply three Newton steps E←E−(E−M−e sin(E)/r)/(1−e cos(E)). Define solar longitude S=282.768422+atan2(√(1−e²)sin(E),cos(E)−e).
2. Set L=wrap(318.351648+13.1763966u), p=wrap(36.340410+0.1114041u). Evection V=1.2739 sin(L+p−2S). The adjusted anomaly A=L−p+V−0.5558 sin(M).
3. Compute B=L+V+6.2886 sin(A)+0.214 sin(2A)−0.1858 sin(M). Let N=wrap(318.510107−0.0529539u−0.16 sin(M)). The lunar argument F=B+0.6583 sin(2(B−S))−N.
4. The signed elongation is wrap(atan2(sin(F)cos(5.145366),cos(F))+N−S). Search for a negative to nonnegative transition close to zero. The wrap at opposition crosses in the opposite direction.

For lunation k use nominal start 2451550.76+k×360/(13.1763966−360/P). Begin four days before its floor. At trial steps 4, 2, 1 days advance the lower bound by that step if elongation at the trial midnight minus its zone fraction is negative. Return the lower bound plus one. UTC uses zero zone. The event’s containing local date is the preceding day in this discrete scheme. To find k from a date, floor the inverse nominal expression and verify the neighbouring starts. A computed month lasting outside 29–30 days requires investigation.


### Numerical construction without a maths library

Use radians for trigonometric arguments unless an angle is explicitly given in degrees. Let r=π/180, with π≈3.14159265358979323846. Keep at least binary64 precision, reduce angles before conversion to radians and disable automatic contraction when matching the published arithmetic. Retain extra precision for phase offsets. Round only at the stated boundaries.

For sine and cosine in degrees, subtract the nearest multiple of 90°. If the reduced radian angle is x, start with sin term x and cos term 1. For n=1…9 multiply the preceding terms respectively by −x²/((2n)(2n+1)) and −x²/((2n−1)(2n)). Sum each series. Restore the quadrant by repeatedly replacing (sin,cos) with (cos,−sin) for each quarter turn modulo four. Magnitude is at most π/4 before summing.

For atan2(y,x), divide the smaller absolute component by the larger. If that ratio t exceeds √2−1, substitute (t−1)/(t+1) and add π/4 to the arctangent afterwards. Evaluate the alternating odd series t−t³/3+t⁵/5… through degree 41. Undo a swapped axis with π/2 minus the angle and use the original signs for the quadrant. Reject a zero vector. For acos(c) use atan2(√((1−c)(1+c)),c). For nonnegative square roots scale by powers of four into [1,4), iterate u←(u+x/u)/2 from 2 until stable, then restore the corresponding powers of two. Return zero directly at zero.

The chosen approximations define reproducible software readings. Numerical agreement to an output unit does not establish equal accuracy against a measured sky. Compare the displayed unit exactly for the selected model. Track observed or tabulated errors separately, especially at a calendar midnight or a grazing horizon.

## Provider interface

The module is `Islamic Computational Calendar.so`. Its stable identifier is `islamic`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_calendar.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `40229eeab44333eb49039826aca43e6e70e5259b`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_calendar_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 1. Set ID, exact display name `Islamic Computational Calendar` and the flags below. Use the same ID in the callback table. Keep the calendar symbols unversioned.

The inclusive input interval is **-97559412 to 102440587 JDN**. Representability and historical evidence have different limits. The three clock capability flags are false. The table stores size, version, calendar ID, fields_from_jdn, format, period_start, add_periods and add_years. Every callback starts with self and signed 64-bit JDN. Return fields through a pointer to signed 64-bit year, three signed 32-bit fields month, day, auxiliary, and a boolean special, in order. The last three operations output a signed 64-bit JDN. The two movement calls take a signed 32-bit delta before that pointer.

Format takes a date part after JDN, then destination, capacity and optional length. The public codes are 1 day, 2 month, 3 year, 4 short and 5 full. Reject code zero and unsupported parts. Use the part’s label alone for a component. For the ordinary English form write day, month, year separated by spaces. Full prepends the weekday, comma and space.

Read a language list in the order LANGUAGE, LC_ALL, LC_MESSAGES, LANG where supported. Scan complete tokens with region or encoding suffixes. Prefer the explicit local vocabulary when matched. Use the English fallback if no supported selection exists. For a host-supplied name accept only a nonempty, bounded and valid UTF-8 string. In the C locale use the English names. The optional weak host hooks are getenv and nl_langinfo where applicable. A missing hook must leave the fallback usable.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

The independent [period generator](../../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **18,605 consecutive days**, JDN 2451551 through 2470155, in 630 represented periods. It checks every field and period start, walks both directions by one and seven periods and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2451551. The full English face must be `Friday, 1 Shawwal 1420 AH`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Tabular Hijri variants and epoch conventions](<https://cldr.unicode.org/development/development-process/design-proposals/islamic-calendar-types>)
- [US Naval Observatory · phases of the Moon](<https://aa.usno.navy.mil/data/MoonPhases>)
- [Dershowitz and Reingold · Calendrical Calculations, research catalogue](<https://reingold.co/calendars.shtml>)
- [NASA catalogues · January 2001 new moon](<https://eclipse.gsfc.nasa.gov/phase/phases2001.html>)
- [US Naval Observatory · absolute day conversion](<https://aa.usno.navy.mil/faq/JD_formula.html>)
