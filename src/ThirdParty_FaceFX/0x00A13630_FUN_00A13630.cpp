#include <new>
#include <string.h>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
class FxFaceGraphNodeUserProperty {
public:
 char* data; unsigned capacity, size;
 FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty& other) {
  unsigned n; if (other.size == 0) n = 0; else n = other.size + 1;
  char* p; if (n == 0) p = 0; else p = (char*)FxAlloc(n); data = p; capacity = n; size = 0;
  unsigned length = other.size; char* source = other.data; memcpy(data, source, length); size = other.size;
  if (size) data[size] = 0;
 }
 ~FxFaceGraphNodeUserProperty();
};
template<class T> class FxArray {
public:
 T* data; unsigned capacity, size;
 FxArray(unsigned n) { if (n == 0) data = 0; else data = (T*)FxAlloc(n * sizeof(T)); capacity=n; size=0; }
 ~FxArray();
 void FUN_00A13630(const T& value);
};
}}
using namespace OC3Ent::Face;
void FUN_00A13EB0_(FxFaceGraphNodeUserProperty*, const FxFaceGraphNodeUserProperty&);
void FUN_00A133A0(FxFaceGraphNodeUserProperty*, FxFaceGraphNodeUserProperty*);
namespace OC3Ent { namespace Face {
template<> inline FxArray<FxFaceGraphNodeUserProperty>::~FxArray() { FUN_00A133A0(data, data+size); FxFree(data, capacity*sizeof(*data)); }
template<class T> __forceinline void Swap(T& a, T& b) { T old=a; a=b; b=old; }
// Appends a property, growing and copying the array as needed.
// FUNCTION: 0x00A13630
template<> void FxArray<FxFaceGraphNodeUserProperty>::FUN_00A13630(const FxFaceGraphNodeUserProperty& value) {
 if (size >= capacity) {
  unsigned n = capacity == 0 ? 1 : capacity * 2;
  FxArray temp(n);
  while (temp.size < size) {
   const FxFaceGraphNodeUserProperty* src = data + temp.size;
   FxFaceGraphNodeUserProperty* dest = temp.data + temp.size;
   new (dest) FxFaceGraphNodeUserProperty(*src);
   ++temp.size;
  }
  FUN_00A13EB0_(temp.data + temp.size, value);
  ++temp.size;
  Swap(data,temp.data); Swap(capacity,temp.capacity); Swap(size,temp.size);
 } else { FUN_00A13EB0_(data+size,value); ++size; }
}
}}


