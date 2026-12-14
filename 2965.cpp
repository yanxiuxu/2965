#include <bits/stdc++.h>

using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;

const ull p = 1000000007ULL;

ull pw(ull a,ull e){
    a %= p;
    ull r = 1;
    while(e > 0){
        if(e & 1) r = r * a % p;
        a = a * a % p;
        e >>= 1;
    }
    return r;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int T = 0;
    std::cin >> T;
    while(T --){
        ull n,m;
        std::cin >> n >> m;
        ull lim = std::min(n,m);
        ull ans = 0, P = 1;
        for(ull L = 1;L <= lim; ){
            ull A = n / L, c = m / L;
            ull R = std::min(n / A, m / c);
            if(R > lim) R = lim;
            ull len = R - L + 1;

            ull geo = 1, cn = c % p;
            if(len > 1){
                ull q = (A % p) * (c % p) % p;
                if(q == 1) geo = len % p;
                else geo = (pw(q,len) + p - 1) % p * pw((q + p - 1) % p, p - 2) % p;
                cn = pw(c % p,len);
            }

            ull head = (A % p == 1) ? 1 : pw(A % p,L);
            ull term = P * head % p * (c % p) % p * geo % p;
            ans = (ans + term) % p;

            P = P * cn % p;

            L = R + 1;
        }
        std::cout << ans % p << "\n";
    }
    return 0;
}
