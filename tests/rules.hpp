// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/GUIDE.pdf for epochs and sources.
// Kepler fixed point iteration and complex-plane projection.
#include <complex>
long double elongation(I j) {
    using C=std::complex<long double>;
    const long double rad=std::acos(-1.L)/180;
    auto unit=[=](long double a){return std::polar(1.L,a*rad);};
    auto sn=[&](long double a){return unit(a).imag();};
    long double t=j-2447892;
    long double M=360*t/365.242191L-3.365119L,E=M;
    constexpr long double e=0.016713L;
    for(int i=0;i<12;++i) E=M+e*sn(E)/rad;
    long double sun=282.768422L+std::arg(C(unit(E).real()-e,std::sqrt(1-e*e)*sn(E)))/rad;
    long double l=318.351648L+13.1763966L*t;
    long double p=36.340410L+0.1114041L*t;
    l+=1.2739L*sn(l+p-2*sun);
    auto a=l-p-0.5558L*sn(M);
    l+=6.2886L*sn(a)+0.214L*sn(2*a)-0.1858L*sn(M);
    l+=0.6583L*sn(2*(l-sun));
    auto node=318.510107L-0.0529539L*t-0.16L*sn(M);
    auto v=unit(l-node);
    return std::arg(C(v.real(),v.imag()*unit(5.145366L).real())*unit(node-sun));
}
template<class Append> void construct(Append add) {
    // Midnight immediately after the conjunction. Use a daily sign scan.
    I start=civil(2000,1,7);
    int number=1420*12+9-12;
    for(I j=start+1;j<=civil(2051,1,1);++j){
        if(elongation(j-1)<0 && elongation(j)>=0) {
            REQUIRE(j-start==29 || j-start==30);
            add(start,1+number/12,1+number%12,int(j-start));
            ++number;
            start=j;
        }
    }
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};

    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    return i+delta*12;
}
