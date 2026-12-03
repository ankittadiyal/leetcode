class Solution {
private:
    vector<int> topoSort(const vector<vector<int>>& adj, vector<int>& indeg, int numNodes) {
        queue<int> q;
        for (int i = 0; i < numNodes; ++i) {
            if (indeg[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        order.reserve(numNodes);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            
            for (int v : adj[u]) {
                if (--indeg[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        return order.size() == numNodes ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }
        
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndeg(n, 0);
        
        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndeg(totalGroups, 0);
        
        for (int curr = 0; curr < n; ++curr) {
            int currG = group[curr];
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                ++itemIndeg[curr];
                
                int prevG = group[prev];
                if (prevG != currG) {
                    groupAdj[prevG].push_back(currG);
                    ++groupIndeg[currG];
                }
            }
        }
        
        vector<int> sortedItems = topoSort(itemAdj, itemIndeg, n);
        if (sortedItems.empty()) return {};
        
        vector<int> sortedGroups = topoSort(groupAdj, groupIndeg, totalGroups);
        if (sortedGroups.empty()) return {};
        
        vector<vector<int>> groupedItems(totalGroups);
        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }
        
        vector<int> result;
        result.reserve(n);
        for (int g : sortedGroups) {
            for (int item : groupedItems[g]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};
