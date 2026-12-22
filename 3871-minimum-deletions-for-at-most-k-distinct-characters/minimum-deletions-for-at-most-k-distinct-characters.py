from collections import Counter


class Solution:

  def minDeletion(self, s: str, k: int) -> int:
    # Count frequencies and sort them in descending order
    freqs = sorted(Counter(s).values(), reverse=True)
    # Delete everything beyond the top k most frequent characters
    return sum(freqs[k:])