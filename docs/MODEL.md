# Islamic Computational Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

This projecting lunar calendar chooses the first UTC midnight following a calculated conjunction. The crescent can remain invisible after conjunction. An authority can therefore assign a different date. A lunar month here depends on a solar and lunar orbit approximation, separate from the alternating civil calendar.

Use the conjunction chapter and select the midnight after each rising zero in lunar elongation. Lunation k=0 opens Shawwal 1420. Let r=17037+k. Return year 1+floor(r/12), month 1+(r mod 12), day J−start(k)+1. For inverse conversion set k=12(Y−1)+M−1−17037. Adjacent starts give the legal length. Advance k by periods or by twelve times the year displacement.
