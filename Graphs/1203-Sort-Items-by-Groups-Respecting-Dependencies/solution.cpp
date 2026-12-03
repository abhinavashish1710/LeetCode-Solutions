class Solution {
private:
    vector<int> topoSort(const vector<vector<int>>& adj, vector<int>& indegree, int count) {
        queue<int> q;
        for (int i = 0; i < count; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            
            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        return order.size() == count ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = groupId++;
            }
        }
        
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);
        
        vector<vector<int>> groupGraph(groupId);
        vector<int> groupIndegree(groupId, 0);
        
        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;
                
                if (group[prev] != group[curr]) {
                    groupGraph[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }
        
        vector<int> groupOrder = topoSort(groupGraph, groupIndegree, groupId);
        vector<int> itemOrder = topoSort(itemGraph, itemIndegree, n);
        
        if (groupOrder.empty() || itemOrder.empty()) {
            return {};
        }
        
        vector<vector<int>> itemsInGroup(groupId);
        for (int item : itemOrder) {
            itemsInGroup[group[item]].push_back(item);
        }
        
        vector<int> result;
        result.reserve(n);
        for (int grp : groupOrder) {
            for (int item : itemsInGroup[grp]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};
