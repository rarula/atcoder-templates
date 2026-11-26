#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include "geometry2f.cpp"

// from https://github.com/rarula/atcoder-templates
namespace geometry2i {
    using T = ll;
    using F = long double;

    struct vec {
        T x, y;

        // ベクトルの長さの2乗を返す
        T norm2() const {
            return x*x + y*y;
        }

        // ベクトルの長さを返す
        F norm() const {
            return sqrt(static_cast<F>(norm2()));
        }

        vec(T x = 0, T y = 0) : x(x), y(y) {}
        vec& operator+=(const vec& v) {
            x += v.x;
            y += v.y;
            return *this;
        }
        vec& operator-=(const vec& v) {
            x -= v.x;
            y -= v.y;
            return *this;
        }
        vec& operator*=(T s) {
            x *= s;
            y *= s;
            return *this;
        }
        vec& operator/=(T s) {
            x /= s;
            y /= s;
            return *this;
        }
        vec operator+() const {
            return vec(*this);
        }
        vec operator-() const {
            return vec(-x, -y);
        }

        friend vec operator+(const vec& l, const vec& r) {
            return vec(l) += r;
        }
        friend vec operator-(const vec& l, const vec& r) {
            return vec(l) -= r;
        }
        friend vec operator*(const vec& l, T r) {
            return vec(l) *= r;
        }
        friend vec operator*(T r, const vec& l) {
            return vec(l) *= r;
        }
        friend vec operator/(const vec& l, T r) {
            return vec(l) /= r;
        }
        friend vec operator/(T r, const vec& l) {
            return vec(l) /= r;
        }
        friend istream& operator>>(istream& is, vec& v) {
            is >> v.x >> v.y;
            return is;
        }
    };

    // 反時計回りに90度回転したベクトルを返す
    vec normal(const vec& v) {
        return vec(-v.y, v.x);
    }

    // 内積 : a・b = |a||b|cosθ
    T dot(const vec& a, const vec& b) {
        return a.x*b.x + a.y*b.y;
    }

    // 外積 : a×b = |a||b|sinθ
    T cross(const vec& a, const vec& b) {
        return a.x*b.y - a.y*b.x;
    }

    // a と b が平行なとき true を返す
    bool is_parallel(const vec& a, const vec& b) {
        return cross(a, b) == 0;
    }

    // a と b が直交するとき true を返す
    bool is_orthogonal(const vec& a, const vec& b) {
        return dot(a, b) == 0;
    }

    struct line {
        vec s, t;
        vec dir() const {
            return t - s;
        }

        line(vec s = vec(), vec t = vec()) : s(s), t(t) {}

        // この直線と点 p の位置関係を返す
        // -  +1 : (点sを基準に) st から見て tp が 反時計回り に曲がるとき
        // -  -1 : (点sを基準に) st から見て tp が 時計回り に曲がるとき
        // -  +2 : 点 t, s, p がこの順番で 同一直線上 にあるとき
        // -  -2 : 点 s, t, p がこの順番で 同一直線上 にあるとき
        // -   0 : 点 s, p, t がこの順番で 同一直線上 にあるとき
        int ccw(const vec& p) const {
            if (cross(dir(), p - s) > 0) return +1;
            if (cross(dir(), p - s) < 0) return -1;
            if (dot(dir(), p - s) < 0) return +2;
            if (dot(dir(), t - p) < 0) return -2;
            return 0;
        }

        friend istream& operator>>(istream& is, line& l) {
            is >> l.s >> l.t;
            return is;
        }
    };

    struct segment : line {
        segment(vec s = vec(), vec t = vec()) : line(s, t) {}
    };

    // 直線 l と点 p が交わるとき true を返す
    bool intersect(const line& l, const vec& p) {
        return abs(l.ccw(p)) != 1;
    }

    // 直線 a と直線 b が交わるとき true を返す
    bool intersect(const line& a, const line& b) {
        return !is_parallel(a.dir(), b.dir());
    }

    // 線分 s と点 p が交わるとき true を返す
    bool intersect(const segment& s, const vec& p) {
        return s.ccw(p) == 0;
    }

    // 線分 a と線分 b が交わるとき true を返す
    bool intersect(const segment& a, const segment& b) {
        return a.ccw(b.s) * a.ccw(b.t) <= 0 && b.ccw(a.s) * b.ccw(a.t) <= 0;
    }

    // 点 a と点 b の距離を返す
    F distance(const vec& a, const vec& b) {
        return (b - a).norm();
    }

    // 直線 l と点 p の距離を返す (点 p から直線 l のどこかへの最短距離)
    F distance(const line& l, const vec& p) {
        return abs(cross(l.dir(), p - l.s) / l.dir().norm());
    }

    // 直線 a と直線 b の距離を返す (交わるときは 0)
    F distance(const line& a, const line& b) {
        if (intersect(a, b)) return 0;
        return distance(a, b.s);
    }

    // 線分 s と点 p の距離を返す (点 p から線分 s のどこかへの最短距離)
    F distance(const segment& s, const vec& p) {
        if (dot(s.t - s.s, p - s.s) < 0) return distance(s.s, p);
        if (dot(s.s - s.t, p - s.t) < 0) return distance(s.t, p);
        return distance(static_cast<line>(s), p);
    }

