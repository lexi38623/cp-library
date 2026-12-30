template <typename T>
struct CartesianTree {
    int n, root;
    vector<int> par, l, r;

    CartesianTree(const vector<T>& a) {
        n = a.size();
        par.assign(n, -1);
        l.assign(n, -1);
        r.assign(n, -1);
        root = -1;
        
        vector<int> st; // min -> increasing, max -> decreasing
        for (int i = 0; i < n; i++) {
            int c = -1;

            while (!st.empty() && a[st.back()] > a[i]) { // min
            // while (!st.empty() && a[st.back()] < a[i]) { // max
                c = st.back();
                st.pop_back();
            }

            if (c != -1) {
                l[i] = c;
                par[c] = i;
            }
            if (!st.empty()) {
                r[st.back()] = i;
                par[i] = st.back();
            }
            st.push_back(i);
        }

        if (!st.empty()) {
            root = st.front();
        }
    }
};