# How Visual C++ 2005 SP1 (/O2) turns source into DAOrigins.exe's code

Read once before your first fix. Each tip is a source shape and what it produces. Add what you learn at the end, with the function address that showed it (agents may suggest additions in their report; the coordinator writes them here).

## Settings

The game was compiled with `/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR` (frame pointer omitted: locals are `[esp+N]`). `tools/daocheck.py` uses them; do not change them unless the coordinator asks.

**Scaleform (GFx) SDK units were built without `/EHsc`; engine units with it.** An SDK unit carries `// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR` when it needs it. Evidence: the SDK-shaped `GFxFontMap::GFxFontMap` (0x0090E440: base constructor, `SetRefCountMode`, `new GFxFontMapImpl`), written on the real `include/gfx/` headers, matches only without exception handling (with `/EHsc` it gains an unwind frame); the engine-emitted out-of-line `GFxState::GFxState` (0x00510E10), the same `SetRefCountMode` call after the same base, has the unwind frame. Likewise `GImage::~GImage` (0x00419EF0, SDK) has none while the engine-emitted copy constructors at 0x00407CD0/0x00407D90 have one. The `*_unit.cpp` SDK files match the same either way. Private `throw()` declarations on SDK functions were standing in for this: write the SDK declarations as they are and set the unit's flags instead.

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
- 0x007E8410: a constructor of a class with many bases stores a vftable at every base's offset (0, 0x18, 0x20, 0x34, 0x38, 0x70). Include each base's header (create it from the evidence if it has none) with its vptr at its real offset and its slot-0 virtual under its real name (a destructor, or e.g. `SmartData::SmartObject::GetClassInfo`); declare base destructors without a body.
- 0x007E8410: members that are float-vector structs with an inline constructor (`x(0), y(0), z(0)`) give `fst` stores interleaved between the neighbouring member constructors.
- 0x00647710 (unsolved): a 4-byte object passed by value and built in place (`push ecx; mov eax,esp; mov [eax],imm`). A user copy constructor gives the in-place form, but with an extra `mov [$T],esp`; the missing ingredient is unknown.
- Any `char x[N]` or `float x[N]` array (a member or a local), and any `__m128` local whose address is taken, turns on /GS, which adds a cookie and a bigger frame. When the original has no cookie, the member was not such an array: find its real type (pointers, ints, an `__declspec(align(16))` struct of 4 floats for 16-byte vectors; 0x00695D70, 0x007D1280).
- 0x0046F0D0: a bool getter of one bit, `mov eax,[ecx+0x6c]; shr eax,4; and al,1; ret`, is an `unsigned` bit-field (`unsigned flags0 : 4; unsigned hasIncludes : 1;`) returned as `return hasIncludes ? true : false;`. `return hasIncludes;`, `!= 0` and `(bool)` give `and eax,1` or a 10-byte form; `bool` or `unsigned char` bit-fields give `mov al, byte ptr`.
- 0x004017D0 (unsolved): `x` set to a constant on one branch and compared right after the join (`if (x > 1)`) gets jump-threaded: the later path is duplicated and the function grows. The `if (x < 2) B else A` form is not threaded but puts B first. The original's merge block (`cmp edi,1; mov [esp+1c],edi; jle`) suggests the constant is hidden, perhaps behind an inlined helper's return value. Not confirmed.
- 0x004017D0: the log macro is `if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), file, line, 0x1f, fmt, ...);`, with ECLog::Log `__cdecl` and varargs. Two such blocks next to each other get tail-merged (a `jmp` into the middle of the second); write both in full.
- 0x004659E0: assigning a whole 64-byte aligned struct gives `rep movsd`. Assigning each `__m128` row gives `movaps` pairs.

### Calls, registers and evaluation order

- 0x00749BA0: a callee defined earlier in the same file or inline in its class header makes VC8 track which registers it clobbers. Without the body every call is assumed to clobber ecx/edx, so `this` is saved in esi/edi or reloaded. With a body that leaves ecx or edx alone, `this` stays in edx/ecx across the call and no `push esi` appears. Use it when the original keeps a value in a volatile register over a call (0x0050F290 base ctor, 0x007A1A20, 0x0079C480, 0x004E9AA0, 0x00764A40, about 25 functions): the body is the callee's real one, from its matched file or its class.
- 0x004E4430: arguments are pushed before the object expression is evaluated, and right to left. In `A()->f(x, 1)`, `1` and `x` are pushed, then `A()` is called. Write chains as one expression when the constant is pushed first (`g_app->GetParty()->Select(id, false)` 0x0070C140, `r->GetTemplateView(&s)->FindFieldById(0x1886)` 0x0058CFB0); split into statements for the other order. `f(g(), h())` calls `h` first (0x004EA350; `vf04() * vf08()` calls vf08 first, 0x00876E90).
- **Only one register differs** (the original loads a value into `edx` where yours uses `ecx`, or `eax` for `edx`; everything else matches): the original kept that register busy or free for a reason. Work through these, one per check, keeping what lowers the score:
  1. The original avoids `ecx`: `ecx` probably holds `this` (make the function a non-static member, 0x00A5D870 below), or is loaded for a later member call (call that callee as a member, not a free function).
  2. Swap the declaration order or first use of two locals or parameters (0x006A2B80 below).
  3. Give a callee defined in this file a body, or remove it (0x00749BA0 below): it changes which registers the compiler thinks a call clobbers.
  4. Split or join the expression: `T* p = arg; use(p->x)` versus `use(arg->x)`; a temporary often moves a load to another register.
  5. Change the parameter's type: a `void*` versus a class pointer, `int` versus `unsigned`, or a by-value struct versus a pointer can change the order of loads.
  Agents gave up 25 times on 2026-11-19 at 1 to 2 bytes off with exactly this pattern (0x005A78F0, 0x0067D0F0, 0x005AFE90).
  But if all five leave a lone parameter load in `ecx` where the original uses `edx` (a `mov edx,[esp+4]; push edx` before a call, `ecx` dead afterwards), stop: the register choice comes from the callee's body being visible in the same file. Put the callee's body in the file before the caller; if it lives in another of our files, give up with `SAMEUNIT: <callee address> must be in this file`. (0x005AFF90 PHYToBlueprintBuilder::SetRevoluteSpring resisted ~20 source shapes and every flag set without its callee in the file.)
