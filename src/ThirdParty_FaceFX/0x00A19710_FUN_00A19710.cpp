namespace OC3Ent { namespace Face { void* FxAlloc(unsigned); void FxFree(void*, unsigned); } }
struct FxTarget { char data[0x58]; };
struct FaceFXObject { int unk0; int mode; char pad[8]; unsigned GetDword_0x10(); void* FUN_00A0E2E0(void*); void* FUN_00A0E350(unsigned*); };
void FUN_00A192E0(FaceFXObject*, FxTarget*);
void FUN_00A193F0_Construct(void*);
void FUN_00A19440(FxTarget*, FxTarget*);
struct Array { FxTarget* data; unsigned capacity; unsigned size; FaceFXObject* FUN_00A19710(FaceFXObject*); };
struct Temp { FxTarget* data; unsigned count; unsigned size; __forceinline Temp(unsigned n) { if(n==0) data=0; else data=(FxTarget*)OC3Ent::Face::FxAlloc(n*0x58); count=n; size=0; } ~Temp() { FUN_00A19440(data, data + size); OC3Ent::Face::FxFree(data, count * 0x58); } };
__forceinline bool Saving(FaceFXObject* a) {if(a->mode==4) return true; if(a->mode==2) return true; if(a->mode==3) return true; return false;}
template<class T> __forceinline T Exchange(T& destination,T value) { T previous=destination; destination=value; return previous; }
// Serializes the target array through an archive.
// FUNCTION: 0x00A19710
FaceFXObject* Array::FUN_00A19710(FaceFXObject* archive) {
 Array* self = this;

 if (archive->GetDword_0x10() < 0x6a4 && (archive->mode == 0 || archive->mode == 1)) { unsigned version = 0; archive->FUN_00A0E2E0(&version); }
 unsigned count = self->size;
 archive->FUN_00A0E350(&count);
 if (Saving(archive)) {
  for (unsigned i=0; i<count; ++i) FUN_00A192E0(archive, self->data+i);
  return archive;
 } else {
  unsigned capacity=count; Temp tmp(capacity);
  for (unsigned i=0; i<count; ++i) { FUN_00A193F0_Construct(tmp.data+i); FUN_00A192E0(archive,tmp.data+i); }
  tmp.data=Exchange(self->data,tmp.data);
  tmp.count=Exchange(self->capacity,capacity);
  tmp.size=Exchange(self->size,count);
 }
 return archive;
}



