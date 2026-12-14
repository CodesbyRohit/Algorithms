
class Solution:
    def countPyramids(self, grid: list[list[int]]) -> int:
        m, n = len(grid), len(grid[0])

        if m < 2 or n < 3:
            return 0

        def count(rows):
            prev = [0] * (n + 2)
            total = 0

            for i in rows:
                curr = [0] * (n + 2)

                for j, cell in enumerate(grid[i], 1):
                    if cell:
                        h = 1 + min(
                            prev[j - 1],
                            prev[j],
                            prev[j + 1]
                        )
                        curr[j] = h
                        total += h - 1

                prev = curr

            return total

        return count(range(m - 1, -1, -1)) + count(range(m))
