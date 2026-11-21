// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8: all 224 function bytes and EH code match. Checker incorrectly parses FUN_00A194F0 inside compiler-generated EH handler and funcinfo symbols as their target address, yielding two false name errors at 0x00AC9959 and 0x00BE4FDC. Placement-copy source and destination temporaries and inline swaps matched instructions; helper name variations leave the errors unchanged.
#include <new>
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
}}
void FUN_00A19440(void*, void*);
class FxBoneRec { public: int unk[22]; FxBoneRec(const FxBoneRec&); };
template<class T> class FxArrayBase {
public:
 T* data; unsigned capacity, size;
 FxArrayBase(unsigned n) { T* p; if (n == 0) p = 0; else p = (T*)OC3Ent::Face::FxAlloc(n * sizeof(T)); data = p; capacity=n; size=0; }
 ~FxArrayBase() { FUN_00A19440(data, data + size); OC3Ent::Face::FxFree(data, capacity * sizeof(T)); }
};
template<class T> __forceinline void Swap(T& a, T& b) { T t=a; a=b; b=t; }
template<class T> class FxArray : public FxArrayBase<T> { public: void FUN_00A194F0(unsigned); };
// Expands the array and copies its records into the new storage.
// FUNCTION: 0x00A194F0
template<> void FxArray<FxBoneRec>::FUN_00A194F0(unsigned n) {
 if (n > capacity) {
  FxArrayBase<FxBoneRec> temp(n);
  while (temp.size < size) {
   const FxBoneRec* source = data + temp.size; FxBoneRec* dest = temp.data + temp.size; new (dest) FxBoneRec(*source);
   ++temp.size;
  }
  Swap(data, temp.data);
  Swap(capacity, temp.capacity);
  Swap(size, temp.size);
 }
}




