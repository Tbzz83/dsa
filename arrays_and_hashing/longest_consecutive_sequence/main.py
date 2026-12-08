"""
https://neetcode.io/problems/longest-consecutive-sequence/question?list=neetcode150
Given an array of integers nums, return the length of the longest consecutive sequence of elements that can be formed.

A consecutive sequence is a sequence of elements in which each element is exactly 1 greater than the previous element. The elements do not have to be consecutive in the original array.

You must write an algorithm that runs in O(n) time.
"""

from collections import defaultdict

class Solution:
    def longestConsecutive(self, nums: list[int]) -> int:
        seen = defaultdict(int)

        for num in nums:
            seen[num] += 1


        lgst = 1

        for num in nums:
            if num-1 in seen:
                continue

            count = 1
            start = num
            while start + 1 in seen:
                start = start + 1
                count += 1

            lgst = max(lgst, count)


        return lgst

sol = Solution()

nums = [2,20,4,10,3,4,5]
print(sol.longestConsecutive(nums))
        
