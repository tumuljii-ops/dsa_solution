class Solution {
public:
    class DSU {
    public:
        vector<int> parent;
        vector<int> rank;

        DSU(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            for (int i = 0; i < n; i++) {
                parent[i] = i;
            }
        }

        int find(int x) {
            if (parent[x] == x) {
                return x;
            }
            return parent[x] = find(parent[x]);
        }

        void unite(int a, int b) {
            int pa = find(a);
            int pb = find(b);
            if (pa == pb) return;

            if (rank[pa] < rank[pb]) {
                parent[pa] = pb;
            } else if (rank[pb] < rank[pa]) {
                parent[pb] = pa;
            } else {
                parent[pb] = pa;
                rank[pa]++;
            }
        }
    };

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU ds(n);
        int m = requests.size();
        vector<bool> answer(m, true);

        for (int i = 0; i < m; i++) {
            int pa = ds.find(requests[i][0]);
            int pb = ds.find(requests[i][1]);

            if (pa == pb) {
                answer[i] = true;
                continue;
            }

            bool allowed = true;
            for (const auto& r : restrictions) {
                int ra = ds.find(r[0]);
                int rb = ds.find(r[1]);

                if ((ra == pa && rb == pb) || (ra == pb && rb == pa)) {
                    allowed = false;
                    break;
                }
            }

            if (allowed) {
                ds.unite(pa, pb);
            } else {
                answer[i] = false;
            }
        }

        return answer;
    }
};