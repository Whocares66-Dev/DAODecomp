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

## ICF iterations: `/OPT:ICF=N` changes nothing; the kept copy's debug bucket does

Hypothesis tested (2026-12-05): GOG folded COMDATs whose callees only become identical by folding (AbilityChains
`vector<pair<uint,uint>>::reserve` 259 B + `ECDynArray::Reserve` with 0x0079DD60 / 0x0079DE70, ChunkTile
`list::_Incsize` with 0x0054A3F0, CCArea `StringMap<ECDynArray<uint>*>::Insert`, GUIPaperdollScene
`Map<uint,SynchSafePointer<Morph>>::Map` with 0x007BD6C0), and our link misses them because it folds in too few passes.
Refuted.

Scratch proofs (real link.exe 8.0, same compiler flags; `scratch/icf_iter_proof/`):

- `proof.py`: two six-deep call chains whose leaves alone are identical, a mutual-recursion pair, and EH-bearing
  `vector<TagN>::reserve -> _Xlen` and `list<TagN>::push_back` chains, callees defined before or after their callers,
  in the same or in separate objects. `/OPT:ICF`, `ICF=1`, `=2`, `=3`, `=4`, `=5`, `=6`, `=10`, with and without
  `/DEBUG`: every level, the cycle and the EH chains fold in every case, the same `.text` size each time. `ICF=0`
  is `NOICF`. link.exe 8.0 refines fold classes to a fixed point; the iteration count does not limit it.
- `bucket_proof.py`: the same EH COMDATs with `/Z7` in some objects. Under `/DEBUG`, an EH-bearing COMDAT with
  associative `.debug$S` never folds with one without (`reserve`, `_Xlen`, `__ehhandler$`), at any `ICF=N`; without
  `/DEBUG`, or for functions without EH, they fold. This is the bucket rule `layout.py` models (`has_eh_debug`).
- `selection_proof.py`: `vector<P>::reserve` defined by a `/Z7` object and by a plain one, `vector<K>::reserve` by a
  plain one. link.exe keeps the copy of the first object in link order: with the `/Z7` object first, `reserve<P>`
  and `reserve<K>` stay apart; with the plain object first they fold. `ICF=10` gives the same.

Whole-program (this branch, objects from one plain build; ClientAIMaster.cpp at its previous revision because HEAD
alone fails with LNK2019 `list<void*>::_Incsize`/`insert`, which STL_unit_01.cpp declares `extern template`):

| `/OPT:` | `.text` VirtualSize | vs GOG 7,177,898 | multi-name addresses | folded names |
|---|---:|---:|---:|---:|
| `ICF` (pure_link default) | 7,181,290 | +3,392 | 5,058 | 29,890 |
| `ICF=1` | 7,181,290 | +3,392 | 5,058 | 29,890 |
| `ICF=2` | 7,181,290 | +3,392 | 5,058 | 29,890 |
| `ICF=3` | 7,181,290 | +3,392 | 5,058 | 29,890 |
| `ICF=10` | 7,181,290 | +3,392 | 5,058 | 29,890 |

`.text`, `.data`, `.tls`, `.rsrc` and `.reloc` are byte-identical across the five links; `.rdata` differs only in the
timestamps and the PDB signature and path. So pure_diff and measure_link cannot differ either, and no setting folds
anything GOG keeps apart. `pure_link.py` keeps plain `/OPT:ICF`.

What does keep the examples apart (`why_nofold.py`: resolve each name to the copy link.exe keeps, compare as ICF does,
recursing into differing targets):

| pair | root cause |
|---|---|
| AbilityChains `vector<pair<uint,uint>>::reserve` / `Reserve` vs KeptEffect's | callee `vector<pair<uint,uint>>::_Xlen` is kept from ObjectNodeVFXMesh.cpp.obj (Bucket B, link position 495, via its explicit `vector<RangePair>::resize`); every other definer is Bucket A and GOG binds the name to the A copy 0x00769830 |
| ChunkTile `list<pair<ECString,VectorUA4f>>::_Incsize` vs Morph's | the two definers (ChunkTile, ModelPlacement) are Bucket A; Morph's name is defined only by Bucket B objects; GOG binds both names to 0x0054A3F0 (B range) |
| CCArea `StringMap<ECDynArray<uint>*>::Insert` vs MoviePlayerInternal's `StringMap<uint>::Insert` | CCArea's copy is A, MoviePlayerInternal's (kept, first of three definers) is B; down the chain `_Hash::insert -> list::_Incsize/_Buynode` differ the same way. GOG binds the CCArea name to 0x005CB460 and MoviePlayerInternal's to 0x0084D460 |
| GUIPaperdollScene `Map<uint,SynchSafePointer<Morph>>::Map` vs `Map<uint,RefHandle>::Map` | not foldable at all: the unwind funclet calls `~SynchSafePointer<Morph>` (38 B, SynchSafePointer.cpp) where the other calls `~RefHandle` (5 B); a type or destructor difference in source |

So the mechanism is COMDAT selection plus the debug bucket, not folding depth: when the first object in our link
order that defines an EH-bearing name is in the other bucket than GOG's kept copy, that body cannot fold with its GOG
partners, and every caller that differs only by it stays apart too. `bucket_audit.py` lists every such name in the
pure link: 116 EH-bearing names kept from the other bucket than the GOG address daocheck binds them to; 93 engine
names (19,548 B of kept bodies, not all of it excess) are in `dev/icf-kept-copy-buckets.tsv` (the other 23 are CRT
members, outside the bucket ranges). For 33 of them (8,576 B) a definer in GOG's bucket already exists later in link
order; the rest need the instantiation to come from the unit GOG took it from (the centralized template holding files
and explicit instantiations such as ObjectNodeVFXMesh's `resize` move the first definer) or a type fix. The GOG bucket
here comes from the range table, so a row is a lead to check, not a proof.

The CCArea row also shows one name bound to two exe addresses: daocheck binds `StringMap<uint>::Insert` to 0x005CB460
in StringMap.cpp (its annotation) and to 0x0084D460 in MoviePlayerInternal.cpp and FacialAnimationManager.cpp, so one
of those units instantiates the wrong `StringMap` type.
