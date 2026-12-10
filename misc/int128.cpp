#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
using i128 = __int128_t;

i128 parse(const string &str) {
    i128 v = 0;
    for (const char chr : str) {
        if ('0' <= chr && chr <= '9') {
            v *= 10;
            v += chr - '0';
        }
    }
    if (str[0] == '-') v *= -1;
    return v;
}

string to_string(i128 v) {
    string res = "";
    i128 num = v;

    bool negative = false;
    if (num < 0) {
        negative = true;
        num *= -1;
    }
    do {
        res += char((num % 10) + '0');
        num /= 10;
    } while ((num > 0));
    if (negative) res += '-';

    reverse(res.begin(), res.end());
    return res;
}

istream& operator>>(istream& is, i128 &val) {
    string str;
    if (is >> str) val = parse(str);
    return is;
}

ostream& operator<<(ostream& os, i128 val) {
    return os << to_string(val);
}
