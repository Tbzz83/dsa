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
        unordered_map<string, int> seen{};

        auto start = 0;
        while (start + 10 <= s.size())
        {
            auto substr = s.substr(start, 10);

            if (seen.count(substr) == 1 && seen[substr] == 1)
            {
                res.push_back(substr);
                seen[substr] += 1;
            } else if (seen.count(substr) == 0)
            {
                seen.insert({substr,1});
            }

            start ++;
        };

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
