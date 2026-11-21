template<class T> __forceinline void FxSwap(T& a, T& b) { T t=a; a=b; b=t; }
namespace OC3Ent { namespace Face { void* FxAlloc(unsigned); void FxFree(void*, unsigned); } }
struct FxArchive { void* stream; int mode; unsigned GetDword_0x10(); __forceinline bool IsSaving() const { return mode == 4 || mode == 2 || mode == 3; } void FUN_00A0C900(void*, int); };
struct FaceFXObject { void* FUN_00A0E2E0(void*); };
struct FxTicker { FxTicker* FUN_00A0E350(int*); };
template<class T> struct FxArray {
 T* data; unsigned capacity; unsigned size;
 __forceinline FxArray(unsigned n) : data(n == 0 ? 0 : (T*)OC3Ent::Face::FxAlloc(n * sizeof(T))), capacity(n), size(0) {}
 ~FxArray() { OC3Ent::Face::FxFree(data, capacity * sizeof(T)); }
};
// Serializes a four-byte element array through an archive.
// FUNCTION: 0x00A10B90
FxArchive* __fastcall FUN_00A10B90(FxArray<int>* self, void*, FxArchive* archive) {
 if (archive->GetDword_0x10() < 0x6a4 && (archive->mode == 0 || archive->mode == 1)) {
  int version = 0;
  ((FaceFXObject*)archive)->FUN_00A0E2E0(&version);
 }
 unsigned count = self->size;
 ((FxTicker*)archive)->FUN_00A0E350((int*)&count);
 if (archive->IsSaving()) {
  archive->FUN_00A0C900(self->data, count);
  return archive;
 }
 {
  FxArray<int> temp(count);
  archive->FUN_00A0C900(temp.data, count);
  FxSwap(self->data, temp.data);
  FxSwap(self->capacity, temp.capacity);
  self->size = count;
 }
 return archive;
}



