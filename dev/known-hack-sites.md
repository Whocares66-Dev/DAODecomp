# Known hack sites

Sites where a cast or helper is kept because the exe's bytes require it and no real type has been found yet.

## Model lists: IBaseObject pointer stored under an Object* element type

- Where: `CCObject::ApplyShownInRoomFlag` (0x0069A7A0), `CCObject::AppendModelObjects` (0x0069A920), `CCCreature::AppendModelObjects` (0x006B7330).
- Exe fact: the element type is `GraphicsStructures::Object*` (`ECDynArray<Object*>::s_default` at 0x00C1D1F0 is shared with the other Object* users, so the array cannot be `ECDynArray<IBaseObject*>`).
- The stored value is the raw `AnimModelLods::currentModel` pointer, which is the `IBaseObject` sub-object (RTTI: `IBaseObject` is at +8 of `Object`). It is stored with no adjustment and no null test; it is read back and used directly as the `IBaseObject*`.
- Measured with a `static_cast<Object*>(IBaseObject*)` at the push: `AppendModelObjects` becomes 77 bytes (original 43) and `ApplyShownInRoomFlag` 479 (original 376), because the downcast subtracts 8 and tests for null.
- Current spelling: `reinterpret_cast<Object*>` at the pushes and an `AsBaseObject` readback helper.
- Open question: what `currentModel` / `GetCurrentModel` / `GetModelObject` were declared as in the original so that an `Object*` array receives the sub-object pointer unadjusted (a `void*` return would do it, at the cost of casts at about 60 callers).
