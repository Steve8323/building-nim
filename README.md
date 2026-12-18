# Building Nim

On an odd number L ≥ 5 of empty stacks, the first player wins exactly when the token supply T is even and T ≥ L + 5. The proof is computer-assisted, with two symbolic checkers and a solver.

Steven Hou · December 18, 2026 · [Game Theory Suite](https://stevehou.com/work/game-theory/2026-12-18) · [All repositories](https://github.com/Steve8323/game-theory-suite) · [Research process](https://github.com/Steve8323/game-theory-suite/blob/main/method.md)

### [The five-token margin that decides Building Nim](nim/paper.md)

On an odd number L ≥ 5 of empty stacks, the first player wins Building Nim exactly when the token supply T is even and at least L + 5.

[Web paper](https://stevehou.com/work/game-theory/2026-12-18/nim) · [PDF](nim/paper.pdf) · [Source](nim/source/)

From the repository root, run the following in a POSIX shell.

```sh
(cd nim && python3 -BS source/verify.py)
```

## Status

These are AI-assisted research preprints with internal checks. Each paper identifies earlier work and states the scope of its contribution. Neither publication priority nor external peer review is claimed.

## Reproduction

Use Python 3.12 with assertions enabled. Some checks use a C11 or C++17 compiler with Clang or GCC extensions and Node.js 22 or later. Each paper gives its exact requirements. The commands given for each paper test the main certificates. Larger table rebuilds, optional solvers and independent comparisons are documented separately where applicable. Checks on sample inputs do not certify the infinite induction steps. Those require the proofs.

To check the files on macOS, run `shasum -a 256 -c SHA256SUMS` from this repository. On Linux use `sha256sum -c SHA256SUMS`.

## Reuse

See [LICENSE](LICENSE) for the MIT software license and CC BY 4.0 terms for the text and original data. Please cite the specific paper and revision you used.
