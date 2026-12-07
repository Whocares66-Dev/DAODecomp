# Known hack sites (no ordinary C++ form found)

## ClientScriptCommand::GETLOCALSTRING (0x006D6210)

The exe keeps the float result and the script variable key at the same stack address:

- `FLDZ; FSTP [ESP+0x14]` at 0x006D624B initialises the float result.
- Every branch passes `LEA ECX,[ESP+0x14]` as `&key` (0x006D634F, 0x006D63C4, 0x006D643D) and the float branch stores
  the result back with `FSTP [ESP+0x14]` (0x006D63D0): the key (8 bytes, +0x14..+0x1B) and the float share one slot.
- The object id is at +0x1C (`LEA EAX,[ESP+0x1C]` at 0x006D6270), the frame is 0x64.

Separate block-local `ScriptVariableKey key(...)` objects give a 0x68 frame (the keys do not share the float's slot), and a
placement new adds a null-check temporary (also 0x68). The source therefore keeps one `locals` struct
`{ union { float fval; int keyStorage[2]; }; int objectId; }` and builds the key in `keyStorage` with the explicit constructor
call `key.ScriptVariableKey::ScriptVariableKey(table, &name, 1)` (3 sites; the same in-place construction the exe does).

## ISceneInstance::UpdateSky (0x00538FA0)

`sky[5..8] = atmosphere->v120..v150` is a 64-byte struct copy. Assigning `Math::Matrix4x4f` instead compiles 8 bytes longer;
no ordinary 64-byte engine type copies the same way, so the local `SkyMatrix { int data[16]; }` stays.
