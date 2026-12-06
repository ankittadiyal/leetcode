
class Solution {
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> inDegree, outDegree;

    int getStartNode() {
        int start = -1;

        for (auto& [node, degree] : outDegree) {
            if (degree - inDegree[node] == 1)
                return node;

            if (degree > 0)
                start = node;
        }

        return start;
    }

    void dfs(int curr, vector<int>& path) {
        while (!adj[curr].empty()) {
            int next = adj[curr].back();
            adj[curr].pop_back();

            dfs(next, path);
        }

        path.push_back(curr);
    }

public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        for (auto& p : pairs) {
            int u = p[0], v = p[1];

            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        int start = getStartNode();

        vector<int> path;
        dfs(start, path);

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};
