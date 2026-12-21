from functools import lru_cache

class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        n1, n2 = len(s1), len(s2)

        def get_lengths(s: str, start: int) -> list[tuple[int, int]]:
            """Returns all (num_value, next_index) starting from a digit at s[start]."""
            res = []
            val = 0
            # Consecutive digits never exceed 3 per problem constraints
            for k in range(start, min(len(s), start + 3)):
                if not s[k].isdigit():
                    break
                val = val * 10 + int(s[k])
                res.append((val, k + 1))
            return res

        @lru_cache(None)
        def dfs(i: int, j: int, diff: int) -> bool:
            # Base case: both strings exhausted
            if i == n1 and j == n2:
                return diff == 0

            # 1. If s1[i] is a digit, expand all possible numeric interpretations
            if i < n1 and s1[i].isdigit():
                for num, nxt in get_lengths(s1, i):
                    if dfs(nxt, j, diff + num):
                        return True
                return False

            # 2. If s2[j] is a digit, expand all possible numeric interpretations
            if j < n2 and s2[j].isdigit():
                for num, nxt in get_lengths(s2, j):
                    if dfs(i, nxt, diff - num):
                        return True
                return False

            # 3. Both are either exhausted or pointing to a letter
            if diff > 0:
                # s1 is ahead; s2 must consume a letter to catch up
                return j < n2 and dfs(i, j + 1, diff - 1)
            if diff < 0:
                # s2 is ahead; s1 must consume a letter to catch up
                return i < n1 and dfs(i + 1, j, diff + 1)

            # 4. diff == 0: both must match the exact same letter
            return i < n1 and j < n2 and s1[i] == s2[j] and dfs(i + 1, j + 1, 0)

        return dfs(0, 0, 0)