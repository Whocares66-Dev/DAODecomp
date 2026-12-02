# GASGlobalContext::GASGlobalContext and the declaration count (2026-12-02)

`GASGlobalContext::GASGlobalContext` (0x0093BF20, src/ThirdParty_Scaleform/GFxAction_unit.cpp) and
`GFxButtonCharacter::GFxButtonCharacter` (0x009700C0, src/ThirdParty_Scaleform/GFxButtonCharacter.cpp) stop
matching when unrelated declarations are added to include/gfx headers. The question was whether our unit or its
headers differ from the original in a way that can be fixed, so that both match whatever headers grow.

Answer: no source fix makes them robust. Both are compiler tie-breaks keyed to the number of declarations
before them, modulo 64. Any header edit can flip them, whatever its content. Both are listed in
dev/decl-count-flaky.txt.

## What differs when it flips

- 0x0093BF20, 46 bytes. Every refcounted `new` runs the inlined `GRefCountBaseImpl::InitNewRefCountMem`, which
  stores GFC_REFCOUNT_KEY1 (0x56471E89) at +4 and GFC_REFCOUNT_KEY2 (0x9FE1234A) at +8. From +0x133 edi is free.
  The exe loads KEY2 into edi and stores KEY1 as an immediate. The flipped build does the opposite. Both
  constants have the same number of uses, so this is a tie. In the 4 `new` sites from +0x133 to +0x1d9 only the
  operands swap; stores, calls and branches are the same. The exe has the same tie elsewhere: it loads KEY2
  into a register 7 times (ebp 5, esi, edi) and KEY1 once (ebp), so either outcome is normal VC8 output.
- 0x009700C0, 4 bytes plus 1 reference problem that follows from them. One independent load,
  `mov esi,[esp+0x30]` (+0x1e8), is scheduled one instruction later.

## Measurements

The tests added N `void ZzDummyK();` declarations at one point of a copy of the unit and checked it with
daocheck. Scripts are in scratch/gac/ (probe.py, sweep.py, variants.py, probe2.py; not committed). A typedef
gives the same pattern as a function declaration.

| Unit, insertion point | N that flip (tested range) |
|---|---|
| GFxAction_unit, right before the constructor | 4 5 19 20 35 47 68 69 83 84 99 111 (0..131) |
| GFxAction_unit, after the include block | 9 10 34 37 43 44 48 49 59 63 73 74 98 101 107 108 (0..109) |
| GFxAction_unit, after GFxObjectProto.h etc. (line 771) | 16 34 37 (0..39) |
| GFxAction_unit, top of file (before every header) | 10 11 15-19 28-31 34 35 37 38 40 41 46 47 (0..47) |
| GFxAction_unit, after the constructor | none (0..11) |
| GFxButtonCharacter, top or between includes up to GFxButtonCharacter.h | 16-24 27 (0..47) |
| GFxButtonCharacter, after GFxButtonCharacter.h or right before the constructor | none (0..69) |

- The pattern repeats every 64 declarations exactly: each flip point recurs at N+64. This fits the c2 rule in
  docs/compiler_tips.md, where a symbol's hash is index*32 mod 2048, which is the index mod 64. Before the
  constructor 6 of the 64 residues flip it. After the includes 10 of 64 do. The unit matches today at N=0 in
  every column, 4 declarations from the nearest flip.
- Different insertion points give different patterns. The outcome depends on the absolute numbering of several
  symbols: the constructor's own symbols, and the compiler state left by the earlier functions in the unit. For
  the button constructor the symbols are those of GFxButtonCharacter.h. Declarations added after that header
  have no effect. Declarations added anywhere before it can flip the constructor.
- With all three requested declarations added (GFxMovieRoot::AddInvokeAlias 0x0095B880, GMatrix2D(NoInit),
  GFxFontManager::GetEmptyFont), both constructors match. Each declaration alone matches too. AddInvokeAlias
  and NoInit together flip 0x0093BF20. GASMouseCtorFunction::GetButtonsState is already declared (GFxMouse.h,
  0x009BF500).

## Our unit compared with the original GFxAction.obj

- The original object covers 0x0092FD00 to about 0x00940000. Before the constructor, about 60 of its functions
  are in other files: GASEnvironment.cpp, GASKeyAsObject.cpp, GFxActionLogger.cpp, GASPagedStack.cpp,
  GASSuperObject.cpp and the GFx_block_* / GFx_unit_lo_* fragments.
- The constructor called 5 of those functions through `FUN_` placeholders: trace 0x009352B0, imecommand
  0x00932500, showLanguageBar 0x009330D0, showStatusWindow 0x00933150, getInputLanguage 0x00933190. The real
  ones are statics of this unit, defined before the constructor in the exe.
- Restored in this change: `GAS_GlobalIMECommand`, an unannotated copy already in the unit, matches 0x00932500
  as written. It is now annotated and used by the constructor. The fragment GFx_unit_lo_11.cpp, which held only
  that function with private types, is removed. The other 4 have no real source yet. GAS_GlobalTrace in the
  unit is not 0x009352B0 (314 points off).
- A second include block sits right before the constructor. Moving it to the top (its only new header is
  GASMovieClipCtorFunction.h) and removing the duplicate `FUN_009CC4C0` declaration changes nothing structural:
  the constructor still matches at N=0 but flips at 14 of 40 N (top), 4 of 40 (after the includes) and 8 of 40
  (before the constructor).

A complete restoration of GFxAction.cpp would still not make the constructor robust. The outcome depends on the
absolute declaration count, modulo 64, at the constructor, and that count includes every declaration in every
header. The original SDK headers declare much that ours do not, so our count matches theirs only by chance. It
would be robust only if all headers were the original ones exactly, and that cannot be checked. Padding to land
in a window is a stand-in (docs/compiler_tips.md) and would itself flip with the next header edit.

## Options

1. Keep both as they are, in dev/decl-count-flaky.txt. reach_compare then reports a flip as LOST_FLAKY, not
   LOST_CLEAN. A header change that flips one still lowers measure_link's identical count by one.
2. When a needed header change flips one, register it NONMATCHING (AGENTS.md) in the same change:
   - 0x0093BF20: `46 bytes differ; KEY1/KEY2 refcount constants swap between edi and the immediate (c2
     symbol-index tie, dev/2026-12-02-gasglobalcontext.md)`. Equivalence: the 4 `new` sites from +0x133 to
     +0x1d9 store the same two constants to [eax+4]/[eax+8]; edi is next written at +0x21a
     (`lea edi,[esi+0x270]`) and not read in between.
   - 0x009700C0: `4 bytes differ; one independent load scheduled one instruction later`.
   daocheck accepts a NONMATCHING function that matches again later and only notes it, so the registration
   survives any later header edit.
3. Not recommended: a `// HACK(0x0093BF20)` padding declaration block. It is a stand-in, and the next header edit
   would need new padding.

Recommendation: option 1 now, and option 2 by whoever lands a needed declaration that flips one. Do not pre-
register while they match, so the identical count stays honest.
