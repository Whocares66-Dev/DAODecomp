# CVirtualMachine::RunScriptChunk 0x00A301B0 and StackPeekString 0x00A2D1E0 (2026-11-24)

Status: both written on the real headers, neither matches yet.

- StackPeekString: best score 49 (45 with `n + ~depth`, 41 with `off = -1 - depth` tested in the condition, but those are
  not natural spellings). Shape is right, GetDword_0x0 partner in the same TU gives the `mov edx, ecx` convention. The
  original computes `-1 - depth` into esi after both bounds tests and adds it to eax; VC folds every single-use spelling
  into `sub/sub` or `not/add`. Tried: helper, early/late local, two uses, pointer base, `off` in the condition.
- RunScriptChunk: 6696 of 6988 bytes, ~1230 of 1950 instructions line up under register-swap normalisation
  (`scratch/rc/cmp.py` style alignment). Frame size 0x1b8, EH state numbers, jump-table range 1..0x36 and every opcode
  block are present. Opcode order in the source follows the exe's block order (4, 0x1b, 1/0x26, 0x30/0x31, 2, 3/0x27,
  0x32/0x33, 5, 0x1f+0x1d, 0x20, 0x1e, 0xb/0xc, 0x14, 6, 7, 0x2a, 0x2b, 8, 9, 0xa, 0xd-0x10, 0x11-0x13, 0x15-0x17, 0x18,
  0x19, 0x1a, 0x22, 0x1c/0x34, 0x2c, 0x25, 0x21, 0x23/0x24/0x28/0x29, 0x2e, 0x2f, 0x36).

What is known from the exe, for whoever continues:
- aux (second code byte) is a type: 3 int, 4 float, 5 string, 6 object, 0x60 resource, 0x10-0x19 engine structures,
  0x20 int-int, 0x21 float-float, 0x23 string-string, 0x24 structure-structure with size, 0x25/0x26 int-float mixes,
  0x3a vector-vector, 0x3b/0x3c vector-float. Operands are big-endian; a 32-bit read is ((((b2<<8)+b3)<<8)+b4)<<8)+b5
  with b2 signed char; 16-bit reads are `(short)((b2<<8)+b3)` (compiled as `mov ch,..; xor cx,dx`).
- `extra` (4th argument) is the debugger's resume record: [0] and [1] are the step flags (== 1), [4] is the
  ScriptDebugger* (ScriptDebugger::FindLine 0x00A3D4C0). include/ScriptDebugger.h declares only FindLine.
- Strings built by the interpreter are temporaries of one slot (ctor from `const char*`, L"" or default; operator+ result
  bound to a const reference): the EH states 0..3 follow source order CONST(4), RSADD(2), ADD(0x14).
- Vector add/sub use SSE on 16-aligned Vector3f locals (zero-initialised: `fldz; fst; fst; fstp`) into a `__m128`.
- Implementer slots used: ExecuteCommand(2), CompareGameDefinedStructure(7), WaitFor(11), WaitUntil(12),
  GetWaitUntilDelay(13), vf3C(15), vf40(16).

What blocks a match (the loop frame, not the opcode blocks):
1. Loop shape. The exe has the head test (`*pc == -1`, then the debugger stepping test) at the loop head with every
   `continue` a direct `jmp head`, and one shared `xor eax,eax` return-0 block laid out at the end. Every spelling tried
   (`for(;;)`, `while(true)`, `do/while`, `goto next`, `while(*pc != -1 && !stepping)`) gives either a rotated loop
   (head test duplicated at the bottom, all `continue`s merged into one trampoline, `*pc += 2` tails merged: ~90 bytes
   fewer) or the epilogue inlined after the head test.
2. Register assignment: the exe has this in esi, pc in edi, aux in ebx, code cached in eax across the switch (reloaded
   after the profiling call); ours swaps this and pc and does not keep code in eax.
3. Frame slot order (opcode at [esp+0x14], aux copy [0x24], code [0x28], debugger copy [0x68], startLine [0x5c],
   startDepth [0x64]) follows from 1 and 2.

The 54 `reference problems` the checker lists are the jump table (it is data in the exe, code addresses here).
