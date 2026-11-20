#include <string.h>
extern void* DAT_00AE56F8;
namespace Physics { class MemoryReadStream { public: int pad[2]; void vfunction8(const char*); }; }
class Stub { public: void NoOp_4(const char*); };
struct Elem { int data[8]; };
struct Vec { Elem* first; Elem* last; Elem* end; Physics::MemoryReadStream alloc; __forceinline Vec() { first=0; last=0; end=0; alloc.vfunction8("EASTL vector"); ((Stub*)&alloc)->NoOp_4("EASTL vector_map"); } void FUN_00439D00(int); void FUN_0043ADA0(Elem*, Elem*, void*); };
struct FeslObject { void* vtable; Vec vec; char name[32]; int value; FeslObject(const FeslObject*); };
// Copies the vector, name, and value from another object.
// FUNCTION: 0x0043C100
FeslObject::FeslObject(const FeslObject* other) : vtable(&DAT_00AE56F8) {
 value = other->value;
 vec.FUN_00439D00(other->vec.last - other->vec.first);
 vec.FUN_0043ADA0(other->vec.first, other->vec.last, (void*)(FeslObject* volatile&)other);
 strcpy(name, other->name);
}

