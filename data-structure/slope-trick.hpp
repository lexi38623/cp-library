template <class T = long long>
struct SlopeTrick {
    static constexpr T INF = numeric_limits<T>::max() / 4;

    T min() const { return min_f; }

    pair<T, T> argmin() const { return {top_l(), top_r()}; }

    int size() const { return int(L.size() + R.size()); }

    T eval(T x) const {
        T res = min_f;
        for (T v : L) res += max(T(0), v + shift_l - x);
        for (T v : R) res += max(T(0), x - (v + shift_r));
        return res;
    }

    void add_const(T a) { min_f += a; }

    void add_x_minus_a(T a) {
        min_f += max(T(0), top_l() - a);
        push_l(a);
        push_r(pop_l());
    }

    void add_a_minus_x(T a) {
        min_f += max(T(0), a - top_r());
        push_r(a);
        push_l(pop_r());
    }

    void add_abs(T a) {
        add_x_minus_a(a);
        add_a_minus_x(a);
    }

    void prefix_min() { R.clear(); }

    void suffix_min() { L.clear(); }

    void shift(T a) { window_min(a, a); }

    void window_min(T a, T b) {
        assert(a <= b);
        shift_l += a;
        shift_r += b;
    }

    void merge(SlopeTrick g) {
        if (size() < g.size()) swap(*this, g);
        min_f += g.min_f;
        for (T v : g.L) add_a_minus_x(v + g.shift_l);
        for (T v : g.R) add_x_minus_a(v + g.shift_r);
    }

private:
    T min_f = 0;
    T shift_l = 0, shift_r = 0;
    vector<T> L, R;

    T top_l() const { return L.empty() ? -INF : L.front() + shift_l; }
    T top_r() const { return R.empty() ? INF : R.front() + shift_r; }

    void push_l(T x) {
        L.push_back(x - shift_l);
        push_heap(L.begin(), L.end());
    }
    void push_r(T x) {
        R.push_back(x - shift_r);
        push_heap(R.begin(), R.end(), greater<T>());
    }
    T pop_l() {
        T res = top_l();
        pop_heap(L.begin(), L.end());
        L.pop_back();
        return res;
    }
    T pop_r() {
        T res = top_r();
        pop_heap(R.begin(), R.end(), greater<T>());
        R.pop_back();
        return res;
    }
};