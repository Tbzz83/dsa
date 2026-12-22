/*
https://leetcode.com/problems/reconstruct-itinerary/description/

You are given a list of airline tickets where tickets[i] = [fromi, toi] represent the departure and the arrival airports of one flight. Reconstruct the itinerary in order and return it.

All of the tickets belong to a man who departs from "JFK", thus, the itinerary must begin with "JFK". If there are multiple valid itineraries, you should return the itinerary that has the smallest lexical order when read as a single string.

    For example, the itinerary ["JFK", "LGA"] has a smaller lexical order than ["JFK", "LGB"].

You may assume all tickets form at least one valid itinerary. You must use all the tickets once and only once.
*/

#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using std::string;
using std::vector;
using hash_map=std::unordered_map<string, std::priority_queue<string, vector<string>, std::greater<string>>>;
using min_heap=std::priority_queue<string, vector<string>, std::greater<string>>;

class Solution 
{
    public:
        vector<string> findItinerary(vector<vector<string>>& tickets) 
        {
            vector<string> res{};

            auto adj_list = build_adjacency_list(tickets);

            auto recurse = [&adj_list, &res](auto&& self, string node) -> void
            {
                // children remain
                while (adj_list.count(node) > 0 && !adj_list[node].empty())
                {
                    // move assign top into next
                    string next(std::move(adj_list[node].top()));
                    adj_list[node].pop();

                    self(self, next);
                }

                // no more children
                res.push_back(node);
            };

            recurse(recurse, "JFK");

            std::reverse(res.begin(), res.end());

            return res;
        }

    private: 
        hash_map build_adjacency_list(vector<vector<string>>& tickets)
        {
            hash_map adj_list;

            for (int i = 0; i < tickets.size(); i++)
            {
                auto k = tickets[i][0];
                auto v = tickets[i][1];

                if (adj_list.count(k) == 0)
                {
                    min_heap heap;
                    adj_list.insert({k, heap});
                } 

                // Copy assign the string for now
                adj_list[k].push(v);
            }

            return adj_list;
        }
};


int main() 
{
    vector<vector<string>> tickets{{"MUC","LHR"},{"JFK","MUC"},{"SFO","SJC"},{"LHR","SFO"}};

    Solution sol{};

    auto res = sol.findItinerary(tickets);

    for (int i = 0; i < res.size(); i++)
    {
        std::cout << res[i];

        if (i < res.size()-1)
            std::cout << "->";
    }
    std::cout << "\n";

    return 0;
}
