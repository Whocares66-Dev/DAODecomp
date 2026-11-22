#include <string.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
struct RefOps { void (__thiscall *AddRef)(void*); void (__fastcall *Release)(void*, int); };
struct ResourceVTable { void* slots[5]; float (__thiscall *Height)(GFxResource*); float (__thiscall *Width)(GFxResource*); void* slot7; float (__thiscall *Rate)(GFxResource*); };
template<class T> struct GPtr { T* p; __forceinline T* GetPtr() const {return p;} __forceinline T* operator->() const {return p;} __forceinline GPtr& operator=(T* value) {if(value) reinterpret_cast<GRefCountBaseImpl*>(value)->AddRef(); if(p) p->Release(); p=value; return *this;} };
struct GFxSprite;
struct ObjectVTable { void* slots[18]; GFxResource* (__thiscall *GetResource)(GFxSprite*); void* slots2[60]; void (__thiscall *SetIndex)(GFxSprite*, int); };
struct GFxSprite { ObjectVTable* vtable; int pad; RefOps* refs; };
struct Entry { int index; GFxSprite* object; };
struct ArrayData { Entry* data; unsigned size; unsigned capacity; void FUN_00951750(unsigned); };
struct State { char pad[0x1c]; GFxSprite* object; };
struct View { int x,y,z,w,a,b; int pad[4]; float sx,sy; int tail; };
struct GFxMovieRoot { virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C(); virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C(); virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C(); virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C(); virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C(); virtual void SetView(View*); char pad4[0x14]; ArrayData entries; GFxSprite* current; GPtr<GFxResource> resource; char pad2c[8]; bool flag; char pad35[0x8b]; State* state; char padc4[0x30]; float inverseRate; char padf8[0x8c8]; bool dirty; char pad9c1[7]; bool changed; bool FUN_00955340(int, GFxSprite*); };
// Inserts a numbered object and updates the primary resource and view.
// FUNCTION: 0x00955340
bool GFxMovieRoot::FUN_00955340(int index, GFxSprite* object) {
 unsigned i=0;
 for (; i < entries.size; ++i) {
  if (entries.data[i].index >= index) {
   if (entries.data[i].index == index) return false;
   break;
  }
 }
 changed=true;
 if(object) object->refs->AddRef(object);
 ArrayData* arr=&entries;
 arr->FUN_00951750(arr->size+1);
 if(i < arr->size-1) memmove(arr->data+i+1, arr->data+i, (arr->size-i-1)*sizeof(Entry));
 Entry* e=arr->data+i;
 if(e) { e->index=index; if(object) object->refs->AddRef(object); e->object=object; }
 object->vtable->SetIndex(object,index);
 if(index==0) {
  current=object;
  GFxResource* r=object->vtable->GetResource(object);
  resource=r; GFxResource* q=resource.GetPtr(); GFxSprite* d=*reinterpret_cast<GFxSprite**>(reinterpret_cast<char*>(q) + 0x10);
  GFxSprite** target=&state->object;
  if(d) d->refs->AddRef(d);
  if(*target) (*target)->refs->Release(*target,0);
  *target=d;
  inverseRate=1.0f/(*reinterpret_cast<ResourceVTable**>(resource.GetPtr()))->Rate(resource.GetPtr());
  if(!flag) {
   r=object->vtable->GetResource(object);
   int h=(int)(*reinterpret_cast<ResourceVTable**>(r))->Width(r); int w=(int)(*reinterpret_cast<ResourceVTable**>(r))->Height(r);
   int h2=(int)(*reinterpret_cast<ResourceVTable**>(r))->Width(r); int w2=(int)(*reinterpret_cast<ResourceVTable**>(r))->Height(r);
   View v; v.x=w2; v.y=h2; v.z=0;v.w=0;v.a=w;v.b=h;v.sy=1.0f;v.sx=1.0f;v.tail=0;v.pad[3]=0;v.pad[2]=0;v.pad[1]=0;v.pad[0]=0;
   SetView(&v);
  }
 }
 dirty=true;
 object->refs->Release(object,0);
 return true;
}



