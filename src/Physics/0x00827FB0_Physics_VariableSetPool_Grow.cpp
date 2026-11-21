#include <intrin.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
void* __cdecl operator_new(unsigned int size);
namespace std {
template<class T> struct vector {
 int head; T* first; T* last; T* end;
 void push_back(const T& value);
 void resize(unsigned int size);
 __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
};
}
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
namespace Physics {
template<class T> class PhysicsNxActorVariableSet;
template<class T> class VariableSetPool {
public:
 std::vector<void*> unk00;
 std::vector<unsigned int> unk10;
 bool Grow(unsigned int count);
};
}
// FUNCTION: 0x00827FB0
template<> bool Physics::VariableSetPool<Physics::PhysicsNxActorVariableSet<NxVec3> >::Grow(unsigned int count)
{
 unsigned int n = count;
 if (count <= 1) n = 1;
 unsigned char* block = (unsigned char*)operator_new(n * 0x18);
 if (block == 0) return false;
 reinterpret_cast<void*&>(count) = (void*)block;
 unk00.push_back(reinterpret_cast<void*&>(count));
 std::vector<unsigned int>& list = unk10;
 unsigned int idx = list.size();
 list.resize(idx + n);
 if (n > 0) {
  count = idx * 4;
  do {
   unsigned int* slot;
   if (list.first == 0 || idx >= list.size())
    slot = (unsigned int*)&ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3>*>::s_default;
   else {
    slot = list.first;
    _ReadWriteBarrier();
    (char*&)slot += count;
   }
   _ReadWriteBarrier();
   count += 4;
   *slot = (unsigned int)block;
   ++idx;
   block += 0x18;
   --n;
  } while (n != 0);
 }
 return true;
}
