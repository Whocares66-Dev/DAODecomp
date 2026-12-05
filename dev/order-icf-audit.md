# /ORDER and /OPT:ICF: what link.exe 8.0 does with a fold class listed in part

## Finding

`/ORDER` never stops an ICF fold. With identical COMDATs where only some are listed in `order.txt`, link.exe 8.0
(VC8 SP1, `/OPT:REF /OPT:ICF /INCREMENTAL:NO`, with and without `/DEBUG`) still folds all of them into one body. What
`/ORDER` changes is where that body goes: link.exe keeps one member of the class by its own rule (not the first listed,
not the first object in link order; it moves with the link order and differs between classes), and the body is placed
where that member is listed, or after every listed COMDAT when that member is not listed. Listing every member of the
class together places the body at the listed spot in every case.

So the earlier description of this task ("identical COMDATs fail to fold when one is in `order.txt` and its twin is
not") is wrong about folding; the real hazard is placement. A class listed in part lands at its listed place only when
link.exe happens to keep a listed member. The two exe addresses quoted with it (0x00763ED0, 0x00A35660) are not
`_Xlen` in the GOG exe: 0x00763ED0 is not a function start and 0x00A35660 is `CNetLayer::HasSessionListEntries`.
Identical `_Xlen` copies that stay apart in the exe come from the debug-info buckets (`dev/debug-info-buckets.tsv`),
which the fold key already models (`has_eh_debug`).

## Proof (scratch, real link.exe)

`scratch/order_icf_proof/proof.py`: four objects `u1..u4`, each defining an identical external `twinN(int)` (calls a
shared `ext`), an EH-bearing `std::vector<TagN>::_Xlen` (through `reserve`), and a distinct marker `markN`. The order
file lists `mark4, <probe>, mark3, mark2, mark1, _main`; "listed" means the folded body lands between `mark4` and
`mark3`, "tail" means after `_main`.

| link order | only twin1/2/3/4 listed | only Xlen1/2/3/4 listed | all twins listed | all Xlen listed | none listed |
|---|---|---|---|---|---|
| u1 u2 u3 u4 | tail / tail / listed / tail | listed / tail / tail / tail | listed | listed | tail |
| u4 u3 u2 u1 | tail / listed / tail / tail | tail / tail / tail / listed | listed | listed | tail |
| u2 u1 u4 u3 | tail / tail / tail / listed | tail / listed / tail / tail | listed | listed | tail |
| u3 u1 u2 u4 | tail / listed / tail / tail | tail / tail / listed / tail | listed | listed | tail |

In every case all four `twinN` share one address and all four `_Xlen` share one address (folding unchanged). Listing
the kept member early and another late puts the body at the kept member's line, not the first listed one. `/DEBUG`
does not change any of this for objects built without `/Z7`.

## layout.py change

`pure_order_file` already gives every row of a fold class the class lead's position, so classes are listed whole,
except where its own rules mark rows of a class for the unlisted tail one by one: library-member rows are exempt from
the "unproven" and "duplicate claimant" demotions, so a class holding a member and a non-member could be listed in
part. A final pass now lists such a class whole at its listed lead (stat `fold class listed in part: member listed with
the rest`). The vote-ranked lead selection and collision re-homing from the previous edit are kept.

## Measured effect (pure link, `scratch/icf_order_verify/run_verify.py`, objects from the addr-parity build)

| | `.text` vsize | order lines | in order | runs | in runs of 16+ | exe code ours lacks |
|---|---|---|---|---|---|---|
| before the previous edit | 7,180,026 | 70,238 | 25,008 | 367 | 24,395 | 219,939 B |
| previous edit (vote-ranked leads, re-homing) | 7,180,026 | 71,074 | 25,015 | 336 | 24,431 | 215,987 B |
| + whole-class listing | 7,180,026 | 71,074 | 25,015 | 336 | 24,431 | 215,987 B |

`.text` size never moves: `/ORDER` cannot change what folds. The whole-class pass fires 0 times on today's inputs
(`order.txt` byte-identical); it is a guard for the member case. Map audit of the link (`audit_map.py`): of 5,069
multi-name `.text` addresses, 9 hold a real name `order.txt` does not list, all of them names `/ORDER` cannot name
(static functions, or names over 2,047 characters); every one of those bodies landed in the listed region. pure_diff
unchanged (25,187 identical annotated, 1 diff).
