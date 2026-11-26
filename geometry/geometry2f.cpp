#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
namespace geometry2f {
    using T = double;
    const T eps = 1e-9;
    const T pi = acos(static_cast<T>(-1.0));

    // eps を考慮して a と b が等しいとき true を返す
    bool equal(T a, T b) {
        return abs(a - b) < eps;
    }

    // ラジアンを度に変換する
    T rad2deg(T rad) {
        return rad * 180.0 / pi;
    }

    // 度をラジアンに変換する
    T deg2rad(T deg) {
        return deg * pi / 180.0;
    }

    struct vec {
        T x, y;

        // ベクトルの長さの2乗を返す
        T norm2() const {
            return x*x + y*y;
        }

        // ベクトルの長さを返す
        T norm() const {
            return sqrt(norm2());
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

        // 正規化したベクトルを返す
        vec normalized() const {
            return vec(*this) / norm();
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

    // 反時計回りに theta ラジアン回転したベクトルを返す
    vec rotate(const vec& v, T theta) {
        T x = v.x * cos(theta) - v.y * sin(theta);
        T y = v.x * sin(theta) + v.y * cos(theta);
        return vec(x, y);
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
        return equal(cross(a, b), 0.0);
    }

    // a と b が直交するとき true を返す
    bool is_orthogonal(const vec& a, const vec& b) {
        return equal(dot(a, b), 0.0);
    }

    struct line {
        vec s, t;

        // 方向ベクトルを返す
        vec dir() const {
            return t - s;
        }

        line(vec s = vec(), vec t = vec()) : s(s), t(t) {}

        // 直線の方程式 ax + by + c = 0 から直線を作る
        line(T a, T b, T c) {
            assert(!equal(a, 0.0) || !equal(b, 0.0));
            if (equal(b, 0.0)) {
                s = vec(-c / a, 0);
                t = vec(-c / a, 1);
            }
            else if (equal(a, 0.0)) {
                s = vec(0, -c / b);
                t = vec(1, -c / b);
            }
            else {
                s = vec(0, -c / b);
                t = vec(1, (-c - a) / b);
            }
        }

        // この直線と点 p の位置関係を返す
        // -  +1 : (点sを基準に) st から見て tp が 反時計回り に曲がるとき
        // -  -1 : (点sを基準に) st から見て tp が 時計回り に曲がるとき
        // -  +2 : 点 t, s, p がこの順番で 同一直線上 にあるとき
        // -  -2 : 点 s, t, p がこの順番で 同一直線上 にあるとき
        // -   0 : 点 s, p, t がこの順番で 同一直線上 にあるとき
        int ccw(const vec& p) const {
            if (cross(dir(), p - s) > eps) return +1;
            if (cross(dir(), p - s) < -eps) return -1;
            if (dot(dir(), p - s) < -eps) return +2;
            if (dot(dir(), t - p) < -eps) return -2;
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

    // 直線 l に点 p から垂線を下ろしたときの交点を返す
    vec projection(const line& l, const vec& p) {
        vec sp = p - l.s;
        vec st = l.t - l.s;
        return l.s + (dot(sp, st) / st.norm2()) * st;
    }

    // 直線 l を軸として点 p を対称移動した点を返す
    vec reflection(const line& l, const vec& p) {
        vec q = projection(l, p);
        vec pq = q - p;
        return q + pq;
    }

    // 直線 l と直線 b の交点を返す
    vec crosspoint(const line& a, const line& b) {
        assert(intersect(a, b));
        T s1 = cross(b.t - a.s, b.dir());
        T s2 = cross(a.dir(), b.dir());
        return a.s + a.dir() * abs(s1 / s2);
    }

    // 線分 a と線分 b の交点を返す
    vec crosspoint(const segment& a, const segment& b) {
        assert(intersect(a, b));
        return crosspoint(static_cast<line>(a), static_cast<line>(b));
    }

    // 点 a と点 b の距離を返す
    T distance(const vec& a, const vec& b) {
        return (b - a).norm();
    }

    // 直線 l と点 p の距離を返す (点 p から直線 l のどこかへの最短距離)
    T distance(const line& l, const vec& p) {
        return abs(cross(l.dir(), p - l.s) / l.dir().norm());
    }

    // 直線 a と直線 b の距離を返す (交わるときは 0)
    T distance(const line& a, const line& b) {
        if (intersect(a, b)) return 0;
        return distance(a, b.s);
    }

    // 線分 s と点 p の距離を返す (点 p から線分 s のどこかへの最短距離)
    T distance(const segment& s, const vec& p) {
        if (dot(s.t - s.s, p - s.s) < eps) return distance(s.s, p);
        if (dot(s.s - s.t, p - s.t) < eps) return distance(s.t, p);
        return distance(static_cast<line>(s), p);
    }

    // 線分 a と線分 b の距離を返す (交わるときは 0)
    T distance(const segment& a, const segment& b) {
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
    T signed_area(const polygon& g) {
        T s = 0;
        int size = g.size();
        for (int i = 0; i < size; i++) {
            s += cross(g[i], g[(i + 1) % size]);
        }
        return s / 2.0;
    }

    // 多角形 g の面積を返す
    T area(const polygon& g) {
        return abs(signed_area(g));
    }

    struct circle {
        vec p; T r;
        circle(vec p = vec(), T r = 0) : p(p), r(r) {}
        friend istream& operator>>(istream& is, circle& c) {
            is >> c.p >> c.r;
            return is;
        }
    };

    enum { OUTSIDE, INSIDE, ON };

    // 点 p が円 c の内部にあるとき `INSIDE`, 円周上にあるとき `ON`, 外部にあるとき `OUTSIDE` を返す
    int contains(const circle& c, const vec& p) {
        T d2 = (p - c.p).norm2();
        if (d2 < c.r * c.r) return INSIDE;
        if (equal(d2, c.r * c.r)) return ON;
        return OUTSIDE;
    }

    // 円 a と円 b の位置関係を返す
    // -  4 : 2円が離れている
    // -  3 : 2円が外接する
    // -  2 : 2円が2点で交わる
    // -  1 : 2円が内接する
    // -  0 : 2円のうち一方が他方の内部にある
    int intersect(const circle& a, const circle& b) {
        T d = distance(a.p, b.p);
        if (d > a.r + b.r + eps) return 4;
        if (equal(d, a.r + b.r)) return 3;
        if (equal(d, abs(a.r - b.r))) return 1;
        if (d < abs(a.r - b.r) - eps) return 0;
        return 2;
    }

    // 円 c と直線 l が交わるとき true を返す
    bool intersect(const circle& c, const line& l) {
        return distance(l, c.p) < c.r + eps;
    }

    // 三角形 abc の内接円を返す
    circle incircle(const vec& a, const vec& b, const vec& c) {
        T ab = (a - b).norm();
        T bc = (b - c).norm();
        T ca = (c - a).norm();
        T x = (bc * a.x + ca * b.x + ab * c.x) / (ab + bc + ca);
        T y = (bc * a.y + ca * b.y + ab * c.y) / (ab + bc + ca);
        T r = distance(line(a, b), vec(x, y));
        return circle(vec(x, y), r);
    }

    // 円 c と直線 l の交点を返す
    vector<vec> crosspoint(const circle& c, const line& l) {
        vector<vec> res;
        T d = distance(l, c.p);
        if (d > c.r + eps) {
            return res; // 交わらない
        }
        vec h = projection(l, c.p);
        if (equal(d, c.r)) {
            res.push_back(h);
            return res; // 接する
        }
        vec e = l.dir().normalized();
        T t = sqrt(c.r * c.r - d * d);
        res.push_back(h - e * t);
        res.push_back(h + e * t);
        return res; // 2点で交わる
    }

    // 円 a と円 b の交点を返す
    vector<vec> crosspoint(const circle& a, const circle& b) {
        vector<vec> res;
        int type = intersect(a, b);
        if (type == 0 || type == 4) return res; // 交わらない
        line l(2 * (b.p.x - a.p.x), 2 * (b.p.y - a.p.y), a.p.norm2() - b.p.norm2() + b.r * b.r - a.r * a.r);
        if (type == 1 || type == 3) {
            auto points = crosspoint(a, l);
            res.push_back(points[0]);
            return res; // 接する
        }
        auto points = crosspoint(a, l);
        res.push_back(points[0]);
        res.push_back(points[1]);
        return res; // 2点で交わる
    }

    // 点 p から円 c に引いた接線の接点を返す
    vector<vec> tangent(const circle& c, const vec& p) {
        return crosspoint(c, circle(p, sqrt((p - c.p).norm2() - c.r * c.r)));
    }
}
using namespace geometry2f;
