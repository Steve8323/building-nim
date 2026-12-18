"""Full-height checks of the winner rule and commuting-square theorem."""
from functools import reduce, lru_cache
from operator import xor


def first(L, T):
    if T == 0 or T % 2 or L % 2 == 0:
        return False
    if L == 1:
        return True
    if L == 3:
        return (T + 2) & (T + 1) != 0
    return T > L + 3


@lru_cache(None)
def g(h, r):
    if not r:
        return reduce(xor, h)
    options = set()
    for i in range(len(h)):
        if i+1 < len(h) and h[i] == h[i+1]:
            continue
        v = h[:i] + (h[i]+1,) + h[i+1:]
        options.add(g(v, r-1))
    mex = min(set(range(len(options)+1)) - options)
    if (sum(h)+r) % 2:
        assert mex == (1-r%2)
    else:
        assert 0 <= mex <= 2-r%2
    return mex


def main():
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    total = roots = 0
    for L in range(1, 23):
        for T in range(23):
            assert g((0,)*L, T) == int(first(L, T))
            roots += 1
            total += g.cache_info().currsize
            g.cache_clear()
    # Three stacks through the next power-of-two boundary
    for T in range(23, 65):
        assert g((0,0,0), T) == int(first(3, T))
        roots += 1
        total += g.cache_info().currsize
        g.cache_clear()
    assert g((0,0,0,3,5), 2) == 2
    print(f'Full-height Grundy checks PASS, {roots} starts, {total} positions')


if __name__ == '__main__':
    main()
