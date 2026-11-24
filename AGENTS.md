# Decompiling one function: instructions for agents

You turn one function of Dragon Age: Origins (`DAOrigins.exe`, GOG 1.05, built with Visual C++ 2005 SP1) into C++ that compiles to **exactly the same bytes**. The work is one function at a time, by trial and error against a checker that says MATCH or shows what still differs. You never need the whole game, only the packet for your function.

Run every command from the repository root `C:\project\DAODecomp`. Bash or PowerShell both work.

## The loop

**Run to the end without pausing.** In a non-interactive run (Codex, Gemini, `claude -p`), replying without a command ends your run on the spot, unfinished. Never stop to report progress or a plan; keep running commands until `tools/accept.py` has run (MATCH or give-up), and only then write your final message.

1. **Get a function.** If your task names an address, use it. Otherwise claim the easiest open one:
   `python tools/next.py --claim <your label>` prints its address (e.g. `0x004EA450`).
2. **Make its packet:** `python tools/packet.py 0x004EA450`. It writes `scratch/0x004EA450/packet.md` and a starter `scratch/0x004EA450/candidate.cpp`. Read `packet.md` fully; it has the original instructions, Ghidra's decompile, what it calls, the data it uses and, when it matters, the class layout.
3. **Write the candidate** in `candidate.cpp`: `#include` the class's header and the headers of the classes it uses (every class with a header in `include/` is declared there and only there), declare what has no header yet (free functions it calls, globals), then the function itself, with `// FUNCTION: 0x004EA450` on the line right above its definition. Never copy a class into your file: a member the header lacks is added to that header, the one declaration of the class.
4. **Check it:** `python tools/job_daocheck.py scratch/0x004EA450/candidate.cpp`. It prints `MATCH`, a compiler error, or a listing: the original on the left, yours on the right, `XX` on rows that differ, and a score (0 = match, lower is closer).
5. **Fix the first difference, check again.** Later differences often vanish once the first is fixed. Until the listing lines up, ignore the `!` reference problems that come after the first difference: they are side effects. Read `docs/compiler_tips.md` once before your first fix; it lists which source shapes produce which instructions. Progress is a lower score *or* a later "first at +0x..." offset.
   - **Build on your best version.** Each check that beats your best so far is saved as `best.cpp` next to your candidate; a check that does worse says so. Then undo that change, or go back to `best.cpp`, before the next idea: never build on a worse version, and never start over from scratch once you are close.
   - **Big or hard functions (a few hundred bytes and up): structure first, then details.** First make the same size, the same frame (`sub esp, N`), the same branches and calls in the same order: a candidate with all of these right and only registers or instruction order differing is close, even at a high score. Then go block by block: `--full` shows the whole listing, and blocks after the first difference that already line up are done; don't disturb them. Register choice and order come from declaration order, statement order, temporaries, and how expressions are split or combined (see `docs/compiler_tips.md`): change one of these at a time and keep what helps.
6. **Finish.**
   - On MATCH: `python tools/accept.py scratch/0x004EA450/candidate.cpp --model "<your model>" --checks <how many daocheck runs> --notes "<one line: what made it match>"`.
   - If you cannot get it (budget: about 25 daocheck runs unless your task says otherwise, or a run of checks in a row with neither a lower score nor a later first difference: 6 for a small function, 12 for one of a few hundred bytes and up, where register and order fixes often take several tries each; and never before 15 checks when you are within 20 points of a match: a score that low is one or two instructions, and `docs/compiler_tips.md` "Only one register differs" lists what to try): `python tools/accept.py scratch/0x004EA450/candidate.cpp --giveup --model "<your model>" --checks <n> --notes "<score, which offsets still differ, the ideas you tried and what each did, what you suspect>"`. Your `best.cpp` is filed if it beats where you ended. Giving up is fine and useful; the next agent starts from your best code and notes. Report the number of checks you really ran: the pipeline counts them.

Report back in a few lines: the address, MATCH or give-up, the number of checks, and anything a tool did wrong.

## Editing a verified class

Use the packet-listed scratch copies under `include/` and `src/` in your job directory when the instructions support a different member type, virtual signature, declaration order or inline helper. Keep the candidate's include spelled as it will be in the repository. The assigned checker searches the private headers first. If the packet missed a verified class, write its qualified name in `class-files.txt` in your job directory (one class per line), then run the assigned checker once to check out both files before editing them. Leave the base manifest alone and keep every existing function annotation in a class source.

