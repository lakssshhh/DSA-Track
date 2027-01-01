class UnionFind {
    unordered_map<int, int> parent;
    unordered_map<int, int> rank;

public:
    int count;

    UnionFind(vector<vector<int>>& stones) {
        for (vector<int>& stone : stones) {
            int row = -(stone[0] + 1);
            int col = stone[1] + 1;

            parent[row] = row;
            parent[col] = col;
        }

        count = parent.size();
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void union_(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY)
            return;

        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }

        count--;
    }
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        UnionFind uf(stones);

        for (vector<int>& stone : stones) {
            int row = -(stone[0] + 1);
            int col = stone[1] + 1;

            uf.union_(row, col);
        }

        return stones.size() - uf.count;
    }
};
