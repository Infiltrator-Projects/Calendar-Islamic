# Islamic Computational Calendar

This projecting lunar calendar chooses the first UTC midnight following a calculated conjunction. The crescent can remain invisible after conjunction. An authority can therefore assign a different date. A lunar month here depends on a solar and lunar orbit approximation, separate from the alternating civil calendar.

The InfiltratorOS calendar resource `islamic` implements the rules in the [Islamic Computational Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=15) from page 15
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Islamic Computational Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The extended solver is a mathematical projection. An ephemeris with more terms can cross midnight on the other side. Keep the time standard and model version with any historical analysis.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Islamic Computational.so` and `/System/Resources/Manuals/Calendars/Islamic Computational.pdf`. The package identifier remains `calendar-islamic`.
