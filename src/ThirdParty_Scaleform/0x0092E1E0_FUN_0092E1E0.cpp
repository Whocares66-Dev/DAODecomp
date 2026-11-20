struct Holder { void* value; bool active; void* Set(void* p); };
void FUN_00928AD0(void* p);
// Assigns a pointer, releasing the previous owned value.
// FUNCTION: 0x0092E1E0
void* Holder::Set(void* p) { if(value != p) { if(value && active) { active = 0; FUN_00928AD0(value); } value = p; } int nonnull = p != 0; __assume(nonnull < 2); active = reinterpret_cast<bool&>(nonnull); return this; }