Submit the candidate through the usual finish command. The coordinator rebases each changed file onto its current version under the filing lock. It checks the entire class, including vftables, RTTI and size, every source that includes the edited header transitively, and your candidate. The files land together after verification. A rejected proposal leaves a diagnostic for your next packet. Edit shared classes only inside your job directory.

## Rules

- Real, readable C++. No inline assembly of your own (the one exception: the game's own source had a few inline-asm helpers, which are in `include/dao_x87.h`; e.g. an `fsincos` in the original means `#include <dao_x87.h>` and `DAO_SinCos(angle, &s, &c)`). No no `__declspec(naked)`, no raw bytes, no hard-coded addresses (`*(int*)0xC2B58C`): declare the global (`extern int g_renderThreadId;`) and use it by name.
- Names: use the packet's names (they come from the address library, the one source of truth for names). A class's real name is in the packet; a callee with no name is `FUN_<ADDRESS>` (e.g. `void FUN_00412340();`), a global with no name `DAT_<ADDRESS>`. The checker checks that every call and data reference goes where the original's does, and that its name agrees with the address library's.
- When the checker says `rename your declaration to X`, do exactly that: X is the address library's name and the library is the source of truth. Never invent a class or base class name (`BaseAt8`, `FooT`), never make a free function a member or a member free, and write a template class as a template (`template<class T> class IndexedPointerMemberLookup`). `NAME:` is only for a name C++ truly cannot spell.
- Never fake a name to satisfy the checker (a `struct std`, a class named like a namespace, a free function posing as a member). If the bytes match (0 bytes differ) and only a name the address library gives cannot be declared truthfully, give up with the note `NAME: <address> <library name> cannot be right because <evidence>`: the coordinator sends it to the address library's keeper.
- Type pointers by their class wherever you know it: a member `Scene* scene`, not `void* scene`; a parameter `CCreature* who`; a return type `Material*`. When you know an object's class only from what is done with it (a virtual call through slot 0x24 that the packet's class skeleton names), declare it with that class. The bytes are the same either way, but your matched file is evidence for what the game's types were: it goes back into Ghidra, so the decompiles of functions still open read better (named virtual calls instead of `(**(code **)(*x + 0x24))(...)`).
- PhysX and Direct3D objects: use the real SDK types, not stand-ins. For PhysX (`NxActor*`, `NxScene*`, `NxShape*`, `NxCloth*`, `NxCapsuleController*`...), write `#ifndef WIN32` / `#define WIN32` / `#endif` and then `#include <NxPhysics.h>` (plus `<NxController.h>` or `<NxCooking.h>` when needed): the game used PhysX SDK 2.8.1, whose headers are on the include path. For Direct3D 9 (`IDirect3DDevice9*`, `IDirect3DTexture9*`...), `#include <d3d9.h>`. Calls through them are virtual: in the packet they show by method name (`nxScene->lpVtbl->overlapCapsuleShapes`), and that is the method to call.
- A callee named `Stub::Something` is folded code (many identical functions share one address). Call whatever the source most likely called there; any name is accepted.
- **Headers, never stand-ins.** This is the rule that matters most; a match that breaks it is not accepted.
  - A class comes from its header in `include/`. If the class has a header, `#include` it. Never define the class in your file: no copy, no partial copy, no "layout" class of padding with the members you need, no class of another name standing for it. A forward declaration (`class Foo;`) is fine where the function only uses a `Foo*` or `Foo&`.
  - A class with no header yet: create its header in `include/`, named after the class (`include/<Namespace>/<Class>.h`), from the exe's facts (the packet's class layout, RTTI bases, vftable slots, its proven size). One definition for the whole program, never in a `.cpp`.
  - A member the header lacks: add it to the header, at its offset from the exe, with a name if the packet has one, else `unk<offset>` (`int unk1C;`); bytes nothing proves stay padding in the header (`char pad1C[4];`). Never contradict what the exe proves: the size, the bases and their offsets, the vftable slots, the offsets and widths of proven fields.
  - After changing an existing header, check every file that includes it (`git grep -l '"<header>"' src include`, then `python tools/daocheck.py` on each): none may get worse. If one does, your header change is wrong: fix it, or give up with a note.
  - Library types are the real ones, from their headers: never a `namespace std { ... }` block, never a `#define` that renames `std`, `wstring` or any other name, never your own `wstring`, `vector`, `list`, `map` or allocator. The engine's string is `ECBase::ECString` (`include/ECBase/ECString.h`); the standard one is `std::wstring` (`<string>`). Which one a variable is follows from the functions the exe calls on it (the checker names them). Containers of strings (`vector`, `map`, `pair`, `hash_map` ...) hold `ECBase::ECString`: no container in the game holds a real `std::wstring` (addr-lib-agent, 2026-11-23: none of their copy paths reaches std::wstring's _Copy 0x004057D0, 182 reach the pool string's). Where the address library still names such a container with `std::wstring`, read it as `ECString`; those names are being corrected.
  - Strings as the source passed them: a literal straight to a `const ECString&` parameter (`f(L"name")`), not an explicit temporary (`f(ECString(L"name"))`) and not a named local. VC8 compiles the implicit conversion differently (it re-takes the temporary's address instead of reusing the constructor's return), and a named string local gets a /GS cookie the original lacks. A struct with a string member is assigned whole (`map[key] = Entry(...)`), not member by member through a local.
  - When the original uses a literal string in more than one place (hash it, then register it), it did so through an inline helper taking `const ECBase::ECString&`, called with the literal: `RegisterNamedMember(table, L"IsPlaceable", &attr)` with the helper hashing `name.c_str()` and passing `&name` on. A named local whose `c_str()` is read inline gets a /GS buffer cookie the original lacks. A callee declared with a pointer gets a one-line `const ECString&` helper passing `&name`. Keep a call and the use of its result in one full expression when the original destroys the temporary after the use: an attribute lookup and its consumer are one expression, `SetField(id, &(v = node->GetAttribute(L"Name", g_emptyString).WideToFloat()))`, so the literal's temporary lives until the consuming call returns. Proof and examples: dev/2026-11-23-central-blockers.md.
  - Allocation as the source wrote it: `new T` / `delete p` / `delete[] p` wherever that compiles to the same bytes (a type with a trivial destructor frees with one call to `operator delete` either way). A bare `::operator new(n)` / `::operator delete(p)` only for raw memory and allocator code, as VC8's own `std::allocator` does. Never a stand-in named `operator_new` / `operator_delete`.
  - Where the exe calls a library member as a function of its own instead of inlining it, declare it as an explicit specialization (the pattern in `include/VC8StringOperations.h`), never a stand-in. This works for engine templates too, alongside a forceinline definition in the class: `template<> Online::HttpRecord& ECBase::ECDynArray<Online::HttpRecord>::operator[](unsigned int);` makes that instantiation's calls go out of line under the true name.
  - A value the original builds from several reads and then copies may be constructed straight from the reads (the reads land in the constructor's parameter slots): look for that before writing a local and a copy.
  - If the function cannot be matched without a stand-in, give up with a note saying what the real header lacks.
- `#include` of the C runtime, the Windows SDK and the compiler's headers is fine (`<windows.h>`, `<string.h>`, `<math.h>`, `<xmmintrin.h>` for SSE `__m128`). The standard library is the real VC8 one: `#include <map>`, `<vector>`, `<list>`, `<string>` and use them as the game's programmers did (`m[key]`, `v.push_back(x)`, `s.size()`). Never write anything in `namespace std`, never reach into a container's internals (`_Myfirst`, `_Mysize`, `_Myres`, a union `buffer`/`heap`), never use per-file layout switches (`DAO_*` macros). The engine's own strings are `ECBase::ECString` from `include/ECBase/ECString.h`. If the bytes only match with a stand-in, the function is not done: give up with what differs.
- Strings: copy them from the packet's data section exactly, with backslashes doubled in C++ (`L".\\DAThreadManager.cpp"`). A compiler warning C4129 means a backslash was not doubled. If you edit the file with a script, check the backslashes survived.
- A helper you write yourself to get the original's register use must be `__forceinline` (a plain `inline` one may stay a separate function, which the original does not have).
- Callee declarations in the packet can be wrong (argument count, return type). The original's instructions are the truth: count the pushes before each call.
- Only edit files in `scratch/<your address>/` and, under the header rule above, headers in `include/`. Never edit `tools/`, `src/` (accept.py writes there), other agents' scratch folders, or the sibling repositories (`C:\project\DAOAddressLibrary`, `C:\project\daolib`). If a tool is wrong, say so in your report.
- Do not commit; the coordinator does.

## Reading the original

- `ret N` at the end: the function takes N bytes of stack arguments (`ret 4` = one int/pointer). Plain `ret` with arguments read from `[esp+4]`: `__cdecl`, the caller cleans up.
- `ecx` used before being written: `__thiscall`, a member function; `ecx` is `this`.
- `mov eax, [ecx]` then `call [eax+0x10]`: a virtual call to slot 0x10/4 = 4. The class's virtual functions must be declared in slot order (the packet's skeleton shows it).
- `ecx` never used, arguments at `[esp+4]...`, plain `ret`: a free function or a `static` member function.
- A custom calling convention (arguments arriving in registers that are not `this` in `ecx`: `esi`, `edi`, `edx`, `eax` read before anything writes them, or a free function taking its first argument in `ecx`), or a caller relying on a register its callee leaves alone, is NOT link-time code generation: no unit was compiled /GL (dev/2026-11-24-gl-subset.md). VC8 does this within one file when the callee's body is in the same translation unit (a `static` or file-local function, or one defined earlier in the file). So put the partner's body in your file, before its caller: neighbouring addresses show which functions shared the original object file. Example: `GRenderer::Cxform::Cxform` 0x009791D0 matches once `SetIdentity` 0x00979080 is defined before it. If the partner is in another of our files, give up with `SAMEUNIT: <partner address> must be in this file`; never `LTCG:`.
- A one-argument member with `ret 4` that compares or copies a whole object: the parameter is usually `const T&` (a pointer on the stack), e.g. `bool operator==(const LocString& other) const;`.
- A float/double constant (`fmul qword ptr [0xaf7eb0]`): the packet's data section prints its exact value; write that value with all its digits, not Ghidra's rounded one.
- A `__cdecl` call's `add esp, N` may be merged with a later call's or moved to the end of the function, so a missing `add esp` right after a call does not make it `__stdcall`. The callee's own `ret N` in the packet is the truth.
- A class with virtual functions gets its vftable pointer at +0 from the compiler: never declare it as a member.
- A data name with a dot (`g_lodManager.bandPassTimer`) is a field of an object the address library names on its own row (`g_lodManager`): declare the object with that field at its offset and use `g_lodManager.bandPassTimer`, never a separate global named after the field.
- `jmp <function>` at the end instead of `call`+`ret`: a tail call; just call it as the last statement (`return f(x);` or `f(x);`).
- Ghidra writes out calls the compiler adds by itself: member and base destructors at the end of a destructor (`std::wstring::~wstring(&this->text)`), member constructors, vftable stores. Do not write those in the source: declare the member with its type and leave the body empty; the compiler adds the calls.
- `push ecx` at the start of a function that does not use it: room for a 4-byte local.
- `lea esp, [esp]`, `mov edi, edi`, `lea ecx, [ecx]`, `nop`: alignment filler the compiler adds before a loop; you get it for free.
- `mov eax, [___security_cookie]` / `xor eax, esp` at the start: the function has a local array (buffer); /GS adds it for you.
- `mov eax, fs:[0]` / `push -1` / `push <handler>`: C++ exception handling for a local with a destructor (a string, a smart pointer, a lock). You need that local, and the functions it calls, to get it.

