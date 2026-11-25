# STL / engine template members the exe calls out of line (2026-11-24)

Scripts and test sources: `dev/stl-outofline-scripts/` (pe.py reads the exe, idx.py finds a stock-compiled COMDAT in the
exe with relocation fields wildcarded, callers.py ranks the found functions by caller count, pat3.py counts inlined
`~vector` tails, cc.ps1/var.ps1/dep.py are the flag and pragma matrices; they were run from a scratch directory and
use absolute paths of the worktree they were written in). Run the compiler from PowerShell: Git Bash rewrites `/O2`.

## Findings

1. Never inlined, anywhere in the exe (counts are `call` + `jmp rel32` to the address, whole .text):
   - `std::vector<T*>::~vector` / `_Tidy` 0x0046C760: 1272 calls + 1175 tail jmps (the two names are one folded body).
     Inlined copies of its tail (`push r; call 0x4136C0; add esp,4; mov [r+4],0; mov [r+8],0; mov [r+0xC],0`): 0 outside
     the two standalone copies (0x46C76A, 0xA5397C).
   - `std::list<T>::push_back`: 0x698C30 (29 callers), 0x54B3E0 (49), 0x4C68E0, 0x4C93E0; `list::insert` 0x649AD0 (2),
     `push_front`. The only `_Buynode` (0x538A00) callers are 5 standalone list bodies (`_Insert(val)` is inlined inside
     the range `_Insert` 0x7D5F60, so list internals do get inlined); no list member is ever inlined into a caller.
   - ECDynArray dtor 0x005E05A0 (8 calls, 20 jmps), Attribute dtor 0x004039F0 (173 calls, 383 jmps), ~CCItem 0x00755F60
     (3 calls, 1 jmp).
   - Inlined in the same functions: `size()`, checked `operator[]`, iterator helpers (0x0086D560 inlines size(),
     operator[] and the implicit ~D3DDeviceCombo, yet calls `~vector` 0x46C760 five times).
2. The out-of-line bodies are VC8 SP1's stock Dinkumware, byte for byte: standalone `template class std::list<int>;`
   compiled with the project flags gives `_Buynode` (51 bytes) = 0x538A00, `_Incsize` (160) = 0x7D4F60, `push_back`
   (50) = 0x698C30/0x54B3E0/0x4C68E0/0x4C93E0, `vector<void*>::_Tidy` and `~vector` (42) = 0x46C760. Explicit
   instantiation of string, wstring, list, vector, map, set, deque (1262 functions): 515 are found byte-identical in the
   exe (the rest are members the game never uses). Not STLport, not a patched or newer STL; the KB971090 tree holds
   libraries only, no headers. (The engine's strings use `ECMemory::StringAllocator`, so string bodies differ by design.)
   So only the call-site decision differs.
3. What does NOT reproduce the exe (stock `<list>`/`<vector>`; `A::Add` = `l.push_back(x)`; `V::~V` with two
   `vector<void*>`): /Ob0 (push_back expands to `end()` + `_Insert` calls: wrong body), /Ob1, /Ob2, /Ox, /Ot, /Oi-,
   `/GL` + `/LTCG` (also with 40 callers), /EHa, /EHs, no EH, /GS-, /MD, /Zp*, /fp:*, /Gs*, /D_SECURE_SCL=0,
   `_HAS_ITERATOR_DEBUGGING=0`, `extern template class`, `#pragma auto_inline(off)` around the includes (any placement),
   call count 1..20 in one function. /Os and /O1 make push_back and `~vector` calls but also make `size()` and
   `operator[]` calls and drop the speed-mode code of the exe (AddObject: ebp frame, 63 bytes vs 77), so they are not the
   cause. `#pragma inline_depth(1)` gives the list and `~vector` pattern but also a non-inlined `size()` (the exe
   inlines it). The decision is categorical per member (counts above), not a size or budget effect; which mechanism in
   the original build made it so is still unidentified.
4. What reproduces it with one rule: `__declspec(noinline)` on the real in-class definition. A copy of stock `<list>`
   with `__declspec(noinline) void push_back` / `push_front` and `<vector>` with `__declspec(noinline) ~vector()`
   gives `Add` = `call push_back`, `V::~V` = `call ~vector` per member, `size()`/`operator[]` still inline, and every
   body unchanged and still identical to the exe (checked with idx.py).

## Recommended rule

Keep the real headers; add the attribute to the member itself, once, for every unit (an overlay copy of the header, or
the specialization form of docs/compiler_tips.md for a unit that needs it), driven by the exe: a daocheck diff that
shows `call X` where we expand a std or engine template member, with X's library name N, adds N to the list of
out-of-line members. Not per file. Not done here: repo-wide verification of an overlay (every unit that includes
`<vector>` or `<list>` is in its reach: run tools/verify.py before and after and compare per file).
