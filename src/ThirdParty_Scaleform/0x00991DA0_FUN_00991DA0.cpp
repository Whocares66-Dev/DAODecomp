struct RefThing { int refCount; void FUN_00924950(); };
struct Inner { int value; };
struct WrapperSource { Inner* inner; RefThing** ref; };
struct Wrapper { int value; RefThing* ref; void Assign(const WrapperSource& source); };
// Forwards reference-counted assignment and releases the old reference.
// FUNCTION: 0x00991DA0
void Wrapper::Assign(const WrapperSource& source) {
    value = source.inner->value;
    RefThing** p = source.ref;
    if (*p) ++(*p)->refCount;
    if (ref) ref->FUN_00924950();
    ref = *p;
}
