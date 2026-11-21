#include <new>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
class FxFaceGraphNodeUserProperty;
}}
void FUN_00A19440(void*, void*);
void FUN_00A13EB0_(OC3Ent::Face::FxFaceGraphNodeUserProperty*, const OC3Ent::Face::FxFaceGraphNodeUserProperty&);
class FxBoneRec { public: int unk[22]; FxBoneRec(const FxBoneRec&); };
template<class T> class FxArrayBase {
public:
 T* data; unsigned capacity, size;
 FxArrayBase(unsigned n) { T* p; if (n == 0) p = 0; else p = (T*)OC3Ent::Face::FxAlloc(n * sizeof(T)); data = p; capacity=n; size=0; }
 ~FxArrayBase() { FUN_00A19440(data, data + size); OC3Ent::Face::FxFree(data, capacity * sizeof(T)); }
};
template<class T> __forceinline void Swap(T& a, T& b) { T t=a; a=b; b=t; }
template<class T> class FxArray : public FxArrayBase<T> { public: void FUN_00A195D0(const OC3Ent::Face::FxFaceGraphNodeUserProperty&); };
// Appends a record, growing the backing storage when necessary.
// FUNCTION: 0x00A195D0
template<> void FxArray<FxBoneRec>::FUN_00A195D0(const OC3Ent::Face::FxFaceGraphNodeUserProperty& value) {
 if (size >= capacity) {
  unsigned n = capacity == 0 ? 1 : capacity * 2;
  FxArrayBase<FxBoneRec> temp(n);
  while (temp.size < size) {
   const FxBoneRec* source = data + temp.size; FxBoneRec* dest = temp.data + temp.size; new (dest) FxBoneRec(*source);
   ++temp.size;
  }
  FUN_00A13EB0_((OC3Ent::Face::FxFaceGraphNodeUserProperty*)(temp.data + temp.size), value);
  ++temp.size;
  Swap(data, temp.data); Swap(capacity, temp.capacity); Swap(size, temp.size);
 } else {
  FUN_00A13EB0_((OC3Ent::Face::FxFaceGraphNodeUserProperty*)(data + size), value);
  ++size;
 }
}
