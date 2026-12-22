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
#include <unordered_map>
#include <unordered_set>

using std::cout;
using std::vector;

using my_tup=std::tuple<int,int,int>;
using adj=std::unordered_map<int, vector<std::tuple<int,int>>>;
using q=std::priority_queue<my_tup, vector<my_tup>, std::greater<>>;

class Solution {
    public:
        int networkDelayTime(vector<vector<int>>& times, int n, int k)
        {
            int res = 0;

            auto adj_list = buildAdjList(times);
            std::unordered_set<int> seen;

            q min_heap;

            //  dist, from, to 
            min_heap.push({0,2,2});

            while (min_heap.size() > 0)
            {
                auto node = std::move(min_heap.top());
                int dist = std::get<0>(node);
                int from = std::get<1>(node);
                //int to = std::get<2>(node);

                seen.insert(from);

                res += dist;

                // Pop all current nodes children
                while (adj_list.count(from) > 0 && !adj_list[from].empty())
                {
                    auto nxt = std::move(adj_list[from].back());
                    adj_list[from].pop_back();

                    int to = std::get<0>(nxt);
                    int dist = std::get<1>(nxt);

                    min_heap.push({dist,from,to});
                }

                min_heap.pop();
            }

            if (seen.size() == n)
                return res;
            
            return -1;
        }

        adj buildAdjList(vector<vector<int>>& times)
        {
            adj res;

            for (auto&& time: times)
            {
                auto from = time[0];
                auto to = time[1];
                auto dist = time[2];

                res.insert({from, {}});
                std::tuple tup{to,dist};
                res[from].push_back(std::move(tup));
            }

            return res;
        }
};

int main() 
{

    Solution sol;
    vector<vector<int>> times{{2,1,1},{2,3,1},{3,4,1}};
    sol.networkDelayTime(times, 4, 2);

    return 0;
}
