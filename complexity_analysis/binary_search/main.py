"""
How we derive the time complexity for binary search
"""
ITERS=10000
import random
import time
import matplotlib.pyplot as plt
from matplotlib.ticker import MultipleLocator

def binary_search_sorted(vals: list[int], find: int) -> int|None:
    """
    Returns the idx of `find` in `vals` if exists else None.
    Assumes `vals` is sorted.
    """

    vals_len = len(vals)

    l,r = 0, vals_len-1

    while l <= r:
        m = (l+r)//2

        v_m = vals[m]

        if find < v_m:
            r = m - 1
        elif find > v_m:
            l = m + 1
        else:
            return m

    return None

def graph_times(times: list[float], ns: list[int]):
    fig, ax = plt.subplots()
    ax.plot(ns, times, color='skyblue')
    ax.xaxis.set_major_locator(MultipleLocator(1000))
    ax.set_xlabel("n (list size)")
    ax.set_ylabel("time (ns, min of runs)")
    fig.savefig("binary-search-O(n)")
    plt.close(fig)
    

def main():
    times = []
    ns = []
    for i in range(ITERS):
        vals = [j for j in range(i+1)]

        total = float('inf')
        n = 1000
        for _ in range(n):
            start = time.perf_counter_ns()
            _ = binary_search_sorted(vals, 1)
            end = time.perf_counter_ns()
            total = min(end-start, total)

        times.append(total)

        ns.append(i)

    graph_times(times,ns)

if __name__ == "__main__":
    main()
