struct RefCounted { int pad[17]; int refCount; };
struct FUN_009B5D70 {
    RefCounted* unk0;
    FUN_009B5D70(RefCounted* value);
};
// Stores the pointer and increments its reference count.
// FUNCTION: 0x009B5D70
FUN_009B5D70::FUN_009B5D70(RefCounted* value) {
    unk0 = value;
    ++value->refCount;
}
