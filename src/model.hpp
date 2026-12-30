// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "core.hpp"
#include "orbit.hpp"
#include "angles.hpp"

namespace calendar {
inline constexpr Day low = -97559412, high = 102440587;
constexpr bool valid(Day j) { return j>=low && j<=high; }
// The first midnight following conjunction opens a computational month.
// January 2000's conjunction is the beginning of Shawwal 1420 AH.
constexpr Day shawwal=1419*12+9;
inline Day startOf(Day k) {
    return sky::memo<512>(k,[=] {
        return sky::midnightAfter(k,[](Day) { return 0.0; });
    });
}
inline Day monthOf(Day j) {
    Day k=sky::estimate(j);
    const Day a=startOf(k);
    if (j<a) return k-1;
    if (j-a>=29 && j>=startOf(k+1)) return k+1;
    return k;
}
inline bool readDate(Day j,Date& d) {
    const Day k=monthOf(j);
    const Day n=j-startOf(k);
    if (n<0 || n>=30) return false;
    d={1+quotient(k+shawwal,12),1+wrap(k+shawwal,12),1+static_cast<int>(n),0,false};
    return true;
}
inline bool move(Day j,Day amount,bool years,Day& out) {
    const Day k=monthOf(j), target=k+amount*(years ? 12 : 1);
    if (target<sky::estimate(low)-1 || target>sky::estimate(high)+1) return false;
    const Day a=startOf(target);
    const int len=static_cast<int>(startOf(target+1)-a);
    if (len<29 || len>30) return false;
    out=a+lesser(len-1,static_cast<int>(j-startOf(k)));
    return true;
}

inline bool first(Day j, Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    out = j - (d.day-1);
    return true;
}
} // namespace calendar
