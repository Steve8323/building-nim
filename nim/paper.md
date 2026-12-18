# Building Nim with any number of stacks

**Abstract.** In Building Nim, the players build the position on which they will play Nim. For any odd number of stacks L ≥ 5, the first player wins from empty stacks exactly when the token supply T is even and T ≥ L + 5. We give a computer-assisted proof of the missing direction of [Duchêne, Dufour, Heubach and Larsson’s Conjecture 3.3](https://arxiv.org/pdf/1502.04068#page=7). The key is to aim for a win visible in the four lowest bits of the Nim sum. A comparison between 18 and 20 remaining placements gives a strategy for arbitrarily many placements. A separate argument by commuting two placements proves the authors’ observation about Grundy values.

## 1. The game and the answer

Place one token per turn on any of L initially empty stacks. After all T tokens have been placed, the next player begins ordinary Nim. A Nim move removes any positive number of tokens from a single stack. The player with no move loses. Call the two players First and Second in order of play.

| Number of stacks | Exactly when First wins |
|---|---|
| 1 | T is positive and even |
| Even | Never |
| 3 | T is even and T + 2 is not a power of two |
| Odd, at least 5 | T is even and T ≥ L + 5 |

For instance, with 101 stacks, Second wins with 104 tokens. Add one token and Second still wins. Add a second token and First can force a win. The change at 106 holds however Second chooses to stack the tokens.

The [original paper](https://doi.org/10.1007/s00182-015-0489-3) established the even-stack and three-stack cases, the losing side of the last row and the five-stack case. The open direction in its context was whether First could always win above the threshold on larger odd boards. Sections 2–5 give that proof. Section 6 supplies the other cases for completeness.

Write X for the bitwise exclusive OR, or XOR, of all stack heights. In binary, a bit of X is set exactly when an odd number of stacks have that bit set. A Nim move from X = 0 must disturb some bit. From X ≠ 0, take a height h containing the highest set bit of X and decrease it to h XOR X. This restores zero. The game terminates, so the next player wins Nim exactly when X ≠ 0.

Odd T gives odd X and puts Second on move in Nim. Henceforth T is even, so First will begin Nim and wants X ≠ 0.

## 2. Why four bits suffice for the strategy

First can aim for the stronger goal S ≠ 0, where S is X modulo 16. An arrangement with X = 16 illustrates the price of this choice. It wins for the player beginning Nim, yet it fails our test. We use this test only to certify wins for First.

Let c₀ through c₇ count heights in each residue class modulo 8. Keep one additional bit t, the bit of X with weight 8. The lowest three bits are the XOR of those indices i for which cᵢ is odd. Placing on residue i transfers one count to i + 1 modulo 8. It toggles t precisely for i = 7. Thus every move relevant to S can be played on this compressed description.

| Old residue i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Mask to XOR into S | 1 | 3 | 1 | 7 | 1 | 3 | 1 | 15 |

For example, 7 → 8 and 15 → 16 both toggle all four low bits. A move from any even height toggles only the lowest bit.

Work over all boards with odd L ≥ 5. With r placements left, First moves for even r, Second for odd r. Let B(r) contain the boards from which Second can force S = 0. Backward induction gives the following test.

- B(0) consists of boards with S = 0.
- For odd r, a board belongs to B(r) if some legal successor belongs to B(r − 1).
- For positive even r, it belongs if every legal successor belongs to B(r − 1).

There are at most eight distinct moves at any position. A move from a residue class of count zero is illegal.

## 3. The finite lemma

**Lemma 1.** For all odd L ≥ 5 the following facts hold simultaneously.

1. B(20) ⊆ B(18) ⊆ B(0).
2. Every member of B(18) has at least 13 even heights and at least 15 stacks. If exactly 13 heights are even, then c₀ = 13 and c₇ = 2.
3. For even r from 2 to 16, every empty board with odd 5 ≤ L < r − 3 lies outside B(r). The minimum stack count in each of B(14) and B(16) is 11.

This is the computer-assisted part of the proof. The [first verifier](source/symbolic.c) and [second verifier](source/infinite.c) build the sets by the recurrence above and check each implication. They share the mathematical target but encode unbounded multiplicities differently. Here is why the finite checks suffice.

### Counting only as far as a player can reach

For a query of at most 20 placements, replace every count ≥ 20 by 20 if even or 21 if odd. In this representation a decrement from 20 goes to 19, and an increment from 21 goes to 20.

With r placements still to be made, the real and stored counts in each bin have matching parity and are either equal or both at least r. This holds at the start. In a differing bin both counts permit a move when r > 0. A decrement leaves both at least r − 1. Increments preserve the condition, including the wrap to 20. Bit t changes identically. At r = 0 parity suffices. The domain restriction on L is preserved as well. A capped or wrapped board has stored total at least 20 after the change, and moves conserve that total between wraps. If neither has occurred the total is exact.

This proves equality of the projected game trees up to equivalence of moves. Each new query starts with the real counts. The capped representation is never carried through an arbitrarily long game.

The first verifier stores functions on the 22⁸ count tuples as decision diagrams. Each node has a child for each possible value of one count. Identical child lists share a node. The leaves record membership separately for t = 0 and t = 1. For each legal residue, read the previous layer after the count transfer, swapping the two leaf entries for residue 7. Combine the answers by union or intersection as appropriate. Ignore illegal moves and remove the vacuous zero-stack case.

Inclusion is tested on pairs of nodes down to the leaves. For a minimum, take the least child cost plus the current count’s contribution. Following all edges attaining the minimum of 13 even heights checks the two boundary counts. Both are below 20, so they transfer exactly to the real board.

### A second representation with infinite count lists

The second verifier stores a finite sequence of children at each node and repeats its last two entries forever. This represents the seed exactly because each count affects the seed only by parity once it reaches five. Moving a count down shifts its list by one, with a separate rule at zero. Moving a count up takes a suffix. Both operations preserve eventual period two, as do pointwise union and intersection.

Inclusion needs only the longer of two explicit lists, since both lists repeat thereafter. For minimum costs, later copies cannot improve on an earlier occurrence. To exclude a single boundary count, inspect one extra period so that the first permitted copy is present. Forbidding either c₀ = 13 or c₇ = 2 separately raises the minimum number of even heights above 13. In both verifiers, sharing requires exact equality of child lists, and capacity exhaustion stops the calculation.

The [transcript](source/verified.log) includes all ten short winning starts and a check that the inclusion in B(0) would fail at 16. Ten empty stacks and one stack of height 14 lie in B(16) even though S = 14. That example concerns the four-bit game.

## 4. From 20 placements to an unlimited supply

Let F act on a set of boards U by retaining every board where each possible First move admits a Second reply into U. If U ⊆ V, every such reply into U is also a reply into V. Consequently F is monotone, and B(r + 2) = F(B(r)) for even r.

Apply F repeatedly to B(20) ⊆ B(18). The sets shrink every two steps from 18 onward. More concretely, from outside B(18) with at least 20 placements remaining, First can choose a move outside B(19), because the current board is outside B(20). Every Second reply then lands outside B(18). Repeat until 18 remain. At any even r ≤ 18 from outside B(r), choose a move outside B(r − 1).

**Theorem 1.** On odd L ≥ 5 stacks, First wins from empty stacks whenever T is even and T ≥ L + 5.

For T < 18, use Lemma 1(3). Otherwise, while the board consists entirely of zeros and ones and at least 20 placements remain, First advances a zero. At the start of each such round the number z of zeros is odd, hence positive, and the number of ones is even, so S = 0.

If Second advances a one, the two masks are 1 and 3. The new S is 2. The board lies outside B(0), hence outside B(18), and the preceding strategy takes over.

If Second advances another zero, r and z each decrease by two. Thus r − z ≥ 5 persists. Reaching r = 18 this way leaves at most 13 zeros. Fewer than 13 contradicts the minimum for B(18). Exactly 13 would require two stacks of residue 7 for membership, impossible on a binary board. First therefore forces S ≠ 0 and wins Nim.

For the 101-stack example, if Second keeps opening stacks, 88 singletons and 13 zeros remain at the handoff. The proof also covers every earlier departure from that line.

## 5. A stronger guarantee for partly built boards

**Theorem 2.** With odd L ≥ 5 stacks of arbitrary heights, the player to move wins whenever the number r of remaining placements is even and at least max(18, L + 5). For L = 5, 7 or 9, a sufficient threshold is 14. For odd L ≥ 13, the threshold L + 5 is sharp.

An odd current sum already ensures odd final X. Write e for the number of even heights. For even r ≥ 18 each of the following conditions suffices.

- S ≠ 0.
- r ≥ e + 7.
- r = e + 5 and either c₀ < 13 or c₇ ≤ 1.

At 18 this follows from Lemma 1. At r ≥ 20 the first condition follows from nesting. For the other two, suppose S = 0. Then e is odd and positive. If c₇ = 1, advance that stack. No reply can match its mask of 15, so S becomes nonzero after the round.

Otherwise advance an even height, preferring residue zero. An odd-height reply cannot match the mask of 1. An even-height reply preserves r − e and cannot increase c₀. In the only remaining boundary case, c₀ ≥ 13 and c₇ = 0, the preferred move advances a zero-residue stack. Only Second could then create a stack of residue 7, giving c₇ ≤ 1. The conditions propagate by induction.

With S = 0 and r ≥ L + 5, either r ≥ e + 7 or e = L and r = e + 5. In the latter case c₇ = 0. The smaller thresholds follow from Lemma 1(3). Sharpness for L ≥ 13 follows from the empty-board loss at L + 3.

## 6. Completing the classification

Here are short proofs of the previously known cases. With even T, one stack is immediate and an even number of stacks can be paired throughout. Second simply mirrors on the partner stack.

For three stacks with T + 2 a power of two, Second puts exactly one token per round on a designated stack, choosing it if First did not. Its final height T/2 consists entirely of binary ones, or is zero. The other heights sum to T/2 and are bitwise complements within those digits, so their XOR cancels the designated height.

Otherwise, for positive even T and three stacks, First leaves (y, x, x) with y ≥ x after each placement. Open at (1, 0, 0). If Second increments a maximum, increase the new maximum. If Second increments one of two strictly smaller equal stacks, increase the other. A last reply incrementing a maximum cannot give zero XOR. The other possibility would require y = x XOR (x + 1). With j trailing ones in x the right side is 2^(j+1) − 1, smaller than x unless x = 2^j − 1. In that exceptional case equality implies T + 2 = 2^(j+2), excluded.

For odd L ≥ 5 and even T ≤ L − 1, Second always answers on another stack of the same old height. Positive heights stay paired and there are enough zeros to start each needed pair. Full XOR finishes at zero.

For T = L + 1 or L + 3, mirror until four placements remain. The number of zeros z is odd and positive. If z ≥ 5 or if z = 3 and First advances a positive height, mirror both remaining rounds. The exceptions follow by counting the tokens already placed.

- At T = L + 1 and z = 3 all positives are ones. Answer a zero move by advancing a one.
- At T = L + 3 and z = 1 all positives are ones. Answer a zero move by advancing a one and a one move by advancing the zero.
- At T = L + 3 and z = 3 there are two twos and the other positive heights are ones. Answer a zero move by advancing a second zero.

In the first two cases the full XOR is now 2, with both parities present among heights 0, 1, 2. Match First’s final move with a stack of the opposite previous parity. The masks 1 and 3 cancel the 2. In the third case XOR is zero and each parity occurs at least twice, so choose the same previous parity. This finishes the table, including the empty game at T = 0.

## 7. A bound on Grundy values

The authors also asked about the small values seen in their [computations on building positions](https://arxiv.org/pdf/1502.04068#page=15). The Grundy value of a position is the smallest nonnegative integer absent from the values of its legal options. Its value at the transition to Nim is X.

**Theorem 3.** For an even final token total and r > 0 placements remaining, Grundy values lie in {0, 1} for odd r and {0, 1, 2} for even r. The upper value 2 occurs, for example at (0, 0, 0, 3, 5) with two placements left.

At r = 1 all successors have even X, so the first missing value is at most 1. Suppose a layer takes only values 0 and 1. One layer earlier the value is at most 2. There, a 0 requires all options to be 1, and a 1 requires all options to be 0. A position one more layer back cannot offer both kinds of move. Placing on stack i and then j gives the same board as placing on j and then i. That common board would need both values. Therefore 0 or 1 is missing, proving the induction. For odd final total, the one-placement layer is uniformly zero and the earlier layers alternate between one and zero.

## 8. Reproduction and use

Run the [verification driver](source/verify.py) with Python 3, a POSIX shell and a C11 compiler. From this article’s directory run

```sh
python3 -BS source/verify.py
```

The driver compiles both verifiers in a temporary directory. It then runs a [whole-height calculation](source/grundy.py) on 548 starts, totaling 462,149 positions counted separately per starting game. This last test checks small examples. The two symbolic verifiers establish the finite lemma used for unbounded sizes.

To play a certified First move, give the remaining placement count followed by the stack heights. The reported stack number starts at one.

```sh
cc -std=c11 -O2 source/symbolic.c -o symbolic
./symbolic 18 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1
```

The program handles odd L ≥ 5, positive even r and even current sum. It covers First’s turns on the winning strategy from empty stacks. On other boards a failure to certify a move leaves the full-XOR outcome undecided.

**Status.** This is a computer-assisted research manuscript. The finite lemma relies on the supplied implementations. The classification concerns fresh games and the stated sufficient conditions for partly built boards. It does not classify every intermediate arrangement.
