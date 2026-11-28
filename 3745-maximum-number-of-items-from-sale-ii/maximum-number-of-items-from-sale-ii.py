
from typing import List
from collections import defaultdict

class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)

        freq = [0] * (n + 1)
        min_price = float('inf')

        for f, p in items:
            freq[f] += 1
            min_price = min(min_price, p)

        opportunities = defaultdict(int)
        multiples = [0] * (n + 1)

        for f, p in items:
            if p >= 2 * min_price:
                continue

            if multiples[f] == 0:
                for x in range(f, n + 1, f):
                    multiples[f] += freq[x]

            free = multiples[f] - 1

            if free > 0:
                opportunities[p] += free

        ans = 0

        for price in sorted(opportunities):
            if budget < price:
                break

            count = min(opportunities[price], budget // price)

            budget -= count * price
            ans += count * 2

        ans += budget // min_price

        return ans
