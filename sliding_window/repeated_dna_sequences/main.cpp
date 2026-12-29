#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>

using std::vector;
using std::string;
using std::unordered_map;

/*
We could trivially use a hash map and store substrings, but that uses quite a bit of 
additional memory and will slow us down. We could also hash the substrings ourselves
but we could run into collisions. Because we are lucky that there are only four unique
characters (A,C,T,G) we can encode each to a decimal (0,1,2,3). Using bitwise ops we can
then fit 10 of these characters (each using 2 bits to store its encoding) into a 32 bit
integer.

Eg. 'AACC' == 00,00,01,01 (bitwise) == 5 (decimal).

To move our sliding window we can take a mask for all the extra space of our 32 bit int
that we won't use. We need 20 bits of space to store our sequence, so our mask will be 
twelve 1's followed by all zeroes, or 1111,1111,1111,0000,0000,0000,0000,0000 == 4293918720 (MASK).
To add a new character, we shift everything left by two, and chop off any remaining ones past
the 20 bit window using &= ~MASK. Then we can just & that value with the encoding of the next char.
*/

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