    // 線分 a と線分 b の距離を返す (交わるときは 0)
    F distance(const segment& a, const segment& b) {
        if (intersect(a, b)) return 0;
        return min({ distance(a, b.s), distance(a, b.t), distance(b, a.s), distance(b, a.t) });
    }

    using polygon = vector<vec>;

    // 多角形 g が凸包のとき true を返す
    bool is_convex(const polygon& g) {
        int size = g.size();
        for (int i = 0; i < size; i++) {
            if (line(g[i], g[(i + 1) % size]).ccw(g[(i + 2) % size]) == -1) return false;
        }
        return true;
    }

    // 多角形 g の符号付き面積を返す
    F signed_area(const polygon& g) {
        F s = 0;
        int size = g.size();
        for (int i = 0; i < size; i++) {
            s += cross(g[i], g[(i + 1) % size]);
        }
        return s / 2.0;
    }

    // 多角形 g の面積を返す
    F area(const polygon& g) {
        return abs(signed_area(g));
    }

    enum { OUTSIDE, INSIDE, ON };

    // 点 p が多角形 g の内部にあるとき `INSIDE`, 辺上にあるとき `ON`, 外部にあるとき `OUTSIDE` を返す
    int contains(const polygon& g, const vec& p) {
        bool inside = false;
        int size = g.size();
        for (int i = 0; i < size; i++) {
            vec pa = g[i] - p;
            vec pb = g[(i + 1) % size] - p;
            if (pa.y > pb.y) swap(pa, pb);
            if (pa.y <= 0 && 0 < pb.y && cross(pa, pb) < 0) inside = !inside;
            if (cross(pa, pb) == 0 && dot(pa, pb) <= 0) return ON;
        }
        return inside ? INSIDE : OUTSIDE;
    }

    // 凸包を返す (凸包の点は反時計回りに並ぶ)
    polygon convex_hull(vector<vec>& points) {
        int size = points.size();
        if (size <= 2) return points;
        auto cmp = [&](const vec& l, const vec& r) -> bool {
            if (l.y < r.y) return true;
            if (l.y > r.y) return false;
            if (l.x < r.x) return true;
            return false;
        };
        sort(points.begin(), points.end(), cmp);
        vector<vec> g1, g2;
        for (int i = 0; i < 2; i++) {
            g1.push_back(points[i]);
            g2.push_back(points[i]);
        }
        for (int i = 2; i < size; i++) {
            while (g1.size() >= 2 && line(g1[g1.size() - 2], g1[g1.size() - 1]).ccw(points[i]) == -1) g1.pop_back();
            while (g2.size() >= 2 && line(g2[g2.size() - 2], g2[g2.size() - 1]).ccw(points[i]) == 1) g2.pop_back();
            g1.push_back(points[i]);
            g2.push_back(points[i]);
        }
        polygon g = g1;
        int size2 = g2.size();
        for (int i = size2 - 2; i >= 1; i--) g.push_back(g2[i]);
        return g;
    }

    struct circle {
        vec p; T r;
        circle(vec p = vec(), T r = 0) : p(p), r(r) {}
        friend istream& operator>>(istream& is, circle& c) {
            is >> c.p >> c.r;
            return is;
        }
    };

    // 点 p が円 c の内部にあるとき `INSIDE`, 円周上にあるとき `ON`, 外部にあるとき `OUTSIDE` を返す
    int contains(const circle& c, const vec& p) {
        T d2 = (p - c.p).norm2();
        if (d2 < c.r * c.r) return INSIDE;
        if (d2 == c.r * c.r) return ON;
        return OUTSIDE;
    }

    // 円 a と円 b の位置関係を返す
    // -  4 : 2円が離れている
    // -  3 : 2円が外接する
    // -  2 : 2円が2点で交わる
    // -  1 : 2円が内接する
    // -  0 : 2円のうち一方が他方の内部にある
    int intersect(const circle& a, const circle& b) {
        T d2 = (b.p - a.p).norm2();
        if (d2 > (a.r + b.r) * (a.r + b.r)) return 4;
        if (d2 == (a.r + b.r) * (a.r + b.r)) return 3;
        if (d2 == abs(a.r - b.r) * abs(a.r - b.r)) return 1;
        if (d2 < abs(a.r - b.r) * abs(a.r - b.r)) return 0;
        return 2;
    }

    // geometry2f::vec to_float(const vec& v) {
    //     return geometry2f::vec(static_cast<geometry2f::T>(v.x), static_cast<geometry2f::T>(v.y));
    // }

    // geometry2f::line to_float(const line& l) {
    //     return geometry2f::line(to_float(l.s), to_float(l.t));
    // }

    // geometry2f::segment to_float(const segment& s) {
    //     return geometry2f::segment(to_float(s.s), to_float(s.t));
    // }

    // geometry2f::circle to_float(const circle& c) {
    //     return geometry2f::circle(to_float(c.p), static_cast<geometry2f::T>(c.r));
    // }

    // geometry2f::polygon to_float(const polygon& g) {
    //     geometry2f::polygon res;
    //     for (const auto& p : g) res.push_back(to_float(p));
    //     return res;
    // }
}
using namespace geometry2i;
