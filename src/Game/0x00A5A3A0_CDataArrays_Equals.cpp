extern "C" void __cdecl _invalid_parameter_noinfo();

#include "Math/VectorUA4f.h"
namespace Math { struct Vector4f; }
class Vector3 { public: static bool __cdecl NotEquals(const Vector3*, const Vector3*); };
namespace ECBase {
class ECString {
public:
    bool operator!=(ECString*);
    char pad0[28];
};
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;

    __forceinline unsigned size() {
        if (first == 0) return 0;
        return last - first;
    }
    __forceinline T& element(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& at(unsigned i) {
        if (first != 0 && i < size()) return element(i);
        return s_default;
    }
};
template<> class ECDynArray<Math::Vector4f> { public: int unk0; unsigned count; void* At(unsigned); };
}
namespace std { class wstring; template<class T> class vector { public: int unk0; T* first; T* last; unsigned size(); }; }
namespace std { struct wstring { int pad[7]; }; }
class Core {
public:
    int unk0;
    std::wstring* first;
    std::wstring* last;
    __forceinline unsigned size() {
        if (first == 0) return 0;
        return last - first;
    }
    template<class T> T* VectorAtOrEmpty(unsigned);
};
class CDataArrays {
public:
    virtual ~CDataArrays();
    virtual int Equals(const void*);
    virtual bool NotEquals(unsigned);
    ECBase::ECDynArray<int>* integers;
    ECBase::ECDynArray<float>* floats;
    ECBase::ECDynArray<int>* flags;
    ECBase::ECDynArray<unsigned>* objects;
    Core* strings;
    ECBase::ECDynArray<Math::Vector4f>* vectors;
    ECBase::ECDynArray<Math::Vector4f>* quaternions;
};
// FUNCTION: 0x00A5A3A0
int CDataArrays::Equals(const void* p) {
 const CDataArrays* other = (const CDataArrays*)p;
 if ((!other->flags && flags) || (other->flags && !flags)) return false;
 if (other->flags && flags) {
  if (other->flags->size() == flags->size()) {
   unsigned i = 0;
   while (i < flags->size()) {
    if (other->flags->at(i) != flags->at(i)) return false;
    ++i;
   }
  }
 }
 if ((!other->floats && floats) || (other->floats && !floats)) return false;
 if (other->floats && floats) {
  if (other->floats->size() == floats->size()) {
   unsigned i = 0;
   while (i < floats->size()) {
    if (other->floats->at(i) != floats->at(i)) return false;
    ++i;
   }
  }
 }
 if ((!other->integers && integers) || (other->integers && !integers)) return false;
 if (other->integers && integers) {
  if (other->integers->size() == integers->size()) {
   unsigned i = 0;
   while (i < integers->size()) {
    if (other->integers->at(i) != integers->at(i)) return false;
    ++i;
   }
  }
 }
 if ((!other->objects && objects) || (other->objects && !objects)) return false;
 if (other->objects && objects) {
  if (other->objects->size() == objects->size()) {
   unsigned i = 0;
   while (i < objects->size()) {
    if (other->objects->at(i) != objects->at(i)) return false;
    ++i;
   }
  }
 }
 if ((!other->strings && strings) || (other->strings && !strings)) return false;
 if (other->strings && strings) {
  Core* theirStrings = other->strings;
  unsigned ourSize = ((std::vector<ECBase::ECString>*)strings)->size();
  unsigned theirSize = ((std::vector<ECBase::ECString>*)theirStrings)->size();
  if (theirSize == ourSize) {
   for (unsigned i=0; i < strings->size(); ++i) {
    if (*(ECBase::ECString*)other->strings->VectorAtOrEmpty<std::wstring>(i) != (ECBase::ECString*)strings->VectorAtOrEmpty<std::wstring>(i)) return false;
   }
  }
 }
 if ((!other->vectors && vectors) || (other->vectors && !vectors)) return false;
 if (other->vectors && vectors && other->vectors->count == vectors->count) {
  for (unsigned i=0; i<vectors->count; ++i)
   if (Vector3::NotEquals((Vector3*)other->vectors->At(i), (Vector3*)vectors->At(i))) return false;
 }
 if ((!other->quaternions && quaternions) || (other->quaternions && !quaternions)) return false;
 if (other->quaternions && quaternions && other->quaternions->count == quaternions->count) {
  for (unsigned i=0; i<quaternions->count; ++i)
   if (Math::VectorUA4f::NotEquals4((float*)other->quaternions->At(i), (float*)quaternions->At(i))) return false;
 }
 return true;
}

