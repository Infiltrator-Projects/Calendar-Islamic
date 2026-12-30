> Historical notes for the previous implementation at `c1dab98dce30`. See the [current design](../README.md#design).

# Islamic Computational Calendar

Islamic chronology and provider formatting remain local; Common 1.19.81 (a99ef676b0e43c7e645c81756e3fd38be0a54406) provides authoritative arithmetic, civil/JDN coordinates, provider ABI and validation. The actual Common submodule is built and linked into this provider instead of copying Common files. Native offline installer and accuracy fixtures are still required for release.