## Compiler flags per file (`// FLAGS:`)

The game's own code and most libraries were built with the standard flags (`/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR`), but **the C runtime and its C++ library code were built for size (`/O1`)** (tools/flagsearch.py, 2026-11-21: 24 of 25 matched CRT functions match under /O1 too; several near misses match only under it). For a function in `ThirdParty:CRT`, or C++ library code next to it, put this line at the top of your file and the checker compiles it so:

```cpp
// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
```

Use it only for those, or where the packet says so: engine code, the STL that engine code instantiates, Scaleform, PhysX and DirtySDK are `/O2`.

## Unnamed functions (FUN_<address>): you name them

Library code with no name in the address library yet (Scaleform, Fesl, FaceFX, the CRT...) comes as `FUN_<address>`. The checker does not compare its name, so matching the bytes is the whole job. Naming comes later, class by class, once most of a class is decompiled (the user, 2026-11-20): what you leave behind is its context. So above the function write one comment line saying what it does (`// Forwards Tell() to the wrapped file at +0x10.`), and propose a name only when the exe states it.

- Name it in your code as what you propose, e.g. `GFxSprite::SetPosition`. Nothing outside your file depends on it.
- The class comes from evidence, never from the subsystem or file: RTTI (`.?AV<Class>@@`), the vftable a constructor stores, what callers pass in `ecx`, the packet's class column. With no evidence, a free function under the library's prefix (`GFx_`, `Fesl_`, `FxFace_`) is better than a guessed class.
- Follow the library's style: Scaleform 3.x uses flat class names with prefixes (`GFxMovieRoot`, `GASObject`, `GRenderer`) and CamelCase methods (`GetVariable`, `AdvanceFrame`). Take names only from what this exe shows. SDK names and signatures may be used (names are API), but never an SDK function body: write every body from the exe, never pasted or adapted from SDK implementation text (`tools/sdk_similarity.py` checks text-level similarity; the same statement structure is fine where the bytes force it).
- On a match, end your notes with one line: `PROPOSE: <address> <Class::Method> | <evidence>`, where the evidence is what the function does and what shows it (a string it logs, the vftable slot, the callers, the fields). The coordinator sends these to the address library's keeper, who checks each one.
- Propose only a name you can back: Ghidra's placeholders (`FUN_...`, `vfunction4`) are not names, and neither is one made of what you see (`GetByteAtE4`, `Holder`). A stand-in class you made up for the build is not evidence. No `PROPOSE:` line is better than a guess; a wrong name costs more than a missing one.
- A function you cannot name with evidence: leave it `FUN_<address>`, and say what it does in a comment.
- **Classes of library code (the user, 2026-11-23).** A class with virtual functions has its real name in the exe's
  RTTI (`.?AVGFxASCharacter@@`): use exactly that name; it is part of the program's bytes. A class without virtual
  functions whose name the exe does not show still needs one declaration in one header, like any class: give it a
  provisional name `<LibPrefix>Unknown_<address of its lowest method>` (e.g. `GFxUnknown_00A1E260`), header
  `include/<Library>/<that name>.h`, and say so in your notes (`PROVISIONAL: <name> <methods' addresses> | <layout
  evidence>`) for the address library's keeper. One provisional class per real class, never one for a whole library:
  its layout is its members' offsets. A real name replaces it later with one rename.

