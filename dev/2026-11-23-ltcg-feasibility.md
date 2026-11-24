# LTCG feasibility: do /GL + /LTCG reproduce the functions set aside as `LTCG:`? (2026-11-23)

The question: functions are set aside when their per-file compile differs only in whole-program effects:
- register conventions;
- argument-free calls;
- destructors kept out of line;
- callers relying on what a callee leaves untouched.

Can our honest source, compiled /GL and linked /LTCG the way the game was built, give those bytes?

## The tool

`tools/ltcg/ltcg_probe.py <address> <target.cpp> [helper.cpp ...] [--caller caller.cpp] [--include-target]` links a
minimal whole program around one function and compares the linked code with the exe's:
- **Build:** the units are compiled with the game's flags (a file's own `// FLAGS:` line is honoured), plus /GL in the
  LTCG mode, then linked by link.exe (/LTCG in that mode) with /FORCE:UNRESOLVED. Callees with no body in the link stay
  unresolved; the code generator then knows nothing about them.
- **Comparison:** the target's code is read from the image at its map address and compared with the exe's instruction
  by instruction. Absolute addresses and call/jump targets outside the function are masked; registers, stack offsets
  and branch structure are not.
- **Mode `plain`:** the same link without /GL and /LTCG. It reproduces the per-file checker's result in every case
  tried, which validates the harness.
- **Probe inputs:** helpers (callee bodies, address escapes) and callers (an entry with an 8-byte-aligned local, which
  calls the target) are in `tools/ltcg/probes/`.

What the whole program has to model, learnt along the way:
1. **Callee bodies must be in the link.** A callee with no body is opaque to the code generator, exactly as per file.
2. **Each function's visibility must be the exe's.** With one known caller and no escaping address, LTCG gives a
   function a custom convention. Examples: `this` in eax for `SetIdentity`; `this` in eax and the argument in ecx for
   `RemoveFromCreatureTree`; the argument-free stream constructor taking `this` on the stack. The exe keeps the
   standard convention for most of these functions.
   - The probes reproduce the exe's convention when the function's address escapes: a handler table, a vtable, other
     users.
   - Whether a function escapes is a property of the whole program.
3. **Stack alignment comes from the root.** A function with 8-byte-aligned locals (the stringstream) realigns its own
   frame (`push ebp; mov ebp,esp; and esp,-8`) when it can be called from code that doesn't guarantee alignment. That
   happens when it is the entry, when it is /INCLUDEd (externally visible), or when its address escapes. Even an
   aligned IL caller didn't remove the realignment for an escaping function. The exe has no realignment in
   GetObjectNameByID, so its real call path must make the alignment known.

## Results (6 of the set-asides, chosen for different mechanisms)

| Function | Mechanism | Per file | /GL + /LTCG |
|---|---|---|---|
| GRenderer::Cxform::Cxform 0x009791D0 | caller relies on the callee keeping ecx (`call SetIdentity; mov eax,ecx; ret`) | differs | **IDENTICAL** (SetIdentity's body in the link, its address escaping) |
| SoundManager::AppendTableCellPath 0x005B8BB0 | argument load order, since the callee GetStringByRowId ignores `this` | differs (score 5) | **IDENTICAL** (the callee's body in the link, its address escaping) |
| GuiFSCommand::GetObjectNameByID 0x007160B0 | argument-free stringstream constructor (0x004D2A20) | differs (328) | the argument-free clone **is produced** (no `push 3/push 1`), but `this` goes on the stack instead of in ecx, and the frame is realigned: not identical |
| RefHandle::RefHandle 0x00812E80 | relies on the base constructor returning `this` | differs | not identical: LTCG gives RefHandle itself a custom convention (`this` in esi) with one caller |
| CCArea::RemoveFromCreatureTree 0x0067D0F0 | the original loads the argument into edx, leaving ecx | differs (2) | not identical. Without escapes LTCG customises both functions; with both addresses escaping it gives the per-file form (ecx) |
| PHYToBlueprintBuilder::SetD6LinearLimit 0x005AFE90 | the same edx-for-ecx choice | differs (2) | not identical, as above. Other flag sets per file (/O1, /Ox, /Oy-, /Ob2, /arch:SSE, /fp:fast, /GS-) don't give it either |

Notes on the misses:
- **The two edx cases look like interprocedural register knowledge.** The exe leaves ecx alive across the call, which
  is only useful if the target's callers know it does. A minimal program with the address escaping can't show that;
  one without the escape changes the convention instead.
- **The convention cases need the true set of callers** and the true visibility of every function involved.

## Conclusions

1. **The whole-program build is a credible path for the "caller knows the callee" class.**
   - Cxform and AppendTableCellPath came out byte-identical as soon as the callee's real body and its real visibility
     were in the link.
   - These need no source trick; the honest source is right.
2. **For the "convention" class, minimal programs aren't decisive.** That covers the argument-free clone's exact form,
   custom or standard conventions, register preservation and stack realignment. Each depends on the complete program:
   all callers, which addresses escape, how the code is reached from WinMain.
   - In 3 of 6 probes LTCG chose conventions the exe doesn't have.
   - So whether the final build reproduces them can only be judged on the (nearly) whole program, and the result
     isn't guaranteed. The exe keeps standard conventions for many functions that our probes customised. That
     suggests a visibility we don't model yet: callers outside the IL objects, address-taken uses, or how the
     original libraries were partitioned.
3. **What the measuring link and build recipe must do:**
   - compile every unit /GL with its own flags (`// FLAGS:` lines such as GUICharGen's `/EHs`);
   - link /LTCG with the game's /OPT settings;
   - keep the real call graph: every caller and every address-taken use (vftables, handler tables);
   - an entry chain that aligns the stack as WinMain does.

   Today's measuring link (`scratch/link_try2.py`) links non-/GL objects: add a /GL object set and an /LTCG link
   beside it. Unresolved externals are fine for measurement (/FORCE:UNRESOLVED leaves them opaque), but every missing
   body is a callee the code generator can't see.
4. **A per-function check exists for class 1.** It's `ltcg_probe.py` with the callee bodies, an escape for each
   function whose exe convention is standard, and a caller.
   - It gives a reliable yes for "caller knows the callee" cases (2 of 2 reproduced).
   - For class 2 it gives only a direction (does LTCG produce the effect at all, e.g. the argument-free clone), not a
     verdict.
   - Recommend splitting the `LTCG:` set-asides into these two classes. Class 1 can be confirmed one at a time with
     the probe; class 2 waits for the whole-program build.
