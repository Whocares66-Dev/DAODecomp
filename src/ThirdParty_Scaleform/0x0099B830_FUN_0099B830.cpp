struct RefCounted { int pad[3]; int count; };
struct First { int pad[3]; void FUN_00980E00(const void*, int); };
struct Second { int pad[3]; void FUN_00982A50(const void*); };
struct Object {
 int unk0; RefCounted* ref; First first; Second second;
 Object* FUN_0099B830(const Object& other);
};
__forceinline void copyParts(First* dst, const First* src) {
 dst->FUN_00980E00(src, 0);
 ((Second*)(dst + 1))->FUN_00982A50(src + 1);
}
// Copies fields and embedded objects, incrementing the shared reference count.
// FUNCTION: 0x0099B830 Object::FUN_0099B830
Object* Object::FUN_0099B830(const Object& other) {
 unk0 = other.unk0;
 ref = other.ref;
 ++ref->count;
 copyParts(&first, &other.first);
 return this;
}
