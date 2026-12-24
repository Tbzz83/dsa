/*
https://leetcode.com/problems/network-delay-time/description/
You are given a network of n nodes, labeled from 1 to n. You are also given times, a list of travel times as directed edges times[i] = (ui, vi, wi), where ui is the source node, vi is the target node, and wi is the time it takes for a signal to travel from source to target.

We will send a signal from a given node k. Return the minimum time it takes for all the n nodes to receive the signal. If it is impossible for all the n nodes to receive the signal, return -1.

this is literally Dijkstra's algorithm
*/

#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <unordered_set>

using std::vector;
using my_tup=std::tuple<int,int>;
using adj=vector<vector<my_tup>>;
using q=std::priority_queue<my_tup, vector<my_tup>, std::greater<>>;

class Solution {
    public:
        int networkDelayTime(vector<vector<int>>& times, int n, int k)
        {
            int res = 0;

            auto adj_list = buildAdjList(times, n);
            std::unordered_set<int> seen;

            q min_heap;

            //  dist, to 
            min_heap.push({0,k});

            while (min_heap.size() > 0)
            {
                auto node = min_heap.top();
                min_heap.pop();
                int dist = std::get<0>(node);
                int to = std::get<1>(node);

                if (seen.count(to) != 0)
                    continue;

                seen.insert(to);

                res = std::max(dist,res);

                // Pop all current nodes children
                while (!adj_list[to].empty())
                {
                    auto nxt = adj_list[to].back();
                    adj_list[to].pop_back();

                    int nxt_node = std::get<0>(nxt);
                    int nxt_dist = std::get<1>(nxt);

                    min_heap.push({dist+nxt_dist,nxt_node});
                }
            }

            if (seen.size() == n)
                return res;
            
            return -1;
        }

        adj buildAdjList(vector<vector<int>>& times, int n)
        {
            adj res(n+1);

            for (auto&& time: times)
            {
                auto from = time[0];
                auto to = time[1];
                auto dist = time[2];
                std::tuple tup{to,dist};
                res[from].push_back(tup);
            }

            return res;
        }
};

int main() 
{

    Solution sol;
    vector<vector<int>> times{{2,1,1},{2,3,1},{3,4,1}};
    auto res = sol.networkDelayTime(times, 4, 2);
    std::cout << res << "\n";

    return 0;
}
