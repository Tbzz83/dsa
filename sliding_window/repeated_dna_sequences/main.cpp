#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>

using std::vector;
using std::string;
using std::unordered_map;

class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        vector<string> res{};
        unordered_map<int, int> seen{};

        auto encode = [&] (char c) -> int
        {
            if (c == 'A') return 0;
            if (c == 'C') return 1;
            if (c == 'T') return 2;
            return 3;
        };

        // 12 1's and 20 0's
        std::uint32_t mask = 4293918720;

        std::uint32_t cur = 0;

        // Encode first 10 chars
        for (int i = 0; i < 10; i++)
        {
            cur = cur << 2;
            // remove excess using mask of 22 1's
            cur &= ~mask;
            cur |= encode(s[i]);
        }

        seen.insert({cur, 1});

        for (int i = 10; i < s.size(); i++)
        {
            cur = cur << 2;
            // remove excess using mask of 22 1's
            cur &= ~mask;
            cur |= encode(s[i]);

            if (seen.count(cur) == 0)
            {
                seen.insert({cur, 1});

            } else if (seen[cur] == 1) // seen exactly once
            {
                auto sub = s.substr(i-9,10);
                res.push_back(sub);
                seen[cur] ++;
            }
        }

        return res;
    }
};

int main() 
{
    string s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT";
    auto sol = Solution();

    auto res = sol.findRepeatedDnaSequences(s);

    for (int i = 0; i < res.size(); i++)
    {
        std::cout << res[i] << "\n";
    }

    return 0;
}
