# How Visual C++ 2005 SP1 (/O2) turns source into DAOrigins.exe's code

Read once before your first fix. Each tip is a source shape and what it produces. Add what you learn at the end, with the function address that showed it (agents may suggest additions in their report; the coordinator writes them here).

## Settings

The game was compiled with `/O2 /Oy /GS /EHsc /Gy /GF /MT /GR` (frame pointer omitted: locals are `[esp+N]`). `tools/daocheck.py` uses them; do not change them unless the coordinator asks.

## Getting the same instructions

- **Declaration order matters.** Locals and parameters get stack slots and registers partly by order of declaration and first use. If two registers are swapped (`esi`/`edi`) or two stack slots swapped, change which local is declared or first used first.
- **Comparisons:** `return a == b;` on ints gives `xor eax,eax; cmp; sete al`. `if (x) return true; return false;` may give jumps instead. Try both shapes.
- **Signedness:** `jl/jg/jle/jge` are signed compares, `jb/ja/jbe/jae` unsigned; `sar` is signed shift, `shr` unsigned; `movsx` vs `movzx` likewise. Pick `int` vs `unsigned` to match.
- **bool vs int:** a `bool` parameter is read with `mov al/bl, byte ptr [...]` and tested with `test al, al`; an int with `mov eax, dword ptr`/`cmp ..., 0`.
- **Branch order:** the compiler usually keeps the `if` body right after the test and jumps over it (`je` past the then-block for `if (x) {...}`). If the original's blocks are in the other order, invert the condition or swap `if`/`else`.
- **Loops:** `for`, `while` and `do/while` are laid out differently: `do { } while (x)` tests at the bottom only; `while (x) { }` adds a test at the top. A loop that counts down to 0 (`sub edi,1; test edi,edi; jg`) is often a `for (i = n; i > 0; --i)` or the compiler's rewrite of `for (i = 0; i < n; ++i)` when `i` is unused in the body.
- **Inlined vs called:** if the original calls a small helper, declare the helper without a body (the checker resolves the call). If the original has the helper's code inline, write the helper `inline` with its body, or write the code directly.
- **Tail calls:** `f(); }` at the end of a void function with no locals to clean up becomes `jmp f`.
- **Constructors/destructors:** a destructor writes its class's vftable to `[ecx]` first, then destroys members in reverse order, then calls the base destructor (often a tail `jmp`). A constructor calls the base constructor, then writes the vftable, then the members in declaration order.
- **Deleting destructors:** the vftable holds `scalar deleting destructor` (`??_G`). If yours shows `vector deleting destructor` (`??_E`), the class needs a matching `operator delete` / no `new[]` use in the file; ask the coordinator if stuck.
- **Strings:** `L"..."` literals are wide (UTF-16): the packet's data section shows `L"..."` for them. Narrow `"..."` otherwise.
- **Ghidra noise:** `this_00`, `extraout_ECX`, `in_stack_...`, `unaff_` are Ghidra artefacts, not variables. `CONCAT`, `SUB4` are register pieces.

## Learned on this game

(Add entries here: `0xADDRESS: source shape -> instructions`.)

