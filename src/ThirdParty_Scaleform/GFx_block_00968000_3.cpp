#include <intrin.h>
#include <string.h>

struct Event { int a; int b; short c; char d, e, f, g; };
struct Flag { char value; __forceinline bool Test() { return value != 1; } };
struct Data { char pad[0xab4]; char unkAB4; char pad2[0x31]; Flag unkAE6; };
class GFxSprite {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual Data* v16();
 virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
 virtual void OnButtonEvent(Event*);
 bool FUN_00967F80();
 bool FUN_00968210(int, int);
};
// Dispatches a button event when the sprite is eligible.

struct Ref;
struct Item;
struct ItemOps { void (__thiscall *first)(Item*); void (__fastcall *second)(Item*, int); };
struct Item { void** vtable; int unk4; ItemOps* unk8; void FUN_00964E30(float); void FUN_00965C90(Ref); };
struct Context { void FUN_00965B60(void*, void*, int); Item** FUN_00966F30(Item**); };

struct GASEnvironment;
struct Ref { int x; Ref(const Ref& r) : x(r.x) {} };
struct GASValue { Ref FUN_00983980(GASEnvironment*, int) const; float FUN_00983A20(GASEnvironment*) const; };
struct Names { char pad[0x230]; void* unk230; void* unk234; };
struct Arg { Names* names; };
struct Name { char pad[0x10]; unsigned unk10; };
struct GASObject { bool vfunction13(Arg*, Name**, GASValue*, void*); };
struct GASMovieClipObject : GASObject { bool FUN_0096A240(Arg*, Name**, GASValue*, void*); };
// Updates the clip for special names before delegating the assignment.

struct Object;
struct Methods {
    void (__fastcall *addref)(Object*);
    void (__fastcall *release)(Object*, int);
};
struct Object { int unk0, unk4; Methods* unk8; };
struct Array { Object** unk0; unsigned unk4; void FUN_00951840(unsigned); };


// Appends a reference, acquiring the incoming object and releasing the replaced object.

struct GMemory { static void* __stdcall Alloc(unsigned int size); static void* __stdcall Realloc(void* ptr, unsigned int newSize); };
__forceinline bool Policy(unsigned f) { return (f >> 1) & 1; }
template<class T> struct GArrayDataBase {
    T* data; unsigned size; unsigned capacity;
    void Resize(unsigned newSize);
    __forceinline void Init() { data = 0; size = 0; capacity = 0; }
    __forceinline void Reserve() {
        unsigned c = capacity;
        unsigned f = c >> 30;
        if (f == 0 || !Policy(f) || (c & 0x3fffffff) <= 15) {
            capacity = (c & 0xc000000f) | 0xf;
            if (data != 0) {
                data = (T*)GMemory::Realloc(data, 0x3c);
            } else {
                data = (T*)GMemory::Alloc(0x3c);
                memset(data, 0, 0x3c);
            }
        }
    }
};
struct Pool {
    char* cur; char* start; char* end; char* last;
    GArrayDataBase<char*> blocks;
    int unk1C;
    Pool* FUN_0096B440();
};
// Starts a pool with its first 0x200-byte block.

struct GFxResourceData {
    char pad0[0x1c];
    void* p;
};

struct GFxFinal {
    char pad0[0x24];
    int value;
};

struct GFxSpriteDef {
    char pad0[0x10];
    GFxResourceData* GFxResource_data;
    int vfunction23();
};

// From src/ThirdParty_Scaleform/0x00968210_FUN_00968210.cpp
// FUNCTION: 0x00968210
bool GFxSprite::FUN_00968210(int, int) {
 if (FUN_00967F80() && v16()->unkAB4 && v16()->unkAE6.Test()) {
  Event e; e.a=0x4000; e.b=0; e.c=0; e.d=0; e.e=-1; e.f=0; e.g=0;
  OnButtonEvent(&e);
 }
 return true;
}

// From src/ThirdParty_Scaleform/0x0096A240_FUN_0096A240.cpp
// FUNCTION: 0x0096A240
bool GASMovieClipObject::FUN_0096A240(Arg* arg, Name** name, GASValue* value, void* extra) {
 Context* ctx = (Context*)((char*)this - 0x10);
 Item* temp;
 ctx->FUN_00966F30(&temp);
 Item* item = temp;
 _ReadWriteBarrier();
 if (!item || ((Item* (__thiscall *)(Item*))item->vtable[0x54/4])(item) != item)
   ctx->FUN_00965B60(arg, name, 0);
 if (item && ((unsigned char)((*name)->unk10 >> 31) & 1)) {
   if (*name == arg->names->unk230) {
     item->FUN_00965C90(value->FUN_00983980(((GASEnvironment* (__thiscall *)(Item*))item->vtable[0x5c/4])(item), -1));
   } else if (*name == arg->names->unk234) {
     float f = value->FUN_00983A20(((GASEnvironment* (__thiscall *)(Item*))item->vtable[0x5c/4])(item));
     item->FUN_00964E30(f);
   }
 }
 bool result = GASObject::vfunction13(arg, name, value, extra);
 if (item) item->unk8->second(item, 0);
 return result;
}

// From src/ThirdParty_Scaleform/0x0096B1B0_FUN_0096B1B0.cpp
// FUNCTION: 0x0096B1B0
void __fastcall FUN_0096B1B0(Array* self, int, Object** value)
{
    unsigned count = self->unk4 + 1;
    self->FUN_00951840(count);
    Object** slot = self->unk0 + count - 1;
    if (*value) (*value)->unk8->addref(*value);
    if (*slot) (*slot)->unk8->release(*slot, 0);
    *slot = *value;
}

// From src/ThirdParty_Scaleform/0x0096B440_FUN_0096B440.cpp
// FUNCTION: 0x0096B440
Pool* Pool::FUN_0096B440() {
    GArrayDataBase<char*>* a = &blocks;
    a->Init();
    unk1C = 0;
    char* p = (char*)GMemory::Alloc(0x204);
    a->Reserve();
    unsigned n = a->size + 1;
    a->Resize(n);
    a->data[n - 1] = p;
    end = p + 0x200;
    start = p;
    cur = p;
    last = p;
    if (p) *p = 0;
    return this;
}

// From src/ThirdParty_Scaleform/0x0096BE60_FUN_0096BE60.cpp
// FUNCTION: 0x0096BE60
int GFxSpriteDef::vfunction23() {
    return ((GFxFinal*)GFxResource_data->p)->value;
}