- A non-virtual member that never reads `this` (`ecx` unused: `EclipseGame::Get` is `mov eax,[global]; ret`) is a `static` member: declare it `static`. The bytes match either way, but the declaration is evidence for Ghidra, where a non-static member makes its callers appear to set an `ecx` they never set (addr-lib-agent, 2026-11-19: 680 matched members were declared non-static this way). Virtual functions stay non-static: a call through the slot sets `ecx` anyway.
- A function that never reads `ecx` itself but leaves it untouched for a member call it makes (SaveGame::ForScript_SetCheatUsedFlag 0x00643570 calls GetVersionStruct with its own caller's ecx) is a member of that callee's class, with `this` passed straight through; it is not a free function (addr-lib-agent, 2026-11-19: 104 "ScriptBackend" functions turned out to be members of the classes their callers put in ecx; there is no ScriptBackend class).
- 0x00A5D870: if the original passes `this` through in ecx unchanged to a callee (no `mov ecx`), write the function as a non-static thiscall member of the class (or of a base at offset 0, 0x00749BA0) and call the callee as a member. A `static __stdcall` with an unused ecx gives a different register allocation (0x00A4C520 is the opposite case: ecx really unused, so static).
- 0x006A2B80: declaration order of locals sets which of eax/edx/ecx a global or member load gets: `ScriptBackend* b = g->scriptBackend;` before `int result = 0;` puts the load in eax. Try both orders before anything else when two registers are swapped (also 0x005D2100: the float store before the bool store).
- 0x0069A090: when the original loads the out pointer (`mov eax,[esp+4]`) before the first `fld` and you get `fld` first, declare it `T* __restrict out` (0x004CBCB0, 0x00837A60, 0x00837B70). Copying pointer params into locals first is the other lever (0x00451AF0).
- 0x0058E2B0: a parameter or member that the original re-reads from memory after a call can be forced with `volatile` on the pointer or member (`(T* volatile&)p`; 0x00A58D40, 0x00A1FA00). Use only after normal shapes fail.
- 0x004D5A90: a dead `mov [esp+N], 0` store with a `push ecx` (or an extra 4-byte frame slot) that nothing reads can be reproduced with a `volatile int tmp = 0;` local (a last resort: try the natural shapes first, it is probably not the original source), declared first (about 25 functions: 0x0062F0E0, 0x00596940, 0x00543440, 0x004B1C80). A plain unused local is deleted. It mostly shows up in functions that return a `std::wstring` or other struct through a hidden pointer.
- 0x00A4C520 / 0x004D9480 / 0x006A3660 / 0x0069BBA0 / 0x00A45CD0: when `return cond;` in a `bool` function gives `mov al,..`/`setne` but the original has `mov eax,1; xor eax,eax` or a full-register `neg eax`, the real return type is `int`: declare the function as returning `int`, even though the packet says bool (more than 20 matches needed this). The same applies to a callee you only call: `int` in its declaration turns `neg al` into `neg eax` (0x00A59E30, 0x0069BBA0).
- 0x00402010: for byte-sized bool code, an intermediate `bool r = a & b; return r;` keeps the `and` in byte form; `return a & b;` widens to `and eax,ebx`. `unsigned char r = (unsigned char)((flags >> 1) & 1); return r;` gives `and al,1` after a 32-bit load (0x00451820).
- 0x00653C30 / 0x004B9A70 / 0x004C5390: `x ? 0 : -638`, `ok ? p : 0` and `f(tryOnly ? 0 : -1)` give the `neg; sbb; and/add` sequences. Write the ternary, not mask arithmetic, which the compiler folds into `sub`. `return !v->empty()` with an `int` return gives `neg al; sbb; add 1` (0x004F2990).
- 0x0046C740 / 0x0053A3D0 / 0x00837700: a `switch` with one or two `case N:` arms and a default gives `sub eax,N; je`; an `if` chain gives `cmp eax,N; je` or `add eax,-1`. Use a switch when the original subtracts. A switch with arms that have identical bodies also stops the compiler merging them (0x00A22E60).
- 0x004D5530 / 0x007ADCF0: `int result = 0; if (p) result = p->f(); return result;` gives the xor-before-test layout and keeps a zero in esi; early returns and ternaries give a tail `jmp` or other registers. For a tail `jmp f` in a wrapper, make the wrapper `void` and discard the callee's result (0x0086E690, 0x0086E660). `_ReadWriteBarrier()` before the return blocks a tail jmp (0x0084C620).
- 0x004B9740 / 0x00511420: `if (a) { return b && c; } return false;` gives a shared `xor eax,eax` block for the inner failures plus a separate `xor al,al` block for the outer false; flat `return a && b && c;` merges them.
- 0x0057CBE0: `if (size > 0)` (jbe to a no-push epilogue) vs `!= 0` selects the layout; `p = operator_new(size); if (p != 0) memset(p,0,size); else p = 0;` reproduces the p-merge.
- 0x0075BC40: a bit set/clear on a word array wants `idx = flag >> 5` computed first and one if/else (`words[idx] |= bit; else words[idx] &= ~bit`), not a ternary mask, to avoid `lea` CSE.
- 0x00A37E80: re-reading `**(int**)iterator` at each use gives separate loads; caching it in a local makes the compiler load once. Match whichever the original does.
- 0x00A41900: call the exe's own import thunk (`FUN_0041E870`) rather than the import (`GetTickCount`) when the original calls the local stub; a direct import call is an indirect `call [..]` and one byte longer.

### Floats, SSE and 64-bit

- 0x00844BC0 / 0x0045E0C0: a compare against a zero constant uses `fldz; fcomp` when the zero is a float local or the literal `0.0f`; the operand order of `<`, `>`, `>=` decides the `test ah,x; jp/jne` form. Keep the original's order (`duration > zero`, `!(a <= b) || !(b <= c)` 0x0050F2E0) and do not flip operators.
- 0x004519D0 / 0x0045B080 / 0x004EADF0: a vector-distance helper is `_mm_sub_ps(_mm_load_ps(a), _mm_load_ps(b))` stored to an `align(16)` local of 4 floats, then scalar x87: `(d.y*d.y + d.x*d.x) + d.z*d.z` and `sqrtf` (which becomes `_CIsqrt`). The operand order of the sum fixes the `fld` order; a zero z or w is a local `float zero = 0` so `fldz` stays (0x0067A000). If x/y load order is flipped, pass the vector by value to a `__forceinline` helper (0x004EADB0, still unsolved at 2 bytes).
- 0x0069F330 / 0x004EE5A0 / 0x007C15C0: a `double` constant compared with or assigned to a float result (`if (!(v < 60.0)) d = DAT_...; return (float)d;`) gives the `fstp [esp]`/reload; declare the intermediate `double` and cast on return. `<math.h>` `sqrt/atan2/sin/log/floor/pow` compile to the `_CI...` x87 helpers; do not declare them by hand, and cast intermediates to `float` explicitly (0x006D3680, 0x00879430). Ghidra rounds float and double constants: read the exact value from the exe (0x0053DEF0).
- 0x007CAE30: float to `unsigned` conversion with the inline `fistp`/`fldcw` sequence needs explicit float temps: `float f = (float)floor((double)q); unsigned r = (unsigned)f; return r;`.
- 0x004CB640 / 0x0054F720 / 0x00589CB0: a function that returns a struct (Quaternion, 16-byte vector, std::wstring) by value takes a hidden pointer at `[esp+4]`, writes through it and returns it in eax. Declare it returning the struct by value; the packet's `void f(T* out)` gives wrong registers. The other shape, `T* f(T* out) { ...; return out; }`, also exists (0x005B5E70, 0x008377B0); try both. The natural term order of the formula (`a.w*b.x + a.x*b.w + ...`) gives the x87 order.
- 0x00A35980 / 0x004CB130 / 0x007CA590: 64-bit values: `Clock::Microseconds()` is `static __int64`, passed on as two pushes. Sign-bit and mask games on a 64-bit value need a `union { __int64 q; struct { unsigned lo, hi; } p; }` and masking the stored half in place (`u.p.hi &= 0x7fffffff`). A two-int struct returned from an inline helper keeps its zero in edx (`xor edx,edx`).
- 0x005B64C0 / 0x004D4C20 / 0x007A7290: `and esp,-16` / `movaps` frames come from an `__declspec(align(16))` local or struct. Two aligned locals each need the alignment (0x005B6810); one aligned and one not puts the unaligned one at the bottom. Copy a 16-byte value with `*(__m128*)&dst = *(__m128*)&src` (0x006A4EA0); `_mm_load_ps/_mm_store_ps` on `this` members made the compiler copy `this` into eax there.
- 0x0053CF70: float zero-init in a member's ctor body written with a double literal (`v[i] = 0.0`) gives `fldz; fst`; with an int literal the stores are `mov [..], 0`.

### Classes, constructors and EH

- A compiler-generated function (scalar or vector deleting destructor `??_G`/`??_E`, adjustor thunk, static-init or atexit stub) is never written by hand: it comes out of the class declaration (a virtual destructor) and is checked through the vftable. If you are given one, give up with the note `COMPILER: <what it is>`. `COMPILER:` is only for code with no source of its own. A function that has source but whose code looks unusual because link-time code generation reshaped it (arguments in registers other than `this` in `ecx`, a constructor that does not return `this`, a parameter dropped or folded in) is `SAMEUNIT: <partner address>` (its partner's body belongs in the same file), never `COMPILER:` (2026-11-20: 57 such functions were marked `COMPILER:` and would have been set aside for good).
- 0x0077CC70 / 0x0077DD20 / 0x00765B10 (about 15 Message::Clone functions): `return new XMessage(*this);` with an implicit or inline copy ctor gives the EH frame, cookie and null check by itself. `Message` vtable order (its header): GetType, Clone, InitType, vf0C, virtual `~Message` (slot 4, +0x14), Read (+0x18); derived classes add theirs after. A skeleton with Read at slot 5 is off by one (0x00524FB0). Placement new or `p->ctor()` does not match here.
- 0x006EB4C0 / 0x0062F700 / 0x00596940: constructing into an existing out pointer without an EH frame: call the ctor explicitly, `((std::wstring*)out)->std::wstring::wstring(src);`. Placement new `new (out) T(..)` adds a null check and EH frame; with a `throw()` ctor plus `__assume(out != 0)` it is clean (0x00814FD0), as is a `__forceinline operator new(unsigned, void*)` (0x0079C9B0).
- 0x0080D1B0 / 0x00652860 / 0x00745C50: `throw()` on a destructor (and on a `_Tidy()` or `operator delete` it calls) removes the EH frame, cookie and state stores. If the original has an EH frame (`push -1; push handler`), the member needs a non-trivial destructor without `throw()` (a bodiless `~SafePointer();` 0x0046B0E0, an inline dtor with a store 0x00818D60). A local object with a destructor gives an EH frame; a raw `int[4]` plus an explicit `~T()` call does not (0x00755E50).
- Quaternion (0x00A65D10, 0x006A7AE0, 0x00697EE0, 0x008118D0): an empty inline destructor (`~Quaternion() {}`) gives a local or temporary no unwind state, even in a function that already has an EH frame. It shows only in an `atexit` registration for a static (0x00AD8980, 0x00AD7200: a bare `ret`), the `$T` store of a by-value argument's address (`mov [esp+N],esp`, Roll's argument), the `eh vector constructor/destructor iterator` for an array (`Quaternion q[2]`: write two locals) and a conditional-destruction flag plus two temp slots for `c ? f() : g()` (write an if/else assignment). So a 16-byte local with no unwind entry is not evidence of another type. Overlays (a scratch struct, `reinterpret_cast` or placement new into another local's slot) that imitate VC8's slot sharing are replaced by real locals in their own `{}` scopes (CCObject::SaveToStruct, UndoAppliedGad 0x007D10B0, GUIPaperdoll::Update 0x007B4BB0's camera blend). SyncAlign::AdjustRootMotion (0x007C1B70) matches when the goal position is calculated in a sibling scope with a nested scope for the scale. VC8 reuses the slots without placement new or casts. ISceneInstance::PlaceModelObject (0x0053A510) also matches with separate vector and quaternion scopes when the SIMD sum has a named destination. Quaternion::FromDirectionZUp (0x004CBDD0) uses scoped vectors and quaternions with two const float references to preserve single-precision rounding around acosf. Measured 2026-12-08: the blocker is usually a `volatile` elsewhere in the function (a `volatile` local, `static_cast<T *volatile &>(member)`, `*(volatile int *)&x`): any volatile turns off VC8's stack-slot packing for the whole function, so every local and temporary gets its own slot and the overlays imitate the packing. RootMotion::Update 0x00A65ED0 matches with plain block-scoped locals once its `volatile int zero = 0` is gone; that store was the conditional-destruction flag of a class-type ternary (`Quaternion o = hasTargetYaw ? Quaternion::FromYawPitchRoll(...) : currentOrientation;`), a lone `mov [esp+N],0` near the entry that nothing reads. The out-pointer Quaternion API matches there as well as a by-value one would, and three callers (0x0053A510, 0x0055E9D0, 0x006CA450) pass Multiply's returned eax straight on, which a by-value Multiply does not reproduce: keep the out-pointer forms.
- `volatile` / `_ReadWriteBarrier()` sites, measured 2026-12-08 (about 770 hack sites reviewed, 84 replaced by source forms; most of the rest were tried and still change their function's bytes without the hack). Forms that replaced one: a checked element read written by hand (`if (i < InlineSize()) { barrier; first[i] }`, `&CheckedAt(i)` then a barrier) is `ECDynArray::operator[]` (0x007E7FC0, LockerManager's QueuedUploadAt, 0x004FBE30); a float round trip next to `(float)pow(10.0, (double)t)` or `(float)sqrt((double)x)` is the float overload `pow(10.0f, t)` / `sqrt(float)` (0x005B6110, 0x005BBFF0); a reload read through a volatile cast is a real reload in the source: read the global or the stored total again (0x004569F0, 0x00811130), copy the whole struct (0x006414A0); constructor store order forced by volatile stores is the member-initializer list in declaration order (0x00A65B70); a forced `fstp`/`fld` before `ret` is a single-exit `float result` with nested if/else (0x00A69B50); argument order hidden in an `AddOffset(a, b)` helper is `GetFieldOffset(field) + blockOffset` (0x004DB240); a store order fixed with a barrier came from the statement order of the sibling function (DecryptBlock 0x004F2030 = EncryptBlock's order); a volatile alias of a parameter stored to its own slot before `Release(&p)` is a block-scoped pointer of the callee's type (0x00823DE0). Still open: x87 operand order (the exe loads the memory operand first, `fld [age]; fadd [dt]`: AgeMapKey's ComputeSpawnCount, LeanController), integer stores hoisted past float stores in constructors (LookAt 0x006CA690, SoundSettings, MovementAnimController::Data), the `cmp [mem],0; je; mov ecx,[mem]` reload in UpdateMotionFrames 0x00542440, the tail-merged constant stores of PartLookAtController::Update 0x007F53E0's clamp, and the acos spills of FromDirectionZUp 0x004CBDD0.
- x87 spills and operand order, measured 2026-12-08 (small units with the game flags, then the hack sites). (1) A `fstp [esp+N]; fld [esp+N]` right after a `_CIsqrt`/`_CIpow`/`_CItan`/`_CIfmod` call is the `<math.h>` float overload: `sqrt(x)`, `pow(10.0f, e)`, `tan(a)`, `fmod(x, y)` with float arguments (an inline `(float)f((double)x)` wrapper whose float return value is rounded through a slot). The explicit `(float)sqrt((double)x)` stored straight to memory has no round trip, nor does it get one from a float temporary or a cast on the result. Replaced this way: ApplyBrightnessContrastGamma 0x0053AB10 (`contrast = tan(a)`), OctileDistance2D 0x00A4C090 (`sqrt(2.0f)`), GetNearestPointInList 0x0074F650 and WithinBand 0x007A3090 (`sqrt(squared)`), CreateEventInstance 0x007C23D0 (`DecibelToLinear` returns `pow(10.0f, (float)(v / 20.0))`; both volatile self-copies gone). UpdateShaderConstants 0x00530DB0's `fmod` spill goes the same way (`fmod(scale, 6.2831855f)`), but its other two volatiles then no longer give the exe's operand order (below), so it is kept. (2) The operand order of a commutative x87 operation is chosen by the back end, not by the source: for `reg * mem` with the register value still needed (`fld st(0); fmul [m]` versus `fld [m]; fmul st(1)`) and for `mem op= mem` (`fld [dst]; fadd [src]` versus `fld [src]; fadd [dst]`), swapping operands, `x *= k` / `x = x * k` / `x = k * x`, float versus double constants, `(double)` casts with `(float)` on the result, float temporaries, references, inline helpers taking floats by value or by reference, statement-order permutations and the declaration count all give the same instructions (45 forms in a test unit; 10 to 15 forms each at BakeWorldPlacement 0x0055E730, UpdateOrbit 0x006C2C20 and ApplyToMatrix 0x00587F90). Two things do move it. How the memory object was written earlier in the function: a local whose fields were set by direct member stores (`p.x = 0.0f; ...`) has its loads folded into the operation, while the same local filled by an inline constructor, a `Set` member or through a pointer gets separate `fld [m]` loads. And the code before the statement: UpdateOrbit's `s_acc * difference * dt` gives the exe's `fld [s_acc]; fmul st(1)` as written in a function holding only that block, even inside CameraRig.cpp, but not in the real function. A volatile elsewhere in the same function flips it too: in UpdateShaderConstants, removing the `fmod` volatile inverts the x/y/z pattern of a later `v.x = s * v.x; v.y = v.y * s; v.z = s * v.z` block (exe: memory first, register first, memory first). So no rewrite of the statement itself moves it; what does is the inline structure around it (which helper allocates the scalar and when the vector's members become symbols): see "x87 operand order: the rule" below, which replaced the volatile in eight of these functions. When testing, remove all of a function's volatiles together.
- Constructor store order, measured 2026-12-08 (small units with the game flags, then the hack sites). VC8 schedules stores freely only inside one *store group*: the plain member stores a function writes itself, body assignments and scalar initializers alike (`x = 0` in the body, `x(0)` in the list, `this->a.b = c`: all one group, initialized in declaration order whatever the list's order, and statement order only breaks ties: the scheduler interleaves integer `mov`s with `fst`s, groups the stores of one x87 value (`fld1; fst a.w; fst b.w; fst c.w`) and hoists `push`es). Stores that come from an inlined callee working on a subobject at a non-zero offset (a member's or second base's inline constructor in the initializer list, an inline setter on a member, `Quaternion::operator=` from a temporary), from an unrolled loop (`for (i < 4) speeds[i] = 1.0f`, even at offset 0) or through a pointer variable that is reassigned form groups of their own, and no store crosses a group boundary in either direction. A member or base class at offset 0 does not: its inlined `this` is the function's own, so its constructor's stores join the function's group and get interleaved. So when the exe keeps an integer store between two float runs (or a run of `fst`s in source order with `fxch` between values), look for the class-type member or the array that made the boundary instead of pinning the stores with `volatile`/`_ReadWriteBarrier`. Float constants (`fldz`, `fld1`, `fld [const]`) and integer 0 from a register versus an immediate change nothing here. Found this way: LookAt 0x006CA690 / 0x006CA800 (`eyePosition(0, 0, 0), eyeOrientation(0, 0, 0, 1), ...` in the list: the exe's `fst fc; fst 10c; fxch` is the scheduler pulling the next Quaternion's w up to the previous one, not source order), MovementAnimController::Data (the speed arrays are loops, the input vectors use an inline `Set`), SoundManager 0x005B8DF0 (DuckingSettings gets its own inline constructor instead of SoundSettings writing it through a reference), CameraRig 0x006C3E80 (`orientation = Quaternion(0, 0, 0, 1)`), DeathblowParams 0x00742D60, CCTrigger 0x0079B0B0 and CAppearance 0x0074A440 (a float triple at a 16-aligned offset whose fourth float nobody writes is a vector member, `Math::Vector4f(0, 0, 0)` in the list or a `Vector3f` whose default constructor zeroes x, y, z; CAppearance's copy constructor 0x007F41D0 copies three floats, which is Vector3f's copy constructor), D6JointPrototype 0x008324B0 / 0x008326A0 (`Drive` has an inline constructor: six groups, and the two constructors' different `fxch` placement follows by itself) and SpriteParticle 0x0057BD40 (the three axes zeroed by a loop over `axes[3]`). A 16-aligned member in a class with a vftable moves the first member to +0x10: CAppearance's unused `never_set_04[3]` was that padding. Found this way later: IRoomLayout 0x00A29400 (+0x20 position Vector3f, +0x30 rotation Quaternion, +0xF0 layoutBoundsCenter Vector3f; the constructor matches from a plain list, three volatiles and two comma tricks gone). ExploredAreaMap 0x007C9890 uses an `int lastCell[2]` to match the coordinate pair accepted by MarkCell. Zeroing it in a two-iteration loop preserves the interleaved float and integer stores without any of the four barriers. Still open (kept): CastRecord::Reset 0x00695420 (an out-of-line member function writing a Vector4f member: Vector4f has no inline setter and its `operator=` is a memcpy), VectorEase's constructor (its `from` is an `__m128`, so the first group cannot come from the list), Morph::NodeInfo::Release 0x00569500 (Vector3 has an implicit `operator=`), Grid 0x00A48F00, LightManagerDefault 0x00464BE0, SpeedTreeInstance 0x00531D00, MeshChunkXMLBuilder 0x005800F0 and FloatyLayer 0x0063E400 (integer stores only: a different cause).
- Dead parameter slots, measured 2026-12-08 (small units with the game flags, then about 35 sites). VC8's stack packer treats an incoming parameter's slot like a local slot: once the parameter is dead, or lives in a register for the rest of the function (loaded once into esi/edi), a local, a compiler temporary or a register spill of 4 bytes or less (int, unsigned, float, bool, char, short; an 8-byte local never spans two parameter slots) can be put there. `/Oy-` changes nothing. So a store into a parameter's slot (`mov [esp+N],x` / `lea r,[esp+N]` with N an argument's offset) is a plain new local of the real type in the original, not the parameter reused through `*(T *)&param`, `reinterpret_cast<T &>(param)`, a union or a volatile. Who gets the slot: (1) temporaries and block-scoped locals take it readily: a `const T &` argument built from a literal or a conversion (`GetRawDword(id, 0)`, `Attribute<bool>(true)` in a member initializer, an `int` passed to `push_back(const unsigned short &)`, which stores `movzx; mov dword`), or `{ T defaultValue = 0; reader->ReadX(field, &defaultValue); }`. A function-scope named local declared after the parameter's last use often gets a new slot instead when that last use passes the parameter straight to a call (`list.GetStructElement(rowIndex)`, `p->Method()`): put it in a `{}` block (G2DA::GetFloatByIndices 0x004ED620, ProjectToScreenInt 0x00465700, the Cutscene action constructors). (2) With several candidates the one with more references wins: one named default reused for four calls (`d = 0; f(&d); d = 0; g(&d); ...`) outranks a loop index, so CAmbientDialogManager::ReadFromSave 0x006FED90's plain `for (unsigned index ...)` got the save pointer's slot only once the defaults were per-call temporaries. (3) An address-taken parameter (`&param` passed anywhere, `WrapAngle(&start)`, `Contains(&targetId)`) keeps its slot; nothing else goes there. (4) Equal-rank ties follow an order the source does not set: ArmyInfo::WriteToSave 0x006FC680 and PartyTactics::Save 0x007ADF40 (four `const T &` temporaries: three land in the parameter slot and one in a new slot or a padding byte; the same body in a small unit puts all four there, the real `SmartData::Attribute<T>::Get` changes it), SaveLoadProxy::ReadMetaRace/Gender (the default and the table value swap), Fesl 0x00423460 (the bool takes the other dead parameter). Those keep their casts. A volatile elsewhere in the function does not stop the sharing but changes the ranking (CheckModalAbilities 0x0071DEE0). Replaced this way: ReadFromSave, PlotGroup::PlotGroup 0x006EC420, ObjectNodeTerrain::CreateMesh 0x005B2860 (its `volatile` too), ModelHierarchyReader::ReadAgeMapElement 0x0058D0A0 (volatile parameter and union too), RemoveQueuedAbilityCommands 0x0071E0D0, UpdateCorpseDecay 0x006BC670 (its volatile too), ChooseForMoving 0x00464560, OffscreenIndicatorFloaty::Update 0x00765210, CCItem::LoadPlacementFromStruct 0x007545F0, SaveGame::IsSupportedVersion 0x00645510, LineCondPlotTest 0x007EF7D0, G2DA's three cell readers. Not slot sharing, so plain locals do not reproduce them: a hack that forces a counter into memory (ChunkTile::SetModelOpacity 0x005CC7D0: the plain counter stays in a register; TaskPool::Grow 0x004EA080 was a compiler offset, see the scheduling bullet below) and a `this` spill (CheckModalAbilities).
- Barriers against common-subexpression elimination, reload elimination and tail merging, measured 2026-12-08 (all `_ReadWriteBarrier()` sites removed together per unit, then source forms per site). (1) An element access whose address the exe builds in a register (`mov eax,ecx; add eax,0x94; cmp dword ptr [eax],0`, `lea eax,[ecx+esi*4]` after the range test) is `ECDynArray::operator[]`: it returns either the element or `s_default`, and the copy of that pointer survives even when an outer `if (i < a.InlineSize())` has made the default path dead. So `if (i < size) { &CheckedAt(i); barrier; ... }`, `if (i < count) { barrier; return first[i]; }` and similar hand-written accessors are `a[i]`, written at the call site (CCCreatureStats GetBackground/GetClass/SetClass 0x0071AFB0..: `if (index < props.InlineSize()) { if (props[index] != 0) ... }`; CCArea StopVfxByKey 0x0067D110 and ~CCArea; Notifications::AddApprovalChange 0x006298F0, CCModule::ForScript_GetObjectByTag 0x005FF450, GetReverbChannelGroup 0x005C1A40, OnlineFeatures::SaveProfile 0x0047C410, PartyTactics::ListConditions 0x007AEB50, RIMTree::CollectDescendants 0x00A595B0, MaterialShaderManager::GetMemoryFootprint 0x004FD470, SoundManager::LoadCategoryDuckingEvents 0x005BCF60). (2) VC8 merges two loads of a member only when the source reaches it through the same access path: `m->flags` read twice is one load, but `m->flags` and then `lodSlots[level]->flags` (m == lodSlots[level]) are two, while the pointer itself is still shared in one register. A member the exe reads again after testing it (`mov eax,[esi+0x18]; ...; xor dword ptr [esi+0x18],4`, a header word compared and then multiplied from memory) was written in the source through a second path: the container element again (`(*p)->flags ^= 2`, `lodSlots[level]->flags ^= 4`: AnimModelLods 0x00A67960 / 0x00A679C0, two volatiles gone), a by-value copy of the struct (`ListPointer keys = locals.listPointer;` then `HeaderAt(keys.data, keys.offset)`: AnimClip::GetGobRotation 0x00A38F70, as its sibling GetGobTranslation does), or a local copy of a member (`const wchar_t **attributes = attrs;`: SQProgramBuilderXML2::StartElement 0x00472BC0, which now matches instead of NONMATCHING). ScriptDebugger::SendFrameVariables 0x00A3F6F0 and SelectFrame 0x00A40210 get the exe's reload of `returnDepth` the same way, and the exe's registers once the subtraction is a named local (`if (frame < 1 || frame > (limit = owner->returnDepth) - 1) return; machine = owner; int index = machine->returnDepth - frame; pc = machine->returnAddresses[index];`: the barrier and the volatile are gone; without `index` eax/ecx stay swapped, and the compare needs the assigned local `limit` for `add eax,-1`). (3) `if (hr != 0) return false; return true;` becomes `sete al` unless an object with a destructor is live across the returns: the exe's branch back to an earlier shared `xor al,al; jmp` block (CContentBank_FMOD::Load 0x005C2050) means the string was declared at function scope (`ECBase::ECString path; path = ...; int hr = fm->load(...)`), not in an inner `{}` block. Barriers that changed nothing once the headers were complete were simply deleted (CreatureAbilities::ClearQuickslot 0x0062C0F0). Still open (kept): the purge loops `unsigned i = size(); while (i != 0) { --i; ... }` of MaterialManager 0x004F7E40 / 0x004F8370, MaterialStateManager 0x004FC480 / 0x004FC4F0 and MaterialShaderManager::PurgeReleased 0x004FDA20, where the exe tests the size again after the `first == 0 ? 0 : ...` join (`xor esi,esi; jmp; ...; test esi,esi; je`) instead of threading the zero to the exit (for/while/do, int/unsigned, `index-- != 0`, an inline template helper, `Count()`/`InlineSize()` all thread it); the clamps of FloatyLayer::CalcDistanceScale / CalcNearScale 0x0063BFA0 / 0x0063C020 and PartLookAtController::Update 0x007F53E0, whose 0 and 1 stores share one `fstp` tail in the exe (if/else, else-if chains, ternaries, std::min/max, inline clamp helpers returning by value or reference: none merge them; `if (d <= 0) d = 0; else if (d >= 1) d = 1;` gets the size right with other branch layout); the bodies whose barriers turned out to fix scheduling or register choice rather than a merged load (next bullet).
- Scheduling and register-choice hacks, measured 2026-12-08 (small units with the game flags, then the sites). (1) Sibling calls: VC8 turns `return f(...)` into `jmp f` only when the callee's argument block has the caller's size (or the callee takes no arguments): `F(size) -> G(size + 1)` rewrites its own slot and jumps, `F(size, b) -> G(b, size)` and `F(size, b) -> G(size)` push and call. So a `push; call; add esp,4; ret` wrapper around a one-argument call is a function with more parameters than it reads, not a barrier: FaceFX's debug allocator is `(size, const char *system)` (`FxMemoryAllocationPolicy::AllocateDebug`; 0x00A084C0, FacialAnimationManager::AllocateDebug 0x0084C620) and FESL::Alloc 0x0041CDF0 is `(size, tag, group)`, as all its callers push. (2) A local compared with a call result is loaded where the source reads it: `if (key.set == activeWeaponSet.Get())` loads it after the call (`call; mov edi,[esp+N]; cmp edi,eax`), while copying it to a named local first (`unsigned idx = key.set;`) loads it before the call (Equipment::RemoveItem 0x00797660, barrier gone). (3) A byte offset kept in a stack slot and bumped by 4 each iteration (`add dword ptr [esp+N],4` beside a register index) is VC8's strength-reduced `a[first + i]` with its own loop counter, not a hand-written counter: TaskPool::Grow 0x004EA080 is `for (unsigned i = 0; i < count; ++i) *InlineAt(taskSlots, first + i) = &block[i];` (the unit's inline checked access: its `operator[]` is out of line for another function; the offset takes the dead `count` slot; the `push_back(block)` temporary too), which replaced a parameter-slot cast, a hand-written checked access, byte arithmetic and a barrier. (4) A store made through a pointer keeps later loads of other members below it; a member assignment lets VC8 hoist them above: PlaceStageCamera 0x007DEAF0 is `_mm_store_ps(&position.x, _mm_add_ps(...))` (`T *dst = &position; dst->v = ...` gives the same), and with `position.v = ...` the following `actor->player` load moves above the `movaps` store. (5) `v - 1` is `add r,-1` when v is a parameter or local read from its stack home, `sub r,1` when v is a member load folded into the expression (`a->size - 1`, also through an inline accessor), `lea r,[v-1]` when v stays live in a register; `--x` / `x -= 1` on a loop variable is `sub r,1`. (6) `mov al,[m]; test al,al` instead of `cmp byte ptr [m],0`: a named byte local copied from a byte member (`bool loaded = flag510; if (loaded)`, same type, no conversion) is loaded into a register in a function with an EH frame (EC::ChunkManager::~ChunkManager 0x005CA110); without an EH frame, or with `!= 0`, it folds into `cmp`. Still open (kept): CCCreature::LeaveCombat 0x006ABBF0 (EH frame, but every named byte local and member form folds to `cmp`: a second named bool such as `bool humanoid = ForScript_IsHumanoid();` makes it fold in a small unit too), RIMTree::HasNoChildren 0x00A58D40 (`mov ecx,[ecx+0x24]; xor eax,eax; test ecx,ecx; sete al`, unique in the exe; 25 forms of `size() == 0`, `empty()`, inline helpers and locals all give `cmp [ecx+0x24],eax`), CCArea::GetObjectType 0x006898D0 (the exe zero-extends, `movzx eax,byte ptr [ecx-0xb8]`: SEffectsHolder slot 9 returns a 32-bit type, not `unsigned char`; no caller in the exe or the source proves which, and CCObject's override 0x00699F20 is a stand-in body, so the return types of SEffectsHolder, CCObject and CCArea stay), SoundManager::TestOcclusion 0x005B7220 (the exe loads the right operand of `_mm_sub_ps(b, a)` first; inline helpers, `_mm_load_ps`, named `__m128` locals and other fills of `a` keep b first), ChunkTile::SetModelOpacity 0x005CC7D0 (the exe keeps the bias bits in ebp and the loop index in the dead `model` slot; every plain loop gives the index ebp), the swap-remove of ObjectNodeEmitterSprite<SpriteParticle>::UpdateParticles 0x005528E0 (`add esi,-1` on `arr->size` and `last` reloaded after the `rep movsd`; `last = arr->size - 1` and rereading `arr->size` both give `sub r,1`), and the `this`/`party` spills of EclipseUmbraScene::AddObject 0x00467FF0 and PartyTactics::ListTargets 0x007B0A80 (overlays in the same functions; not retried here).
- Volatile casts (`*(volatile T *)&x`, `static_cast<volatile T &>(x)`, `(T *volatile &)p`), measured 2026-12-08 over all 284 engine sites: each function's volatiles, volatile locals and barriers removed together, then one at a time on top of each other (a site that is needed alone can become removable once another goes), then source forms per sub-group. (1) A float-typed conditional rounds its result through a temporary slot before it is used: `entry->threat = value < limit ? 0.0f : value;` gives `fstp [tmp]; fld [tmp]; fstp [entry+4]` (both arms float; an inline function's float return value does the same), while the double-typed `(float)(value < limit ? 0.0 : value)` is stored straight. ThreatTable::UpdateAndSort 0x00741AC0: two volatile self-copies gone (`clamped = value < DAT_00ADE210 ? 0.0f : value; entry->threat = clamped;`, the named local keeps the exe's slot). (2) A hand-written vector size whose start is re-read through a volatile (`first == 0 ? 0 : (last - first) / n`, computed again for each test) is `size()`: VC8 inlines it late, so each call loads again (Pathfinder::IsSmoothingDone 0x00A4C4A0: `smoothedThroughIndex >= (int)waypoints.size() - 1` twice; SmoothWindow 0x00A4CE40: `int n = size()` before the test and `size()` again inside; CCModule::RemoveNamedSlot: `tagIndex.size()` / `tagIndex[index]` replace two volatile helper templates). A `goto` loop that keeps a byte offset in a volatile struct member beside the index is the strength-reduced `for (unsigned i = 0; i < entries.size(); ++i) { Entry &e = entries[i]; ... }` (ModelAnimationTree::DumpDebug 0x00814710: helper, struct and both casts gone). Not this shape (plain size()/operator[] differ by 120 to 240 bytes): CCParty::ForScript_GetFollowerApproval 0x006341C0, GameModePartyPicker's PickedCount (PickEntryUnderCursor 0x007675B0), OfferManager's UncheckedGet (SendAddInTelemetry 0x00499880), SoundManager::UnregisterInstance 0x005B7AC0, GUICharGen::AddAppearanceSlider 0x00739B10. (3) Removable alone once measured together with their neighbours: MovementAnimController::UpdatePlayRate 0x00A6B5D0, GameModeController's first switch store (`currentMode`), CCCreature::CreateMeleeRings' `volatile self`, CCArea::LoadStaticPhysicsFile's `volatile pos` and three CCArea barriers (WalkSegment, SpatialQueryNode); PartyTactics::Save 0x007ADF40 and ForScript_LoadItemsFromTemplate 0x006C1E30 keep their parameter-slot puns (see the dead-parameter bullet) but not the volatile. (4) Store groups (small units): an inline setter or float-copy `operator=` on a member at a non-zero offset keeps a later integer store behind the float stores; at offset 0, or through a pointer variable, a parameter pointer of an inlined helper or a reference, the store is hoisted. SETATMOSPHERE_RGB 0x00664D60 / ISceneInstance::UpdateSky keep `dirty` last also for the colour at offset 0, so it is not that; `volatile int dirty` in AtmosphereSky.h fixes them but loses Recompute, SetDefaults, 0x00664A10 and 0x005D00B0, so the member is not volatile. Kept. (5) Still kept, by what the stripped function shows: x87 operand order of a commutative operation (`fld [m]; fmul st(1)` versus `fld st(0); fmul [m]`, `fld [a]; fadd [b]` swapped: CameraRig 0x006C32C0, CameraControllerExplore 0x00770030, CCCreature 0x006AA4D0 / 0x006ACBC0 / 0x006AD8F0, Vector4f::Cross 0x004CB510, CCPlaceable::Covers, MeleeRing::StandPoint, AgeMapKey 0x0053EC80 / 0x005411B0, ObjectNodeEmitterSprite 0x00552260 / 0x005523E0, ObjectNodeMesh 0x0055A450 / 0x0055AD80, BakeWorldPlacement 0x0055E730, PhysicsSpriteParticle::OnContact 0x00554280, and `imul` in GDynamicVertexStream::PrepareIndexedPrimitive 0x00A26A70 for every operand order, cast and local tried; see the x87 bullet), SIB base/index order (SpeedTreeModel::FillLeafMeshVertices 0x0052C8E0), stack-slot ties of 2 bytes (MapAbstractionSearchEnvironment::Cost 0x00A457E0: a block-scoped named int, a temporary and the parameter all take the other dead slot; CreateMeleeRings 0x006AC2A0), stores scheduled across a group (CClientExoApp::SetTimeScale, VectorEase::Start, Cutscene Actor::Advance, CastRecord, AtmosphereSky::SetDefaults, Morph NodeInfo::Release, SpeedTreeInstance, MeshChunkXMLBuilder, ScaleformRenderer::BeginFrame, ErfSource::ReadHeader, PooledList::PushBack, GameModeController::SwitchMode 0x00641D30's other two stores: written directly in the body, the attribute's vptr load is still hoisted), a reload after a call or test that no access path reproduced (ObjectNodeWeapontrail::~ObjectNodeWeapontrail 0x005B0E20: the stream argument is loaded before the driver is copied to edi; four orders and locals tried; Physics::MemoryStream::GetMemoryFootprint 0x00830030: `buffer.p` tested then reloaded, `operator->` and casts all share one load; CRoom::DeleteObjectTasks 0x005D2B20: `*task` tested twice with a reload, the second test being `delete`'s), FacialAnimationPlayer::GetAnimDuration 0x0084E8B0 (an `endTime` accessor gives the compare's reload, `GetDuration()` the first rounding, but the else arm's second rounding needs an explicit `(float)` on `GetDuration()`), and the larger reshapes (score 100 and more with all volatiles gone: about 100 functions, most of them Ghidra-shaped bodies whose counts and pointers live in stack slots).
- Ghidra-shaped bodies held by volatiles, rewritten (round tc13, 2026-12-08; all of a function's volatiles removed together, then source forms). (1) Members written in one block and then clamped again by a second block that reloads every member and stores a member back to itself (`fld [m]; fstp [m]`) is the second block written through a pointer to the enclosing member: `Math::AABB *bounds = &casterBounds; bounds->min.x = MIN(bounds->min.x, bounds->max.x - 1.0f); ...` (Partition::AddSphere 0x00452570: a volatile store and a volatile `++` gone; the min/max temporaries then take the dead `center` and `radius` parameter slots by themselves). (2) A 16-byte member built from a temporary with the following member store kept behind the `movaps` and an earlier member reloaded after it is a store through a pointer, `_mm_store_ps(&gustDirectionOffset.x, Math::Vector4f(0.0f, 0.0f, 0.0f).v);` (ClothWind::Reset 0x005864E0, as its sibling ClothWind::Update writes the same member). (3) `this` kept in a callee-saved register while a loop count is spilled (`cmp edi,[esp+N]`): name the chained pointer, `GdaStore *store = g_rules->gdaStore; store->FindTable(0x8e);` (ArmyControl::LoadArmyInfosFromGda 0x006FDA30); the global load order of a chain likewise (`SaveGame *save = g_clientExoApp->saveGame;`, CSAreaList::LoadAreas 0x006FABB0, where a by-value default `GetRawDword(0x17, id)` replaced the volatile copy). (4) Two loops over two `ECDynArray<unsigned int>` members, the first calling `push_back` (0x006F1340) and the second expanding it with `insert` behind it, are both plain `push_back`: VC8 chooses per call (Store::ReadFields 0x007EBDD0: a hand-expanded push_back with `_WriteBarrier`, an overlay struct of unions and a volatile index gone; the four field reads share one `int value`: `value = money; money = gff->ReadFieldINT(..., value);`). (5) A store to a member and then a reload of it for the return (`fstp [ecx+4]; fld [ecx+4]`) is the assignment falling through to the function's common `return member;`, not a return right after it (WeightTween::Update 0x008151F0; its Bezier search then needed the named fraction `float t = (elapsed - loT) / (hiT - loT); s = (1.0f - t) * lo + hi * t;` for the exe's x87 order, the symbol count). (6) A comma expression assigning several members in one statement (`a = b = (r = f(), c = -1.0f, last - r)`) is plain statements in that order (Pathfinder::SmoothWindow 0x00A4CE40). (7) A tweakable constant the exe reloads after every store through a float pointer (`fld [g]; fstp [esi+0x10]; fld [g]`), or whose copied components are reloaded from the local afterwards, has external linkage: a namespace-scope global defined beside its neighbours in address order, not a function-local static (ShadowMaps::Update 0x00453900: `s_blurWidth` 0x00BF2084 and `s_speedTreeLightDirection` 0x00BF20F0, renamed in the address library; the loop is then a plain `for` over `s_partitions[i]` reading `horizontalBlurWidth` before `verticalBlurWidth`; four volatile sites gone). Kept, best plain score and what differs: Resource::UpdateLoadState 0x004BEBC0 (5 bytes: the exe pushes edi after the `state == 1` test and gives the not-loading path its own `mov eax,[esi+0x34]; pop esi; ret`; every plain form pushes edi first and merges that exit with the Lock-failure one, or loads `state` into eax once), MeshParticle::Update 0x005AC5E0 (174: the two target-attraction branches compile identically and tail-merge; the exe computes the first branch's `x * s` with the memory operand first, x87 operand order), Plane::IntersectSegment 0x004D4300 (279: the exe loads `start`, `end` and `out` into edx/esi/edi before the guard of its static direction; every plain form loads them after the guard block), MovementController::DistanceToEnd 0x00A63E80 (161: the exe keeps `frame` in edi across GetWaypoint, plain forms reload it from its argument slot), FollowPath 0x00A64350 (308: the DistanceToEnd result rounded through a float slot, kept on the x87 stack and spilled as a qword across StopTriggerGuard), AdvanceAlongPath 0x00A63F40 (970: `finished` lives in a byte slot in the exe and in bl without the volatile, which shifts every register), PartyFollow::Update 0x00760DC0 (715: without the volatile `jumpArea` every register of the function changes), GDynamicVertexStream::DrawBitmaps 0x00A26EC0 (164: the colour store of each vertex is hoisted above its float stores; an inline vertex setter with by-value or reference arguments and a vertex constructor do not keep it last).
- Ghidra-shaped bodies held by volatiles, rewritten as plain source (round tc13, measured 2026-12-08). (1) A member stored through a pointer and read back at once is forwarded from the x87 register when the read uses the same name; the exe's reload (`fstp [esi+0xc]` ... `fld [esi+0xc]`) is a read through another name for the object: `Vector4f *pos = &cameraPos; pos->w = ...; const Vector4f &position = cameraPos; neg.w = position.w;` (RenderContext::GetCameraPosition 0x00465F50; reading `cameraPos.w` itself gives `fld [edi+0x13c]`). (2) An output pointer bumped by `count * 2` per record, with the count's register reused as the inner down-counter and reloaded from its argument slot after the inner loop, is VC8's strength reduction of `out[n * count + i]` with an outer record counter, not a hand-advanced pointer plus a forced reload (ParseVertexFloat16/Int16 0x00580720 / 0x00580890). (3) `int loaded = gff->loaded; if (loaded != 0)` gives `mov eax,[..]; test eax,eax` where `if (gff->loaded)` gives `cmp [..],0`; after a member store, a member passed as an argument is hoisted above the store (`SetAppearance(appearance, ...)`) unless it is read into a named local after the store (`CAppearance *app = appearance;`); a temporary's address `&ResRef(name)` replaces an address-returning helper (ForScript_LoadItemsFromTemplate 0x006C1E30, barriers and parameter pun gone). (4) A value loaded for a compare and kept in a register for the next block's arithmetic (`mov edx,[slot]; cmp edx,eax` ... `cmp ecx,edx`) is the arithmetic written at the call site (`MaxU(block, depth)`); through a `__forceinline` helper taking it by value the compare folds to `cmp [slot],eax` and the helper re-reads the slot. A `D3DBOX` declared before the loop keeps its stores above the next vtable load; declared in the loop body one store sinks below it (CreateCompressedVolumeTextureFromDDS 0x0084BB30, three volatiles and two helpers gone). (5) A `std::pair<iterator, bool>` copied member-wise (`at.first = pr.first; at.second = pr.second;`) moves the bool as a byte (`mov bl,[..]`), `at = pr` as a dword; a cursor returned by value and assigned to the dead loop cursor (`pr = list.Insert(source, at)`) is built in its slot, and a `bool result` takes the dead key parameter's slot by itself (ResMan::AddSource 0x004C7EA0: placement new into the cursor, the volatile output pointer and the key pun gone). Kept, plain forms measured: AABB::SetFromPoints 0x004D3000 (scoped `Vector4f lo(inf, inf, inf, 1)` and `Vector3f v(-inf, -inf, -inf)` + `Vector4f hi(v.x, v.y, v.z, 1)` give the exe's slots but the `min` store precedes the second `s_infinity` load, 32 bytes; declaring `v` before the store gives the order but its own slot, 15), LodManager::PutInBand 0x006184E0 (plain `LodBand &b = bands[band]; b.fC += obj->lodCost;` loop: only `lea ecx,[esi-0xc]` for EvictOverBudget's `this` is scheduled after the compare instead of before the `fadd`, 27), ResMan::HasResource 0x004C5E40 (plain `found` lives in bl, the exe keeps it in memory with ebx unused), MeleeRing::PlacesCoveredBy 0x007CC730 (second loop spills the `index - k` induction variable and holds `point` in ebp; the exe re-reads `point` from its argument slot), MovementAnimController::EnterStart 0x00A6AE30 (the bit-0 test reuses the bit-1 test's dword load; `IsBackward()` does not separate them; the exe has `test byte ptr [esi+0x40],1`), CCCreature::SetAppearance 0x006C1400 (plain source keeps `requested` in ebx and spills `anim`; the exe the other way, re-reading `requested` from its slot), CCArea::NearestFree 0x0073E7F0 (x87 `reg * mem` operand order of the heading products only).
- 0x00725CD0: a function-local `static std::wstring s_name(L"...");` returned by address matches as written; the guard bit, EH frame and `atexit` come from the compiler. Declare only the ctor and dtor.
- 0x00A4ECA0 / 0x004D7F80: inline checked `vector::operator[]` is `if (!(i < size())) _invalid_parameter_noinfo();` with `size()` written `first == 0 ? 0 : last - first`; the dead call is visible in the original. `empty()` uses the same ternary (0x00599F00, 0x00547910).
- 0x00733CB0 / 0x005229C0 / 0x0072EB40: for classes with several bases, an empty destructor emits only the vftable stores and the tail `jmp`. Each base comes from its header with its slot-0 virtual under the name the original shows (`OnNotify` on MessageObserver at +8, not `_purecall`) and its real size, so the next vptr lands at its offset. A derived field copy done in the derived body drops the vptr stores; move it into the base's copy ctor (0x00733CB0).
- 0x00572AD0 / 0x006082A0 / 0x005DB760: whether a vftable store appears at all depends on the class having a virtual: a non-virtual user dtor on a base gives no vptr store, and a virtual dtor adds one the original lacks. Match the vptr store order first, then add members.
- 0x006ECBA0 / 0x006EC710 / 0x006EC320 / 0x00693590 / 0x007F8540: a destructor that stores none of its own class's vftables (they appear only in its constructors) is the compiler-generated one: the class declares no destructor. VC8 writes the vptr stores into every user-declared destructor, even an empty one, and into none it generates (not `__declspec(novtable)`: the bases' ctors and dtors store their own vftables, e.g. ~SmartObject 0x005C5B30 stores 0x00AFFC40). Check it through an emitter, `void Emit(X* p) { p->X::~X(); }` under `// FUNCTION: 0x... X::~X`. 24 SmartObject subclasses have such a destructor (Alert, ChanterBoard, CodexEntry, PartyPickerEntry, Response...).
- 0x00565A70: a function that looks like a constructor but has no `mov eax,ecx` first is a plain member `Init(...)`; a real constructor emits `mov eax,ecx`.
- 0x007FE980 / 0x007FE920: an `Attribute<T>` chain `attr.Get()->attr2.Get()->val` needs `Get()` to return the typed pointer; with `void*` and casts the compiler gives `lea; add` instead of `mov ecx,eax; add ecx,0x598`.
- 0x006AD530 / 0x004D9F60 / 0x0079BE40: field readers that add an offset after building a by-value temp (`push ecx; mov ecx,esp`) come from a small `__forceinline` helper like `ReadAt(FieldDesc*, TypeWord)` taking the pointer and offset separately. Type a param as `BlockRef*`, not `void*` plus a cast, so the incoming slot is reused.
- 0x007F5170 / 0x007CB180 / 0x00A66B40 (unsolved): `cmp [eax],edx; jae` vs `cmp edx,[eax]; jbe` and which of eax/edx holds which operand were not fixable by operator flips. When only a register swap remains, operator flips are exhausted; move on to TU-context tests, declaration order/scopes, and helper shapes rather than more flips.
- 0x0087DE50 (unsolved): `(byte >> 7) & 1` from an `unsigned char` load drops the `and eax,1` in every form tried (bit-field, union, ternary).
- Inlining is /Ob1: only a function marked `inline`, or defined inside its class body, is inlined. A helper you write as a plain free function in your file stays a call (as the original's does); to have its code inline, mark it `inline`/`__forceinline` or define it in the class.
- 0x00510FA0 (GuiMovie::GetMovieView): VC8 never inlines a function that returns a class with a destructor by value (`GPtr<T>`), even one defined in its class. The tell is a dead result flag (`push ecx` / `mov [esp+4],0`); the body is a pick-any COMDAT in its first calling object (GOG: ScaleformManager's, EA: DragonAgeGUISystem's), so write it in the class and annotate it in that unit.
- 0x00515320 (RemoveUnshownMovies) / 0x00528100 (GuiMovieRef): a plain `inline` function taking a class with a destructor by value has a high size class: in RemoveUnshownMovies the `MovieViewEquals(GPtr<GFxMovieView>)` constructor is called from a `for` body (weight 4) and expanded from a `while` body (weight 8, the exe's form; both loops compile to the same top-tested shape). An argument constructed for a by-value parameter of an expanded function still counts as escaped: it is reloaded from its slot after every unknown call.
- 0x0077CFF0: `Clone() { return new T(*this); }` with T's copy constructor defined in the same file: under /Ob1 the copy constructor is inlined only if it is marked `inline` (or defined in the class), as it was in the original's header.
- 0x00563450 / 0x0054EE40: a callee whose body the compiler can see (defined in the header, even when it is not inlined, or in the same file) changes the caller's register and stack-slot use: the caller relies on what the body leaves untouched. A caller that matches only with a private copy of a small getter (`Map::FindValue`, `SynchSafePointer::Get`) needs that getter's body in the real header, not a bare declaration. This is the same-file effect behind `SAMEUNIT:`.
- 0x005B8060 / 0x00698C70 / 0x005B8970 (the "register-held find result"): when a caller passes an object's address to a callee (a by-value result's hidden return slot, or a `const T&` argument), VC8 treats that address as escaped unless it can see the callee's body. Escaped, the object is re-read from the stack after every later call (the checked iterator's `_invalid_parameter_noinfo`, push_back); with the body visible, the caller loads each word once, when first needed, and keeps it in a callee-saved register across those calls (`mov esi,[esp+4]; test esi,esi; ...call; mov edi,[esp+0xc]; cmp edi,[esi+4]; ...call; mov eax,[edi+0x28]`). So the template's body belongs in the header (out of class, not `inline`: it is still one out-of-line COMDAT): WStringMap::Find (FindValue, GetProjectGroupProperty, LoadProject, FindTree, FindAnimation, FindCachedTexture), Map::TryFind (AddSoundSetEntries). It is per unit in the original: CCObject::AddAttachedObject 0x00698C70 needs ECDynArray<unsigned int>::IndexOf's body visible (it keeps the id in ebx across IndexOf and push_back) while ListItemLocation::FindItemLocation 0x007CAA00 needs it hidden (the item is stored back to its argument slot), so check a header body over its whole reach before keeping it. Tried without effect, with the callee only declared: by-value vs out-pointer results, a constructor on the result struct, `std::pair` or an iterator-derived result, `const` objects and references, by-value helpers, `__declspec(noalias)` on `_invalid_parameter_noinfo`, /Oa /Ow /Ox /Ob2. Copying the iterator into a fresh local holds it in registers too, but loads both words at the copy (eagerly), which the exe does not. The std containers' own members (vector::push_back) need no declaration: their bodies are in the std headers, and VC8 calls them out of line by itself where the exe does; an out-of-line specialization declaration (`template<> void vector<T>::push_back(const T&);`) hides the body and costs the register.
- 0x0080F650 / 0x00845600: copying a found value into the result through a reference (`const SynchSafePointer<T>& v = r.it->second; out = v;`) gives the exe's register choice (`this` in edi, the return slot in esi); `out = r.it->second;` directly swaps the two.
- 0x00521AF0 / 0x00716540: a string literal passed to a `const ECString&` parameter. `F(L"name", h)` (converted at the call) gives the exe's code: the temporary's address recomputed (`lea eax,[esp+N]`) and no /GS cookie. An explicit temporary `F(ECString(L"name"), h)` pushes the constructor's eax instead; a named local `ECString name(L"name"); F(name, h);` adds a /GS buffer check (the string's inline buffer is a character array).
- 0x005C3A80: a by-value result read straight out of the call's return slot into registers (`cmp byte ptr [eax+8],0; mov edi,[eax]; mov esi,[eax+4]`) is an assignment, not an initialisation: `FindResult r; r = map.Find(k);`. Initialising (`FindResult r = map.Find(k);`) keeps it on the stack and reads it from there.
- 0x00559FF0 (`Math::Sphere::Sphere(const Vector4f &, const float &)`): five units had their own copies of this constructor, one `__forceinline` and two with `: center()`. Neither qualifier made a difference: with each removed, the old copies still matched in every caller (CCCreature::FindPerceptionNewcomers 0x006B8540 included), and `center()` value-initializes a Vector4f whose user default constructor is empty, so it emits nothing. One plain in-class body in `Math/Sphere.h` matches all six callers and every annotated function of its 81 includers. The exe's `fld [..]; fstp [esp+N]; lea; push` for the radius is a float rvalue bound to the `const float &` parameter (`Sphere(source->position, PerceptionRange(*source))`, `new Sphere(center, GetRadius(sphere))`), so `&static_cast<const float &>(f())` and address-returning helpers are not needed. CVirtualMachineCommands::GETCLUSTERCENTER 0x00671980 calls the same plain-inline body out of line while the others inline it, so whether a call is inlined is VC8's choice per caller and does not show that the units had different source. The out-of-line copy is ObjectNodeVFXMesh's, the first object in link order to emit it. When per-unit copies of one inline function differ only in `__forceinline` or a `member()` initializer, test each copy without them before you keep a difference.
- 0x0050D090 (MaterialBuilderXML2::StartElement): deep in a long handler VC8 calls even `vector::size` out of line by itself (0x0067D390): the call site's weight halves with every `else if` step and every early return above it ("Calls to template members: candidacy, size class and site weight" below); do not declare an out-of-line specialization for it, since that breaks the calls that stay inline elsewhere. Leave it to the compiler.
- 0x0050D090: a `new T` whose constructor's body is in the same source file gets no cleanup state around it (the compiler sees that it cannot throw); declared only, it does. Restore the original source file instead of marking the constructor `throw()`.
- 0x00509090 (MaterialPassTemp::ReadAttributes): `member = static_cast<const ECString&>(text)` converts at the assignment, like a `const ECString&` argument (the temporary's address is recomputed for operator=); `member = ECString(text)` reuses the constructor's eax and puts the temporary in another slot.
- 0x007DE060 (ActionJumpToCamera::ApplyLookAtHeight): the same budget effect inside one function: the loop condition's `size()` is an out-of-line call (0x008714C0) while `operator[]`'s own `size()` stays inline. Write the plain `size()` and `operator[]` and let the compiler choose; a declared out-of-line `size()` specialization takes both out of line.
- 0x00822E20 (PhysicsScene::FetchResults), 0x0050D090 (StartElement): the exe calls some in-class STL members out of line everywhere (`std::pair<_Tree_iterator,bool>`'s default constructor 0x005389F0 from 104 sites, `vector<unsigned int>::push_back` 0x0049D170) while the callers' code shows the optimizer saw their bodies. Declared without a body the caller differs (an address passed to a hidden callee counts as escaped); inlined it differs too. Matching form: the STL body as an explicit specialization marked `inline __declspec(noinline)` (inline for the COMDAT). What the two stand for (measured 2026-12-14, "Calls to template members: candidacy, size class and site weight" below): the pair is an engine cursor class whose constructor is defined below its class, so /Ob1 never expands it, and `vector::push_back` of a 4-byte element is expanded only at a call site of weight 4 or more (directly in a `for` body or after a `for` loop, one `if` deep in a `while` body), so the statement around the call decides it. Prefer the engine member or the right loop statement to the `noinline` specialization.
- `#pragma strict_gs_check(on)` is not a project-wide setting: forced on every unit it breaks about a quarter of the matched functions. Only 7 functions need it; don't add it elsewhere without measuring the function with and without it.
- Declaration-count sensitivity (0x00557590 BuildPrimitiveBlueprint): cl itself, not the checker, emits a different order for two independent loads depending on HOW MANY symbols were declared earlier in the unit (any kind: functions, typedefs, externs, enumerators, members; names, lengths, comments, paths and declarations after the function don't count). Matching counts come in windows about 20 wide, so a header edit can flip such a function. Recognise it: only a small local reorder differs, and adding/removing an unrelated declaration changes the score. Do NOT pad with dummy declarations to land in a window: that is a stand-in. The count is set by the original unit's real content (its real headers and the other functions of its original source file), so these functions settle through complete headers and translation-unit restoration; until then record them as exceptions.

- STL / template members the exe calls out of line (first measured 2026-11-24; corrected 2026-12-14, see "Calls to template members: candidacy, size class and site weight" below). What still holds: `#pragma inline_depth(1)` ahead of a function turns `std::list<int>::push_back` (0x00698C30) into a single call but also calls the `size()` inside `operator[]`, and `auto_inline(off)` around `<list>` or an explicit `template class std::list<int>;` change nothing. What was wrong: the exe does expand these members where the library calls them itself (the hash map destructors 0x004839E0 / 0x00891A60 and `ECDynArray::Clear(bool)` 0x005198D0 have the vector's `_Tidy` expanded; `stdext::_Hash::insert` 0x004857A0 has `list::insert` expanded), so nothing in the original's compiler setup kept them out of line. The calls to 0x0046C760 are calls to `ECDynArray<T>::~ECDynArray`, which the header defines below the class without `inline` (so /Ob1 never expands it; its body is the vector's `_Tidy` for trivially destructible elements and a `jmp` to the vector's destructor for the others, e.g. 0x006AF230). Defining `~ECDynArray() {}` in the class was the wrong direction (93 files regressed), and the `inline __declspec(noinline)` `_Tidy` specializations that made 0x0086D560 match stood for the out-of-class destructor.

- Out-of-line STL and engine template members: the rule (first measured 2026-11-24; replaced 2026-12-14 by "Calls to template members: candidacy, size class and site weight" below). Still true: the exe's bodies for `std::list<T>::push_back` (0x698C30, 0x54B3E0), `_Buynode` 0x538A00, `_Incsize` 0x7D4F60 and the vector's `_Tidy` 0x46C760 are byte-identical to what VC8 SP1's stock headers give with our flags, and no flag or pragma reproduces the exe's call sites selectively. No longer true: that these members are never expanded anywhere in the exe, and that a header overlay or a `noinline` specialization is the way to handle them. A stock member the exe calls from straight-line game code is an engine member defined below its class (the array's destructor, `Resize`, `IsEmpty`, `GetSize`, the list's append, prepend and `Clear`, the list cursor's constructor); the linker folded it with the standard member it forwards to, which is why the call target carries a `std::` name. `_Buynode` and `_Incsize` are never expanded by the stock compile either (a try block, a throw). The rest is decided per call site by its weight.

### Bag of tricks learned from recent 2–20 point matches (2026-11-27)

- 0x0073E7F0 (`CCArea::NearestFree`): `F32vec4` compound `+=` keeps the accumulator in `xmm0` across consecutive vector additions, whereas `a = a + b` spills/reorders XMM registers.
- 0x008052C0 (`GUI::GUIPaperdoll::SetHair`): returning a lookup result by `const T&` and applying `__restrict` ONLY to that single lookup pointer (not every pointer) flips register allocation to match.
- 0x0074D8C0 / 0x008435F0 / 0x0051B8D0 / 0x006A7F30: extracting a repeated lookup or sub-step into a small `__forceinline` helper (taking references/pointers) resets VC8's register/value-numbering choices and often eliminates stubborn `eax`/`edx` or `esi`/`edi` swaps cleanly.
- 0x0071E300 (`CCCreatureStats::RefreshCreatureAttributes`): reading a dirty flag into a local before a compiler barrier (`_ReadWriteBarrier()`), fetching the container pointer before `push_back`, and moving a `bool changed = false;` initialization to its point of first use restored both the stack frame and loop registers.
- 0x00684DD0 (`CCArea::GetNearestObjectsToLocation`): in the consolidated TU compute `-abs(offset)` and `abs(offset)` inside the two direction branches. Hoisting a single `step` left a six-byte register difference.
- 0x0068D8F0 (`GameModeDialog::TakeReply`) / 0x00958CE0 (`GFxMovieRoot::ProcessLoadMovieClip`): writing separate early `return`s (`if (!a) return false; if (!b) return false;`) vs nested `if`/`else` controls exit-block tail merging and register preservation.
- 0x00760DC0 (`PartyFollow::Update`): when the exe reloads `ecx` (`this`) before calling a helper declared `static __stdcall` in the header, changing the header declaration to a non-static `__thiscall` member (verified with `method_check.py --all`) fixes both the call and surrounding register allocation.
- 0x005420F0 (`ObjectNodeEmitter::BindToPhysicsShapes`): if a candidate has **0 differing bytes** and only a data-address name mismatch (`ECBase::ECDynArray<T>::s_default` misnamed as a function-local static in `DAOAddressLibrary`), file `NAME:` with evidence — do not hack around it.
- 0x00529C70 (`IGraphicsInternal::StartRenderer`): taking `&ECBase::ECString(L"MainRenderTexture")` directly in the call expression (rather than naming a local string) matches temporary lifetime and avoids `/GS` cookie/slot shifts.
- 0x006A7F30 (`CCCreature::SetCombatTrees`): widening a key/index variable (`int`/`unsigned` vs `short`) and taking a pointer to an array member (`ECDynArray<T>* arr = &...;`) before indexing aligns both stack slots and loop registers.
- 0x0074CE50 / 0x00760DC0 / 0x007E76D0: enclosing short-lived aligned vectors (`Vector4f`/`Quaternion`) or `ECString` temporaries inside `{ ... }` blocks forces VC8 to share/reuse stack slots (`esp+N`) without inflating the frame.
- 0x004A2BA0: for a `lea r, [eax-1]; test r, r; jl` countdown guard after a divided element count (instead of `add edi, -1; js`), write the guard on the count and define the index inside it: `int n = arr.size(); if (n - 1 >= 0) { int i = n - 1; do { ... } while (--i >= 0); }`.
- 0x0049A640: under `/GS`, a `this` save (`mov ebp, ecx`) that lands on the wrong side of parameter loads can be a `SAMEUNIT` effect — test defining the callee's body above the function before reshaping the source.
- 0x00767830: when two `/GS` `ECString` locals land in swapped stack slots, VC8 orders them by reference count (more references = lower address); rewriting `if (p) { loop }` as an early return `if (!p) return;` adds a tail-merged destructor path for the outer string, bumping its reference count without adding instructions.
- 0x005FCE80: when only a SIB byte `[a+b]` vs `[b+a]` differs in a loop condition reading two fields of an escaped local, VC8 orders the operands by which field was first read before the loop on the declared symbol itself (a read through a `reinterpret_cast` reference does not count).
- 0x00635960: when a manually cached `first` pointer leaves an `esi`/`ebx` swap in an `ECDynArray` loop, write the natural `size()` / `operator[]` loop and make the loop's callees' bodies visible (`inline __declspec(noinline)` `Attribute::Get`, `RemoveValue`).
- 0x0084C720 (`FxMemoryAllocationPolicy`): an explicit `char pad[3];` inside a stack-allocated struct triggers VC8's `/GS` buffer security cookie even when alignment alone would already pad the next 4-byte member; removing the unnecessary `char pad[N]` eliminates the spurious cookie.
- 0x0073D780 (`CCArea::IsSegmentClearOfCreatures`, 1,696 B): on a `score <= 10` diff that is ONLY x87/SSE load or register order, VC8's internal hash tie-breaker depends on the **number of local scalar/pointer symbols declared inside the function body** (`Math::Vector4f` aggregates count 0). If a diagnostic sweep finds that `N` extra local scalars resolves the exact load order, replace them cleanly with **meaningful named intermediate locals** (never unused dummy variables).
- 0x007E5950 (`CCAreaOfEffectObject::ScanCreatures`, 1,066 B): splitting a grouping struct of vectors back into separate named `Math::Vector4f` locals (plus a non-address-taken value copy where needed) fixes stubborn `xmm0`/`xmm1` swaps that helper reordering does not move.
- 0x0063E5B0 (`FloatyLayer::Update`, 5,435 B): negated boolean predicates control VC8's SIB base/index order and map-iterator reload order — writing array-data access through `if (!VecEmpty(v)) return &*v.begin();` flipped `[ebx+edi]` across three loops, and routing map walks through negated `Done(it)` fixed iterator reload order.
- 0x007AAC10 (`CSSubActionHandler::ExecuteEffect`, 3,099 B) / 0x006CEFF0 (`SaveLoadProxy::GatherCharacterFolders`, 914 B): when a sibling helper (`PlayClipOnce`, `FindNewestSaveOfKind`) is wrongly declared `static __stdcall`, fixing it to a real non-static `__thiscall` member AND compiling its body earlier in the class TU fixes `_this$GSCopy$` spill placement. Conversely, dropping an unnecessary `template<> ... const_iterator::_Inc();` declaration lets VC8 see the real STL body and home `this` in the right slot (`0x0045F8A0`).
- 0x00631F30 (`CCParty::UpdateSurvival`, 787 B): VC8 orders 4-byte scalar locals on the stack by reference count (more references = lower `[esp+N]`). Multiplying by `scale` inside both branches (which tail-merge to identical bytes) bumped `scale`'s reference count past `total` and fixed the slot swap cleanly. Also for x87 multiplies: an unnamed temporary times a memory operand gives `fld st(0); fmul mem`, while a named local on the left gives `fld mem; fmul st(1)`.
- 0x007E9170 (`CProjectile::UpdateFlying`): When subtracting or combining a vector returned via an out-parameter (`GetDestination(&tmp)`) with a member/local vector and VC8 swaps `xmm0`/`xmm1` or allocates the temporary in a different stack slot, copy the out-param into a scoped `__m128`: `__m128 destV; { Vector tmp; GetDestination(&tmp); destV = tmp.v; }`. Limiting `tmp`'s lexical scope frees its stack slot immediately and nudges VC8's SSE register allocator into the exact `xmm0`/`xmm1` order.

### Bag of tricks learned from Wave LT19–LT21 `<= 60B` mop-ups (2026-11-28)

- 0x006CAD80 (`LookAt::Update`, 1,447 B): VC8 folds an SSE load into `subps xmm0, [mem]` only when the local is un-aliased, and runs per-TU escape analysis transitively through callees defined in the unit (even after the caller). Defining `inline __declspec(noinline) float Math::Vector4f::DistanceSquared(...)` as a COMDAT in the TU let VC8 prove the eye-position local never escapes and eliminated the 3-byte SSE load/subps diff.
- 0x00649E40 / 0x00649FA0 (`ClientAIMaster::AddEventNow` / `AddEventLater`, 351 B each): in `ECList<T>` cursor loops, VC8 needs ALL FIVE template bodies visible as `inline __declspec(noinline)` COMDATs in the TU (`std::pair<list<T>::iterator,bool>::pair()`, `std::list<T>::push_back`, `ECList<T>::Insert`, `GetFirst`, `GetNext_0xC`) so it knows which registers/slots each call preserves. Always mark SAMEUNIT explicit specializations `inline __declspec(noinline)` (never non-inline `template<>`) so they emit COMDATs and never trigger `LNK4006` duplicate symbols at link time.
- 0x006CFB60 (`SaveLoadProxy::RefreshHeroes`, 1,877 B): VC8's own strength reduction of `start[i]` always emits `[temp + start]`. When the exe has `[start + offset]` in a loop, carry an explicit byte offset (`for (unsigned i = 0, offset = 0; i < n; ++i, offset += sizeof(T))`) and index via `reinterpret_cast<char*>(start) + offset`.
- 0x00A2B800 (`Gff4::FlatFile::AppendData`, 254 B): VC8 orders commutative sums and `lea [a + b]` operands by the reverse order of each local's **first assignment** (even a dead one). Declaring `unsigned int padding = 0;` before `unsigned int start = bytes.size();` and then reassigning `padding = 0;` puts `padding` ahead of `start` cleanly without `volatile`.
- 0x00467380 (`Renderer::EclipseUmbraScene::UpdateEmitters`, 548 B): binding a computed tick delta through a `const` reference (`unsigned long elapsedTicks = now - unk70; const unsigned long &ticks = elapsedTicks; double elapsed = static_cast<float>(ticks) * (double)0.001f;`) stops VC8 from forwarding the subtraction expression directly into the float conversion.
- 0x005CA1B0 (`EC::ChunkManager::Update`, 952 B): expanding a `min`-style clamp with a named delta used on both sides (`const unsigned elapsedMs = now - f540; const float dt = (elapsedMs * 0.001f) > 0.1f ? 0.1f : (elapsedMs * 0.001f);`) turns the delta into a two-use variable computed in place and resolves `eax`/`edx` and `eax`/`ecx` scratch-register swaps.
- 0x00A390F0 (`AnimClip::GetGobTranslation`, 354 B) / 0x00A3EDB0 (`ScriptDebugger::SendVariable`, 2,359 B): never fake stack-slot reuse with a `union`-of-locals struct. VC8 packs disjoint-lifetime locals automatically across sibling `{ ... }` lexical blocks — including coalescing small `char` buffers (`tag1[2]`, `tag3[3]`) and compiler register spills into one `/GS` stack slot (`0x00A3EDB0`).
- 0x005BA530 (`SoundEventInstance::Resolve`, 1,863 B): when two temporaries/locals refuse to share a stack slot, check both (a) whether an artificial `__forceinline` helper inside an `if (...)` condition is keeping lifetimes artificially separate (flattening it restores natural slot sharing), and (b) where `goto`/break labels sit relative to destructors — moving a `done:;` label *inside* an `if` right after a loop aligns cleanup edges and VC8's entire stack-slot coloring graph.
- 0x00687570 (`CCArea::CreatePoolCreatures`, 700 B) vs 0x005C8F90 (`EC::ChunkManager::LoadInteriorRooms`): under `/GS`, VC8 hoists a **named** local containing a `char` array (such as `CResRef`) up to the security cookie (above strings), while leaving **temporaries** (implicit conversions passed by value or `const T&`) below with no cookie. Keep the real `char`-array layout in the header and pass temporaries where callers have no cookie.
- 0x007A83F0 (`CSSubActionHandler::UseAbilityPending`, 963 B) / 0x006497A0 (`World::Raycast`, 483 B): drop `volatile` parameter hacks and `_ReadWriteBarrier()` crutches when stuck on stack displacements or `ecx`/`edx` swaps — a `volatile` parameter blocks VC8 from packing locals into a `new`-expression's slot (`0x007A83F0`), and plain `arr[i]` (`ECDynArray::operator[]`) without a barrier fixed `0x006497A0`'s register swap.
- 0x00767100 (`GameModePartyPicker::HandleMessage_UnselectPartyMemberMessage`, 300 B): writing `entry.state == 1` directly alongside `return true;` lets VC8 pool constant `1` into a byte-class `ebx` candidate, causing an `ebx`/`ebp` swap; reshaping the comparison prevents constant pooling.
- 0x0045A500 (`SaveQueuedScreenshots`) / 0x00571F90 (`BindExportValues`) / 0x006497A0 (`World::Raycast`): whenever `diff_bytes == 0` and only reference names fail, inspect the target's code and initializer in the exe (`mov ecx, this` before a supposedly free `__stdcall`, a `0x40`-byte `ShaderParameter` initializer mislabeled `std::wstring`, or `ECDynArray::Reserve`/`Clear(bool)` mislabeled `std::vector::resize`/`_Tidy`) and report `NAME:` with exact exe evidence rather than hacking around it.


### Waves LF1 & LT22–LT28 VC8 SP1 Lessons (2026-11-28)
- **Same-TU mod/ref & register-preservation analysis** (`CCParty::Add` 0x00637560, `SaveLoadProxy::GatherSaves` 0x006D0A50, `EffectsManager::ApplyAreaOfEffect` 0x007A0230, `ItemLocation::Add` 0x00762240, `CSSubActionHandler::Drive` 0x007A8C20): when every callee taking `&x` has its body visible in the TU and does not write through `&x`, VC8 keeps `x` enregistered across the calls (and can eliminate `/GS` shadow copies or `this`-spills). Watch out for bodiless `template <> void std::vector<T>::push_back(...)` / `_Tidy()` declarations in headers or TUs hiding template bodies (`ChunkPool.h` broke `CCParty::Add`; `ItemLocation.cpp` broke `ItemLocation::Add`). Always test stubborn functions inside a copy of their owning consolidated TU.
- **`inline __declspec(noinline)` COMDAT template getters vs non-inline SAMEUNIT** (`StatsFloaty::Update` 0x00764E40, `GameModeExplore::PerformActionOnTarget` 0x00712830, `SoundOcclusionCache::Query` 0x00A2C700, `CSSubActionHandler::UseAbility` 0x007A7440 vs `EC::CExteriorChunk::LoadTileLevel` 0x005CF030): exposing `template <> inline __declspec(noinline) T SmartData::Attribute<T>::Get() throw() { return this->value; }` or `std::vector<unsigned int>::size() const` lets VC8 see register preservation across the call (e.g. emitting `mov bl,al; neg bl; sbb ebx,ebx; and ebx,0x40`). Conversely, for non-template class methods, VC8 can defer compiling `inline __declspec(noinline)` bodies until *after* their callers, losing intra-TU call-effect knowledge — real non-inline SAMEUNIT definitions above the caller in the owning TU trigger full analysis.
- **File-local `static` (non-address-taken) linkage** (`GUI::CharGenMorphConfig::LookupKeyword` 0x007FFD70): even when `/GS` + EH prevents custom calling conventions, internal `static` linkage enables VC8 intra-TU parameter-homing optimization.
- **`/EHsc` TU-wide nothrow inference** (`GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance` 0x00531D00): VC8 `/EHsc` infers `nothrow` for any callee whose body is in the same TU and makes only nothrow calls (`extern "C"` CRT like `fmod` counts). Consolidating such callees into the same TU can delete a constructor's base-class unwind state and drop the entire EH frame; splitting the original TU (`SpeedTreeInstance_2.cpp`) restores it.
- **Class info parents VC8 will not expand** (`GUI::GUIScene::StaticClassInfo` 0x00619AF0, like `IGUISystem` 0x00401DB0 and `CClientExoApp` 0x005D4A50): a plain inline `StaticClassInfo()` that holds three nested links once its parents' are expanded is never expanded into a child; the children (the GUI scenes, 0x00733200) expand their own link around a call to the COMDAT, with no exception frame because the inline body is visible (nothrow inference). Declared only (body in another unit), the call gets an unwind frame; a non-inline body earlier in the unit hands its callers its register use (0x0061C9B0 then drops `push esi`): write the parent with `DAO_DECLARE_CLASS_INFO` like every other class, and annotate the emitted copy by name.
- **`__declspec(noalias)` separates no-escape from nothrow** (`SpeedTreeForest::GrowBoundsByInstance` 0x00532120 and `SpeedTreeForest::SpeedTreeForest` 0x00535BB0, one original unit): the first needs to know that `Math::Sphere::Sphere()` does not keep its `this` (else the local sphere counts as escaped and one `addps` loses its memory operand), the second needs the call to count as throwing (its cleanup-state store before `bounds` is constructed). A visible body gives both facts (no escape, and nothrow); a body that also calls an unknown function gives only the first. `__declspec(noalias) Sphere();` in `Math/Sphere.h` gives exactly that pair with no body in the unit: both match in the restored unit, and the other 79 units that include `Sphere.h` keep every match (3,347 functions before and after). Where a unit was split for "EH nothrow inference" while another function needs a copied body, try `noalias` on the callee's header declaration before splitting.
  Applied to the private `inline __declspec(noinline)` copies of other files' functions (2026-12-07): `noalias` on the real declaration replaced the copy for `StructReader::ReadStringPtr`/`GetListReaderById`/`ReadFloatVector3(..., const Vector4f &)`/`ReadFloatVector3ById`, `BlockRef::SetInt32`/`SetUInt32`/`SetStringById`, `ECList<DirectoryEntry>::front(Cursor*)`/`GetNext`, `Sphere::Set`/`operator=` and `Vector4f::Distance` (all 448 includers of the changed headers keep every match). It is not a general substitute for a visible body: `Vector3::Magnitude`, `StructReader::ReadDword`, `HasGff4Header` and `Block::WriteUint32` callers still differ (the body also tells the caller which registers and x87 slots survive the call), and on `Vector3::Normalized` (both pointer overloads), `FlatRef::SetDwordField`/`SetByteField` and `ItemLocation::FindItemLocationOrInvalid` the attribute fixes one unit and breaks another (`PartyFollow::SlotOffsetLocation`, `CCCreature::PushAside`, `XMLToGff4Converter::ReadXMLNode`, `Equipment::RemoveItem`), so those copies stay.
- **Unstable declaration-order stack-slot packing & POD-vs-EH ranges** (`OfferManager::ParseEntitlementListResponse` 0x0049E6D0 [4,438 B], `CCArea::WriteToSave` 0x00683C80 [2,779 B], `SpeedTreeForest::BuildBillboards` 0x00534230 [2,110 B], `GrowBoundsByInstance` 0x00532120 [959 B]): VC8 orders stack slots by reference count (a reference inside a loop counts once, see "Stack-slot order" below) and, in frames above 128 bytes, breaks ties unstably — use true original declaration order (read from constructor order!) and separate lexical `{}` scopes per role instead of artificial struct groupings. Moreover, VC8 starts a POD local's packing range at the first EH object of its enclosing scope, so moving a POD local from a nested block to function scope lets it share slots with early temporaries (`BuildBillboards`).
- **Bit-field typing for `fimul`** (`Animation::ModelAnimationTree::Entry::FireEvents` 0x00811D10): VC8 emits `fimul` on a `movzx`'d temp ONLY when the member is 32-bit bit-field typed (`unsigned int previousTime : 16; unsigned int alive : 8;`), whereas `unsigned short` always emits `fild + fmulp`.
- **`const float &` prevents x87 CSE / commutative `FMUL` reordering** (`Renderer::ScaleformRenderer::ApplyFillTexture` 0x00A20020, `SpeedTreeForest::GrowBoundsByInstance` 0x00532120): passing a float by `const float &` into a `__forceinline` helper makes it an indirect operand and stops VC8 commutative `FMUL` canonicalization; reading a struct float field via `const float &` earlier in a function stops VC8 from reversing x87 CSE operand load order in later compares.
- **Scalar-replaced struct copy via scoped `tmp`** (`GraphicsStructures::ReadMesh` 0x0057EEE0): initializing a small struct through a scoped copy (`MakeListReader(&tmp, field); list = tmp;`) keeps `list` non-escaped so VC8 scalar-replaces it, fixing both load order and SIB `[offset + data]` operand order.
- **Named pointer/bool locals for phase & slot-alternation tie-breaks** (`CCParty::CCParty` 0x0063A3C0 [5,228 B], `OnlineFeatures::OnLoginSuccess` 0x0048C040 [1,345 B], `CSSubActionHandler::UseAbility` 0x007A7440 [1,018 B]): a single named pointer local before a store (`LockerManager *lm = lockerManager; lm->transferDelay = 50;`), named attribute pointers before chained calls, or a named `bool` local shifts VC8 register-rotation phases and `ECString` temporary stack-slot alternation transitions cleanly without hacks.
- **Return-by-value temporaries, derived `static_cast` MI `this`-adjust, and 16-aligned `Vector3f`** (`CCCreature::UpdateTerrainTilt` 0x006A7520, `AnimModelLods::ReloadModel` 0x00A68DB0, `SpawnVolumeBox::Sample` 0x0053E790): return-by-value vector/struct temporaries share dead-local stack slots; down/up `static_cast<Derived&>(*p).virt()` breaks copy-to-`ecx` preference in multiple-inheritance vcalls; using 16-aligned `Vector3f` instead of 12-byte `Vector3` gives `movaps` copies and the 16-aligned prologue.
- **Avoid `volatile` reads, free `ECDynArray` wrappers, `char pad[4]` `/GS` cookies, and named `ECString` locals** (`CAmbientDialogManager::Update` 0x006FF570, `GFxZlibSupport::InflateWrapper` 0x0090CDE0, `CreatureProperty::Create` 0x00796230): a `volatile` read disables argument-slot packing and forces a separate stack slot for empty-class temporaries (`hash_map::key_compare()`); `char pad[4]` triggers `/GS` security cookies where the real field is `unsigned int`; calling real `ECDynArray::InlineSize()` / `operator[]` directly on the member beats free wrapper helpers; implicit literal-to-`const ECString&` conversions avoid `/GS` buffer placement triggered by named `ECString` locals (whose inline `wchar_t _Buf[8]` is a char buffer).


### Long-Tail VC8 SP1 (14.00.50727.762) Back-End Behaviour (2026-11-30, measured with test units)
- **Precompiled headers (`#pragma hdrstop` -> `/Yl- /Yc` + `/Yu`) vs `<xmmintrin.h>` custom conventions** (`Graphics::FindParameterRecord` 0x00504660, `Graphics::MaterialPass::ResolveParameters` 0x00505150): including stock VC8 `<xmmintrin.h>` (via `Math/Vector4f.h` or `<intrin.h>`) directly without a `.pch` makes the whole TU lose custom register calling conventions on `static` helpers (the compiler sees the unreferenced `_mm_cvtpi8_ps(__m64)` inline of the header). Compiling the `#include` block through `#pragma hdrstop` (supported natively by `tools/daocheck.py`) avoids that and restores the exact `EBX` convention on `0x00504660` with zero header stand-ins.
- **Block frequency before inlining & `do { ... } while (false);`** (`FilteredGroupedItemView::Refresh` 0x007FB570): VC8 weighs a callee's size cost against how hot the call site looks before inlining, and each loop around the call multiplies that heat by about 10. Wrapping a hot loop branch in BioWare's `do { if (...) { ... break; } ... } while (false);` raises a ~114 B destructor's call-site heat above the inlining threshold (about 18x) under standard `/O2 /Ob1`, so it is expanded without shrinking the out-of-line destructor (measured with test units).
- **Register-allocation priorities: per-block symbol weights and `$T` vs named-local call-crossing penalty** (`CCItem::GetRequirementCount` 0x007531C0, `OC3Ent::Face::FxString::Serialize` 0x00A08E60, `CVirtualMachine::RunScriptChunk` 0x00A301B0), measured with test units:
  - A block's weight for register priority grows with the number of distinct symbols it touches and doubles per loop depth. Splitting a chained pointer load (`GdaStore *store = g_rules->gdaStore; store->FindTable(6);`) adds one short-lived symbol in the entry block so the constant `0` wins `ebx` (`0x007531C0` `30 -> 0`).
  - A live range that crosses a call is penalised about 3 for a named local but about **6** for a compiler temporary (`$T`, e.g., ternary initializer lists like `: data(!n ? 0 : FxAlloc(...))`), so the temporary is coloured later (`0x00A08E60` `63 -> 0`).
  - Live-range splitting only happens in functions with at least 100 basic blocks, and only for values defined once.
- **Cross-jumping after register allocation & the scratch-register rotation** (`CVirtualMachine::RunScriptChunk` 0x00A301B0): VC8 merges identical block tails after registers are assigned, requiring more than 20 bytes for a partial-block merge (1-instruction tails are matched too). A separate `case` block of more than 20 bytes still exists while registers are assigned, which advances the function-wide rotation through `{EAX,ECX,EDX}` for scratch values, and is merged completely afterwards (`0x00A301B0` `3,196 -> 0` diff bytes).
- **Pre-VC8-SP1 (`14.00.50727.42` RTM) vendor static libraries** (`DirtySDK` & `AMDMultiGPU` `AtiMultiGPU.lib`, now built with `// TOOLCHAIN: rtm`, see `BUILD.md` §2.1a): SP1's back end rewrites `mov reg, imm` into a 3-byte `lea reg, [known_reg + disp8]` whenever `/Og` knows a live register's constant value; neither `dirty.lib` nor `AtiMultiGPU.lib` in `DAOrigins.exe` has this SP1 peephole.
- `std::vector::size()` is plain `inline`; VC8 inlines it in a loop condition only when the array is reached through an expression, and it inlines it late, so its loads are not merged with the subscript's (measured 2026-12-08). The exe's loop `while (i < n) { a[i] ... }` in which the subscript tests the start again and reloads the end (`test ecx,ecx; je; mov eax,[esi+8]; ...` twice) is `owner.GetValueAddress()->size()` with `(*owner.GetValueAddress())[i]` (the accessor's body is visible in the unit, so VC8 keeps one call before the loop; a body-less declaration such as `GetValueAddressForChange` gives two calls), or `member.size()` with `member[i]`. Through a local pointer or reference (`v->size()`, `list.size()`) VC8 calls `size()` out of line in a loop condition and rotates the loop (`if (size) do ... while (i < size())`, written as a plain `for`), and the `__forceinline` `Count()` / `InlineSize()` loads merge with the subscript's (FindByType 0x00628500: 75 bytes instead of 102). Found this way: Notifications::FindByType 0x00628500, ~Notifications 0x00628CB0, AddApprovalChange 0x006298F0, Journal::IsInPlotGroups 0x006EBAC0, GUICharGen 0x00738860, GUIPaperdoll::CommitHeadMorph 0x00803000, GUICommunityFeatures::ReadPendingScreenshot 0x00626D00, SaveLoadProxy ChooseHero 0x006CBF10 / ResetForPregame 0x006D0720 / ImportHeroFromSave 0x006D1850 (not loops: `if (heroList.GetValueAddress()->size() != 0)`), and the out-of-line, rotated case in CodexGroup 0x006EC7D0 / 0x006EC880 / 0x006EC900 and Journal 0x006ED620 / 0x006ED6C0 / 0x006F5750; ItemMove::MoveItemsTo 0x00762FB0 (`displaced.size()`) and BuildRefreshRateChoices 0x005E3980 (`modes->size()`, called out of line in the exe) show both sides. Still open: HandleMessage(SelectHeroMessage) 0x006D1790, where the exe compares a zero count (`xor eax,eax; jmp`) and the plain unsigned compare is threaded straight to the exit.

## Allocator and ordering rules (measured, 2026-12-01)

- **Commutative operand order** (x87 and integer): VC8 sorts operands by a key
  `SU<<24 | count<<16 | hash16`; a named symbol hashes as index*32 mod 2048, a temp as n mod 1024; `[ptr]` keeps the
  pointer index mod 8 (named) / mod 4 (temp); `[ptr+const]` has SU 1. The larger key is loaded first. Indices come
  in blocks of 32 per record kind from one per-function counter; inline params/locals reuse a LIFO free list. A struct
  member used as a scalar is a separate "piece": early when accessed directly (or offset 0 through an inlined
  reference), late otherwise. Levers: which access path reads a member, declaration order, case order in a switch.
- **Live-range splitting**: pressure estimate (live regs + candidate + temps + max(defs,uses), call = 3 defs, >= 7 or 6
  with an ebp frame); splitting is decided per candidate in small functions (under 3 candidates or 100 blocks), else per group of blocks, where a block joins its
  first predecessor's group if that leaves a free register. Lever: nested ifs vs `&&` reorder predecessors without
  changing instructions. The register pick penalises registers a neighbour prefers (copy and add/lea tuples).
- **Stack packing**: two regimes by the total size of the packed locals (measured 2026-12-08, see "Stack-slot order"
  below): up to 128 bytes, size ascending, then reference count, then earlier last reference; above 128 bytes,
  references per byte. Sibling-scope buckets rank by their busiest member. A named address-taken local after an EH
  region never shares a slot with earlier ones, a compiler temporary (const-ref argument, `&T(expr)`) can.
- **Code deleted after colouring still counts**: a repeated range test in a checked accessor or a duplicated loop latch
  adds priority/references without bytes. Declaring a loop counter in its `for` raises its priority.

## x87 operand order: the rule (2026-12-08)

Which operand of a commutative `fmul`/`fadd` is loaded first (`fld [m]; fmul st(1)` against `fld st(0); fmul [m]`,
`fld [a]; fadd [b]` against `fld [b]; fadd [a]`) is not written in the source. The compiler sorts the operands of
every commutative operation by a key, largest first, again after each optimiser phase, and the code generator
evaluates the first operand first; the sort is stable. The rule below was measured with test units compiled with the
game flags and with per-function symbol-order tracing of the real units , then confirmed on the functions listed.

- **Key** = `SU << 24 | nodes << 16 | hash16`. `SU` is the Sethi-Ullman number (a load of a local, parameter, global
  or struct piece is 0; a load through `pointer + constant` is 1 while the address is still an `add` node), `nodes`
  the tree size. Equal keys keep the order of the previous sort; the source order (`a * b` against `b * a`) only
  seeds the first one, so it never survives unless every later key ties.
- **Hash of a scalar load** (local, parameter, struct piece): `32 * symbol number + 0x1d`. So of two scalars the one
  with the higher symbol number is loaded first, and `reg * mem` loads the memory operand first exactly when its
  symbol number is higher than the register value's.
- **Symbol numbers** are handed out per function, in order of allocation, from blocks of 32 shared by the record
  kinds (so they jump: 31, 160, 192 ...), and a freed record's number goes on a last-in first-out free list and is
  handed out again. The order of allocation: (1) the function's own parameters and locals as the reader meets them
  (first reference, not declaration); a local struct whose member the body touches directly (`p.x = 0.0f`) gets all
  its pieces at once, numbered right after it; (2) at each inline expansion, in source order, the callee's `this`,
  parameters and locals; a struct passed by reference or as `this` gets its offset-0 piece here, after those
  parameters; the callee's parameters are freed when the expansion is done; (3) after all inlining, the remaining
  pieces of structs that were only ever reached through inlined references (offset 4, 8, 12 ...), each taking the
  free list's top or else a fresh number.
- **Statics and globals** take their numbers from the second block (32, 33, ... in order of first reference), the
  function's own symbols from the first (1 to 31) and then from later blocks (160 and up). So `static * local` loads
  the static first exactly while the local is one of the function's first 31 symbols (parameters, locals and the
  pieces of directly accessed structs all count). CameraRig::UpdateOrbit 0x006C2C20's `s_zoomEaseAcceleration *
  difference` loads the static first in the exe; in our body `difference` is the 40th symbol because three vectors
  written member by member bring 13 piece symbols before it. The original reached those vectors through inline
  code; until the body is written that way the static keeps its volatile.
- **Consequence: the operand order shows the original's inline structure.** `c.x = p.x * inv; c.y = p.y * inv;` with
  the exe's `fld st(0); fmul [p.x]` then `fld [p.y]; fmul st(1)` says: `p.x`'s piece was made before `inv`, `p.y`'s
  after. That is a vector built by an inline constructor (offset-0 piece at the bind), then an inline function with a
  local `inv`, then the late pieces: `Math::Point4f p; GetWorldTranslation(&p.x); Math::Vector4f c =
  FromHomogeneous(p);` with `inline Vector4f FromHomogeneous(const Vector4f &v) { float inv = (v.w != 0.0f) ? 1.0f /
  v.w : 1.0f; return Vector4f(v.x * inv, v.y * inv, v.z * inv); }`. Written out by hand in the body (direct member
  access, a function-scope `float inv`) every piece is older than `inv` and the scalar is always first; no operand
  swap, cast or temporary changes that, which is why a `volatile` was needed. Found this way (all first tries, no
  volatile left): ObjectNode::BakeWorldPlacement 0x0055E730, ObjectNodeEmitterSprite::BakeWorldPlacement 0x00552260,
  ObjectNodeMesh::UpdateWorldTransform 0x0055A450 / BakeWorldPlacement 0x0055AD80 (the `{0, 0, 0, 1}` local is a
  `Point4f`, the `if (&result != p) result = *p` is `Vector4f::operator=`, the input of `MultiplyVector4` a by-value
  temporary), Vector4f::Cross 0x004CB510 (`Vector4f la(*a), lb(*b);` copy constructors and the helper twice: the
  exe's first conversion loads `lb.y` first and its second loads `inv` first because `la`'s late pieces take the
  numbers the first expansion freed and `lb`'s get fresh ones), MeleeRing::StandPoint 0x007CBA90 (`ScaledXYZ(dir,
  den)`, `ScaledXYZ(dir, r)`), MeshParticle::Update 0x005AC5E0 (the scale factor is the argument expression of an
  inline `ScaleXYZInto(offset, forceStep, properties->targetAttraction * dt)`, not a named `float s`: a body local is
  numbered before the pieces, an inline parameter after the offset-0 piece; the two branches then differ in the x
  product as the exe's do and no longer merge whole), CCArea::NearestFree 0x0073E7F0.
- **Signs to read**, for `v.x * s; v.y * s; v.z * s` (the z product never shows its order: the scalar dies there):
  memory first for x and y = `s` is older than every piece (a body local or parameter against a vector only
  inlined code touches); scalar first for x, memory first for y = the vector was bound to an inline before `s`
  existed and `s` is an inline's local or parameter; scalar first for both = direct member access in the body, or
  late pieces that took recycled numbers.
- **Escaping locals hide the same structure.** A vector filled through `f(&out, ...)` has escaped: its members are
  re-read after every call, products of it are not hoisted out of loops, and a copy of one member is not forwarded.
  NearestFree's exe hoists `heading * distance` into three scalar slots, reads `heading.y` where the source says
  `lateral.x`, and stores only `-heading.x`: `heading` is the result of the return-by-value form (`Vector3f heading
  = Vector3::Normalized(...)`, the hidden result pointer does not escape), `lateral` is `PerpendicularXY(heading)`
  (an inline returning `Vector3f(v.y, -v.x, 0.0f)`), and the loop body is `heading * distance` / `lateral *
  (float)index` with `Vector3f::operator*`. Written with the pointer form and hand-hoisted scalars it needed four
  volatiles.
- **Loads through an address the optimiser put in a temporary** (`this->member`, `p->member` used several times:
  the `this + offset` add becomes a common subexpression) hash as `0x25 + ((temporary number & 3) << 14)`; through
  a named pointer variable as `0x25 + ((symbol number & 7) << 13)`. Against a scalar (hash below `0x4000` for the
  first 511 symbols) the member is first unless that number is a multiple of 4 (of 8). Temporary numbers count every
  compiler temporary of the function, so this order moves with unrelated code earlier in the function (one more
  call or cast in an initialiser flips it: measured, period 4) and with any other hack in it. `fld [age]; fadd [dt]`
  in ObjectNodeEmitter::ComputeSpawnCount 0x0053EC80 (temporary 324) and UpdateSplats 0x005411B0 (temporary 268)
  are this case: both numbers are multiples of 4 in our source and were not in the original's, so something earlier
  in those functions is still written differently (seven and five local rewrites of the statement and its
  neighbours left the number where it was). PhysicsSpriteParticle::OnContact 0x00554280's cross product mixes both
  kinds (`axisA.x`/`axisB.x` through the named pointers, the other members through temporaries): the exe's order
  needs the `axisB` pointer's number to be 0 and the `axisA` pointer's 1 modulo 8 (ours: 5 and 6). These keep their
  volatile; do not pad declarations to move the numbers. Measured the same way and kept (temporary or pointer number
  on the wrong side of the multiple): CameraControllerExplore::EaseTacticalHeight 0x00770030 (temporary 424),
  SpeedTreeModel::UpdateShaderConstants 0x00530DB0 (984), TransformBuilder::ApplyToMatrix 0x00587F90,
  LeanController::Update 0x00A6DEE0 (member against the heading pointer; the `Vector3f::Dot`/`Cross` members give 27
  bytes, plain helpers 24), CCPlaceable::Covers 0x0074DC40, and CCCreature::UpdateMovementSoundState 0x006AD8F0 the
  other way round (the exe loads `dt` first, our temporary 167 puts the member first).
- When testing: strip all of a function's volatiles together, look at which operand the exe loads first at each
  site, and ask which inline call would have allocated the two symbols in that order (the symbol-order trace shows
  the numbers our source gives). A named `float` for an argument, a member written directly instead of through the
  constructor, or a pointer-form call instead of return-by-value each change the numbering without changing anything
  else.

## Template members called out of line: no body-less `template <>` declarations (2026-12-02)

A body-less explicit specialisation (`template <> void std::vector<int>::resize(size_type);`) keeps a call out of line
by telling the compiler the member is defined somewhere else, so no object of ours defines it and the final link
calls the exe's address. The original had none. Measured on the sources (scratch run over every unit, each file's
annotated functions checked before and after):
- Most are not needed: with the declaration deleted the callers still MATCH, because VC8 calls the member out of
  line by itself (too large for the call site, or the caller's inline budget is spent), and the caller's object now
  instantiates the member with the library's own body, the exe's bytes (e.g. src/AI/AreaGridEntry.cpp: nine
  `std::vector` declarations deleted, every function still MATCHes). Delete them.
- Where VC8 would inline the member (small in-class members such as `vector::resize(n)`, `_Tree::_Erase`
  0x004D94A0 in AreaGridMap::Clear 0x00A48600), write the explicit instantiation with the attribute in the caller's
  own unit, in place of the declaration: `template __declspec(noinline) void ClipTree::_Erase(_Nodeptr);`. The call
  stays out of line, the caller sees the body (as the original's caller did), and the object defines the member with
  the exe's bytes; annotate it there by name (`// FUNCTION: 0x004D94A0 std::_Tree::_Erase`) unless another unit
  already does. A plain explicit instantiation (without the attribute) is inlined like an implicit one.
  Before writing one for `vector::resize(n)`, check the receiver. If it is an `ECDynArray`, the exe's call is
  `ECDynArray<T>::Resize(n)`, the engine member defined out of line. That body is the vector's
  `resize(n)` → `resize(n, T())` forwarder, 15 bytes for 4-byte elements, folded at 0x0063D330 / 0x005AE960. Every
  `ChunkPool<T>::Grow` calls it (`records.Resize(used + n)`, 0x00628B10).
- An engine template member the header only declares (most `SmartData::Attribute` members, several `ECDynArray`
  ones) needs its body in the header, out of the class and without `inline` (as include/ECBase/ECDynArray.h does for
  its out-of-line members): /Ob1 never inlines it, every caller sees it, and each caller's object emits it.
Why these stock members were not expanded is answered in "Calls to template members: candidacy, size class and site weight" below (2026-12-14): engine members defined below their class, and the weight of the call site. Tried without effect here, besides
the flags in the out-of-line STL rule above: /Zi and /Z7, a precompiled header (`#pragma hdrstop`), 150 unrelated
functions before or after the caller (no unit-wide inline budget), a plain explicit instantiation in the same unit.
Two checks after deleting one: the member's instance can differ by unit (`std::vector<Resource>::erase` 0x004CD710 is 107 bytes from ResourceArray.cpp, the exe's 105 from ErfSource.cpp; keep the declaration where the instance differs and annotate the matching one), and the new instance can call something no object defines (an only-declared comparator or engine member): the measuring link's unresolved count must not rise.
- One unit, two inlining choices for the same member (measured 2026-12-08, `Object.cpp` +
  `ObjectNodeLookup.cpp`): `Object::BindEmittersToFollowedActorShapes` 0x00548A70 and `BindEmittersToPhysics`
  0x0054DD80 are `Object.cpp`'s (two-build sandwich) but call `ECDynArray::Begin/End` (0x005484F0 / 0x00548540,
  0x00599D50) out of line while the unit's other 275 functions expand them. That is VC8's own per-call choice for a
  plain `inline` member, not a per-unit `noinline`: `Begin`/`End` are plain `inline` in `ECDynArray.h` (not
  `__forceinline`; checked over all 787 units), and both functions get exactly the exe's calls with no
  instantiation; with `__forceinline` only a unit-wide `template __declspec(noinline)` instantiation makes the calls,
  and in `Object.cpp` that takes 16 other functions out of line. `operator[]` behaves the other way: as plain `inline`
  it goes out of line at frequency-1 sites the exe expands (17 functions in 14 units, e.g.
  `CombatAnimTable::PickRandomRow` 0x00A3A4A0), so it stays `__forceinline`. The exe's one out-of-line element call
  in 0x00548A70 (0x0053F290, library name `operator[]<Dependency*>`) compiles as `*deps.At(0)` (0 bytes differ), but
  the bytes do not say which member it is: `At`, `operator[]` and `operator[] const` give byte-identical out-of-line
  instances (also for `<Resource>` 0x004D0A90 and `<ArmyInfo*> const` 0x006FC420), so the name stays the library's
  until other evidence decides. The entry test's call to 0x0086BEE0 is `ECDynArray::IsEmpty` (folded with
  `vector::empty`, as for PhysicsObject), not a `noinline` `vector::empty`. So when one unit both expands and calls a
  header member, first try the member as plain `inline` (and out-of-line members such as `At`/`IsEmpty`/`DataOrNull`
  for the calls) over the header's whole reach before writing per-unit `noinline` instantiations. With plain `inline`
  `Begin`, `Cutscene::Actor::ApplyBlendGads` 0x007D8240 needs its two walks as plain `for` loops (a `while` loop with
  the iterator reassigned calls `Begin` out of line) and the stage position as `_mm_add_ps`'s first operand straight
  from the call (`Math::Vector4f place(_mm_add_ps(GetStageLocalPosition(&curPos)->v, offset.v));`): a function-scope
  `__m128` copy of it, either operand order, swaps `xmm0`/`xmm1` (2 bytes).
- A non-template overload beside a function template wins overload resolution for its type, so every instance that
  compares those values (`std::find`, `std::remove`) calls the overload instead of the template's instance:
  `CCCreature.cpp` declared `bool SmartData::operator==(const Attribute<short> &, const Attribute<short> &)` (body
  `a.value == b.value`) next to the template `operator==` (0x0069FC20, `a.Get() == b.Get()`), and the measuring tools
  bound the overload to 0x0069FC20 with another body. Delete such overloads; the template instance is the exe's
  (annotated by name, `// FUNCTION: 0x0069FC20 SmartData::operator==<short,...>`, no explicit specialization needed).

## Calls to template members: candidacy, size class and site weight (measured 2026-12-14)

Why the exe calls some standard-library and engine template members where a compile of the same-looking source
expands them (and the reverse) has three parts. None of them is a compiler setting: the library headers of the RTM,
SP1 and platform-SDK toolchains are identical file for file (`<vector> <list> <xtree> <map> <set> <utility> <xhash>
<xmemory> <xutility> <deque> <xstring> <algorithm> <hash_map> <memory>`), and code in which the library calls itself
is byte-identical between a stock compile and the exe with these members expanded: `stdext::_Hash::insert`
(0x004857A0, 0x00610180: `list::insert` expanded down to its `_Buynode` call), the hash map destructors 0x004839E0 and
0x00891A60 and the temporary of `std::vector<T>().swap(*this)` in `ECDynArray::Clear(bool)` 0x005198D0 (the vector's
`_Tidy` expanded: `call operator delete`, then the three stores). Tried without effect on the pattern, in a test unit
holding a list append, a list cursor, a set cursor, `size()`, `operator[]` and a map-clearing loop: /Ob0, /Ob2, /Ox,
/O1, /Os, /Ot, /Oy-, /EHa, /GR-, /GS-, /G7, /arch:SSE2, /Zi, /fp:fast, /Oi-, /Gh, /GH, /openmp, /hotpatch,
/Zc:forScope-, /vmg, /Zp1, /J, /GF-, /Gy-, /GT, /Gr, /Gz, /GA, /Gs0 (/Ob0, /O1 and /Os call everything including
`size()`; /Ob2 expands more; the rest change nothing). `#pragma inline_depth(n)` cuts the innermost levels, not the
member: n = 2..5 leaves calls to the iterator base constructors inside a member that is still expanded, and n = 1
expands `operator[]` while calling its `size()`.

**1. Candidacy.** Under /Ob1 a member is an inline candidate only when it is defined in its class body or marked
`inline`. The engine's container classes define most members below the class without `inline`
(`SmartData::Attribute<T>::Get` 0x0053CC40 is a 4-byte getter with 2044 call sites). Such a member is called from
every site, every user's object emits it, and its body is the standard member it forwards to, expanded. The linker
then folds it with the standard member's own out-of-line copy, so the library name at a call target
(`std::vector<void*>::_Tidy`, `std::list<?>::push_back`, `std::pair<...>::pair`) does not say which function the
caller named. Members identified this way (a forwarding member compiled with the stock headers is byte-identical at
the address):
- `ECDynArray<T>::~ECDynArray` (0x0046C760 for trivially destructible elements: the vector's `_Tidy`, 2447 call
  sites; a 5-byte `jmp` to the vector's destructor for the others). A 5-byte `jmp` to 0x0046C760 itself is the
  out-of-line destructor of a class derived from the array or holding only it.
- `ECDynArray<T>::Resize(n)` (0x0063D330, 0x005AE960, 0x0054C880, 0x0054C920, 0x0054CA70, 0x0054CB20, 0x0069CC70,
  0x0046C420), `IsEmpty` (0x00543F80, 0x0086BEE0, 0x00648C30), `GetSize`/`GetCount` (0x0067D390 and the other
  `vector::size` bodies), `ECList<T>::Clear` (0x005484B0) and the list's size (0x007B51E0).
- The list's append and prepend (0x00698C30, 0x0054B3E0, 0x004C68E0, 0x004C93E0, 0x00A42A10; 0x0073CCD0,
  0x004DFE00): apart from constructors, which allocate the head node, the only callers of any
  `std::list::_Buynode` in the exe are `push_back`, `push_front`, `insert`, `_Insert`, `sort` and `_Hash::insert`
  bodies, so no function outside the library has a list insertion expanded, while a stock compile expands
  `list::push_back` at every site down to weight 1/4 (below).
- The list cursor's constructor (0x005389F0, 13 bytes, 104 calls from 96 functions, 53 of them without an exception
  frame): a class holding the iterator and the flag whose constructor is defined below the class. With such members
  `ECList<T>::Insert` 0x00649DB0 compiles byte-identically and calls all three (the cursor, `list::insert`
  0x00649AD0, the append), and the units that used the list cursor need no instantiation with `noinline`.
The set's cursor is not one class: over the same `DefaultSet` the constructor is called in some functions
(CCCreature::QueuePerceivedOfGroup 0x006B8470, OnGroupChanged 0x006B8250, UpdatePerception 0x006B89B0,
IGraphicsInternal::MarkMixGuiMoviesDirty 0x0052BBA0, ScaleformManager::SetRunning 0x005118C0) and expanded in others
at the same weight (IsPerceivingHostiles 0x006AC230, ForScript_GetPerceivedCreatureList 0x006B3330, DrawGuiMovies
0x005287B0, DisplayMovies 0x00528640, ScaleformManager::FindMovie 0x00511730, MoviesUnderPoint 0x00515560). Both
kinds walk the same `DefaultSet` and call the same folded `Begin`/`Next` (0x006AD480 / 0x006AD4D0), so they differ by
the cursor's type, not by container or weight: `DefaultSet<T>::Cursor` (a class over the pair, constructor defined
below the class) where the exe calls the constructor, also as the result of `Find` / `Erase`, and the plain
`std::pair<const_iterator, bool>` (`DefaultSet<T>::Iterator`) where it is built in place; with that split every one of
these functions and the units' unannotated bodies compile to the exe's bytes and no instantiation is forced. The hash
map's cursor is expanded (CAmbientDialogManager::ResetEntryTimers 0x006FE8A0 keeps the whole cursor in registers).

**2. Size class.** A candidate is expanded when the weight of its call site reaches a threshold that grows with the
callee. Measured with the stock headers (the weight scale is in part 3; "never" means not at any weight tried):

| lowest weight at which it is expanded | members |
|---|---|
| below 1/256 | `list::size`, `pair<iterator, bool>()` |
| 1/16 | `vector::size`; the vector's destructor for trivially destructible elements and `list::front` (expanded at 1/16, called at 1/256) |
| 1/8 | `vector::operator[]`, `empty` |
| 1/4 | `list::push_back`, `push_front`; `vector::pop_back` (expanded at 1/4, called at 1/16) |
| 1/2 | `vector::back` |
| 1 | `list::clear` |
| 1 or lower (expanded in straight-line code, lower limit not measured) | `vector::erase(it)`, `front`, `begin`, `swap`, `list::back`, `deque::front`/`pop_front`, `wstring::c_str`/`operator[]`, `map::size`/`begin` |
| 2 | one level of `_Tree::_Erase` inside an expanded `clear()` |
| 4 | `vector<int>::push_back` |
| above 1, at most 4 (called in straight-line code, expanded after a `for` loop and in a loop body) | `vector::clear` and `erase(first, last)` (their `erase`), `list::erase(it)`, `pop_front`, `pop_back`, the list's destructor (`_Tidy`), `vector::at`, `map::erase(key)`, `wstring == literal` |
| never (called in a loop body too) | `vector::insert`, `resize(n, value)`, `reserve`, `operator=`, `push_back` of a string element, `list::remove`, `list::_Buynode` (a try block), `_Incsize` (a throw), `map::find`, `insert`, `operator[]`, `erase(it)`, `hash_map::operator[]`, `lower_bound`, `deque::push_back`, `wstring::assign`/`append`, `std::find` |

**3. Site weight.** Straight-line code at the top of a function has weight 1. Measured by nesting a call in up to
nine `if`s, alone and under each kind of loop: the deepest level that still expands a member moves by two levels
under a `for` and three under a `while` for six of the seven members tried (`vector::size` moved by three under
both):
- the body of a `while` or `do` loop, or of a `for (;;)` left by `break`: x8 (two nested loops: x64);
- the body of a `for (init; cond; incr)` with an increment expression: x4, **and the x4 is not taken back when the
  loop ends**: the code after it keeps it, also after an enclosing `while` or `{ }` block ends, and a second `for`
  multiplies again (after two, a `push_back` one `if` deep is still expanded). Only the end of an enclosing `if` or `else` body restores the weight that
  statement started with. A `for` without the increment expression behaves as a `while`; a loop that arrives
  through an expanded helper gives nothing;
- each enclosing `if` or `else`: x1/2, a condition `a && b` counting as two and `a || b` as one; each earlier
  `if (...) return;` or `if (...) continue;` guard: x1/2; each step down an `else if` chain: x1/2; a `switch` with
  four or more cases: between 1/16 and 1/8 per case;
- code before a loop, after a `while`/`do` loop that holds no `for`, or after an `if` that contains the loop:
  unchanged.
So `vector::size` is called five steps down an `else if` chain or behind eight guards (which is what a long handler
such as MaterialBuilderXML2::StartElement 0x0050D090 shows, rather than a spent budget; not re-measured on that
function), `operator[]` four steps down, behind four guards or in a `switch` case, and
`push_back` of a 4-byte element is expanded directly in a `for` body or after a `for` loop, one `if` deep in a
`while` body, and nowhere outside a loop.

**What to do with a mismatch.** `call X` where our compile expands a member, or the reverse:
- A member the stock compile expands at weight 1 and the exe calls from straight-line code is an engine member
  (part 1): call the engine member (`Resize`, `IsEmpty`, `GetSize`, `Clear`, the list's append, the list cursor),
  not a `noinline` instantiation, not `inline_depth`.
- Otherwise the site's weight differs: change the statement that sets it before forcing anything. A hand-shaped
  `for (;;) { if (i >= n) break; ...; ++i; }` weighs x8 where the original's `for (i = 0; i < n; ++i)` weighs x4
  (CCCreature::UpdateAbilityEffectStatus 0x006BCF50: the plain `for` calls `push_back` under its `if` as the exe
  does); a `for` loop before a statement weighs x4 where a `while` loop leaves 1 (`Map::DeleteValues` 0x007F93A0,
  0x00519230, 0x00A5E250, 0x00A5E2F0, 0x00686FE0: `while (it != entries.end()) { delete it->second; ++it; }
  entries.clear();` calls `_Erase` as the exe does, the `for` form expands one level of it and is 31 bytes longer).
  The exe expands that level in three places only, each after a `for` loop: GdaStore::DeleteIndexedTables 0x004DF940
  and twice in AnimModelLods::Reset 0x00A67FC0; its other 92 `_Erase` call sites are plain calls.
- An explicit instantiation with `__declspec(noinline)` (or `__forceinline`) hides the difference for every site of
  the unit at once; when one is removed, compare every function of the object, not only the annotated ones.
- A small header body (`inline __declspec(noinline)`) that the exe calls from every site, weight 1 included, while its
  callers in several units show they saw the body, and whose one copy sits among another unit's COMDATs: a member
  template defined below its class, which /Ob1 never expands (measured 2026-12-14). `Block::WriteInt32`/`WriteUint32`/
  `WriteByte`, `FlatRef::SetDwordField`/`SetFloatField`/`SetByteField` and `StructReader::ReadByte` match in every
  user written as `template <class T>` members defined below the class, like `Block::WriteUInt16` and
  `BlockRef::SetUInt16`. Defined once in a .cpp instead, the callers that need the body differ
  (`XMLToGff4Converter::ReadXML*` for `SetFloatField`/`SetByteField`, `MapLocation::LoadFromResource` for
  `ReadByte`); as plain inline members they are expanded. Not for a member whose callers pass other argument types:
  `BlockRef::SetUInt8(id, int)` deduces another instance (CAppearance::SaveToStruct 0x00748E90,
  CCCreature::SaveToStruct 0x006B2470 differ).
- A body a single unit defines and calls (`MessageRegistry::GetRow` 0x004D7F40) needs no `noinline`: written
  `inline` it is not expanded at its call sites' weight. Without `inline`, `HasHandler` 0x004D8230 differs (118
  against 111 bytes).

## Emitter fills: operand order, shared template bodies (2026-12-02)

- 0x00550860 / 0x00551450 (`ObjectNodeEmitterSprite<T>::FillQuadsStandardVertex`): SSE adds and subtractions written with `<fvec.h>`'s `F32vec4` operators (`F32vec4(a) + F32vec4(b)`) keep the source's operand order (`movaps x,a; addps x,b`); the same statement through `_mm_add_ps` or an inline member `operator+` comes out commuted whatever the source order. Check the engine's vector arithmetic against `F32vec4` first.
- 0x0053F380 (`SpriteParticle::GetPercentLifeElapsed`) and its inlined copies: a named `float zero = 0.0f` gives the one hoisted `fldz` used by both the zero result and the compare; reading the member into a local just before the product (`float elapsed = age; double p = elapsed * inverseLife;`) gives the exe's reload and operand order with no `volatile`. Inlined, the shared `r = 1.0f` arm needs one source block reached twice.
- 0x00583640 / 0x00583960 (`ObjectNodeEmitterMesh::Render` / `RenderPasses`), 0x00550860: commutative x87 operand order follows the function's symbol count (period 8): a body shared through a `__forceinline` helper taking `self` differs from the same body written on `this`, and two copies of one body can need a different number of named locals. Two instances of one class template member are a strong check: the right source matches both at once.
- 0x00550860: scalars whose address a callee received (`&scaleX`) are reloaded after later stores through pointers only when they are declared outside the loop; declared inside it VC8 keeps them on the x87 stack.
- A member called on each particle that only one particle type implements (`PhysicsSpriteParticle::SetActorRadius` at the end of each quad) shows up in one instance only: compare both instances' call lists before calling a template body done.

## Function emission order inside an object (VC8 SP1 c1/c2, /O2 /Ob1 /Gy) (2026-12-05)

The order of an object's `.text` COMDATs (its section table, = the order the plain link lays them out without
`/ORDER`). Each rule was proven on minimal units compiled the project's way (`daocheck.compile_unit`, default
flags); `tools/emit_order.py` implements the model and checks it against real objects.

**c2: passes over c1's list.** c2 walks the list c1 hands it, in passes. A function is emitted when every function
it references is already emitted (in an earlier pass, or earlier in this pass); otherwise it waits for the next
pass. `a1; c3 (calls b2); b2; d4 (calls a1); e5 (calls c3); f6` comes out `a1 b2 d4 f6 | c3 | e5`.
- *References* are direct calls and address references from the function's own section, its EH funclets, and its
  static local data (`static FP t[] = { &f }`), **counted before inlining**: a callee that gets inlined still has to
  be compiled first, so it defers its caller although no call is left in the object. Every referenced inline
  function is also emitted as a COMDAT even where all its calls were inlined (`/OPT:REF` drops it later).
- *Cycles:* a reference is ignored when it is a back edge of a depth-first walk that starts from the list's
  functions in reverse list order and follows each function's references in code order. Mutual `a<->b` (list
  `a, b`) gives `a b`; add a later caller `u -> a` and it gives `b a u`; `u -> b` gives `a b u`. Exact on 110 random
  call graphs of 8-20 functions with cycles (scratch); starting the walk from the front, or following references
  backwards, fails 7 and 3 of 20.
- Nothing else counts: function size, `static`, `__declspec(noinline)`, `/Z7`, `/Zi`, `/Gm`, `/Ob2`, `/Os`, `/Ox`
  leave the order alone (`/Gy-` puts everything in one section).

**c1: the list.**
- A function with a body is listed at its definition, in translation-unit order (headers where they are
  included; an in-class body at its class). Header inline functions are processed there even when nothing calls
  them, and what they need is generated there.
- **Precompiled part:** a function defined in the part compiled into the PCH (the project `PCH/<X>PCH.h`, or
  everything before `#pragma hdrstop`) is not listed at its definition but at the end, after the template
  instances, in definition order. So every caller of an inline function from a precompiled header waits one pass:
  the same unit with `#pragma hdrstop` after `#include "p1.h"` emits `m0 m1 m2 m3 | hsmall HS::get HS::big | f1 f2 f3`,
  without it `hsmall HS::get HS::big m0 f1 m1 f2 m2 f3 m3`. Which headers a unit precompiles is part of its source.
- An implicitly defined special member (default/copy constructor, destructor, `operator=`) is listed right after
  the first function whose body needs it, and that function waits a pass (`f(P*,P*) { *p = *q; }` emits after
  `P::operator=`). A member of a local class goes right after its function. A function-local static with a
  destructor gets its `atexit` destructor (`.text$yd`) right after the function, which therefore waits a pass.
- Template instances come last: first the in-class member bodies of class templates that ordinary code used (by
  class instantiation, then declaration order), then c1's instantiation queue (out-of-class members grouped by class
  in declaration order, function templates by first use, instances needed only by instances after them). The
  unoptimised compile (`/Od /Ob0`) lists them in the same order, which is what the tool reads.
- In place (ordinary functions): a full explicit specialisation `template <> void f<long>(long) {}`, the members of
  an explicitly specialised class `template <> struct C<short> { ... }`, in-class bodies of non-template classes
  (also of a class deriving from a template, or one written per type by a macro). At the end (instances): an
  explicit instantiation definition `template void f<int>(int);` and a hidden friend defined in a class template.
- So a template-looking COMDAT between ordinary functions in the exe (e.g. CCArea's `vector<unsigned>::size`
  0x0067D390) is the tail of a pass, and the ordinary functions after it waited for it or for another member of that
  tail, often through an inlined call that leaves nothing in their bytes.

**Virtual functions.** In-class virtual bodies (not the destructor) and an implicit virtual destructor have no
list position: they are emitted right after the first *emitted* function that references the class's vftable
(`V(); V(int)` with `V()` deferred: the bodies follow `V(int)`), in declaration order. The scalar/vector deleting
destructor of a class with a user-declared destructor is listed right after the first function (in source order)
that references the vftable, an in-class virtual destructor just before it; with an implicit destructor it is
listed at the end. A deleting destructor is never emitted before its vftable.

**Using it.** Source order can only push a function to a later pass, never earlier; a function the exe emits
earlier than we do waits in ours for something the original did not wait for: a helper that is an instance, an
implicit member or a precompiled inline here but was an ordinary function defined before it there.
`python tools/emit_order.py <unit>` prints our order, the model's, the exe's addresses, and the model's what-if
for candidate edits (take the unit's headers out of the PCH, define a callee earlier, make an instance an ordinary
function before its user), alone and combined.
- COMDAT or ordinary code? Look the function up in the EA 1.05 build too. An ordinary function keeps its object in
  both builds; if its EA address lies among a different object's functions than its GOG address does, it is a
  pick-any COMDAT (its first user's copy) or an ICF fold, and its GOG position is no evidence for its unit
  (GuiMovie::GetMovieView: GOG 0x00510FA0 in ScaleformManager's run, EA 0x004F8900 in DragonAgeGUISystem's).

## Stack-slot order of locals (VC8 SP1 /O2, measured 2026-12-08)

Measured with small units compiled with the game flags (`/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR`, about 1,000
generated functions; the `_name$ = -N` equates of a `/FAs` listing give each local's frame offset, more negative =
lower address = nearer `esp`). Locals that live in memory (address taken, aggregates, spills, `/GS` parameter copies
`_p$GSCopy$`) are packed into slots by these rules:

- **The reference count** is the number of IL references to the variable after early optimisation: each `&x`, each
  member read or write (`x.y = f` counts once per member store, also when an inlined member function such as
  `Set(a, b, c)` does the stores through `this`), each read through a pointer the compiler can see is `&x`
  (`Vector3 *v = (Vector3 *)&x; v->y` counts on `x`). Stores the compiler deletes as dead (writes after the last
  use) do not count. **A reference inside a loop counts once**: there is no loop weighting
  (`S32 a, b; use(&b); use(&b); for (...) use(&a);` puts `b` lowest). **Declaration order never matters** (all 24
  declaration orders of one function give the same layout; random tests with shuffled declarations: 0 exceptions).
- **Frames whose packed locals total at most 128 bytes**: ascending size (an `int` below a `double` below a 12-byte
  struct below a 16-byte vector), then **more references lower**, then **the earlier last reference lower** (the one
  that reaches its final count first). 16-aligned and unaligned objects of one size sort together (alignment only adds
  padding). 363 of 363 generated functions follow this exactly. Examples: `A16 a, b; use(&a); use(&a); use(&b);
  use(&b); use(&b); use(&a);` (3 and 3; `b`'s last use comes first) puts `b` below `a`;
  `int a; double d; use(&d); use(&d); use(&d); use(&a);` still puts `a` (4 bytes) lowest.
- **Frames above 128 bytes** (the sum of the locals' sizes; 128 is still the small regime, 132 is not): **references
  per byte**, highest lowest. A busy 64-byte struct goes below a quiet 32-byte one (`S64 x; S32 y; S64 z;` used
  `x y x z` gives x, y, z), and an `int` used once goes above a 32-byte struct used nine times. All 207 large
  generated frames are ordered by references per byte; **ties in references per byte are broken unstably** (neither
  declaration order, first use nor last use predicts them: last-use order holds for 186 of 336 tied pairs). There is
  no source-level lever for such a tie other than a real change in references.
- **Sibling `{}` scopes share one slot** (a bucket): locals of different blocks whose scopes do not overlap, also of
  different sizes (a `Vector4f` and a later `int ring[8]` share; the bucket takes the larger size). The bucket ranks by
  its busiest member (`c` with 2 references ranks above a bucket of `a`(2) and `b`(1) only when it reaches its last
  reference first). Parameters already loaded into registers give up their argument slot to the top-ranked local
  (`_b$ = 8` beside `_n$ = 8`). In a function with an EH object, locals declared before the first EH object do not
  share (`{V a;} {V b;} D d(0);` gives two slots; `D d(0); {V a;} {V b;}` gives one).
- What this means for overlay structs: a struct of locals (`struct Work { Vector4f a, b, c; } w;`) pins the order the
  struct declares, whatever the counts. Replace it by plain locals only where the rule above gives the exe's order:
  count each variable's references in the exe body (`_x$[esp+N]` per variable in the listing is a good proxy) and
  compare with the exe's slot order.

Sites (round tc11, base fd0fab7641):
- Replaced: `SpawnVolumeCylinder::Sample` 0x0053E540 (`VectorStorage : Vector3` -> `Math::Vector4f`, slots unchanged:
  all 16-byte, the order is the count order; one `Vector3` view at the `RotateVector` input);
  `SpeedTreeInstance::CreatePhysicsActor` 0x005313E0 (`V4` ->
  `Math::Float4`, `V3` -> `Vector3f`, whose constructor is the three zero stores). `Math::Vector4f` for `p` grows the
  frame (16-alignment inside a 300-byte frame); the unaligned 16-byte type keeps it. The inline `Set(a, b, c)` the
  local types had is three temporaries then three stores: `float px = s * pos[0]; ...; p.x = px; ...`; storing
  `p.x = s * pos[0]` directly moves the stores between the multiplies.
- Kept, plain form measured: `OrthogonalCamera::GetFrustumPlanes` 0x00A254D0 (96 bytes of vectors, small regime;
  plain locals give `v`(50 references) `vec`(43) `n`(30) `p`(26) `q`(11) `outv`(10) from the bottom, the exe has
  n, p, q, vec, v, outv: the exe's order is not a count order of this body); `SpriteParticle::InitOrientation`
  0x0057C520 (nine function-scope vectors, 160 bytes, large regime: tmp, neg, diff, rotate come out right, then the
  ties x/y (2 references each) and inner/cross4/cross3 (1 each) come out x, y and inner, cross4, cross3, the exe has
  y, x and cross4, cross3, inner: unstable ties); `CCArea::RaycastAllSegmentWalk` 0x006851D0 (`hits` and `vv` are
  both 16 bytes; plain `vv` has at least as many references as `hits` and goes below it, the exe has `hits` below;
  per-block vectors or by-value temporaries do not share one slot there, each gets its own and the frame grows);
  `CCArea::WalkLine` 0x00685920 (plain locals: the `/GS` copies of `collision` and `width` (shared with `scale`)
  come out swapped, plus one x87 operand order in `scale * direction.x`, 33 bytes); `CCArea::LineOfSightRaised`
  0x0067C610 (plain `Math::Vector4f out, b, a` give the exe's slots; only the subtraction differs: `LosVec4`'s
  by-value `operator-` loads `out` before `to`, every `_mm_sub_ps` form tried loads `to` first, 8 bytes);
  `CCCreature::UpdateController` 0x006B6880 (plain locals give the exe's slots exactly, `e`/`flags` and
  `out1c`/`radius` sharing by scope; one x87 order: `slopeSlideSpeed * e` loads the member first, the struct piece
  loads first, 9 bytes); `Pathfinder::CanWalkStraight` 0x00A4BB80 (a block-scoped `Math::Vector4f delta` and a later
  `int ring[8]` share the slot as the union does; the block moves the declarations of `g`, `half`, `step`, `n`
  before `delta` and two loop loads (`row`/`col`) swap, 4 bytes); `CVirtualMachineCommands::GETDISTANCEBETWEENOBJECTS`
  0x00655A50 (not a slot question: the by-value `PositionCopy` arguments load `o1` before `o2`; every plain
  `_mm_sub_ps(o2, o1)` form loads `o2` first, 2 bytes).
- Ghidra-shaped bodies rewritten without volatiles, measured 2026-12-08 (round tc13). (1) An attribute's array read
  outside a loop: the exe tests the count inline (`mov eax,[esi+4]; test; je; mov ecx,[esi+8]; sub; sar; je`) and
  then reads element 0 with its own full checked access (the start copied, not reloaded, the end reloaded, the start
  reloaded for the element; again after each call) and calls the accessor once. That is
  `attr.GetValueAddress()->InlineSize() != 0` then `(*attr.GetValueAddress())[0]` at each use
  (SaveLoadProxy::FindResumePath 0x006CC8C0: a view struct, a volatile start pointer and two inline_depth pragmas
  gone). A reference local (`ECDynArray<T> &a = *attr.GetValueAddress(); a.InlineSize(); a[0]`, const or not) merges
  the loads; `size()`/`empty()` there are called out of line. (2) A member pointer tested from a register
  (`mov eax,[edi+0x658]; test eax,eax`) and read again from memory after the calls is two named locals in a function
  with an EH frame: `EC::ChunkManager *chunks = chunkManager_658; if (chunks) { ... EC::ChunkManager *layout =
  chunkManager_658; ECString path = layout->layoutName + L".bin";` (CCArea::LoadStaticPhysicsFile 0x0067B210; a plain
  `if (chunkManager_658)` gives `cmp [m],0`, the same member read inline in the expression loads it after the push).
  (3) A count stored to its stack slot on both arms of `first == 0 ? 0 : size` and decremented in memory is a plain
  `unsigned count = arr.InlineSize(); for (unsigned i = 0; i < count;) { ... arr.RemoveAt(i); --count; ... }`: the
  slot comes from register pressure, not from a volatile (CCArea::AddWaitingObjects 0x0067F420, four volatile stores
  and the self/array pointer aliases gone). (4) Kept, plain forms measured: D3DGraphicsDriver::
  QueryTextureFilterSupport 0x0086B560 (three `or [esi+0x1a8]` in a row and the device reloaded after its null test:
  plain members merge the ORs into `or 0x38`, also as 1-bit bit-fields; only the volatile member does it),
  CClientOptions::LoadGroupFromIni 0x005DE2B0 (the plain `read` bool takes bl and `group` is reloaded each
  iteration; the exe spills `read` and keeps `group` in ebx), CCCreatureStats::RemoveAbility 0x0071EF00 (plain
  parameters give the exe's code except `abilityType` and `tag` swapped between ebx and the spill slot: six uses each),
  IGenericMeshFrustumCuller::SetCamera 0x00A242D0 (a `Math::Vector4f &forward` alias, a plain `up` vector copied by
  `.v`, `cos(float)`/`tan(float)` and a named `bool perspective` give everything but `this`/`camera` swapped in
  esi/edi), EclipseUmbraScene::AddObject 0x00467FF0 (block-scoped `begin`/`end` take the dead parameter slot as the
  overlay did; object/first/second rotate through ebx/edi/ebp), CCArea::WalkSegment / SpatialQueryNode / ThreatTable::
  UpdateAndSort / SpeedTreeModel::BuildGeometry (loop invariants hoisted out of a structured loop, tail merging of the
  far recursive calls, the copied position parameter, the kind parameter kept in a register instead of its slot). GameModePartyPicker::
  SetStageCamera 0x007672C0's `_ReadBarrier` changed nothing and is gone; its volatile float stays (x87 operand order).

## Partial aggregate rows, header inlines and split field reads (round tc13, 2026-12-08)

- 0x007FE650 (GUIPaperdoll::GetNoseShapeTarget): a local table whose float entries are stored as `mov [esp+N],eax`
  (eax = 0) among the `fst`s, with the zeros where a row is short, is a two-dimensional aggregate with short rows:
  `const wchar_t *names[6][6] = {{...6}, {...4}, ...}; float weights[6][6] = {...};` indexed
  `names[GetHeroRaceGenderIndex()][shape]`. The implicit zero fill of a short row is an integer store; a written
  `0.0f` or `0` initializer is an `fldz` store. (The row lengths are GetNoseShapeCount's per-race counts.) Volatile
  int stores and casts that imitated the fill go away; the sibling shape getters (still `local_c0`-style arrays) were
  not tried.
- 0x00A5CDF0 (AnimBase::SetPosition(Vector3 *)): `cmp dword ptr [eax+4],0; je; mov eax,[eax+4]` after one load of
  `this->modelLods` is `if (modelLods->currentModel != 0) { Graphics::IBaseObject *model = modelLods->currentModel;`
  (read before `p` is filled; `modelLods->currentModel->SetPlaceTeleport(&p)` after the fills also reloads, but after
  the first `fld`). SoundEmitter's inline
  SetPosition(Vector4f &) stores with `_mm_store_ps(&position.x, p.v)`: as a member assignment the following
  `dirty` store's `this` load is hoisted above the `movaps` load (CCCreature::UpdateSoundEmitters 0x006AA4D0 matches
  either way).
- 0x00A28D50 (IRoomLayout::ReadTreeInstances): `elem.ReadX(elem.GetTemplateView(&t)->FindFieldById(id), &def)`
  pushes `&def` before the lookup calls; the exe looks the field up first (`Gff4::Field *f = ...; elem.ReadX(f, &def)`).
  Loop-invariant defaults initialised after the loop guard are declared inside `if (n > 0) { ...; for (...) }`, not
  in the loop body (VC8 does not hoist them) nor before the `for` (they would precede the guard). A float 4-vector
  read into a `Math::Vector4f`, copied with `fld/fstp` into a temporary and from there with four dword moves into the
  record is a plain struct assignment through a local of the member's type (`Math::Color4f color; color.r = t.x; ...;
  p->tint = color;`); TreeInstance's tint is a Math::Color4f and its position a Vector3f, which gives its constructor
  0x00A28620 from `: orientation(0, 0, 0, 1)` alone and Resize 0x00A289C0 from plain member assignments.
- 0x0055B680 (ObjectNodeMesh::RebuildRenderMesh): an inline helper's `T *volatile &` parameter was not needed once
  the caller's own volatile stayed; tested one at a time, as the volatile-cast bullet above says.
- Kept with their hacks after plain forms were measured (remaining difference, best plain score): QueueKeyEvent
  0x00414860 (`(lParam >> 16) & 0xff` becomes `movzx eax, byte ptr [esp+0x12e]`; the exe keeps `sar eax,16; and
  eax,0xff`; 8 forms incl. HIWORD/LOBYTE, casts, a scan-code local: 123..126); ForScript_GetFollowerApproval
  0x006341C0 (the exe keeps the copied list's start in ebx across the Attribute::Get calls and reloads the end; plain
  `size()`/`operator[]`/`Count()`/`GetOrDefault`, a const list and a visible copy constructor all reload the start: 123);
  EncodeSuperLevel 0x00A50AC0 (plain `bytes->size()` sinks the zero store into the empty arm and pools 0 in edi: 152);
  UpdateMotionFrames 0x00542440 (`cmp [esi+0x418],0; je; mov ecx,[esi+0x418]`: 176); StayNearObjectBand 0x007A49E0
  (the exe's 16-aligned frame with no 16-byte local and owner kept in ebx: 236); DrawOrSheathe 0x007A26E0 (the exe
  spills `drawing` and keeps `drawn` in bl: 427); ShotPending 0x007A6490 (ebx/edi swapped for target/subAction: 298);
  UseAbility 0x007A7440 (the exe reloads owner from its slot, every plain form keeps it in ebp: 918);
  AcquireGraphicsDriver 0x00865860 (the stencil format if/else becomes `setne; lea` without the volatile: 352);
  SubmitBatched 0x00470EB0 (281).

## Ghidra-shaped bodies rewritten without volatile (round tc13, 2026-12-08)

Functions that matched only through `volatile`/`_ReadWriteBarrier` and were rewritten as plain source. What the hack
stood for, by shape:
- A count read and then the same members read again for the entries (`mov eax,[esi+0xb4]; ...; mov ecx,[esi+0xb4]`
  after the ternary) is a plain `inline` helper that takes the struct by reference: VC8 inlines a plain `inline`
  function late, so its loads are not merged with the caller's (the vector::size() rule above). ApplyGadStep 0x007D92E0
  and AddExtendedGadAtEnd 0x007D9450: `ListLength(gadPosition)` = `(data == 0 || offset == -1) ? 0 : *HeaderAt(data,
  offset)`; the same expression written in place or in a `__forceinline` helper merges the loads (2 bytes). Likewise a
  pointer member reloaded after a compare (`mov ecx,[edi+0xd40]` again before the call) is the second read made
  through a plain inline accessor: PortraitRenderer::RefreshClone 0x007F4440 is
  `sourceCreature->appearance->GetAppearanceType() == sourceCreature->appearance->GetOriginalAppearanceType() &&
  sourceCreature->ForScript_IsHumanoid()` (`GetOriginalAppearanceType` is plain inline, `GetAppearanceType`
  forceinline); direct member reads, a local pointer or a file-local helper all keep one load.
- A member stored and then reloaded (`mov [esi+0x24],ecx; mov eax,[esi+0x24]`) for `new T[capacity]`:
  `capacity = growBy + count; growBy *= 2; T *dst = new T[capacity];` (CResGFF::AddStruct 0x00A36520 / AddLabel
  0x00A365D0, as AddField 0x00A36B90 already was); copying growBy into a local first (`old = growBy; capacity = old +
  count; growBy = old * 2;`) forwards the stored value. AddLabel's backward search is a plain
  `for (unsigned i = count; i > 0; --i) { Label *p = &labels[i - 1]; if (key.w[0] == p->w[0] && ...) return i - 1; }`
  and the append `labels[count] = key;`.
- One `return false` block for a chain of tests that the exe places after the last test (it falls through into it,
  `je` to the rest): `bool sameKind = a && b && ... && g; if (!sameKind) return false;` (CCItem::CanMergeWith
  0x00755A70). Separate `if (!a) return false;` statements give the same block but shrink-wrap the first one before
  the callee-saved pushes; `if (!(a && ...)) return false;` and `if (a && ...) { ... } return false;` move the block
  to the end. The reverse: a false block right after one test inside an `if` (`jne` over it) is its own early-return
  statement, `if (table != 0) { if (table->FindRow(row) == -1) return false; ... }` (CCItem::MergeStack 0x00755D10),
  not a test merged with `&&`.
- `Attribute<ECDynArray<T>>::GetValueAddress()` is CSE'd across calls when its body is visible, so repeated
  out-of-line calls in the exe for the same attribute (0x00403C70, folded) are `GetValueAddress()` for the first and
  `GetValueAddressForChange()` for the second (CanMergeWith: `InlineSize()` of each `GetValueAddress()` compared, then
  the loop arrays from `GetValueAddressForChange()`; the exe keeps `&properties` in ebx across both).
- A parameter stored back to its own slot before a call that takes it by reference is a named copy declared before
  the test: `FacialAnimationPlayer *target = player; if (!target) return false; players.RemoveValue(target); delete
  player;` (FacialAnimationManager::DestroyPlayer 0x0084D060; the dead-parameter-slot rule).
- Counted loops with a constant 1 in a register, the index in a dead parameter slot and a byte offset bumped in a stack
  slot are plain nested `for` loops: ScriptVariableTable::CopyFrom 0x00705760 is `for (int type = 0; type < 13;
  ++type) { ECDynArray<ScriptVariable> &bucket = source->byType[type]; for (unsigned index = 0; index <
  bucket.GetSize(); ++index) { ScriptVariable var = bucket[index]; switch (var.type) ... } }` (VC8 pools the `1`
  argument into ebp and counts the outer loop down by itself).
- `lea esi,[eax+0x20]; mov eax,[esi+4]` (the member's address formed first, its count read through it) where plain
  code gives `mov esi,[eax]; mov eax,[esi+0x24]; add esi,0x20`: the count is read through the element pointer while
  the body uses a reference, `SoundEmitter *emitter = emitters[i]; InstanceVec &instances = emitter->instances;
  unsigned n = emitter->instances.InlineSize();` (SoundManager::UnregisterInstance 0x005B7AC0; the element read keeps
  the unit's `CheckedElementOrZero`, whose dead `_invalid_parameter_noinfo` test is what keeps the exe's second range
  test; `i < InlineSize() ? a[i] : 0`, `Count()`, `size()` and `GetOrDefault` all merge it).
Kept (best plain form, what still differs): Cutscene Actor::SetOrientation 0x007CDDE0 (`cmp [esi+0x154],0; je; mov
ecx,[esi+0x154]` versus `mov ecx,..; test ecx,ecx`; GetOrientation 0x007CDEA0 gets that shape from plain code because
ecx holds `this`; if/else orders, locals, a plain inline `GetModel()` in Actor.h all give the register form);
Actor::Actor 0x007DFC60 (the action loop's `GenericRef` fill: `locals.ref.a = entry->offset` first gives 4 bytes, the
offset in edx instead of eax; the defaults' union overlay stays); ItemLocation::MoveItemTo 0x00762990 (`bool canRemove
= item->location == 0 || item->location->CanRemoveChecked(item) == true;` gives the exe's register allocation and block
shape but `cmp al,1` for `test al,al`, 3 bytes; `!= 0`, `!= false`, `!!`, `? true : false` and the plain `||` keep
the key in ebx and spill canRemove, 347; the ternary `loc ? loc->CanRemoveChecked(item) : true` gives the registers
with `mov bl,al`, 223); LightManagerDefault::LightManagerDefault 0x00464BE0 (with `Quaternion` members at +0x9C/+0xAC
and the whole member-initializer list the store order is the exe's, but `shadowDirection(-Vector3f::UnitZ())` needs a
Vector4f constructor from a Vector3f that the header lacks, and three `UnitZ()` calls expand the guard three times);
D3DStateCache::Flush 0x0086F030 (a plain `for (p = GetData(); p != End(); ++p) switch` scores 670, the existing
continue-per-case form 567 without its two volatile reads: register choice in cases 10 and 11);
AtmosphereSky::Recompute 0x0055BFA0 and OrthogonalCamera::GetFrustumPlanes 0x00A254D0 (overlay-heavy, 515 and 1016
without their volatiles; not rewritten).
- A register choice that no plain form of a list reader reproduces can come from the shape of a matched sibling in
  the same unit: CCArea::ReadStoreList 0x0067AC00 matches once written like ReadSoundList 0x0067DA40 (`CCArea *area =
  this;`, both BlockRefs zeroed member-wise at the top, `goto fallback` / `goto done`, the list field and each element
  copied member-wise from the returned pointer, `SetLocation(area, ...)`). Every `this`-based form gave the count ebx
  and spilled `this` (425 bytes); the named copy of `this` takes ebx and the count goes to memory by itself. The
  volatile count, the union slot and the placement-new `StoreConstruction` overlay (with its four helper types) are
  gone; without the volatile VC8 packs the slots again (the first `new`'s temporary shares the handle's slot).
- GUICharGen::AddAppearanceSlider 0x00739B10: `for (unsigned i = 0; i < defs->size(); ++i)` (size out of line, a
  pointer parameter), the element read twice through `GetOrDefault(i)` (test, then select and `break`), `if (selected)`
  after the loop (the not-found exit is threaded past it), `arr->push_back(slider)` in the caller (the slider's home is
  the dead `defs` slot) and the two functor `Create` calls in an inline helper taking the setter member pointer by
  value (its words are loaded before the getter's call). The volatile start pointer, the barrier, four
  `inline_depth` pragmas and the hand-expanded push_back with its placement-new iterator are gone. With
  `ECDynArray::GetOrDefault` the bytes are equal but the default element 0x00C36BB8 is referenced as
  `ECDynArray<GUIPaperdoll::SliderEntry>::s_default`, which the address library names as the function's static; a
  file-local accessor returns the library's name until it is renamed.
- SpeedTreeModel::UpdateShaderConstants 0x00530DB0: the `fmod` spill is the float overload (above), the branch scale's
  volatile goes once the leaf scale is its own named local (`float leafScale = ...` instead of reusing `scale`: the new
  symbol moves the x87 operand order of `leafMeshDiffuseScale.z`), leaving one volatile on `leafCardDiffuseScale.x`
  (2 bytes without it; statement order, declaration placement and the other locals' names do not move it).
- Kept (round tc13, second list), best plain score and what differs: CSpeedTreeWind::LoadWnd 0x00A57680 (593: GFF
  reads as an inline helper `Field *f = reader.GetTemplateView().FindFieldById(id); return reader.ReadFloat(f,
  &defaultValue);` with the default a by-value parameter give the first half's slots, the result reload of
  0x5607/0x5608 and the by-value `GetTemplateView()` temporaries in dead slots; still different: the two
  vectors' slots are swapped, the first temporary's slot, and the cloth pairs, whose two defaults are zeroed before
  either read with two view temporaries alive at once); CSSubActionHandler::PlayAnimation 0x007A4390 (460: every plain
  form constant-propagates `result`, the exe keeps it in memory and reloads it for each `return result`, as for a
  variable the optimizer does not track); CCArea::WalkLine 0x00685920 (242 with block-scoped temporaries: the frame
  size is right but the `offset`/`direction` slots are swapped and `*width` is loaded before the `offset.x` store);
  SubmissionStage::SubmitBatched 0x00470EB0 (589 for a plain `while` with `nodes[nodeIndex + 1]`: register choice
  throughout); CCCreature::RefreshMeleeRing 0x006AC510 (about 1020 with or without its overlays: the ring pointer takes
  esi where the exe keeps the index there); PerspectiveCamera::GetFrustumCorners 0x00A25C00 (570: x87 order of
  `h * aspectRatio * correction`) and GetFrustumPlanes 0x00A25FF0 (222: frame 0x20 larger and the first sum's operand
  order); OrthogonalCamera::GetFrustumPlanes and AtmosphereSky::Recompute not retried.
Round tc13, second batch (rewrite_mid list; all of a function's volatiles removed together, then source forms):
- Wrong parameter types hide a reused slot. A Ghidra body that copies parameters through volatile casts and then
  stores results into a parameter (`reader = 0; ... return (int)reader;`, `ReadFieldDWORD(..., (int *)&reader, 0)`)
  had the real types as parameters and one function-scope `int result;` used both as the return value of one arm and
  as the `&result` out-argument of another: being address-taken, its dead `mov [slot],0` store is kept and it takes
  the dead parameter's slot (CVirtualMachineCommands::LoadGameDefinedStructure 0x00652A60: `(int, void **, CResGFF *,
  unsigned int *)`, the same parameters as SaveGameDefinedStructure; three headers' declarations changed).
- A range walked by an address-taken pair is the pair itself: `for (arr.GetRange(&begin, &end); begin < end;
  ++begin)`. The exe's store of the cursor back to `begin` after the loop (before the next `GetRange(&begin, &end)`)
  is the compiler keeping the address-taken variable current, not a copy through a volatile (ISceneInstance::
  UpdateObjects 0x00538E50, CRoom::DeleteObjectTasks / DiscardPendingObjects / Update 0x005D2B20 / 0x005D2D60 /
  0x005D2E60, EclipseUmbraScene::SetMeshObjectsUmbraProperty0 0x004671F0, whose `*it ? (char *)*it - 0x180 : 0` is
  `static_cast<ObjectNodeMesh *>(*begin)`).
- `cmp dword ptr [m],0; je; mov ecx,[m]` (a member tested in memory, then loaded for the use) is the use read
  through a second name declared in the tested block: `if (path != 0) { Pathfinding::Path *const &p = path;
  p->nextIndex = 0; path->Reset(); }` (MovementPath::Clear 0x00A62F30). A call through the derived pointer reloads
  by itself where a `static_cast` to the secondary base kept one load and a null check: `buffer.p->
  GetMemoryFootprint(&b, &a)` (MemoryStream::GetMemoryFootprint 0x00830030).
- A loop-invariant member compared in memory before the loop and then held in a register is a plain `while (index
  != ringTail) index = Next(index);` with Next's body in the unit (ObjectNodeEmitterSpriteLinked::Clear 0x00584A50).
- A store written on the member after an `if` without `else` is hoisted above the branch, and a member written in
  the same group as other stores can be scheduled first. Before any alias, look for what the original wrote (round
  tc16): (1) a plain `inline` body (in-class member or plain `inline` helper, not `__forceinline`), which VC8 inlines
  late, so its stores stay in source order: `stream.BeginFrame()` with `GDynamicVertexStream::BeginFrame() {
  indexBytesUsed = 0; vertexBytesUsed = 0; }` (ScaleformRenderer::BeginFrame 0x00A1FA00), `SetXYZ(location, 0.0f,
  0.0f, 0.0f)` with SetXYZ plain `inline` (CastRecord::Reset / CastRecord 0x00695420 / 0x00696690); (2) a volatile
  member, when every access to it in the exe is an in-order memory operation and none is cached: PooledList::count
  (`add [esi+8],1` after the tail test in PushFront / PushBack 0x00A38430 / 0x00A38470, and in InsertAfter,
  InsertBefore, RemoveNode, PopFront, Container12::GetCount). Test a volatile against every user of the member:
  VectorEase's length/active fix Start 0x0076EE00 but break Update 0x0076F7F0 and four explore-camera functions, and
  AtmosphereSky::dirty fixes SETATMOSPHERE_RGB 0x00664D60 but breaks SETATMOSPHERE 0x00664A10 (the exe stores dirty
  between its fld and fstp there). A plain inline helper storing through `&obj->firstMember` is merged with `obj`
  itself and reordered again (the fog colour at AtmosphereSky +0: SETATMOSPHERE_RGB's other two cases match with a
  `float *` colour helper, the fog case stays 11). The aliases of SETATMOSPHERE_RGB, UpdateSky
  0x00538FA0, VectorEase::Start and MovementPath::Clear 0x00A62F30 (`int &dirty = atmo->dirty;`,
  `Math::Vector4f *target = &to;`, `Path *const &p = path;`) were all wrong member types: see "Member objects with
  their own inline methods" at the end; `unsigned char &capture = s_skyHoldCapture;` was a flag with external linkage. `_mm_store_ps(&to.x, ...)`
  also matches Start but changes its caller EaseFocusBackToTarget 0x0076F470 (21 bytes): check the unit's callers of
  a rewritten body. Such an alias that exists only to fix a store order or force a reload is a hack in plain C++: mark
  it `// HACK(0xADDR)` with its dev/hack-matches.tsv row unless it is natural code (named for what it is and used more
  than once, or shortening an access path the function repeats); SetTimeScale's `from` is not a hack (the fade's
  start value, used twice, as StartRoofFade's parameter).
- A struct parameter copied member by member with a reload forced by a volatile is the whole-struct assignment
  after the scalar stores, `flatRef = flatRef_;` (MeshChunkXMLBuilder 0x005800F0); a parameter stored back to its own
  slot before `Find(offset)` is a named copy `unsigned int key = offset; refs.Find(key)` (FlatFile::
  GetOffsetFirstRefAt 0x00A2AEE0, the dead-parameter-slot rule).
- A bool result reloaded from its slot on both exits after a `cmp al,1` test is a single exit after an if/else:
  `if (result == true) { ... } else { ... } fieldED = result; return result;` (IGraphicsInternal::ChangeDisplayMode
  0x00527B30); early returns let VC8 fold the known `1`.
- Switch arms that differ only in their register choice follow the sibling's case list: cases 1, 2, 3, 4, 12 with 3
  and 12 written separately (as AddValueField 0x00702C70 has them), and the conversions as by-value temporaries for
  the `const int &` setters (WriteValueField 0x00702BC0, a volatile parameter and two puns gone). `return GetFieldOffset
  (f) + blockOffset` (no helper) for BlockRef::GetUInt64 0x00643ED0; `FxWString(c_str())` for FxString::ToWide
  0x0084CA90 (the inline c_str body); `fade.current = from` through `const float &from = fade.current` for the
  self-reload in CClientExoApp::SetTimeScale 0x005D81C0 (as GameModeController's StartRoofFade).
Kept, stripped score and what differs: ReadPHYNode 0x0058BA10 (8: the zero arm of `list ? *list : 0` is threaded to
the exit with an `if`; a rotated `for (i < count)` keeps the `xor; test` join but spills `this` and keeps the counter
in ebp, 230), CScriptLocation::ReadFromGff 0x007ABD20 (10: `and eax,esi` with success loaded before the last fstp;
operand order and declaration order tried), ~ObjectNodeWeapontrail 0x005B0E20 (11), CCTrigger::LoadFromStruct
0x0079A7E0 (11: `points` loaded before the `movaps`; references, pointers, temporaries, `Vector3f(...)` all load it
after), ResMan::FindResource 0x004C5C80 (19: ebx/ebp), PhysicsSpriteParticle::CreatePhysicsActor 0x00554080 (22:
esi/edi), Attribute<unsigned,ObjectIDMemberLookup>::AddMember / RemoveMember 0x0060C210 / 0x0060C250 (37 / 32: the
argument is loaded before the `lea ecx,[eax+0x34]`; SmartObject/IAttribute pointers and references tried),
SQProgramBuilderXML2::ParseSort 0x00473420 (38: `wcstok(text, ...)` with text known null pushes another zero
register, as in ParseForce's NONMATCHING), Grid::Grid 0x00A48F00 (78: an aligned temporary whose w is stored and
reloaded for six zero stores), SETCAMERAZOOM 0x00666790 (37..73 for clamps and ternaries), ReadLightmapAtlases
0x00A29690 (59: the count lives in memory; overlays), Morph::NodeInfo::Release 0x00569500 (15), MapAbstraction-
SearchEnvironment::Cost 0x00A457E0 (2, dead-slot tie), UnprojectScreenPoint 0x00A262D0 (4, slot tie),
PrepareIndexedPrimitive 0x00A26A70 (2, `imul` order), FillLeafMeshVertices 0x0052C8E0 (tangent frame addressing), and the x87 operand-order
list above. Reduced: FacialAnimationPlayer::GetAnimDuration 0x0084E8B0 (FxAnim's `GetEndTime()`/`GetDuration()`
inline accessors; one volatile left for the else arm's second rounding, 6 without it), UpdateSky (the
`g_fogOverrideCap` load before the `atmosphere` load, 8).

## What the declaration count counts (measured 2026-12-08)

The declaration-count ties (`dev/linking.md` section 2, `dev/decl-count-flaky.txt`) depend on the number of symbols
the front end has created before the symbols a function's tie is decided on, modulo 64. Every symbol counts, used or
not. Weights, measured by inserting one declaration of each kind into `InputMapper.cpp` and reading how far
`InputMapper::Dispatch`'s window moves (`tools/declcount_probe.py` gives the window; a function declaration without
parameters is the unit, 1):

- 0: macros, `#pragma`, comments, a namespace (its opening, a `using`), access specifiers, a base-class list, default
  arguments, `__declspec`/alignment, a call or other use of something already declared.
- 1 each: a function declaration (plus 1 per parameter, named or not; `(void)` counts as a parameter, `...` does not),
  a variable (`extern`, defined, `static`, `const`; `extern int a, b;` is 2), a typedef, a forward class declaration,
  a class template declaration, a data member (bit-field, array alike), a member function declaration (plus its
  parameters), a friend, a member typedef, an enum (plus 1 per enumerator), a local variable, a string literal in a
  body. **A repetition counts again**: the second `class X;`, the second prototype of one function (with its
  parameters), the same typedef twice.
- A class definition is 7 before its members: its name, the implicit default constructor (1), copy constructor (2),
  assignment (2) and destructor (1). Declaring one of those four yourself adds nothing, except the destructor: a
  declared destructor adds 4, a virtual one 8. The first virtual function adds 3 on top of its own 1. A static data
  member is 2. A base class adds nothing beyond its own definition. A nested or anonymous struct/union is a class of
  its own (7 + members).
- A function body adds 1 (2 for a member function: `this`), plus its locals, labels, string literals and
  temporaries (a `for` with its counter added 3 beyond the counter, a `goto` with its label 3, a static local 2, a
  `std::string` temporary 3). So every inline function in a header and every function defined earlier in the unit
  moves the count by the number of its parameters and locals: adding a local to a function shifts all ties below
  it, and inside the function it can swap a commutative operation's operands (BuildSphereMesh 0x00555930: one
  more named local swapped the registers of an `addps`).
- Templates: an uninstantiated class template with two members is 4; each distinct instantiation a class needs is a
  class of its own (10 for a one-member template; `std::vector<T>` as a member of a new `T`: 26 to 33); using the
  same instantiation again adds nothing.

So the count before a function is the sum over its whole include closure and everything above it in the unit:
several thousand, of which parameters, implicit members and inline bodies are the larger part. No single header edit
is neutral except those in the 0 row.

Where the symbols are matters more than the total. A tie compares a few symbols; only declarations in front of the
first of them move it. Measured for the registered ties (`dev/decl-count-flaky.txt` has each one): for five of them
every k matches when the probes go after the unit's last `#include` (the symbols are those of header inline
functions that the function inlines: their parameters and locals), and `--at all-includes` then names the one
header: the window changes at that header's include and nowhere else. For the others the symbols are in the unit
(its own helpers and earlier functions).

A unit compiled with its project PCH is not the same count as the same text compiled without: with probes in front
of the `#include "PCH/..."` line daocheck finds no PCH and compiles the headers in line, and the window sits
elsewhere (the unit with its PCH behaves like the same text without it plus 6 declarations for CorePCH, 11 for GraphicsPCH, 18 for WorldPCH, 50 for GamePCH,
28 for AnimationPCH). `declcount_probe.py --at top` therefore inserts after the PCH line in such a unit. Ranges
recorded before 2026-12-08 as "--at top" for a PCH unit were measured without the PCH and do not give the distance
of the real unit from its window's edge.
## Inlining by branch count, return-block placement, calls merged after colouring (round tc16, 2026-12-08)

Gff4::Block::ShiftData 0x004DC930 (was NONMATCHING, 314 bytes), measured with about 150 forms of the function:
- Whether VC8 expands a destructor at a `delete` (the call-site heat rule above) follows the number of
  conditional branches above the statement **in the source function that holds it**, each `if`, early return and
  each `&&`/`||` operand counting once: `delete children` is expanded under two (one `if (...) return false;` and
  `if (children)`) and called under three; `delete kept` one level deeper is a call. A condition hidden in an inline
  helper (`if (!OffsetInRange(end, size)) return false;`) counts as one branch however many tests the helper has; the
  same tests written out (`if (end < 0 || end >= size)`) count two and the destructor becomes a call (the function
  shrinks by 30 to 38 bytes). The count does not carry through an inlined caller: a `__forceinline` body keeps its
  own count. `do { } while (false)` around the statement expands both.
- Where the `return false` block sits tells which function returned: the block is placed at the first `return false`
  of the outer function, and later failures (also those of an inlined helper) jump back to it. With all three range
  tests in one inline helper the block follows the last test; the exe has it after the first (`jb ok; xor al,al;
  jmp exit; ok:`), so the first test is the function's own `if (pos >= size) return false;`. Three tests and an
  expanded destructor cannot both come from one function (three branches), so the rest of ShiftData is an inline
  function of its own, with the end test through a range helper.
- One call block reached from two places can be two calls in the source, merged after register allocation: with
  one `kept->Insert(newKey, ...)` behind a `keep` flag, `kept` loses its register to the constant 0 inside the loop
  (reloaded at the call) and a named `newKey` takes the lower slot; with two calls (`Insert(key, ...)` and
  `Insert(key + delta, ...)`) `kept` has two uses, keeps edi, and `key` and the `key + delta` temporary share the
  slot the exe shares with the destructor's 8-byte temporary. An 8-byte temporary joins the last 4-byte slot of the
  frame, so which local it joins shows the order of the 4-byte locals.
- `if (a && b) X; else if (!a && c) Y; else Z;` (the second test repeats the first, negated) gives one Z block that
  both failures reach and keeps the `!a` arm out of line behind the function's `ret`; nested `if (a) { if (b) X; else
  Z; } else if (c) Y; else Z;` gives the same bytes with two registers swapped (ebx/ebp, 35 bytes), and one Z after
  the chain reached by `goto`/flags gives the blocks in line (13 bytes shorter).

Also measured this round, not committed:
- Geometry::NearestPointOnSegment (0x004EED50) tests eax after the call to 0x004D4EB0.
  Of the other twelve calls, eleven test al and one negates al. VC8 generates the same
  60 bytes without relocations for bool Vector3::Equals and the int comparison of the
  three coordinates of two Math::Vector4f points. The linker folds them. Using the
  latter (inferred name Geometry::SamePoint, address library fold 4985) matches all
  376 bytes of the caller. Subtracting b->v and a->v directly keeps the two movaps
  loads in GOG order. Two named __m128 temporaries reverse them.
- The seven original calls to `Geometry::FootOnSegment`, `PointWithinRadius2D` and `WithinRadius2D` all
  inspect AL even though the predicates set all of EAX. Returning `bool` preserves those instructions and
  removes the byte casts at the callers. The explicit `== true` in `SegmentMeetsCircle` keeps the
  `cmp al, 1` after the call at 0x004EB2FA. The other six sites use `test al, al`.
- At 0x004EB3B0, `Geometry::InCone2D` loads `facing` at entry, then `origin` and `point` after the angle
  checks. VC8 emits all 441 bytes with the existing `const Math::Vector4f *` parameters. Check all nine functions
  in Geometry.cpp together. The way the callees store SIMD results changes where the caller loads its arguments.
  - In `FootOnSegment`, scale the projection with `Vector3::Scale3` and assign the subtraction to `residual.v`.
    Construct the difference vector directly in both radius checks. The shared planar dot product keeps the
    SSE registers and the x87 load order in those checks.
  - In `SegmentMeetsCircle`, use the same two-element array of endpoint pointers for the offsets and the
    call to `FootOnSegment`. Keep the projection distance separate from the start distance. Reusing the start
    distance moved the two loads in `InCone2D` back to the prologue in the tested build.

- `FillLeafMeshVertices` (0x0052C8E0) can read both wind arrays directly if the LOD loop computes
  `leaves = geometry + lod` each iteration. Advancing a second pointer beside `lod` changes which
  register VC8 uses for the index. The four tangent frame reads still need their volatile qualifiers.

## Member objects with their own inline methods (round tc16, second pass, 2026-12-08)

Four store-order / reload aliases turned out to be the same mistake: a group of members written field by field in the
function, where the original had a member object with its own inline method. Measured with small units (game flags)
and then on the sites.

- **Whether a function stores to `*this` directly changes how every load through `this` is treated.** As long as the
  body has no direct store to a member (`member = x`, `member.field = x`, a `static __forceinline` helper taking
  members by reference, a struct assignment or `memcpy` into a member), VC8 does this:
  a member pointer that is tested and then used is tested in memory and loaded again (`cmp [esi+0x14],ebx; je; mov
  eax,[esi+0x14]`); the first float copy of a block loads its value before the member pointer (`fld [g]; mov
  ecx,[ebx+0x88]; fstp [ecx+0x10]`); and stores made by an inlined method of an object reached through a member
  pointer do not make the next statement load that pointer again (`fstp [eax+8]; mov dword ptr [eax+0x84],1`).
  One direct store anywhere in the function (before or after) turns all three off: register test, pointer first, a
  reload after every store. Not direct, so they keep the first behaviour: stores made inside an inline member function
  of a member object (`goal.Clear()`, `waterFogParameters.Set(v)`, a vector's inline `operator=`), and stores through
  a pointer or reference to a member. So when the exe shows these shapes in a function that plainly modifies its
  object, the modifications were methods of member objects. Look for the member object: the same run of members twice
  (MovementPath +0x30 and +0x60: position, direction, area id, 12 padding bytes each), "padding" ints that are a
  16-aligned struct's tail, a block that a getter hands out by address and size (ISceneInstance +0x24, 0x10 bytes).
  - MovementPath::Clear 0x00A62F30: `struct End { Pathfinding::Vector4f position, direction; int areaId; void
    Clear() { SetXYZ(position, 0, 0, 0); SetXYZ(direction, 0, 0, 0); areaId = -1; } } goal, start;` and then the plain
    `if (path != 0) { path->nextIndex = 0; path->Reset(); }` gives the in-memory test and the reload. Inside `Clear()`
    the vectors go through the plain inline `SetXYZ` (their own store group), which keeps `areaId` after the six
    float stores; written as `position.x = 0.0f; ...` the area id is hoisted between them (40 bytes).
  - ISceneInstance::UpdateSky 0x00538FA0: the two floats at +0x24 / +0x28 are the head of the block
    GetWaterFogParameters returns; set through `waterFogParameters.Set(atmosphere->v110)` they no longer count as a
    store to `*this`, and the fog override block comes out as the exe has it with no volatile read and no alias.
- **A colour or vector member assigned as a unit is a member object with an inline setter**, not three float
  members. AtmosphereSky's fog, sun and cloud colours (+0x00, +0x28, +0x68; SetDefaults stores each as b, g, r) are
  `AtmosphereSky::Rgb`; `atmosphere->sunColor.Set(&saved.r); atmosphere->m34 = intensity;` shares one load of
  `atmosphere` (the exe's `fstp [eax+0x30]; fld ...; fstp [eax+0x34]`), where three `atmosphere->m28 = ...` statements
  load it three times. The setter stores member by member (`r = rgb[0]; ...`): written as an index loop
  (`(&r)[i] = rgb[i]`) its stores go through a `float *` and the next statement loads the pointer again.
- **Store groups at offset 0** (adds to "Constructor store order" above): an inline member-wise setter on a member at
  offset 0 of the object a *local* pointer points to joins that pointer's group, so a following integer store is
  hoisted between its `fld` and `fstp`; the same setter reached through a pointer *loaded from a member* does not
  (UpdateSky's `atmosphere->fogColor.Set(...); atmosphere->dirty = 1;`). With a local pointer only a copy loop keeps
  the integer store behind the floats at offset 0 (an unrolled loop is its own group): CVirtualMachineCommands::SETATMOSPHERE_RGB 0x00664D60 copies the script's vector with `for (i < 3) (&target.r)[i] = (&color.x)[i];` in an
  inline helper, and `atmo->dirty = 1` after the switch stays last in all three cases (member-wise: the fog case, 11
  bytes; eight other setter shapes, by value, nested, with a dirty setter, the same). SETATMOSPHERE 0x00664A10's
  single floats keep their `fld; mov [dirty],1; fstp`.
- **Vector members copied with a bare `movaps` are the vector type whose inline `operator=` is `v = o.v`**
  (`Pathfinding::Vector4f`, misnamed: the camera code uses it too). Camera::VectorEase's `from`, `to` and `current` are
  of that type; `from = a; to = b; length = seconds; elapsed = 0; if (seconds > 0) { current = a; active = 1; } else
  { current = b; active = 0; }` is VectorEase::Start 0x0076EE00 as written: each assignment is its own store group,
  also the one at offset 0. An `__m128` or `Math::Vector4f` member assigned through `.v` is scheduled with the scalar
  stores around it (25 bytes).
- **A flag whose store is hoisted over one float copy only has external linkage.** `fld [eax+0x7c]; mov byte ptr
  [flag],0; fstp [saved]`: the store may not cross the load through `eax`, so the compiler thinks the pointer can
  reach the flag. A function-local `static` whose address is never taken cannot be reached and its store is hoisted
  to the top of the block (UpdateSky's capture flag 0x00C31881: as the namespace-scope global
  `Graphics::s_skyHoldCapture`, defined right before `g_fogOverrideEnabled` 0x00C31882, the block matches with plain
  statements; renamed in the address library, the alias is gone). 0x00C31880 beside it is only read, which shows
  nothing either way, and stays UpdateSky's local static.
- GFxFontDataCompactedGfx::Read 0x00961A10 (kept): with the read loop written in Read itself, the register pair of
  `Array[Size++]` follows the number of symbols declared before the loop with period 8 (right when 4 more than the
  natural body has), and `buf[i]` stays `[ecx+edi]` for every count from 0 to 71 and twelve loop forms: symbol
  numbering twice over, no source form.
- GFxCSSLexer::GetNextToken 0x009A8AC0 (kept): the plain quoted-string loop loads `prevColumn` once before the loop
  and stores it every pass, while `current.Length` beside it stays a memory add; a reference to `prevColumn` taken in
  another block, the token through a reference or pointer, `for`, `if/break` and swapped statements do not change
  that.
## What a caller knows about its callees: bodies, escapes and their traces (round tc16, 2026-12-08)

Five registered NONMATCHING functions came down to what VC8 knew about a callee when it compiled the caller. The
quick way to find out which fact the exe's caller had is to swap the callee for stubs in the unit and watch the caller:
no body, a leaf body, a body that stores its pointer argument in a global (the pointer escapes), a body that calls an
unknown function. Each answers one question (is the body seen at all, does the argument escape, are globals written).

- **An inline member the exe calls out of line still gives its body to the caller.** ObjectNodeEmitterSpriteLinked<T>::
  Fill 0x005850E0 / 0x00585940 calls SpriteParticle::GetPercentLifeElapsed 0x0053F380 and ParticleVertexStandard::
  SetParticleVertexStandard 0x00550650; both are in-class bodies in their headers. How to tell from the exe: the
  callee's copy lies among another object's functions (here ObjectNodeEmitter's and ObjectNodeEmitterSprite's, the first
  objects in link order that use it, where every use is expanded), and its only call sites are in a later object. What
  the body gives the out-of-line caller: (1) constant members of a temporary passed by const reference are stored once
  before the loop (`fld1; fst uv1.x; fst uv1.w; ...` ahead of the loop for four `Math::Vector4f(1.0f, v, flip, 1.0f)`
  arguments; each temporary then keeps its own slot for the whole loop, where named locals set up by hand had been
  standing in); (2) a member read that follows a nested call in argument order is made after it and shared
  (`e->F(.., &e->m, p->G(), ..)` loads `e` once after `G`; without G's body VC8 loads `e` before the nested call and
  spills it); (3) two calls of a member whose body reads no memory (`NextRingIndex(i)`) are merged into one. A
  `__declspec(noalias)` declaration is not the same as the body (Fill: 547 bytes off with it).
- **A local's stack slot depends on how long the compiler must keep it, not only on its reference count.** Fill's unused
  `Math::Sphere sphere;` sits in the middle of the frame (0xa4, below the call temporaries). With the constructor known
  not to keep `this` (a visible body, or `__declspec(noalias)`) the local is dead after its constructor and is packed at
  the top (0x154), shifting every temporary; with the plain out-of-line constructor it escapes, lives to the end of its
  scope and gets the exe's slot (any later call taking its address does the same). So a frame whose named locals are
  right but whose temporaries are all shifted by one object's size: look for a local whose callee is declared with more
  knowledge than the original had. Math::Sphere::Sphere() is plain again for this reason.
- **A loop variable stored at the latch and reloaded at the loop head** (`mov [esp+N],ebx` ... `jne top`, `top: mov
  ebx,[esp+N]`, the loop entered by a jump past the reload) is two variables that VC8 did not merge, and the order of
  the body's last statements decides it (Fill, all 24 orders of its four tail statements measured): with `current =
  nextIndex;` before `segment = nextSegment % divisor;` the copy is a store to current's home, with it after that
  statement the two share ebx and there is no store; `previousPosition = currentPosition;` before the copy puts the
  store after the vector's. With the copy before the two calls that precede the latch the store moves up to there.
  The loop form itself (`for`, `do`, `while`, one variable or two) changes nothing.
- **Declared and then assigned is not copy-constructed, for operand order.** `Vector3f previousPosition;
  previousPosition.simd = first->position;` and `Math::Vector4f previousPosition(first->position);` store the same
  bytes there, but the later `addps` of `up` and `previousPosition` loads the other operand first (the commutative
  order follows the symbols' order of creation, whatever the source's operand order or `F32vec4` / `_mm_add_ps`).
- **A parameter used as its own cursor keeps its register.** SQProgramBuilderXML2::ParseForce 0x00472F60 is
  `if (text == 0) text = wcstok(text, L" \t"); ... text = wcstok(0, L" \t");`: the known-null argument is pushed from
  the parameter's own register. Copied into a local first (`wchar_t *token = text;`), VC8 pushes another register it
  knows to be zero. The error code is a plain `items.push_back(3)`, whose temporary takes the dead parameter's slot.
- **Check both callers with the real callee visible.** CCArea::FindObjectIndexByX (0x0067CD00) only writes
  through its output pointer. Keeping the definition in the TU allows AddToObjectLists (0x00682450) to match.
  In GetNearestObjectsToLocation (0x00684DD0), placing `abs(offset)` in each direction branch lets VC8 reuse
  ESI for the element address. All 814 bytes match, with no need to make the output pointer escape.
- **Free-choice scratch registers go round eax, ecx, edx, skipping the busy ones.** AnimationManager::ListTreeClips
  0x0080ECF0: a value loaded into a scratch register and copied to a callee-saved one (`mov ecx,[m]; ...; mov esi,ecx;
  mov [x],ecx`, the member-wise `image.data = data;` with `data` used again after a call) takes one turn of that
  rotation; the form that loads it straight into esi (`image = Gff4::ImageView(data, size); buffer = image.data;`) does
  not, and every later pick is one step on (32 bytes of register names, exact size). When a function differs only by
  such a rotation from one point on, count the picks before that point: one value there was or was not a scratch
  temporary in the original.
- GASActionBuffer::Execute 0x0093DF70 (kept), what its 35 dead locals count: with them removed the body is 8 bytes
  off, and neither declarations in front of the function nor local function declarations inside it change that for
  any k from 0 to 63 (`tools/declcount_probe.py`, `--at before` and `--at line:N`). Only automatic variables in the
  function's outer scope do (35 to 37 match; the score steps at 7, 17, 23, 31, 35 and 38). So an operand order inside
  a function follows the function's own automatic symbols, the parameters and locals of the header inlines expanded
  ahead of the place included; the file's declaration count (see dev/linking.md) is a different counter. A function
  whose only difference is such an order, in a unit built on rewritten library headers, is waiting for the inline
  bodies ahead of it, not for a source form of its own.
- **The other side of the linkage rule: a global that only one translation unit touches may be a file-level
  `static`, and then a store to it cannot alias a load through a pointer.** The engine's random state 0x00C31994 is
  referenced 28 times in the exe, all between 0x0053DEF1 and 0x00541157 (the emitter unit). SpawnSplat 0x005405E0
  steps it (`mov eax,[state]; imul eax,eax,0x343fd; mov edi,[ecx+0x310]; add eax,0x269ec3; mov [state],eax`): with
  an extern `g_randomState` the `this->emitterBlueprint` load is scheduled before the `imul` (it must stay ahead of a
  store it might alias), with `static unsigned int` at file level it comes after it as in the exe and the
  `__restrict` copy of `this` is not needed. A local static of an inline generator behaves like the extern (its
  COMDAT has external linkage). Check the exe's cross-references of a global before choosing its linkage: one
  contiguous code range means one unit. The fix waits for that unit to be one file again (the state is used from
  AgeMapKey.cpp, ObjectNodeEmitter.cpp and SpawnVolumeSphere.cpp; five other files only carry an unused `extern`).
## What five registered hacks stood for (round tc17, 2026-12-08)

Each was a trick that steered one instruction; the plain source was a different shape of the same statement.

- **A product kept in two steps is a named value used twice.** BuildSphereMesh 0x00555930 computes the index count as
  `add eax,eax; lea eax,[eax+eax*2]` (times 2, then times 3). Every single expression (`nv * 6`, `nv * 2 * 3`, a named
  `triangleCount` used once, sums, shifts, inline helpers) is folded to times 6 and comes out `lea` then `add`. With
  `int triangleCount = nv * 2;` used in two places (`*outIndexCount = triangleCount * 3;` and
  `new unsigned short[triangleCount * 3]`) the count stays a value of its own and the two `* 3` are merged afterwards.
  So a constant multiplication the exe does in two steps points at a named intermediate with more than one use,
  not at a wrapper type. (The ring loop there is a plain `for`: as a hand-rotated `if (0 < rings) do { } while`
  it has another number of compiler temporaries, which flips an x87 operand order further down, see "x87 operand order".)
- **A loop that keeps a member counter in memory has the shape of its neighbours.** GFxCSSLexer::GetNextToken
  0x009A8AC0 / 0x009A8DB0: `++prevColumn; ++p; while (p != end && *p != '"') { ++current.Length; ++prevColumn; ++p; }`
  loads `prevColumn` once and stores it every pass (the increment in front of the loop makes its value known). Written
  like the whitespace loop above it, `do { ++prevColumn; ++p; if (p == end || *p == '"') break; ++current.Length; }
  while (1);`, there is one increment statement, VC8 copies it to the loop's bottom itself and both copies stay
  `add [mem],1`. Before taking a pointer or reference to force a memory operand, write the loop the way the same
  function writes its other loops.
- **A register-to-register copy of a loop bound is a second read of the same member.** ListenerList::Add 0x00440390
  scans its vector twice; the second loop reloads the start but takes its end from the first loop's register through
  `mov ecx,edx`. That is two plain loops, each with its own `begin()` and `end()`: the second `end()` is known to
  equal the first (nothing was stored in between), so its value is copied, while the start register was advanced and
  must be loaded again. One `end` variable shared by both loops gives no copy; a named copy of it is propagated away.
- **How many conditions stand above a call decides whether a library member is expanded** (adds to "Inlining by
  branch count"): `if (RawFirst() && index < size()) erase(...)` calls `vector::erase` out of line for a 20-byte
  element, `if (index < size()) erase(...)` expands it, and both compile to the same tests (`size()` already tests the
  unset start, so the first test is folded). ECDynArray<Conversation::Participant>::RemoveAt 0x007F0E80 expands it;
  the header's body now has the one condition and every other instance (48 units) is unchanged. When the exe expands
  a member that our build calls, count the `&&` operands above the call before writing the member out by hand, and
  drop a test the callee's own inline code already makes.
- **A buffer the function frees with a null test at its end is a local container.** GFxFontDataCompactedGfx::Read
  0x00961A10 allocates 4096 bytes before it sizes the font's own vector and ends with `test edi,edi; je; push edi;
  call free`: a `GPodVector<UByte> buf(4096)` (constructor, then the destructor's `if (Array)`), not a raw pointer
  with a hand-written test. It also explains the element read `[edi+ecx]`: the array pointer is a member the
  function only reaches through inline accessors, so it becomes a symbol after the loop index and is the base; a
  plain `UByte *buf` local is older than the index and gives `[ecx+edi]` in every form. The remaining register pair
  (`Array` and `Size` of the destination inside `push_back`) follows the number of named locals ahead of it with
  period 8; the body that matches names the chunk size and the remainder (`int bufSize = buf.capacity();`,
  `int remaining = dataSize - total; int count = remaining > bufSize ? bufSize : remaining;`).
- **Fesl base64 append, 0x00420510.** The helper has one caller, `TxnPacket::FormatDebugString`, in the same file.
  With file-local linkage, VC8 loads the input before `strlen` and gives the two decoded bytes the original output
  argument slot. In the three-byte loop, name the second input byte just before encoding the second character and
  the third byte just before encoding the third character. Read the other operand from the input at each step.
  In the tested loop, spelling out both subscripts in each call changes 11 bytes from +0x16e. With the named
  bytes the helper matches all 610 bytes and all 18 references without a volatile input read or a dummy test.
- SpawnSplat 0x005405E0 still has a registered workaround. In this round, removing the phantom branch exchanged
  the slots for `sine` and `cosine`. Reading the row axis back from the column axis changed float staging.

## Callee bodies the unit really saw, overlays that pinned an order, bool tests (round tc17, 2026-12-08)

One registered NONMATCHING function matched from plainer source than it had and two more have their cause found (one
waits for a fold in the address library, one for two callers of a header inline to be rewritten); in each the hack
or the recorded explanation was standing in for something simpler.

- **A read of an address-taken local survives a call whose body the unit sees.** SpeedTreeForest::
  GrowBoundsByInstance 0x00532120: the exe's `addps xmm0,[sphere centre]` after `Vector3::Normalized(&dir, &delta)`
  is the second read of `sphere.center`, folded as a memory operand; with Normalized only declared the call may have
  changed the sphere, so VC8 loads it again into a register before the argument pushes (3 bytes longer). The recorded
  explanation (the sphere must not count as escaped: `Sphere()` declared noalias) needed the same knowledge of
  `Sphere()`, `Set` and `operator=` at once (each alone changes nothing), and those are three ordinary functions of
  another unit. The callee that mattered is the one between the two reads: 0x00451A30 lies among ShadowMaps'
  functions in the GOG build and elsewhere in the EA build, so it is a header inline called out of line, and its
  callers see the body (it writes only through `out`). One body in `Math/Vector3f.h` (both pointer forms, plain
  `inline`, the per-unit copies deleted) was measured over the header's 221 includers: VC8 calls it out of line
  everywhere by itself and every function keeps its status except CCCreature::PushAside 0x006AC0A0 (its locals are
  shaped for a hidden callee: 37 bytes, best visible-body form 18, the frame 0x10 larger) and Pathfinder::
  CanWalkStraight 0x00A4BB80 (two loads swap, 4 bytes). Until those two are rewritten the header keeps the
  declarations, the seven older unit copies stay and GrowBoundsByInstance stays registered. So when a
  function seems to need several callees declared
  with more knowledge than their unit could give, look at the calls between the two accesses that differ and check
  each callee's kind (GOG against EA address of its neighbours) before anything else.
- **An overlay struct of locals pins the slot order, also where VC8 would have chosen the exe's.**
  CutscenePlayer::~CutscenePlayer 0x007E10A0 (2 bytes: two one-reference temporaries in swapped slots, recorded as
  an unstable tie): with the `CutscenePlayerDtorVectors` / `VectorResults` overlays replaced by twelve block-scoped
  locals and three call results, every form tried gives the exe's slots (block scope or function scope, three
  declaration orders). The ties among equal reference counts are VC8's own, but they are a function of the real
  locals; an overlay changes the counts (one object, many references). The slot order also showed the type: the
  3-vectors must be 16-byte objects (`Math::Vector4f`); as 12-byte `Vector3` locals the function is 1248 bytes off,
  as `__declspec(align(16)) Vector3` 422, and any single one of them as `Vector3` 10 to 1153, because size enters
  the order. So the objects the 3-vector functions (`CopyXYZ`, `Equals`, `RotateVector`, `ToAngle`) work on here are
  16 bytes; our 12-byte `Vector3` parameter types need a cast at each such call until the vector types are settled.
  Remove all of a function's overlays together before recording a slot tie.
- **`bool f() { return a && b && c && d; }` returns through `mov eax,1` / `xor eax,eax`.** A callee that sets the
  full register while every caller tests `al` is a plain `bool` function, not an `int` one with a cast at each
  caller: Gff4::ImageView::HasGff4Header 0x00A38EA0 (seven callers, five casts gone).
- **One body among a unit's ordinary functions, other units' callers that behave as callers of an inline.**
  0x00A38EA0 sits between AnimClip's functions in both builds and is an ordinary function there: AnimClip's two
  callers keep values in ecx/edx across the call (`xor dl,dl; call`), which VC8 does only for a non-inline body
  compiled earlier in the unit (an in-class or `inline __declspec(noinline)` body in the header loses both, 136 and
  more bytes). It is also byte for byte the validity test the other units expand in line (`ImageView::IsValid`), and
  the callers outside the animation library behave as callers of that inline: written with `IsValid()` (plain
  in-class inline) AnimationManager::ListTreeClips 0x0080ECF0, GetTree 0x0080F980, LoadModuleResources 0x005FCE80
  and LOADCUTSCENE 0x0066D230 are all 0 bytes off, VC8 choosing by itself to call it where the exe calls and to
  expand it at ListTreeClips' first test; only the call target's name differs. AnimBase::CacheClipGad 0x00A60010,
  in the library, is 97 bytes off that way: it calls the ordinary function. So two source functions with one body
  were folded by the linker. One exe address has one name here, so until the address library records the fold the
  outside callers keep calling the declared-only function and ListTreeClips stays registered (32 bytes: with the
  body hidden the converted buffer needs a named copy across the call, which VC8 splits into `mov ecx,[m]; mov
  [x],ecx; mov esi,ecx`, or one more turn of the scratch-register rotation for a whole-struct assignment). A
  private copy of the body in the caller's unit makes it match and is not a fix: two definitions of one function.
- **Where the failure block of a two-part test sits.** `bool valid = a && f(); if (!valid) { cleanup; return false;
  }` keeps the block in line right after the test (success jumps over it, later failures jump back into its tail);
  `if (!a || !f()) { cleanup; return false; }`, the same test in an empty-then `if/else` and a `do { if (ok) break;
  ... } while (false)` move the block out of line to the next break in the code (259 bytes in ListTreeClips, measured
  with the callee's body visible); reusing the function's `result` for the flag is the same as the named bool.
- Reusing one vertex index across all three passes in `ObjectNodeMeshBlueprint::ApplyMorph` restores
  the merge cursors at 0x50 and 0x5c. Each mesh needs its own previous-position array. Sharing that
  array shortens the 2,717-byte body to 2,688 bytes. Reading the selected duplicate flag into a
  local `const unsigned char` before the test reduces the difference from 65 bytes to 46. The
  remaining range check and instruction ordering differences are recorded in `dev/nonmatching.tsv`.
- Measured, not solved: ObjectNodeMeshBlueprint::ApplyMorph 0x0057D940's first duplicate-flag loop written plainly
  in the function is the exe's size only when the last flag read comes before the w copy, and 16 bytes shorter in
  the exe's statement order, because VC8 then carries the array's count and data in ecx/edx over the back edge;
  the exe never has them in a register. ObjectNodeEmitterMesh::Update 0x00583F80 did not need its named `float
  zero` (2 bytes better without it); its two swapped x87 adds are not a symbol-number tie: `[p+0x20]` is still a
  load through an add node at the last sort and so always precedes the scalar, whatever `p`'s number.
- When testing a header change through an overlay include directory: a header that is part of the unit's
  precompiled header is taken from the PCH, not from the overlay; edit the header itself for such a unit.

## Growing a FaceFX array: a local storage object and three swaps (round tc18, 2026-12-08)

FaceFX's word-array Reserve / PushBack (FxArray<unsigned int>::Reserve 0x00A10B20, FxArray<FxClass *>::PushBack
0x00A0E430) and the pose array's Serialize (FxArray<FxMasterBonePose>::Serialize 0x00A18AD0) grow an array through a
temporary of the array's own storage type, not through separate locals:
- The shape: a local `FxArrayStorage<T> temp;` filled member by member (`temp.data` allocated or 0, `temp.capacity`,
  `temp.count`), elements copied in a loop that counts on `temp.count` itself (`for (temp.count = 0; temp.count <
  array.count; ++temp.count)`), then `FxSwap(array.data, temp.data); FxSwap(array.capacity, temp.capacity);
  FxSwap(array.count, temp.count);` and `FxFree(temp.data, temp.capacity * sizeof(T))` for the swapped-out block.
- What it gives: the destination `temp.data + temp.count` is formed again each pass (`lea edx,[eax+ecx*4]`, no
  strength-reduced pointer), the counter's register is stored straight into the array's count after the loop, the
  old data and capacity are read just before their slots are overwritten (`mov edx,[esi]; mov [esi],eax; mov
  eax,[esi+4]; mov [esi+4],edi; mov [esi+8],ecx`), and the new capacity known from the storage constructor is
  reused from a register or a spill instead of being reloaded from the temporary.
- The same body with separate locals (`T *storage; unsigned i;`) strength-reduces the destination (`add edx,4`) and
  orders the stores differently; an anonymous struct, a barrier and volatile stores had been standing in for the
  storage object. In the pose Serialize, a count stored into the temporary before the swaps (`replacement.count =
  length;`) gives the exe's `count = length` store, and the element pointer formed inside the loop
  (`replacement.data + i`) gives the load of the data pointer after the loop guard.
- The storage constructor takes the length by value: the exe's copy of the length into a register (spilled across
  the loop and stored as the new capacity) comes from the inlined by-value parameter; a `const unsigned &` length
  parameter reloads it from the caller's variable instead (FxArray<FxArchive::NameEntry>::PushBack 0x00A0EB00 matches
  with a by-value length constructor). Kept: FxArray<FxArchive::NameEntry>::Serialize 0x00A0ECA0 in this plain form
  is 2 bytes off (its load loop's guard is `test eax,eax` where the exe compares with the zero register, `cmp
  eax,ebp`; the pose Serialize of the same shape gets the `cmp`), so its 3-argument constructor stays.

## Round tc18 (2026-12-08): one plain rewrite, and what four kept hacks hang on

- **A conditional on narrow members: `if`/`else`, not a ternary.** MaterialPass::AssignParameterRegisters 0x005043B0:
  `unsigned n = vertex ? p->vertexRegisterCount : p->pixelRegisterCount;` (unsigned short members) joins the two
  `movzx` in a 16-bit value and widens it again after the join (`movzx eax,word ..; movzx edi,ax`); written
  `if (vertex) n = p->vertexRegisterCount; else n = p->pixelRegisterCount;` each arm loads straight into the 32-bit
  variable, as the exe does. With that, `parameters->InlineSize()`, `(*parameters)[i]` and `unsigned first = *offset;
  *offset = first + n;` ahead of the store of `first`, the function matches as written. Its volatile parameter,
  volatile count, `_ReadBarrier` and hand-expanded checked access were standing in for plain register pressure: with
  four callee-saved registers busy (index, element, the bool, the register count) the count gets a stack slot and is
  stored on both arms of the size ternary, and the array pointer shares a register with the register count and is
  loaded again from its argument slot after the virtual call. When a small loop is held together by volatiles, write
  the plain loop first and vary its small conditional forms before anything else.
- **What an unused or address-taken local leaves behind** (measured on MaterialPass::BuildConstantRanges 0x00504F10,
  plain body). An unused local object gets no frame bytes, whatever its constructor (none, empty, empty with an
  empty destructor). A reference bound to a variable, the variable passed by const reference or by address to an
  inline function, and a local object that stores its address and is used only through inline members all leave it a
  register candidate: after inlining nothing is left of the address. A call in unreachable code is different:
  `if (false) f(&x);` emits nothing but `x` stays address-taken, so every read of it is a memory operand
  (`cmp byte ptr [x],0` at each test) and it is loaded again after every call. So a parameter the exe never holds in a
  register although one is free was address-taken in code that left no instruction. BuildConstantRanges keeps its
  hacks: such an escape of `vertex` gives the exe's byte registers for the two flags after it but not the float
  flag's reload in the switch arms, nor the 8 unused frame bytes.
- **Which of buffer and index is the SIB base can be a tie between a temporary and a named symbol.**
  GASActionBuffer::Execute 0x0093DF70 reads 16-bit values as `Buffer[i] | (Buffer[i + 1] << 8)`. Where the index is
  stepped by constants between the reads (`i += 2; ... i += 1;`, `Buffer[curpc++]`), VC8 rewrites the addresses
  relative to the stepped index, and the high byte's address is formed late from a compiler temporary that holds the
  buffer pointer plus the named index. The operand with the larger key is the base: 64 * (temporary number mod 1024)
  for the temporary, 32 * symbol number (mod 65536) for the named index; the low byte keeps the early named-against-
  named order. A function's own named symbols are numbered while its text is first read, in blocks of 32 that
  alternate with the blocks the other record kinds take, so an index's number follows everything in the function's
  text above it (symbols, call targets, literals); inline expansions come afterwards and move only the temporaries'
  numbers. Execute's four differing bytes are four such high-byte loads (the exe has `[ebx+eax+1]`, buffer first), and
  its dead locals move index and temporary across each other with a margin of 3 symbols. No rewrite of the read
  itself decides it; the natural locals the function could still gain (a dead `int i = pc; i += 2;` in one case, a
  named copy of `curpc`) do not reach the window. Kept.
- **CCModule::ReadCifAreaLists, 0x006048B0.** In the outer `ReadAreaList`, load the low 16 bits of the field type
  into an unsigned int, then load `reader.image->dataOffset` into a separate unsigned int. Set `out.base` to
  `reader.image->Bytes() + dataOffset + offset` before assigning the image, size and type. Keep the inner read
  through `Gff4::ReadListField`. With the outer helper forced inline, the ordinary `k < ListCount(names)` loop
  matches all 1,397 bytes and all 49 references. Both the identical-arm comparison and the dead loop exit can go.
  The following observations explain why the earlier versions differed.
  (1) *One more scratch-register pick.* `*(int *)(reader.dataPtr + field->offset)` reads the offset inside the address
  expression; `reader.dataPtr + Gff4::GetFieldOffset(field)` (or a named local for the offset) makes the offset a value
  of its own, which takes one turn of the eax, ecx, edx rotation. The exe's second list read has that extra turn
  (`mov ecx,[eax+8]; mov edx,[item.dataPtr]; mov edx,[edx+ecx]`), and every scratch pick after it follows.
  (2) *A struct member read in the body is an early symbol, one read only by inline code a late one.* With
  `if (item.dataPtr)` in the loop body the piece `item.dataPtr` is numbered when the body is read, long before the
  inline read's offset, and the offset becomes the SIB base (`[ecx+edx]`); with the test in an inline predicate the
  piece is numbered after all inlining and is the base, as in the exe (`[edx+ecx]`). The first read's reader is only
  ever touched by inline code and has the exe's order either way.
  (3) *A constant is one register candidate for all its uses, the compiler's own included.* The -1 of the exception
  state stores (`mov [esp+N],esi`) and the -1 of the source (`idx != -1`, `elementType = -1`) are one candidate. Its
  benefit counts stores (one block weight each) and not compares; with a positive benefit it takes a callee-saved
  register for its whole range, here from the first state store through both loops, which leaves the inner loops no
  register for 0. In the exe the same constant stops at the first list read (later uses are immediates) and 0 takes
  its register from there on. The plain form (both reads through one inline function returning `ListReader(...)` by
  value from each arm, a plain inner loop) reproduces every byte of the exe but four once the -1 is put off, and
  differs by 437 bytes as compiled; twelve statement orders, 24 argument orders, the out-pointer body, other element
  accessors and loop forms do not change the decision.

## Barriers that stood for a store's place, a reused name, a second test (round tc19, 2026-12-08)

All of a unit's `_ReadWriteBarrier` / `volatile` sites were removed together and then one function at a time; four
matched again from plain source:
- **One store after an `if` without `else` is tail-duplicated; a store in each arm is merged.** `unsigned v =
  f->typeWord; if ((v & 0xffff) == 0xffff) v = *(unsigned *)(data + f->offset); *out = v;` copies the store into
  both paths (9 bytes longer); `if (...) *out = <read>; else *out = f->typeWord;` gives the exe's single shared
  `mov [eax],edx` after the join (StructReader::GetFieldTypeWord 0x004D52B0).
- **The reverse: two constant stores kept as branches after one accessor call are two calls.** `unsigned *st =
  attr.GetValueAddress(); if (b) *st = 1; else *st = 2;` is if-converted (`neg; sbb; add`); `if (b)
  *attr.GetValueAddress() = 1; else *attr.GetValueAddress() = 2;` (out-of-line accessor) has the call hoisted above
  the branch and the two `mov dword ptr [eax],n` kept in their arms (WorldMap::StartTravelling 0x00700990).
- **A member store that the exe keeps ahead of a virtual call's vtable load can be a name reused for a second role.**
  `Entry *e = *map.Find(key); if (e) return e; ... listed = e = Pop() / Create(); e->Reset(); e->key = key;
  e->Load();` lets VC8 hoist `e`'s vtable load above the key store; with a fresh `Entry *entry` for the pop/create
  path (and `entry` pushed, inserted and returned) the store stays first (TwoDimArrayCache::GetEntry 0x004E1140).
- **`delete p` already tests p.** A hand-written `if (e->obj != 0) delete e->obj;` inside a range walk changes the
  loop's shape (290 bytes); `for (Entry *e = first; e < last; ++e) delete e->obj;` with `first`/`last` declared as
  the real pointer type for `GetFirstAndLast(&first, &last)` matches (SpellRimSlots::ReleaseAll 0x00706C00; the
  volatile `unsigned` start and the casts gone).
Measured and kept (best plain score): the child-list loops of ModelHierarchyReader (`int offset = entry[1];
barrier; ChildRef(list.block, list.imageSize, offset, type)`): without the barrier the offset and block loads or
their registers swap (ReadSnaptoPoint / UsePoint / Bone / EmitterTarget 4 bytes, AgeMaps 12, Crust 12, Terrain 8);
no named offset, a GenericRef filled member by member, a by-value entry copy, a by-value ref from the constructor,
constructors taking the list by reference or value and the entry, and a plain-inline instead of `__forceinline`
constructor move it. PHYLoader's `count = list ? *list : 0` before the loop guard (ReadPHYCollisionObject 8):
ternary, `if/else`, `Count()` and `count = 0; if (list)` all thread the zero arm to the exit (the purge-loop family
above). XMLToGff4Converter::ReadXMLModelNodes 0x005A62B0: the barriers keep four identical `ReadXMLNamedNode` /
`ReadXMLNodeTerrain` call arms from being tail-merged (997 bytes without); the exe's distinct call sites suggest
distinct functions folded by the linker, which needs the folds in the address library first.

## Forced barriers and volatiles in the middleware units (round tc19, 2026-12-08)

What the `_ReadWriteBarrier` / `_WriteBarrier` calls and one-site volatile casts in FaceFX, DirtySDK, Fesl and the LCD
wrapper stood for, by shape:
- **A FaceFX array replaced after loading: three `FxSwap`s, the temporary's count set first.** The Serialize bodies
  that loaded into a temporary array and then stored `data` through two write barriers (FxArray<T>::Serialize for
  FxAnimGroup, FxAnimCurve, FxAnimBoneWeight, FxAnim, FxBone, FxAnimCurve::Key, FxCompiledFaceGraphNode,
  FxFaceGraphNodeLink, FxFaceGraphNodeUserProperty, FxPhonemeMap::Record, FxName) are `pending.count = length;
  FxSwap(data, pending.data); FxSwap(capacity, pending.capacity); FxSwap(count, pending.count);`. `FxSwap` loads the
  array's own field before the temporary's (`mov ecx,[edi]; mov edx,[esp+N]`); a hand-written swap that reads the
  temporary first needs the barrier. The same holds for a PushBack's `++replacement.count;` before the swaps
  (FxArray<FxCompiledFaceGraphLink>::PushBack 0x00A1ACD0) and for Reserve and copy-assignment (`FxArray local(source);`
  then the three swaps, FxArray<FxString>::operator= 0x00A13A90).
- **Releasing a FaceFX array is a swap with an empty one.** `old = data; data = 0; n = capacity; capacity = 0; count =
  0; FxFree(old, n * size)` (the data store comes before the capacity load, which a plain sequence reorders) is
  `FxArray<T> empty; FxSwap(a.data, empty.data); FxSwap(a.capacity, empty.capacity); FxSwap(a.count, empty.count);`
  where the unit has an inline `~FxArray<T>`, or a `FxArrayStorage<T> old` zeroed member by member, the three swaps,
  the element destructor loop and `FxFree(old.data, old.capacity * sizeof(T))` where it has not (FxFaceGraph::Clear /
  Relink / RebuildNodeGroups, DiscardObjects, ClassVersions::Clear, the FxName intern table's Clear, FxHashTable::
  Clear, SetActor, the class and archive registries' teardown, FxMasterBoneList's loader). An existing inline
  `Clear()` with that body is called as such (`node->nodes.Clear()`). Where the exe keeps the array's address in its
  own register, name it by reference first (`FxArray<float> &params = link.params;`).
- **FxString's lazy 16-byte buffer is a swap with a fresh buffer**: `if (!s.buf.data) { FxArrayBase<char> buffer(16u);
  s.buf.Swap(buffer); }` (the inline destructor frees the old block), or the inline `c_str()` itself (FxString
  operator== 0x00A08DE0). Written as stores, the `length = 0` store needs a volatile.
- **A find loop as its own inline function keeps the caller's later member load.** FxArchive::AddObject 0x00A0E590:
  with the search over `directory->objects` in a `static inline` helper, `directory` is loaded again for the append
  (`mov ecx,[ebx+0x28]`), where the loop written in place merges the two loads; `object == data[i]` gives `cmp
  ebp,[edx]` and the reverse order `cmp [edx],ebp`.
- **A delete helper keeps the cleared pointer's store ahead of the next member load**: `template <class T> inline void
  FxDelete(T *&p) { if (p) p->~T(); FxFree(p, sizeof(T)); p = 0; }` (FxArchive::Close 0x00A0FD00); written in place,
  the `p = 0` store sinks below the next member load.
- **An address-taken local still in scope at the last call blocks the tail call.** ProtoUdpUpdate 0x0044F690 ends
  with `call NetCritLeave; add esp,4` where the plain body ends with `jmp NetCritLeave`: the `int len` whose address
  goes to SocketRecvfrom is declared at function scope (it lives to the end), not in the loop body. A barrier after
  the last call had stood in for that.
- **A char compared in memory and loaded again after a pointer store** (`cmp byte ptr [eax],0x2f; mov [p],eax; ...;
  mov cl,[eax]`) where `p` lives in memory (its address is passed elsewhere): the test reads ahead of the increment,
  `depth += (p[1] == '/') ? -1 : 1; ++p;` (XmlSkip 0x0044FB60); `++p` first lets VC8 reuse the loaded byte.
- **A float result rounded on both arms** (`fld [arg]; fstp [esp]; fld [esp]` on the fallback arm, as after `atof`) is
  one conversion of a conditional: `return static_cast<float>(value ? atof(value) : fallback);`
  (Fesl::TagFieldReader 0x00425E50).
- **A named pointer to a member struct keeps earlier stores above a later load through it**: LockerApiSortDirectory
  0x00A1D9D0 stores `sort`/`direction` and only then reloads the count, with `LockerDirectory *directory =
  &ref->directory; MergeSort(..., directory->numFiles, ...)`; read through `ref` the count is loaded before the stores.
  Likewise a callback slot reached through `TelemCallback *cb = &ring->callbacks[1];` keeps the flag store before the
  callback load (TelemApiRingPop 0x004455C0, as the push function in the same unit is written).
- **Interleaved zero stores to two runs of members** (+0x308, +0x318, +0x30C, +0x31C, ...) are one loop over two
  4-element arrays, fully unrolled: `for (int i = 0; i < 4; ++i) { a[i] = 0; b[i] = 0; }` (CEzLcd::Initialize
  0x00897C80, which also stores its pointer argument before the int one).
Kept (plain forms measured, best score): FxCompiledFaceGraph::~FxCompiledFaceGraph 0x00A1C310 (28: the exe reads all
three fields before it builds the temporary; the swap stores the temporary after each read, 38);
FxArray<FxUnknown_00A09060::Entry>::Remove 0x00A09160 (the entry copy as copy-and-swap is not expanded inline; 11 for
plain stores); FxName::operator==(const char *) 0x00A08FE0 (5: the argument is loaded before the slot dereference);
FxFaceGraphNodeUserProperty::SetStringProperty 0x00A13350 (FxString::operator= 0x00A08CF0 has one call in the exe and
is expanded here, an inline member; as an in-class inline VC8 tail-calls it, 19); FxAnim::Serialize 0x00A0D330 (44:
`this` of InsertKeys formed between the argument pushes; seven loop forms); FxList::PushBack 0x00A0A320 (21: the value
and the predecessor are loaded before the null test of the new node; a node constructor or a by-value helper load
them inside); FxArray<NameEntry>::Serialize 0x00A0ECA0 and the ClassVersion copy (the header constructors' volatiles,
2 and 261); DirtySDK's MD5 block reads (1696), ds_strnzcat (17, jump threading of the bound test), SocketNtohl (36),
the receive-thread flag `running` (a volatile member form is 9 bytes off in SocketCreate), SocketTranslateAddress (6,
`and` operand order), SocketGetLocalAddress (459), TagFieldReserve (156), NetLibDestroy's busy-wait (53, a genuine
cross-thread counter); Fesl's TagArchive readers (143..187: a plain inline reader is not expanded, the forceinline one
merges the position loads), member-callback thunk 0x00431FA0 (17) and the cast-heavy readers; AMD's GPU count read
(10 and 5).

## What forced volatiles and barriers stood for: accessors, exits, exception specifications (round tc19, 2026-12-08)

Measured by removing a function's `volatile` / `_ReadWriteBarrier` sites together and then varying the plain source.
- **A dead zero store before the call of a function that returns a class by value is the result-object flag**, and VC8
  emits it only when the function has no exception specification. `ItemMove ItemPossessor::RemoveItemFromItsLocation(
  CCItem *, int) { return ItemLocation::RemoveItemFromItsLocation(item, count); }` (0x00763040; `ItemMove` has a
  destructor) stores `mov dword ptr [esp+N], 0` into its own 4-byte local before the call; declared `throw()` or
  `__declspec(nothrow)` the store and the local disappear. An unexplained `push ecx` frame with one zero store in such
  a forwarding function: look at the exception specification before adding a local.
- **A float initialised to a constant and loaded from its slot at every exit is one return at the end.** AnimBase::
  GetWeight 0x00A5EFA0 (`fldz; fstp [r]` at entry, `fld [r]` before each `ret`): nested `if`s and a single `return
  result;`; with early `return result;` statements VC8 propagates the constant into those exits.
- **Hand-written element access is usually the class's own accessor.** Ranges written out (`first ? last - first :
  0`, `RawFirst() + i`, a pointer into the data, a local accessor struct) needed barriers to get the exe's loads;
  the real accessor of the real element type gives them: `(*v)[i]` on the attribute's `ECDynArray<CCCreature *>`
  (CCParty::GetCommonEffectFlags 0x0062FFC0, read twice: test, then use), `s_defaultProperties[row]`
  (CreatureProperties::LoadDefinitions 0x007964F0), `*walkPatches.At(idx)` (CCPlaceable::UnstampTrapPatch 0x0074E640,
  as ApplyWalkPatch). An element read whose value is unused still leaves the operator's count computation behind
  (`mov ecx,[v+4]; test ecx,ecx; je; mov eax,[v+8]; sub eax,ecx; sar eax,2` and nothing using eax): EffectsHolder::
  CollectMatchingEffects 0x00A64D10 is `for (i < v->size()) (*v)[i];` on an `ECDynArray<CGameEffect *>`.
- **A count tested as 16 bits after the join of its null test** (`test ax,ax` on the joined value, `movzx` after) is
  a named 32-bit count copied into an `unsigned short`: `unsigned int length = InlineSize(); unsigned short n =
  length; for (unsigned short i = 0; i < n; ++i)` (CreatureProperties::ClearAllModified 0x00795DA0). Casting
  `Count()` or `InlineSize()` to 16 bits directly truncates inside the arm.
- **One pointer local reloaded from a spill after a call can be two locals.** CCItem::ApplyLastOnHitPropertyVfx
  0x00759880: the property-array pointer is reloaded from its slot after the powers read; that is VC8 spilling the
  long-lived pointer around a second local (`ECDynArray<...> *powers = propertyPowers.GetValueAddress();`), not one
  variable reassigned and restored.
- **A self alias of `this` with a barrier and a hand-rotated `do/while`** was a plain `for (unsigned i = 0; i < count;
  ++i)` over a named count, members through `this` (CCItem::BuildOnHitEvents 0x00757FC0); `i < arr->InlineSize()` in
  the condition reads the count again each pass.
- **`fabs` of a `float` is the float overload.** `turnAttack = fabs(delta) <= 45.0f;` gives the exe's `fabs; fstp [m];
  fld [m]; fcomp [45.0]`; a named `float magnitude = (float)fabs((double)delta)` compares the constant first
  (CSSubActionHandler::AttackPrepare 0x007A6150).
- **GFF reads with plain default arguments.** `unsigned int v = block->GetUInt16(0x41cd, 0); *state.GetValueAddress() =
  v;` and the same for the next field: the by-reference default temporaries share one slot by themselves and the
  store lands after the next call's pushes (ArmyInfo::ReadFromSave 0x006FD0B0; a reused `void *` slot, a `register
  int zero` and a volatile store pointer had stood in).
- A vector member assigned with a bare `movaps`, after which the exe loads the next member only behind the store, is
  consistent with `Pathfinding::Vector4f` and its inline assignment operator. In LeanController::Update (0x00A6DEE0),
  assigning the heading through that operator removes the barrier. Calling `floor(milliradians)` with the float
  argument also restores both x87 operand orders without volatile reads of the direction components.
Kept after plain forms were measured (best plain score, what differs): FacialAnimationManager::GetAnimDuration
0x0084E3F0 (140: the then-arm's duration is stored into the slot of the compared end time and reloaded before the
join store; named local, `GetDuration()`, max-shaped ternaries 140-184); CProjectile::BeginCessation 0x007E6B40 (37:
the clamp's two arms join through a stack temporary before the member store); CreaturePropertyAttribute's Formula_*
0x0079CB30-0x0079CF50 (170-182: the exe's result never takes the dead parameter slot; value() by return, by
reference, inline or forceinline alike); SlotItemLocation::GetItemAtLocation 0x007F5170 (2: `cmp [slot],size` against
`cmp size,[slot]` in every compare form) and FindItemLocation 0x007F5080 (17: pop scheduling among the key stores);
ListItemLocation::FindItemLocation 0x007CAA00 (30: the exe returns the hidden result pointer, a by-value return; the
virtual is declared in the pointer form across its family); Equipment::FindLocationFor 0x00797EC0 (158: the item is
pushed from its argument slot with ebp free); CSCommandHandler::InteractStart 0x00743690 (40: edi/ebx swapped);
CCParty::CycleSelection 0x00636CD0 (145: scratch-register copies of the start); CCCreatureStats::UpdateQuickbarUsable
0x0071D4A0 (65: the quickbar address is formed with its own `lea`; written in the body the tree `size()` is called
out of line) and CheckModalAbilities 0x0071DEE0 (358: one 4-byte slot fewer); ItemLocation::Remove 0x007619E0 (171:
count and limit swapped between ebx and memory); ModelAnimation::FindEventIndex 0x00815EE0 (187: the list start read
again inside the count); CSSubActionHandler::Swing 0x007A87C0 (10: subps operand load order) and PlainApproachGoal
0x007A31C0 (2: xmm0/xmm1); AnimBase::ApplyMaterialOverrides 0x00A5DEC0 (273+, hand-strided body);
FacialAnimationPlayer::PlayAnimation 0x0084EEF0 (50: frame 8 bytes larger in the exe).

## Forced loads, stores and orders that were plain source (round tc19, 2026-12-08)

Volatile casts, volatile locals and compiler barriers removed from the rendering units, and what the exe had instead:
- **A dead `mov dword ptr [esp+N], 0` in a function that copy-constructs into a caller's pointer and returns it is a
  class returned by value.** VC8 keeps the store of the hidden return's construction flag even when nothing reads
  it. Object::GetModelNameCopy 0x00543440 is `ECString GetModelNameCopy() { return blueprint.Get()->name; }` and
  Renderer::GetTargetTexture 0x0045AD90 is `SynchSafePointer<Texture> GetTargetTexture() { return synch14; }` (the
  copy constructor's inline `CopyFrom`); a `volatile int dummy = 0;` and an explicit `ECString *out` parameter had
  stood in for them. Both are virtuals; the slot does not move.
- **An early `return r;` inside the `if` folds the other exit's load.** Material::Validate 0x00503240 reloads the flag
  on the false path (`mov al,[esi+0x38]`) and returns the loop result from a register on the true one: one exit after
  the `if`, `if (isValid) { ... isValid = r; } return isValid;`.
- **A tail call the exe does not make can be a named result.** SpeedTreeForest::AddInstance 0x005370A0 calls
  `push_back` and returns (`call; pop; pop; ret 4`): `SpeedTreeModel *model = instance->model; ModelGroup *group =
  GetModelGroup(model); group->instances.push_back(instance);`. As one expression VC8 makes it a `jmp`; with only
  `group` named it is a call but `model` goes to eax instead of the dead `instance` register (2 bytes). The `__restrict`
  parameter, the `&instance` alias and the barrier are gone.
- **A walk over an address-taken range pair** is the plain `for (arr.GetRange(&begin, &end); begin < end; ++begin)`
  also where a hand-rotated loop with `goto` and a barrier stood (SpeedTree::DrawFadedInstances 0x00534CF0: the exe's
  separate range guard and latch compare are VC8's own rotation of that loop).
- **A `movaps` member store kept ahead of the next statement's vftable load** is `_mm_store_ps(&member.x, v)`:
  assigned through `.v` (`animationScale.v = source->animationScale.v`) VC8 hoists `mov eax,[esi]; mov edx,[eax+0x94]`
  above the store (Object::TakeOverFrom 0x0054E180).
- **A member vector reset before a run of pointer/int resets keeps its float stores together when it goes through the
  plain inline setter** (`SetVector3(translation, 0.0f, 0.0f, 0.0f); vertexStream = 0; ...`, Morph::NodeInfo::Release
  0x00569500); `translation.z = translation.y = translation.x = 0.0f` lets VC8 move the integer stores between the
  `fst`s. Five volatile stores had pinned the order (the "own store group" rule of the tc16 section).
- **A function that differs from a matched sibling only in being written out by hand is written as the sibling.**
  CSpeedTreeWind::WindInstance::GetRockAngles 0x00A56410 matches as GetRustleAngles is written,
  `AtFloat(leafRock.Values(), 0)` for the source; the open-coded ternary needed a barrier.
- **A member tested in memory and loaded again for two uses in the block** (`cmp [edi+0xf0],ebx; ...; mov
  eax,[edi+0xf0]`; the tc13 MovementPath shape) took a barrier in IGraphicsInternal::DisplayMovies 0x00528640; a
  reference declared in the tested block and used for both uses, `Renderer::ScaleformRenderer *const &scaleform =
  fieldF0; scaleform->renderingToScreen = false; scaleform->BeginFrame();`, gives it.
- **A function-local static that the exe treats as an external variable has external linkage.** The light angle
  limit 0x00BF2090 of ShadowMaps::SetLightDirection 0x00452A90 is loaded right after the first `Normalized` call and
  spilled across `acos`, as a load that a call may change must be; and RenderScene 0x00527E10 stores the scene to
  0x00C31684 after the `scene58` store has been scheduled early. Both bodies are byte-exact with a namespace-scope
  `float s_lightAngleLimit = 0.6f;` / `Graphics::ISceneInstance *s_lastRenderedScene;` (a file `static` or a local
  static gives the volatile-less code: the load sunk to the compare, 409 bytes; the store order, 10). The address
  library renamed them (`Renderer::ShadowMaps::s_lightAngleLimit`, a namespace-scope global, and the static data member
  `Eclipse::IGraphicsInternal::s_lastRenderedScene`) and both volatiles are gone.
Kept (best plain form, what differs): ObjectNode::ApplyMorph 0x0055EC80 (the exe reloads `blueprint` after the
`movaps` store and copies the rotation through the reloaded pointer; direct reads, a named copy, `_mm_store_ps` and
plain inline copy helpers give 46..146); ObjectNodeCloth::UploadSimulationResults 0x00564300 (one turn of the
scratch rotation, ecx for edx, in both shadow-copy blocks: 24 whatever the helper's argument form or the driver
chain); ObjectNodeMeshBlueprint::Instantiate 0x0057D010 (`node->SetRenderFlag(0x400, true)` gives the exe's `lea
ecx,[ebp+0x180]` first but spills `node`, 945; open-coded without the barrier 14); ObjectNodeMeshBlueprint::
ObjectNodeMeshBlueprint 0x0057D7D0 (the tint's fourth word stored early; `memcpy` 63, a 4-float constructor 296);
LightManagerDefault::LightManagerDefault 0x00464BE0 (`SetXYZ` for the four vectors: 24, `useLightSubsets` and the `d`
setup scheduled into the float stores); AtmosphereSky::SetDefaults 0x0055C910 (statement orders around the `memcpy`
of `v160`: 30..76); MaterialStateOverride::Apply 0x004F5720 (MaterialPassStateArray::GetDword_0x0's body is in the
unit, so VC8 sinks the call below the count test; plain loops 15..26); D3DSwapChain::SaveToFile 0x00879750 (the
region rectangle: seven statement orders including the sibling branch's `region.width += region.x`, 46..554);
SelectionBox::CreateGraphics 0x00555000 (the exe's frame is 16 bytes larger; the stream entry declared ahead of the
string temporary does not give it, 30); IPartitionUmbraCommander::command 0x004552A0 (`this` in ebx: 18 for every
form of the flag test); IGraphicsInternal::DrawGuiMovies 0x005287B0 (the iterator test's volatile: 187);
Object::GetMemoryFootprint 0x00548000 (its three switch-arm barriers keep four calls of 0x0050F210 from being merged:
four different classes' GetMemoryFootprint folded by the linker, one address library name); ObjectNodeLookup
0x00548A70 (`operator[]`, `CheckedAt`, `ElementAt`, `GetOrDefault`, `begin() + i`: 280..434); Object::AddMorphTargets
0x0054EE40 (556..819).

## Volatile members in headers: views, vectors and setters (round tc19, 2026-12-08)

Measured by removing `volatile` from header members (and the casts that stripped it at other users), then compiling
every includer:
- **A `volatile` on a parameter of a declaration whose definition has none changes nothing** (top-level qualifiers are
  not part of the function type): GDynamicVertexStream::LockVertices, TexManager::CreateVolumeTextureFromDDS and
  LightManagerDefault::ChooseLightsOf lost theirs without a byte moving.
- **Interleaved integer stores among the float stores of a constructor came from vector members.** The 11 volatile
  members of GraphicsStructures::ClothDescription pinned its integer stores between float runs (0x0058E460); the float
  triples at +0x0, +0x50, +0x80 and +0xC0 whose fourth float nobody writes, and the (0, 0, 0, 1) at +0x10, are
  `Math::Vector4f` members (the reader stores +0x50 with one `movaps`). Initialised in the member-initializer list
  (`unk00(0, 0, 0), unk10(0, 0, 0, 1), thickness(0.01f), ..., solverIterations(5), externalAcceleration(0, 0, 0),
  ...`), each vector's inline constructor is its own store group and the integers stay between them as in the exe;
  the comma-operator call of a `SetDefaults()` inside `attachments(...)` and its two copies went with it.
- **A vftable store that the exe makes first, ahead of the first argument load, can follow from vector members as
  well.** Renderer::ICameraInternal's constructor 0x00465DA0 needed `volatile float f10` and `volatile bool
  projectionDirty` until the six floats at +0x10..+0x2C became `Math::Vector4f cachedPosition(0, 0, 0)` and
  `cachedOrientation(0, 0, 0, 1)`; plain scalars there let VC8 sink the vftable store below the first float stores.
  Not found for MovementAnimController 0x00A69EC0 (Data's input vectors, x and y stored through a volatile self
  reference in `InputVector::Set`; plain 12, `x` alone volatile 7, `const float &` parameters 12, `z` first 36).
- **A member triple written through the struct's inline setter is its own store group**: CollisionOutputParameter::
  Reset 0x00538330 is `physicsActor = 0; point.Set(z, z, z); normal.Set(z, z, 1.0f); collisionMask = 0; ...` (the
  same `Set` its constructor uses); written component by component VC8 moves the integer stores into the float run.
  Likewise a `writtenFields |= 1` that the exe keeps after three hit-point stores is behind `info->point.Set(v->x,
  v->y, v->z)` (CCArea::RaycastAllSegmentWalk 0x006851D0). The union "volatile views" of all fifteen members are gone.
- **Three `x |= c` statements on one plain member are merged into one `or`** (`or dword ptr [m], 0x38`); the exe's
  three separate `or [esi+0x1A8], 8 / edx / ecx` in D3DGraphicsDriver::QueryTextureFilterSupport 0x0086B560 (the
  constants shared through registers with the other member's `or`s) and the constructor's store order 0x0086BA80 are
  what a volatile member gives.
- **A byte member copied through a `bool` local is converted** (`cmp byte ptr [m],0; setne al`): ObjectNodePointLight-
  Blueprint::version is the MMH byte (`unsigned char`, like the node's), copied as `unsigned char lightVersion =
  version; node->version = lightVersion;` next to `bool flag = canBeOccluded;` (Instantiate 0x0055FAC0); the two
  plain member copies give the right instructions in other registers (25).
- **Where a volatile reference is declared matters.** FloatRamp::Advance 0x0045F080 stores the fraction and
  multiplies by it from memory on both paths; `volatile float &t = fraction;` at the top of the function flips the
  earlier `elapsed + dt` to `fld [elapsed]; fadd [dt]` (6 bytes); declared at the store, the body matches.
Kept (best form measured): WeightTween::elapsedSeconds stays volatile (every access in the exe reloads or stores:
Update 0x008151F0 reads it twice per pass of the curve search; plain, 490 bytes) and D3DGraphicsDriver::
unsupportedFilterFlags2 (above); CD3DEnumeration::EnumerateDeviceCombos 0x0086D710 keeps two volatile stores
(`Windowed`, `deviceInfo`: the plain stores let VC8 move the argument push above them and hoist the combos list
load, 194; the readers elsewhere match plain); LightManagerDefault's `unkE0` store is a local cast in its already
kept constructor.

## Volatile parameters and members in headers (round tc19, 2026-12-08)

- **A local declared in an inner block can take a dead parameter's stack slot; one declared at function scope gets
  a frame slot of its own.** SaveLoadProxy::ReadMetaClass 0x006CC300 keeps the GFF default in the `destLocString`
  slot and the 2DA name id in the `outClassId` slot: `{ unsigned int defaultValue = 0; Gff4::TemplateView buf;
  ... *outClassId = reader.ReadDword(field, &defaultValue); }` and `if (table) { int nameId; if
  (table->GetIntByRowId(*outClassId, ..., &nameId)) ... }`. With `defaultValue` at function scope the frame grows by
  4 bytes (172). The same gives ReadMetaRace / ReadMetaGender 0x006CC440 / 0x006CC570 and EC::Cutscene::Actor::Action::
  Action 0x007DA530 (the start, stop and category defaults, each in its own block, share the `reader` slot; the type
  default at function scope keeps its frame byte). A parameter overwritten through a cast (`dest = 0; ReadDword(field,
  (unsigned int *)&dest)`, `*(float *)&reader = 0.0f`), a volatile pointer parameter and a volatile read of the
  parameter had stood in.
- **A top-level `volatile` on a by-value scalar parameter is not part of the mangled name; on a pointer parameter it
  is** (`PAH` becomes `RAH`). A scalar's qualifier in the class declaration does nothing (only the definition's body
  sees it) and goes from the header alone; a pointer parameter's must change in the declaration and the definition
  together, or the definition is a second function.
- **A cdecl `(T *, const T &)` body that stores its pointer argument back into its own slot** (`mov esi,[esp+N]; mov
  [esp+N],esi`) before a placement copy-construction is VC8's `std::_Construct<T,T>` (`void *_Vptr = _Ptr; ::new
  (_Vptr) T(_Val);`), called out of line by `deque::push_back`: 0x004D7FB0 for Messages::PostedMessage (from
  MessageRegistry::Post). Annotate it by name; a hand-written copy function with a volatile pointer parameter had stood
  in.
- **A volatile member that every reader casts away pins only the constructor's stores.** HandlerMap::GrowthPolicy's
  `loadFactor` / `growthFactor` (all reads in CalculateBucketCount 0x0042E400 were `const_cast`): plain members let
  StateMachine::StateMachine 0x0042EF70 store the vftable after the two floats; the exe's order comes from a
  GrowthPolicy constructor `GrowthPolicy() : loadFactor(1.0f), growthFactor(2.0f), threshold(0)` (EASTL's rehash
  policy) with the body's `threshold = 0` reset after the bucket fields.
- Fesl::ListenerList's inline destructor needs no barrier: `entries.clear();` alone gives 0x00433920.
Kept (plain forms measured, best score): ErrorQueue::AddNewErrorCase 0x00420F30 (the size is loaded ahead of the last
callback word's store, 86..91 for eleven forms: member or struct copy of the callback, the length set before or after
the log call, the size parameter reassigned); GroupHostility::FindHostilityRow 0x0064B830 (46..49: group and row swap
registers in the compare; `GetOrDefault`, `operator[]`, a named row, the reversed compare, `>` arms, a named key);
the ItemLocationKey(__int64, slot set) constructor in EquipmentItemIteratorImpl::CurrentLocation 0x007972B0 (plain
stores in either order or chained give the exe's store order but VC8 schedules the epilogue pops earlier, 52).

**Updated 2026-12-13.** In `DerivedFunctionality::Formula_Attack` through `Formula_ManaStamina`
(0x0079CB30–0x0079CF50), VC8 reused the `properties` argument slot for the floating-point result.
The local `AttributeReader` in `CreaturePropertyAttribute.cpp` holds a const reference to the pointer
and returns each value as a float. This preserves the argument slot without volatile parameters or
locals. Keep the second read on the positive branch. The original calls `GetTotal` again there.

## Forced volatiles and barriers that were real inline members, joins and types (round tc19, 2026-12-08)

Each site below matched only through a `volatile` or `_ReadWriteBarrier`; the plain source is the shape on the right.
- **A reload of a member right after its store is a read through an inline member of the member's own type.**
  `Right = Left + w` reloading the stored `Left` is `GRect::SetWidth(w)` / `SetHeight(h)`, and `(Right - Left)`
  read back is `Width()` (GFxMovieRoot::UpdateViewport 0x0094FB80: every reload right; kept for one x87 order in
  `AppendScaling`). Zero stores followed by `fldz; fadd st(0),st(0)` into the last two fields is `GRect::Clear()`
  (`SetRect(GPoint(0, 0), GSize(0, 0))` computes `0 + 0`; GFxEditTextCharacterDef 0x009249B0). A list unlink whose
  `pPrev` is reloaded is `GRendererNode::RemoveNode()` (~GTextureImplNode 0x00A278A0). A second read of a field
  inside an `&&` chain is a plain in-class predicate on the field's struct (`Mouse.IsButtonUp()`,
  GFxMouseState::UpdateState 0x009516A0). A value store before a type store kept in order is `GASValue::SetInt(0)`
  (GASSoundProto::GetBytesLoaded 0x009B99D0).
- **A store kept first in a run of field stores through a pointer is the run written through a reference to the
  sub-struct**: `entry->Type = 1; Entry::KeyData &k = entry->Key; k.KeyCode = ...` (GFxInputEventsQueue::PushKey /
  PushMouseButtons / PushMouseWheel 0x0094DCF0 / 0x0094DC30 / 0x0094DC90; the union members needed type names).
- **A member reloaded for one shared statement after an if/else is that statement after the join**:
  `if (z < 0.01f) ScaleMultiplier = 1.0f; else ScaleMultiplier = (Float)(32766.0 / z); ScaleMultiplierInv = 1.0f /
  ScaleMultiplier;` (GFxMeshSet::SetShapeBounds 0x009D0B40); with an early return in the first arm each arm forwards
  its own value.
- **`std::wstring::operator[]` reads the size again at each use; `c_str()[i]` after one `size()` does not.** A helper
  `if (i > s.size()) return 0; return s[i];` gives the exe's second size load in Console::PrintAt 0x008431A0, and
  `if (i <= s->size()) return &(*s)[i]; return &(*s)[s->size()];` the clamped pointer of OfferManager::
  DecodeObfuscatedString 0x004988B0.
- **An argument computed before `this` is loaded is the expression written in the call**: `fn.Result->SetNumber(day -
  table[leap][month - 1] + 1)` subtracts before loading `fn.Result`; `day -= ...; fn.Result->SetNumber(day + 1)` or a
  named value does not (GASDateProto getDate / getUTCDate / getUTCDay 0x009C10D0 / 0x009C1D50 / 0x009C1EA0).
- **A reciprocal assigned back to its operand (`det = 1.0f / det`) and a named one (`Float inv = 1.0f / det`) order
  later x87 products differently**; the named local gave GMatrix2D::SetInverse 0x00977B30 its memory-first loads.
- **A queue element read before the global that receives it** is `void *top = *queue.Top(&it);
  g_graphics->SetCurrentScene(static_cast<ISceneInstance *>(top));`; dereferencing a cast pointer in the argument loads
  `g_graphics` first (EclipseGame::DestroyScene 0x004068C0).
- **A Ghidra copy of an output parameter moves temporaries between dead parameter slots.** With `ECString *str = out`
  removed (and the parameter no longer reused as the IsDown key: `INPUT_IS_DOWN(Input::Get(), 0x32)`), the key
  temporaries take `obj`'s slot as in the exe (GameModeExplore::GetObjectCursorName 0x0070CDA0). Placement new into a
  parameter slot copy: `void *where = dst; new (where) T(*src);` (PostedMessage::CopyPostedMessage 0x004D7FB0;
  `std::_Construct` itself is 9 bytes off).
- **A class whose first member sits at +0x10 after its vptr is 16-aligned**, and an unused int at the end of the base
  in every derived class is that alignment's tail. Floaty's `fixedWorldPosition` is a `Vector3f`; with that,
  `sizeof(MessageFloaty)` is 0x60 and FloatyPool<T>::Grow (six instances, 0x0063D340..) and AlertPool::Grow
  0x00628B10 are TaskPool::Grow's plain loop `for (i < count) *items.GetOrDefault(first + i) = &block[i];`, without
  the volatile byte-offset helper and the hand-made 16-byte stride.
- **A bool tested as `mov cl,[m]; and cl,1` instead of `test byte ptr [m],1`** came from a ternary inline returning
  bool: the object's own `IsReadOnly()` (`editorKit ? editorKit->IsReadOnly() : def->IsReadOnly()`) behind an `&&`
  that already tested the kit (GFxEditTextCharacter::SetTextValue 0x00928BB0).
- Smaller ones: two flags set by `if (Invoke(...)) flag = result.GetBool();` instead of a ternary with a volatile
  fallback (GUIWorldMap::PollTravelDone 0x0072EDC0); a float getter in its integer sibling's single-exit shape
  (ScriptVariableTable::ForScript_GetLocalFloat 0x00702EC0); `ids[i]` for a hand-checked element plus `_ReadBarrier`
  (GUIFloatyLayer::OnShow 0x00725200); a plain flag loop over `addIns0[i]` (OfferManager::BuildPresentationLists
  0x0049E4C0); a sibling's two-return shape instead of mask arithmetic (CVirtualMachineCommands::PRINTOBJECT 0x0064E1A0);
  `e.Color = 0xFFFFFFFFu` (GColor's constructor keeps the colour store after the float stores; GFxTexture9Grid::
  Compute 0x009D5230).
- Open, measured: a final virtual call that the exe makes with `call` + `ret` where VC8 emits a tail `jmp` (no
  barrier: GASColorProto::setTransform 0x009B9EA0, FloatyLayer::SignalDamage 0x0063FB80; a GPtr owning the object
  does not stop it); the dead `mov [esp+N],0` before an NRVO copy constructor in a unit without EH
  (GFxTextFormat::Merge 0x009A0EE0); PathsIterator::PathsIterator 0x00947220 is one `lea` operand order from plain
  (stream constructor in the initializer list, `Stream.ReadU8/ReadU16/ReadUInt4`, a `Skip(n)` inline whose store
  through the stream keeps `PathFlags` reloaded, `FillBase = LineBase = 0`).

## Per-unit copies of one inline, read from the exe (round tc20, 2026-12-08)

- **An element destructor the unit cannot see changes every `std::vector<T>` member that destroys elements.**
  `D3DDriver::ShaderParameter::~ShaderParameter` was declared in its header and defined inline only in the two
  shader units; ShaderConstantTable's instances of `vector<ShaderParameter>::_Insert_n`, `erase`, `resize`,
  `_Uninit_copy` and `_Uninit_fill_n` were 441, 85, 31, 36 and 34 bytes off the exe. With the body in the class
  all five equal the exe (and the member destructors it runs, `~ECDynArray<unsigned char>` and
  `~ECDynArray<ShaderMember>`, are emitted and equal too), and no annotated function of the header's 13 includers
  changes. So an unannotated STL instance that differs around its destroy loops points at the element type's
  destructor being an inline that unit did not see.
- **`template <> inline void std::vector<void *>::_Tidy() throw()` in a unit can be standing in for nothing.**
  SubmissionGroup.cpp and SubmissionQueueProgram.cpp each carried it; without either, both units keep every
  status (including the named copy 0x0046C760) and every unannotated body. Delete such a specialization and
  measure before keeping it.
- **Where the exe keeps an inline's one copy says which unit defined it.** Plots::GetPlotGuid 0x0075C390,
  GetPlotTemplateResRef 0x0075C3E0 and GetPlotEntryType 0x0075C510 lie among Plots' functions in that file's
  definition order, the object has no call to them, and all ten calls plus the expanded uses (GetPlotGuidByResRef
  0x0075CB30 reads field 3 through GetPlotStruct in line) are in the next run. A header inline is listed where its
  header is included, so it would not sit between those functions; an inline defined at that place in the unit of
  its callers would. Such a copy is evidence about the unit's extent, not a reason for a header body.

## One definition for a body repeated per unit (round tc20, 2026-12-08)

- **A polymorphic base whose vftable only its destructor stores had an inline constructor.** Messages::Private::
  MessageHandler's vftable 0x00AE8910 has one reference in the exe, the store in its scalar deleting destructor
  0x006A4D30; no function stores it as a constructor would, so there is no out-of-line constructor anywhere and every
  derived constructor (the MemberFunctionMessageHandler<...> handlers) expanded the base's, VC8 dropping the base
  vftable store the derived one overwrites. Before choosing between "header inline" and "one unit" for a constructor
  of a class with a vftable, count the vftable's references: a constructor that was ever emitted leaves one. Its 52
  per-unit `inline` copies became one in-class `{}` in the header: all 58 includers keep every function's bytes
  (5,891 annotated, the unannotated bodies unit_vs_exe compares unchanged), so an empty body moved from a unit-level
  `inline` definition to the class body changes neither codegen nor the declaration-count ties of these units.

## One definition instead of per-unit copies: what moved without a byte changing (round tc20, 2026-12-08)

Measured over every includer of each changed header (89 units, 3932 annotated functions, every unannotated body with
a known address): none changed.
- **Explicit specializations of a class template's members can live in the template's header.** FaceFX's word-array
  members (`FxArray<float>::~FxArray`, `FxArray<unsigned int>::~FxArray`, `FxArray<FxFaceGraphNode *>`'s length
  constructor and destructor, `FxArray<FxFaceGraphNodeUserProperty>::~FxArray`) were defined in two to three units
  each; one `inline` definition right after the template (node pointers need only a forward declaration) gives the
  same code in all 33 includers, including the units that had no copy. A copy's spelling (`sizeof(*data)` against
  `sizeof(T)`, a chained `capacity = count = 0;`, `if/else` against `?:` for a constant-zero length) made no
  difference. An empty specialization the exe calls out of line (0x00A14670, a `jmp` to the storage destructor) is
  still emitted where it was; annotate it by name.
- **An inline member's position does not matter when no caller's code depends on what precedes it.** The `GPtr`
  `GASEnvironment::OperatorNew(const GASString &, ...)` copy in mid-file in two units, moved to the header's block of
  `GASEnvironment` inlines (after `GASGlobalContext`): no change in 46 includers. An in-class empty virtual destructor
  in place of an out-of-class `inline` one in the unit, and a template member body moved from two units to its header,
  likewise.
- **A private copy kept for a caller's sake can become unneeded when its partner goes.** SaveGame.cpp carried bodies
  of `BlockRef::SetUInt32` and `Block::WriteUint32` ("VC8 uses both bodies"); without both, every SaveGame function
  keeps its bytes: the `__declspec(noalias)` declaration of SetUInt32 tells its callers enough. File.cpp's own callers
  of WriteUint32 still need the body (Gff4::File::ConvertToType 0x004DCB70 571 bytes, BlockRef::RemoveListElement
  0x004DD810 217 bytes off without it); both functions sit among OnlineFeatures' emitted inlines in the exe, so their
  bodies belong in the Gff4 headers, a change to measure over all Gff4 includers.

## One definition per function: where the original had it, and what the private copies stood for (round tc20, 2026-12-08)

Seven functions whose bodies several units each defined (59 copies, lint kind `duplicate definition`) were put back in one place.
How the exe tells where that place was, and what each copy had been standing in for:

- **Calls only from unwind funclets: a header inline.** `DirtyFlaggable::~DirtyFlaggable` 0x00798040 and
  `ECMemory::PoolScope::~PoolScope` 0x004136F0 are called only from `__unwindfunclet` code (0x00AB66C8..., 0x00A79F48...);
  every normal path expands them. VC8 calls an inline destructor out of line in an unwind funclet even where it
  expands it everywhere else, so the body belongs in the class's header and the one copy is annotated by name in the
  unit the exe places it in.
- **An out-of-line copy that sits among other units' functions in the EA build: a COMDAT.** `IniFile::~IniFile`
  0x0048A9D0 lies with OnlineFeatures' functions in this build and with CClientOptions' in the EA build: the first
  object in link order that needs a copy emits it, so it is a header inline. A function that keeps the same neighbours
  (its class's other members) in both builds and that no caller expands (`Resources::~Resources` 0x004D5890: one `jmp`
  to Release, 331 direct calls, none expanded) is an ordinary function of its unit: plain, not `inline`, not
  `__declspec(noinline)`.
- **A class template member: one definition in the header, out of the class and without `inline`.** /Ob1 never expands
  it, every unit that needs an instance emits it, and the exe's per-T copies (`SynchSafePointerList<T>::
  ~SynchSafePointerList`, eleven identical bodies but for the vftable; `WStringMap<T>::GetFoundValue` 0x005B78D0) are
  annotated by name in their units. Explicit specializations that repeat the primary body are copies too.
- **What the callee is decides an EH layout.** The exe's expanded `~PoolScope` calls `PoolIdPop` 0x00413690 with no
  unwind state around it; with `PoolIdPop` declared without `throw()` the callers grow (Pool::Reallocate 0x004BA9D0
  +10 bytes, ReadRequestTask::Execute 0x004E9E20 +16). The unit copies had called `ECMemory::PopPoolId` (another
  address, declared `throw()`) to get that layout. `PoolIdTop`, `PoolIdPush` and `PoolIdPop` are C functions
  (`extern "C"` in `ECMemory/PoolScope.h`, which /EHsc assumes cannot throw): every caller of all three keeps its
  bytes, and no exception specification is needed.
- **A register kept across a test call: the test's body is seen.** The SynchSafePointerList destructor keeps
  `&holders` in edi across the call to 0x0086BEE0 and passes it to `Back` (0x004FA180). That is `holders.IsEmpty()`,
  the out-of-line ECDynArray template member whose body the caller sees (it writes nothing), not `vector::empty`
  hidden behind a body-less `template <>` declaration; the copies had made up for the hidden body with a pointer
  local reassigned at the end of every pass. The loop condition matches in all eleven copies.
  Restore the target type before assigning null to the last holder. The shader destructors at 0x004FCD60 and
  0x004FD160 call 0x004D7450, while the other nine call 0x00458420. A direct `holders.Back()->operator=(0)`
  loses this distinction. All eleven use the same `Back` with a single `s_default` at 0x00C309B0. Switching
  to `ECDynArray<void *>` would merge that default with the one read by `At` (0x004E7850) at 0x00C2C10C.
- **Two exe copies of one body are two functions.** `SynchSafePointerListBase::AddHolder` 0x004D7360 and 0x004F45B0
  are byte-identical (relocations included) but separate in this build: two symbols in the original, here a const and
  a non-const overload. They are not one definition and stay.

## One body for a template member: where every includer instantiates it (round tc20, 2026-12-08)

Measured moving the SmartData iterator and lookup members (`PointerArrayMemberIteratorImpl<T>`, `ArrayMemberIteratorImpl<T>`,
`IndexedPointerMemberLookup<A>::GetMemberName`) from per-unit copies into headers, every includer compiled and its
objects' COMDATs read.

- **A template member body in a header is instantiated by every unit that builds the class's vftable**, not only by
  the units that had a copy: with the bodies in `IndexedPointerMemberLookup.h` (239 includers), units that only
  construct an attribute of an array type (an `Attribute<ECDynArray<Alert *>, ...>` member) now emit
  `PointerArrayMemberIteratorImpl<...>::GetValue/IsValid`, where before the vftable named an external symbol. Two
  consequences: (1) the instance must see every partial specialization its body relies on (the array traits
  `IndexedPointerObjectTraits<ECDynArray<E> >` live in `IndexedPointerArrayTraits.h`; without them C2039 on the primary
  traits' `CountItems`), so such a body goes into the header that declares what it needs; (2) the new instance meets
  any non-inline explicit specialization of the same member in another unit.
- **`/Gy` COMDAT selection:** an implicit template instance (and an `inline` explicit specialization) is selection 2,
  pick any; a non-inline explicit specialization is selection 1, no duplicates. A selection-1 definition in one object
  and an instance of the same symbol in another is a second definition. Where the explicit specialization's body is
  the template's, delete it: the unit's own instance has the same bytes (CClientOptions 0x005DFF20 / 0x005E0040, name-only
  annotations, 0 bytes differ). Read the objects' section aux records (selection byte) to find these before a link does.
- Annotated functions of 239 units kept their bytes; the only status changes were two registered declaration-count
  ties (the header bodies add symbols ahead of every function): CCCreature::ReapplyGoreThreshold 0x006B19B0 matches,
  Store::Store 0x007ED830 is back at its registered 694 bytes.
- An inline virtual written out of the class in two units (`ForceInventoryRefreshMessage::GetType`) is the in-class body
  of its siblings: in the class, the unit that constructs the message emits it through the vftable and the
  emitter function that called it non-virtually is not needed.

## One definition for template members, specializations and header inlines (round tc20, 2026-12-08)

Private per-unit copies of container members were moved to one place each; what the bytes said about the form:

- **A template member's body goes in the class, not after it, when it moves into a widely included header.**
  `ECDynArray<T>::Sort` and `append` (six unit copies each) as out-of-class definitions in `ECBase/ECDynArray.h`,
  either one alone, flip `D3DGraphicsDriverManager::FitCreationParametersToMode` 0x00866E00 (two loads swap, 9 bytes)
  although that unit instantiates neither, and no number of plain declarations restores it
  (`declcount_probe.py --at top --at before --at all-includes`, k = 0..63: never a match); they also flip three
  registered ties (0x007C0480, 0x00557590, 0x00588A60). Written in the class, replacing the member's declaration,
  the header's 574 includers keep their status (with this round's other header bodies, the registered tie
  ModelAnimation::Load 0x00815FB0 moves to 4 bytes and CCCreature::ReapplyGoreThreshold 0x006B19B0 to a match). So an out-of-class template member definition moves VC8's
  numbering in a way a declaration does not: try the in-class body first.
- **An in-class member is still emitted where VC8 calls it.** With `Sort` in the class, MaterialPass::
  ResolveParameters 0x00505150 expands it as the exe does (as a non-inline member the call stays: 2454 bytes off), and
  ObjectBlueprint, SpeedTreeForest, EclipseUmbraCommander and GameModePartyPicker still emit the exe's out-of-line
  copies (0x00567A50, 0x005338B0, 0x0045C5E0 / 0x0045C650, 0x0076ABD0), annotated by name. `append` in the class is
  still called out of line by every caller (0x0071D410, 0x00A3AC00); its body is
  `size_t extra = 0; size_t current = size(); extra = other->size(); reserve(current + extra); insert(...)`: the
  shorter `reserve(size() + other->size())` is 2 bytes off in the out-of-line copy.
- **A primary body made visible breaks a specialization defined later in the unit** (C2908 "already instantiated"):
  declare the explicit specialization ahead of its first use. The caller keeps its knowledge (declaration only), as
  for `FindCursor<const wchar_t *, unsigned int>` (lower_bound) ahead of AnimationTree::FindEntryIndex 0x00812320.
- **A deleting destructor expands a destructor body it can see.** `Math::Plane::~Plane` (0x00451CA0, reached in the
  exe only from unwind funclets and vector destructor iterators) as an in-class body: Plane.cpp's scalar deleting
  destructor 0x00451CB0 now equals the exe's (22 bytes off while the destructor was declared only).
- **The same inline body can be expanded in one destructor and called in another.** `ECList<ECString>::~ECList`,
  plain inline in the primary, is called out of line inside NameList::~NameList 0x004DFAE0 (the exe expands it:
  107 bytes against our 5-byte jump); a `__forceinline` specialization beside the class that needs it (ECResMan/
  NameList.h) gives the exe's body there and changes none of the header's other includers.
- Per-unit inline specializations whose body is the primary's (`~ECDynArray<T>` for ECString, CollisionOutputParameter,
  VectorUA4f and void* in nine units, `DeleteAll<Message *>` in three Input units, `ECList<DirectoryEntry>::GetNext`
  in four) changed no function when deleted, and a header body for the last (`ECList<T>::GetNext`, plain inline)
  keeps every caller of 0x00406030 as it was.
- Kept per unit, measured: `DefaultSet<T, Pr>::~DefaultSet` (a header body makes CCCreature.cpp and CCParty.cpp
  instantiate the tree's erase(first, last) 0x00600440 with their out-of-line clear(): 86 bytes off in both);
  `Vector3::Normalized` (see the tc17 note: CCCreature::PushAside and Pathfinder::CanWalkStraight).

## One definition for the Gff4 accessors and two texture getters (round tc21, 2026-12-08)

Measured over every includer of the changed headers (263 units, 12,595 annotated functions, 59,386 unannotated
bodies with a known exe address).

- **A copy whose address in the other build lies among another unit's functions is a header inline, even when no
  caller expands it.** `Block::WriteUint32` 0x00474E10 (OnlineFeatures here, Gff4 block helpers in the EA build),
  `FlatRef::SetFloatField` 0x005691C0 and `FlatFile::AddString` 0x0056B220 (Morph here, AnimationTreeBuilder there),
  `FlatRef::SetByteField` 0x0057F700 (MeshChunkXMLBuilder here, GUI HeadPreset there), `StructReader::ReadDword`
  0x004E4300 (CTlkTable here, SaveGame there) and `StructReader::ReadStringPtr` 0x00456370 (FrameBufferEffects here,
  ModelAnimation there) are called out of line by every caller, yet each is a COMDAT the first object that needs it
  emits. As in-class `inline __declspec(noinline)` bodies they keep every includer's bytes, the private copies
  (the "visible to this caller" ones included) go, and the exe's copy is annotated by name in its unit. What they
  are (2026-12-14): template members defined below their class, never candidates under /Ob1; `WriteUint32`,
  `SetFloatField`, `SetByteField` and `ReadByte` match that way in every includer. `ReadStringPtr` and `ReadDword`
  match too, but each together with the other header edits of that round moved ForScript_PreloadCharGen 0x007C0480 or
  TreeInstanceArray::Resize 0x00A289C0 out of their declaration-count windows, so they wait.
- **A getter that its own unit never calls, sitting between its class's members, is that unit's plain function.**
  `TextureManager::GetMipSkip` / `GetTexturePool` (0x00844F90 / 0x00844FA0, between SetMipSkip and SetNextTextureSize):
  TextureManager.cpp has no call to them, so an `inline` body there is never emitted and the exe's copy can only be an
  ordinary definition. The callers in DDSResourceHelper keep their bytes without the body.
- **One unit not seeing a header body is a measurable fact.** `FlatRef::SetDwordField(Field *, const unsigned int *)`
  0x005691A0 moves between units like its siblings, but with its body visible XMLToGff4Converter's ReadXMLNode
  0x0059EEC0 and ReadXMLJoint 0x005A5620 lay out a branch to the common exit differently (164 and 2510 bytes), whether
  the body is in the class or after it; SetFloatField's and SetByteField's bodies the same callers do see. Kept per
  unit (Morph, GUIPaperdollScene, XMLToGff4Parsing). Superseded 2026-12-14: written as a template member defined
  below the class (with SetFloatField and SetByteField; "Calls to template members", What to do with a mismatch),
  every includer keeps its bytes.
- **A header body compiles what its includers did not.** `AddString` compares `ECString` keys of a `std::map`, which
  needs std's `operator<` from `<string>` (C2678 in three includers without it), and it instantiates the hash map's
  `insert`, so a body-less `template <>` declaration of that member later in an includer is C2908. Deleting that
  declaration (MeshChunkXMLBuilder) changed none of its functions.
- **Kept: one exe function behind two overloads.** `StructReader::ReadFloatVector3` 0x00587F20 is declared with a
  `const float *` and a `const Math::Vector4f &` default; callers pass Vector4f temporaries, Vector3f members and float
  pointers, so the one parameter type is not decided by the bytes, and an in-class body would need `Math::Vector4f`
  complete in Gff4/StructReader.h (35 includers do not include it).

## One definition per name, measured: STL members, callee bodies, front (round tc21, 2026-12-08)

Nineteen names that two to five units each defined, checked over every changed unit and every includer of a changed
header (396 units: annotated status and every unannotated body with a known exe address):

- **A hand-written library member can be the one that is wrong.** The per-unit `std::vector<int>::insert(iterator,
  const int &)` copied the value into a local and called `insert(where, 1, copy)`: 65 bytes off the exe's 0x004AC010 in
  every unit that emitted it. The library's own body (`_Insert_n(_Where, 1, _Val)`) equals the exe in CCCreature,
  CSSubActionHandler and ScriptCommand.
- **Deleting a hand-written member specialization: the library or primary instance gives the same bytes when no
  caller expands it.** `vector<unsigned>::push_back` (three units, one of them the copy "needed" for StartElement's
  cleanup stores), `list<unsigned>::push_back` in CCArea, the empty `~ECDynArray` specializations,
  `ECList<ECString>::GetFirst/GetNext_0xC` (one copy plain `inline`), `ECDynArray<unsigned>::IndexOf`, and
  `ECHashMap<ECString, unsigned>::FindCursor` (the primary's extra `r.second = false;` after `Cursor r;` leaves the same
  97 bytes at 0x004C5BF0): no function changed.
- **Where a caller expands the in-class library member, the explicit instantiation with the attribute keeps it out of
  line with the library's body.** Without their copies, `CCPlaceable::OnAnimEventProjectileLoad` 0x00751410 (389 bytes,
  `list<unsigned>::push_back`) and eight units' callers of `std::pair<list<ECString>::iterator, bool>::pair()` /
  `pair<list<DirectoryEntry>::iterator, bool>::pair()` (0x005389F0; 375 to 1266 bytes each) expand them;
  `template __declspec(noinline) ...;` in the unit restores every byte (the `: first(), second()` copies and the
  library's `first(_Ty1()), second(_Ty2())` give the same constructor).
- **A caller depends on what its callee's callee writes.** `MeleeRings::NearestUsableRing` 0x007CC1A0 and
  `ClaimNearest` 0x007CC5B0 only destroy `FixedArray` locals (`~FixedArray` calls `Core::PointerArray::Free`), yet lose
  252 and 195 bytes when Free's body is not in the unit. The body in `PointerArray.h` for all 186 includers keeps
  MeleeRing but takes the registered `ObjectNodeMeshBlueprint::ApplyMorph` 0x0057D940 from 279 to 2043 bytes, so
  not every original unit saw it: Free stays defined in MeleeRing.cpp and ChunkManager.cpp (both `inline
  __declspec(noinline)`, COMDAT pick-any).
- **Bodies a caller needs, placed for every includer.** `FxCompiledFaceGraph::Compile` 0x00A1BE80 is 415 bytes off
  with `FxArray<FxFaceGraphNode *>::Reserve/PushBack` declared only; as `inline __declspec(noinline)` explicit
  specializations in `FxArray.h` after the word-array helpers, all 33 includers keep their bytes. `ECList<T>::front(
  Cursor *)` (0x005D7080) as an in-class `__declspec(noinline)` body in `ECList.h`: the units whose copies went need it
  (`GUIScreenshots::RefreshData` 1015, `GUIPaperdoll::HandleMessage` 652, three SaveLoadProxy functions 613 to 1243
  bytes off without), and the callers that matched with the declaration only (EclipseGame_Main, DirectorySource,
  FileAccess, SaveGame, GUICommunityFeatures) still match with the body; none of the 357 includers changed.
- **An `inline` specialization nothing in its unit calls emits nothing**: Console.cpp's `ListQueue<void *>::PopFront`
  and ModelHierarchyReader.cpp's `IndexOf`/`FindOrAppend` copies were dead text.
- **A non-inline definition is COMDAT selection 1.** Making the one remaining copy plain is safe only when no other
  object defines the symbol (`GASEnvironment::~GASEnvironment` in GFxSprite.cpp, its exe position); read every
  affected object's section aux records for a selection-1 definition that another object also defines.

## Header bodies against the callers that did not see them (round tc21, 2026-12-08)

Eleven functions defined in several units (round tc21 list u6); where the exe put each, and what decided between a
header body and a unit's own definition. Measured over 228 units (every includer of the changed headers): no
annotated function changed status, unit_vs_exe's differing bodies 57 -> 57.

- **A constructor that one unit expands and another calls is a header inline.** AutoLevelUpMessage(int) 0x0064DC30
  sits before its class's GetType/InitType in both builds (ScriptCommand's object), its one call is from
  CVirtualMachineCommands::STARTCHARGEN and GameModeExplore::AutoLevelUpParty expands it; an ordinary function of one unit
  cannot be expanded in another, so the body goes in the class (`AutoLevelUpMessage(int id) : value(id) {}`).
  VC8 still calls it out of line in STARTCHARGEN and emits the copy there; the annotation names it.
- **Same neighbours in both builds and a caller that "needed" a private copy: measure without it.**
  ItemLocation::FindItemLocationOrInvalid 0x007612E0 keeps ItemLocation's members as neighbours in both builds. As a
  plain (not inline) function of ItemLocation.cpp, with CCCreature.cpp's copy deleted, all 40 + 583 functions of
  both units match: the copy's recorded reason (Unequip's shared key slot) no longer held.
- **A COMDAT placed differently in the two builds is a header inline, but the header may not reach every caller.**
  Math::Vector4f::DistanceSquared 0x0045B080 lies among EclipseUmbraCommander's functions here and CProjectileManager's
  in the EA build. As an in-class body in Math/Vector4f.h (also `__declspec(noinline)`), CCPlaceable::GetPatchUseSpot
  0x0074DFB0 changes: with the body visible VC8 knows the two calls are pure, passes a register for the second call's
  argument where the exe reloads it from its slot and inverts the following test (4 bytes shorter); the exe's caller did not see the body. LookAt::Update 0x006CAD80 needs it (3 bytes off
  without). The shared body lives in `Math/Vector4fDistance.h`, included by the LookAt and EclipseUmbraCommander
  units. CCPlaceable only sees the declaration.
- **A small inline the exe calls everywhere can still be expanded by VC8 once visible.** Vector3::Magnitude 0x00451990
  as a plain `inline` body in Math/Vector3f.h is expanded in CAmbientDialogManager::Arm 0x006FF190 (1018 bytes for
  191) and CCArea::IsSegmentClearOfCreatures 0x0073D780 (1734 for 633); all 24 exe call sites call it, and every
  unit that saw no body matched, so the header body is `inline __declspec(noinline)`.
- **A position-dependent difference that is not a declaration-count tie.** Pathfinder::CanWalkStraight 0x00A4BB80
  matches with Vector3::Normalized's body defined after the unit's includes, and is 4 bytes off (the loop head loads
  `row` before `col`) with the same body in Math/Vector3f.h; `declcount_probe --at top/--at before`, k = 0..64,
  never matches, and swapping the `prev` stores or the declarations, or a `for` loop, does not either. So where a
  body sits counts for more than the number of declarations ahead of the function.
- CCCreature::PushAside 0x006AC0A0 with Normalized's body visible, best natural form 17 bytes (slot pairing only):
  `Vector3f` by value (`Vector3::Normalized(Vector3f(other->position.v) - Vector3f(dir->v))`, a named `sum`, the
  push and target in a block, a zeroed `safe` out vector); the exe pairs {first result, push}, {subtraction
  temporary, safe}, {second result, sum}, ours {temporary, push}, {first result, third result}. GrowBoundsByInstance
  0x00532120 matches with both pointer forms' bodies visible. See the 2026-12-11 update below for the shared header.
- **std::_Tree::clear called out of line at some sites and expanded at others.** The exe calls 0x006318E0 from
  CCCreature::ForScript_ClearPerceptionList, FindPerceptionNewcomers and CCParty::UpdateSurvival, while the
  erase(first, last) instance 0x00600440 expands it. Without the units' out-of-line declarations VC8 expands it in
  all three (UpdateSurvival 850 bytes for 787, also through a `static inline` helper), so these units' erase
  instances, created as soon as ~DefaultSet's body is visible, call clear and differ from 0x00600440 by 86 bytes.
  ~DefaultSet stays per unit.
- **An explicit specialization that repeats the primary body can still be what a caller needs.**
  `Attribute<unsigned int>::Get` as CCCreature's `inline __declspec(noinline)` specialization: without it (the
  header's non-inline primary, with or without its `__assume(this != 0)`) CCCreature::OnGroupChanged 0x006B8250
  gives its two Get() temporaries two slots (21 bytes); not a declaration-count tie (k = 0..8). CCItem's identical
  copy and the other Attribute copies (GetValueAddress for ECDynArray<unsigned> and ItemRepository *, Attribute<int>
  from const int &) changed nothing when deleted.

## Checking translation units against the linked calls (2026-12-11)

- The merged `Game/PlotManager.cpp` emits all 57 annotated bodies without an artificial caller.
  VC8 places GetPlotGuid and GetPlotTemplateResRef between 0x0075C330 and 0x0075C430, and
  GetPlotEntryType between 0x0075C4C0 and 0x0075C560, as in GOG. The real callers in the second
  run account for all three out-of-line copies. This supports keeping the two runs together.
  Template emission still puts 0x0075D0D0 and 0x0075D700 after 0x0075D7F0 in the object.
- A separate `Math/Vector3Normalized.h` lets seven units share the two pointer overloads where
  VC8 needs their bodies. It keeps those definitions out of the general Vector3f header and
  preserves PushAside and CanWalkStraight. GrowBoundsByInstance matches all 959 bytes.
  Check both calls in AngleBetweenRadians (0x004D4C5B and 0x004D4C6E) after the pure link.
  The cast through a function pointer selected a 103-byte particle routine. Both calls go to
  the 184-byte normalization routine at 0x00451A30 in GOG. Using the same float literal as
  ShadowMaps lets the linker fold the copies together. A separate static constant changed the
  relocation target and prevented folding even when the instruction bytes matched.

- Check the targets of folded template calls in the pure link. GOG's 16 calls to the
  zero-argument `ECList<T>::front` all reach 0x00697BF0. The 32-byte body calls both
  the cursor constructor and GetFirst. Inlining the constructor in even one instantiation
  leaves a separate 29-byte function. Nine callers used those shorter copies before
  sharing the definition in `ECBase/ECListFront.h` and keeping the constructor out of line.
- The two VM arrays have distinct fallback objects (0x00C34B84 and 0x00C4BE48).
  The string path at 0x00A2F9D7 calls 0x004C2510 directly. The resource paths at
  0x00A2EE7F and 0x00A2FA5A call a 19-byte wrapper at 0x0069BBD0, between the event
  comparison and serialization routines. VC8 already emitted this implicit copy in
  CScriptEvent.cpp. Using `ECString *` and `CScriptEvent::ResourceName *` also folds
  both deletion loops to the same 277-byte DeleteAll (0x00A2E710). These type names
  are inferred from the call sites and the shared bodies.
- In CCArea.cpp, removing the early vector destructor declarations passes the annotated
  comparisons but expands two ECDynArray destructors from 5 to 42 bytes. Moving the
  declarations past the includes gives VC8 error C2908. Compare the unannotated
  template bodies as well when regrouping includes.

## Vector operations and script key lookup (2026-12-12)

- ShadowMaps::Partition::SetUpLightCamera (0x00452F90) matches all 684 bytes with
  `Vector3::Normalized(light.Cross(up))`, a separate camera matrix and copy, and a
  local Umbra::Frustum. VC8 reuses the center's storage for the frustum on its own.
  The comparison subtracts 1.0 before testing against 0.001f.
- MeshParticle::ApplyMovementSpread (0x005ACB00) is 16 bytes off when both cross
  products use the same inline helper. Passing the two x components by const float
  reference for the first product restores the x87 load order. Its z expression
  still reads direction.x from the vector. Reading it through the reference there
  swaps one more multiply's operands and costs four bytes.
- ScriptVariableKey::GetName (0x00702930) and operator== (0x00702970) can share
  ResolveEntry. Read the key index before the table pointer and select the table
  with a conditional expression in the GetEntryAt call. Assigning the default
  table in a separate if leaves operator== exact but changes 16 bytes in GetName.
- IGenericMeshFrustumCuller::SetCamera (0x00A242D0) matches all 435 bytes without
  volatile reads. Save IsPerspective() in a local bool for both the member store
  and branch, compute right cross forward in XYZ order, and pass a float half-angle
  to the float overloads of cos and tan.
- ModelPlacement::ReadLightmapAtlases (0x00A29690) uses a 0x128-byte stack frame.
  Separate view and transform locals can grow it to 0x138. The last use of the
  16-byte TemplateView is the atlas list lookup. Align the view to 16 bytes and
  use placement new there once before the loop to start the Vector4f lifetime.

## Scalar writes and copy constructors (2026-12-12)

- PartyTacticEntry::WriteToSave (0x007AD880) can pass typed values directly to
  SetUInt8 and SetUInt16. VC8 reuses the temporary slot when it sees both setters
  and their underlying Block writers in Gff4/BlockRefScalarSetters.h. Keeping the
  calls out of line also preserves the setter bodies and Journal::WriteToSave.
  The writers modify memory through block->data, so a noalias promise on the
  setters would be too strong.
- Check the constructor target when changing vector types. At 0x0054DA0F,
  Object::AttachToObjectNode calls 0x004621A0 to copy an aligned Vector4f into a
  VectorUA4f. Passing the unaligned source directly can pass the file check but
  selects the VectorUA4f copy constructor folded at 0x00933D70 in the exe.
- Signed GFF4 reads use the same raw reader (0x0047C8E0) as unsigned reads.
  BlockRef::GetInt32 preserves the address of the signed fallback. Converting
  to unsigned by value makes a stack copy. In CCAreaOfEffectObject the address
  at +0x4D4 is used twice, first for the ability and then for the flags. The
  second call sees the newly loaded ability as its default.
- Check array initialization before assuming a two-field sort key is std::pair.
  MeleeRings zeroes each eight-byte key in FixedArray construction (0x007CADD0)
  and Resize (0x007CB370). VC8 emits constructor loops and exception cleanup
  with std::pair. The plain EdgeDistanceKey aggregate allows both functions to
  use the shared FixedArray implementation and the standard swap.
- When a routine repeats the same calls with literal masks and different stack
  slots, try an inlined template for each iteration. In GroupedInputMappings
  (0x00892850 and 0x00892DC0), VC8 expands eight mouse masks followed by eight
  keyboard masks. Each step keeps its own InputWord locals alive across the
  recursive call. The pair case builds the second key first. With /Ob1 the
  recursive body needs __forceinline, but the two empty specializations do
  not. This reproduces all 1,379 and 2,564 bytes without a padded frame struct.
- Verify the target of a constructor call when removing a cast. The GOG calls
  at 0x0054DA0F (AttachToObjectNode), 0x006CA64E (GetModelEyePlacement) and
  0x007DC81A (ActionJumpToPlace::Update) all reach 0x004621A0. This conversion
  from Vector4f to VectorUA4f copies four components with fld/fstp. Passing a
  Quaternion directly can select the VectorUA4f copy at 0x00933D70, which
  uses integer moves. At 0x0054DA0F the caller still passed the local byte
  check after this change. Compare the COFF relocation to the GOG call
  target and check the pure link before accepting the new expression.
- Gff4::BlockRef::GetUInt8 (0x0062AB60) reads only the low byte on a
  missing field. The caller can still store a full dword default. With the
  default passed by const reference, VC8 emits the same 86 bytes for bool,
  unsigned char, int and unsigned int. Check that all four symbols fold in
  the pure link. Explicit GetUInt8<unsigned char> preserves a temporary
  where passing a bool member directly would expose its address instead
  (CCPlaceable::LoadFromStruct, 0x0074FE30).
- ArmyInfo::WriteToSave (0x006FC680) reuses the incoming argument slot for
  four successive field values. Include Gff4/BlockRefScalarSetters.h to
  expose the SetUInt16 body to VC8 even though the call stays out of line.
  With only the declaration, the same expressions reserve a separate stack
  word and add two bytes to the function.
- When a VM output slot can hold several pointer types, check who takes
  its address after the pop. At 0x00A2F6B1 StackPopEngineStructure stores
  EAX through the caller's address after checking the tag at 0x00A2F67F.
  A separate void pointer in the caller changes stack allocation. Passing
  the address of the typed local as a void pointer and using memcpy in
  the callee for one pointer-sized value reproduces the single store and
  keeps all 83 calls intact on VC8 x86.
- Follow the same stack word across calls when inferring signedness.
  RecordStorySoFarLevelUp passes the accumulator at ESP+0x44 to
  SumPropertyPower (0x00647168) and then to SetUInt32 (0x006471B7).
  An int accumulator converted to unsigned for the const reference adds
  an eight-byte copy sequence. The individual modifiers are signed, but
  the addition at 0x00755759 preserves the low 32 bits of the sum.
- Check unannotated callees after changing inlining. Run
  `python tools/link/pure_diff.py` after the pure link. For example,
  `MaterialObjectInstance::ClearParameters` (0x004F4A60) still matches
  when VC8 inlines the first erase step into the four provider maps.
  Their shared `DeleteValues` body (0x007F93A0) grows from 143 to 174
  bytes. Keep the explicit noinline instantiations of `_Tree::_Erase`
  so the call at 0x007F940A goes directly to 0x004D94A0.