- 0x00456740: a `char buf[N]` local turns on /GS: the security cookie code (`mov eax,[___security_cookie]`, `xor eax,esp`, `call __security_check_cookie`) appears. If the original has none, use a struct of ints for the out-buffer instead of a char array.
- 0x00456740: count the pushes before each call. If the original pushes an argument that your declaration does not take, add the parameter. A bare `mov ecx, eax; call` passes no stack argument.
- 0x00501010: in `x = A()->f(x);`, where `x` is a parameter, `x` is loaded before A is called. To have the call first, split it: `p = A(); x = p->f(x);`.
- 0x00501010: `lea eax,[esp+N]` (N = an argument's slot) passed as a key means the source reassigned the parameter and passed it by const reference (`map[name]`). The incoming argument's slot is reused.
- 0x004659E0: `push ebp; mov ebp,esp; and esp,-16` with `movaps` means 16-byte-aligned data: `__m128` (`#include <xmmintrin.h>`) or `__declspec(align(16))`.
- 0x004E4430: in `f(g(a))->h(b)`-style chains, VC8 pushes `h`'s argument `b` before it calls `g`. If the original pushes later, split the chain into statements.
- 0x0053C960: pointer parameters that are written through, and whose address is also passed to a callee, are reloaded from the stack each time when used directly. If the original holds them in registers, copy them into locals first (`unsigned* a = pa; unsigned* b = pb;`).
- 0x0053C960: a method on an interface at `this+0xC` that calls the object's own method with `ecx` unchanged: cast `this` to the object's type in the call. The adjustment is done by the thunk, not by this function.
- 0x005265E0: a constructor storing two vftables (`[esi]` and `[esi+0x10]`) means multiple inheritance; the second base starts at +0x10. Follow the packet's skeleton exactly; a virtual destructor written inline (`virtual ~X() {}`) gives the right scalar deleting destructor and adjustor thunk by itself.
- 0x005265E0: a new virtual with the same name but another signature (`StartElement(void*, void*)` beside the inherited `StartElement(unsigned short*, unsigned short**)`) is an overload with its own slot after the inherited ones.
- 0x004557D0: a constructor with `: kind(k), exposeMode(2)` and a `std::wstring name` member stores the vftable, then the init-list ints, then constructs the wstring, then runs the body (bool flags = false, `name = n`). Members with destructors (std::wstring) bring the EH frame (`push -1; push __ehhandler; mov eax, fs:[0]`): declare such members with their real type, and declare the type's destructor.
- 0x004557D0: one `xor eax,eax` shared by several byte stores and the EH state store: separate statements `a = false; b = false; c = false;`.
- 0x004C9A90: `return F(a, std::wstring(L"*"), b, c);` constructs the temporary in place and passes it by reference; a bool result kept in `bl` across the temporary's destructor (`mov bl,al` ... `mov al,bl`) comes from this shape.
- 0x004D1CD0: `AssignText(std::wstring(s));` in a constructor whose `std::wstring text` member is default-constructed: member constructor first (EH state 0), then the temporary (state 1).
- 0x007E8410: a constructor of a class with many bases stores a vftable at every base's offset (0, 0x18, 0x20, 0x34, 0x38, 0x70). Give each base a stand-in whose vptr sits at its real offset, and declare the bases' slot-0 virtuals under their real names (a destructor, or e.g. `SmartData::SmartObject::GetClassInfo`). Declare base destructors without a body.
- 0x007E8410: members that are float-vector structs with an inline constructor (`x(0), y(0), z(0)`) give `fst` stores interleaved between the neighbouring member constructors.
- 0x00647710: a `std::vector` stand-in's destructor: `void _Tidy() throw(); ~vector() { _Tidy(); }`. Without `throw()` there is an extra EH state store (`mov [esp+N], -1`) before the call.
- 0x00647710 (unsolved): a 4-byte object passed by value and built in place (`push ecx; mov eax,esp; mov [eax],imm`). A user copy constructor gives the in-place form, but with an extra `mov [$T],esp`; the missing ingredient is unknown.
- Any `char x[N]` (in a member stand-in or a local) turns on /GS, which adds a second cookie and a bigger frame. Use `int pad[N/4]` or pointer members.
- 0x0046F0D0: a bool getter of one bit, `mov eax,[ecx+0x6c]; shr eax,4; and al,1; ret`, is an `unsigned` bit-field (`unsigned flags0 : 4; unsigned hasIncludes : 1;`) returned as `return hasIncludes ? true : false;`. `return hasIncludes;`, `!= 0` and `(bool)` give `and eax,1` or a 10-byte form; `bool` or `unsigned char` bit-fields give `mov al, byte ptr`.
- 0x004017D0 (unsolved): `x` set to a constant on one branch and compared right after the join (`if (x > 1)`) gets jump-threaded: the later path is duplicated and the function grows. The `if (x < 2) B else A` form is not threaded but puts B first. The original's merge block (`cmp edi,1; mov [esp+1c],edi; jle`) suggests the constant is hidden, perhaps behind an inlined helper's return value. Not confirmed.
- 0x004017D0: the log macro is `if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), file, line, 0x1f, fmt, ...);`, with ECLog::Log `__cdecl` and varargs. Two such blocks next to each other get tail-merged (a `jmp` into the middle of the second); write both in full.
- 0x004659E0: assigning a whole 64-byte aligned struct gives `rep movsd`. Assigning each `__m128` row gives `movaps` pairs.
