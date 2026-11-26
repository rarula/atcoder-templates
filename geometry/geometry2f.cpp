#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// from https://github.com/rarula/atcoder-templates
namespace geometry2f {
    using T = double;
    const T eps = 1e-9;
    const T pi = acos(static_cast<T>(-1.0));

    bool equal(T a, T b) {
        return abs(a - b) < eps;
    }

    T rad2deg(T rad) {
        return rad * 180.0 / pi;
    }

    T deg2rad(T deg) {
        return deg * pi / 180.0;
    }

    struct vec {
        T x, y;
        T norm2() const {
            return x*x + y*y;
        }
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

    vec normal(const vec& v) {
        return vec(-v.y, v.x);
    }

    vec rotate(const vec& v, T theta) {
        T x = v.x * cos(theta) - v.y * sin(theta);
        T y = v.x * sin(theta) + v.y * cos(theta);
        return vec(x, y);
    }

    T dot(const vec& a, const vec& b) {
        return a.x*b.x + a.y*b.y;
    }
    T cross(const vec& a, const vec& b) {
        return a.x*b.y - a.y*b.x;
    }

    bool is_parallel(const vec& a, const vec& b) {
        return equal(cross(a, b), 0.0);
    }
    bool is_orthogonal(const vec& a, const vec& b) {
        return equal(dot(a, b), 0.0);
    }

    struct line {
        vec s, t;
        vec dir() const {
            return t - s;
        }

        line(vec s = vec(), vec t = vec()) : s(s), t(t) {}

        // ax + by + c = 0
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

        // +1 : (点sを基準に) st から見て tp が 反時計回り に曲がるとき
        // -1 : (点sを基準に) st から見て tp が 時計回り に曲がるとき
        // +2 : 点 t, s, p がこの順番で 同一直線上 にあるとき
        // -2 : 点 s, t, p がこの順番で 同一直線上 にあるとき
        //  0 : 点 s, p, t がこの順番で 同一直線上 にあるとき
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

    bool intersect(const line& l, const vec& p) {
        return abs(l.ccw(p)) != 1;
    }
    bool intersect(const line& a, const line& b) {
        return !is_parallel(a.dir(), b.dir());
    }
    bool intersect(const segment& s, const vec& p) {
        return s.ccw(p) == 0;
    }
    bool intersect(const segment& a, const segment& b) {
        return a.ccw(b.s) * a.ccw(b.t) <= 0 && b.ccw(a.s) * b.ccw(a.t) <= 0;
    }

    vec projection(const line& l, const vec& p) {
        vec sp = p - l.s;
        vec st = l.t - l.s;
        return l.s + (dot(sp, st) / st.norm2()) * st;
    }
    vec reflection(const line& l, const vec& p) {
        vec q = projection(l, p);
        vec pq = q - p;
        return q + pq;
    }

    vec crosspoint(const line& a, const line& b) {
        assert(intersect(a, b));
        T s1 = cross(b.t - a.s, b.dir());
        T s2 = cross(a.dir(), b.dir());
        return a.s + a.dir() * abs(s1 / s2);
    }
    vec crosspoint(const segment& a, const segment& b) {
        assert(intersect(a, b));
        return crosspoint(static_cast<line>(a), static_cast<line>(b));
    }

    T distance(const vec& a, const vec& b) {
        return (b - a).norm();
    }
    T distance(const line& l, const vec& p) {
        return abs(cross(l.dir(), p - l.s) / l.dir().norm());
    }
    T distance(const line& a, const line& b) {
        if (intersect(a, b)) return 0;
        return distance(a, b.s);
    }
    T distance(const segment& s, const vec& p) {
        if (dot(s.t - s.s, p - s.s) < eps) return distance(s.s, p);
        if (dot(s.s - s.t, p - s.t) < eps) return distance(s.t, p);
        return distance(static_cast<line>(s), p);
    }
    T distance(const segment& a, const segment& b) {
        if (intersect(a, b)) return 0;
        return min({ distance(a, b.s), distance(a, b.t), distance(b, a.s), distance(b, a.t) });
    }

    using polygon = vector<vec>;

    bool is_convex(const polygon& g) {
        int size = g.size();
        for (int i = 0; i < size; i++) {
            if (line(g[i], g[(i + 1) % size]).ccw(g[(i + 2) % size]) == -1) return false;
        }
        return true;
    }

    T signed_area(const polygon& g) {
        T s = 0;
        int size = g.size();
        for (int i = 0; i < size; i++) {
            s += cross(g[i], g[(i + 1) % size]);
        }
        return s / 2.0;
    }

    T area(const polygon& g) {
        return abs(signed_area(g));
    }

    struct circle {
        vec p;
        T r;
        circle(vec p = vec(), T r = 0) : p(p), r(r) {}
        friend istream& operator>>(istream& is, circle& c) {
            is >> c.p >> c.r;
            return is;
        }
    };

    enum { OUTSIDE, INSIDE, ON };
    int contains(const circle& c, const vec& p) {
        T d2 = (p - c.p).norm2();
        if (d2 < c.r * c.r) return INSIDE;
        if (equal(d2, c.r * c.r)) return ON;
        return OUTSIDE;
    }

    // 4 : 2円が離れている
    // 3 : 2円が外接する
    // 2 : 2円が2点で交わる
    // 1 : 2円が内接する
    // 0 : 2円のうち一方が他方の内部にある
    int intersect(const circle& a, const circle& b) {
        T d = distance(a.p, b.p);
        if (d > a.r + b.r + eps) return 4;
        if (equal(d, a.r + b.r)) return 3;
        if (equal(d, abs(a.r - b.r))) return 1;
        if (d < abs(a.r - b.r) - eps) return 0;
        return 2;
    }

    bool intersect(const circle& c, const line& l) {
        return distance(l, c.p) < c.r + eps;
    }

    circle incircle(const vec& a, const vec& b, const vec& c) {
        T ab = (a - b).norm();
        T bc = (b - c).norm();
        T ca = (c - a).norm();
        T x = (bc * a.x + ca * b.x + ab * c.x) / (ab + bc + ca);
        T y = (bc * a.y + ca * b.y + ab * c.y) / (ab + bc + ca);
        T r = distance(line(a, b), vec(x, y));
        return circle(vec(x, y), r);
    }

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

    vector<vec> tangent(const circle& c, const vec& p) {
        return crosspoint(c, circle(p, sqrt((p - c.p).norm2() - c.r * c.r)));
    }
}
using namespace geometry2f;
