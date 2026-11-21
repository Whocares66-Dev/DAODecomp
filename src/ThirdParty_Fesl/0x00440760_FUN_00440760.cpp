#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
namespace Physics { struct MemoryReadStream { int unk0; void vfunction8(const char*); }; }
struct Stub { void NoOp_4(const char*); };
extern int DAT_00AE5758;
struct FeslObject { int unk[16]; FeslObject(const FeslObject*); };
struct Stream {
 int* unk0; int pad4[14]; int unk3C;
 int unk40[3]; Physics::MemoryReadStream unk4C; unsigned char unk50;
 void FUN_0043FD80(const int*);
 Stream* FUN_00440760(const Stream&);
};
__forceinline void init(int* v) {

 v[0] = 0; v[1] = 0; v[2] = 0;
 ((Physics::MemoryReadStream*)(v + 3))->vfunction8("EASTL vector");
 ((Stub*)(v + 3))->NoOp_4("EASTL vector_map");
}
__forceinline void copy(int* dst, const int* src) {
 ((Stream*)dst)->FUN_0043FD80(src);
 unsigned char flag = *((const unsigned char*)src + 16);
 _ReadWriteBarrier();
 *((unsigned char*)dst + 16) = flag;
}
// Copies the base and the embedded vector map.
// FUNCTION: 0x00440760
Stream* Stream::FUN_00440760(const Stream& other) {
 ((FeslObject*)this)->FeslObject::FeslObject((const FeslObject*)&other);
 unk0 = &DAT_00AE5758;
 init(unk40);
 unk3C = other.unk3C;
 copy(unk40, other.unk40);
 return this;
}


