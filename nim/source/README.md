# Building Nim reproduction

Run `python3 -BS verify.py` here. The scripts need Python 3, a POSIX shell and a C11 compiler called `cc` or named by the CC environment variable. No Python packages or downloads are required. The driver builds in a temporary directory and runs the tests serially. Leave assertions enabled. [Expected output](verified.log) is provided for comparison.

- [symbolic.c](symbolic.c) stores count tuples up to the two parity representatives 20 and 21. The [shell tests](replay.sh) also check the placement policy, including a position for which the policy declines to certify a move.
- [infinite.c](infinite.c) stores infinite lists of multiplicities as finite prefixes followed by alternating tails. It separately computes both inclusions, minima and the boundary cases. The witness at 16 remaining moves is a negative control.
- [grundy.py](grundy.py) exhausts ordinary full-height positions on small boards and checks the initial winners and the layer bounds.

For the mathematical justification, see the accompanying article, *Building Nim with any number of stacks*. Four low bits suffice for the winning strategy. A zero in those bits does not decide the full game.

To ask for a move, build the first checker and supply the remaining placement count followed by the heights. For example,

```sh
cc -std=c11 -O2 symbolic.c -o symbolic
./symbolic 10 0 0 0 0 0
```

The first stack is numbered 1. The policy expects an odd number of stacks at least five, a positive even number of placements remaining and even sum of heights. Use actual heights at every query. Use the ordinary Nim rule after the last placement.