## Standard-library functions (std::vector<...>::erase, std::_Tree<...>::_Lrotate, std::_Uninit_copy<...>)

Their code is the compiler's own: the VC8 headers (`<vector>`, `<map>`, `<list>`, `<hash_map>`, `<algorithm>`, `<string>`, `<xtree>`) are on the include path and are exactly what the game used. Don't write the function: include the header, declare the element type, instantiate, and name the function in the annotation:

```cpp
#include <vector>
struct Elem24 { int a, b, c, d, e, f; };            // the element: right size, and copy/destroy behaviour
// FUNCTION: 0x007D4100 std::vector<Elem24>::erase
template class std::vector<Elem24>;                   // explicit instantiation compiles every member
```

- The name after the address finds the function among the compiled ones (template arguments the compiler fills in, like `std::allocator<Elem24>`, can be left out). Overloads of one name are told apart by their bytes.
- For a free function template (`std::_Uninit_copy<A*,B*>`, `std::_Push_heap<...>`), instantiate it with a small function that calls it with the right argument types, or `template Elem24* std::_Uninit_copy(Elem24*, Elem24*, Elem24*, std::allocator<Elem24>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);`.
- What makes the bytes differ is the element type: its size (from the packet's offsets and `imul`/`shl` strides), whether it is copied by `operator=` or `memmove` (a scalar or a pointer is; a struct with an assignment operator is not), whether it has a destructor (`_Destroy_range` loops call it), and its alignment. Use the real class when the packet names it (`GUI::HeadPreset::Texture`), declared with what is known of it; that also proves its size for the rest of the project.
- No `std::` stand-ins in these files: the real headers only.
