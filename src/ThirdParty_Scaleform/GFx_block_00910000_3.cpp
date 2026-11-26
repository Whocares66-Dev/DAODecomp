#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include <new>
#include "GFxResource.h"
#include "GFxPlaceObject2.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include "GFile.h"  // verified class header (tools/adopt.py)
#include "GImage.h"
#include "GImageInfo.h"

int __stdcall FUN_0090F000(const char* a, const char* b);

// Scaleform stores a resource kind followed by a resource pointer or binding index.
struct GFxResourceHandle {
    int kind;
    union {
        GFxResource* resource;
        unsigned index;
    };

    void Assign(const GFxResourceHandle& other);
};

// Copies a reference-counted resource handle.

class GFxMorphCharacterDef : public GFxResource { public: GFxMorphCharacterDef() throw(); void FUN_0095D310(void*, int, int); char pad[0xe4]; };
struct Key { unsigned value; Key(unsigned v): value(v) {} Key(const Key& k): value(k.value) {} };
class ResourceTableOwner { public: void FUN_0091BB70(Key, GFxResource*); };
class Stream { public: char pad[0x15]; char unk15; char pad16[0x12]; int unk28; int unk2C; char pad30[4]; unsigned char* unk34; void FUN_00915C40(int); };
struct Loader { char pad[0x1c]; char unk1C[0xc]; ResourceTableOwner* unk28; int unk2C; Stream stream; char pad68[0x27c]; int unk2E4; char pad2E8[0x28]; Stream* unk310; };
void FUN_009105E0(char*, const char*, int);
// Reads a morph shape identifier, constructs its resource, and registers it.

struct FUN_00916630_Stream {
 char pad[0x15]; unsigned char flag; char pad16[0x12]; int pos; int end; int unk30; unsigned char* data;
 void FUN_00915C40(int);
 char* FUN_009160B0();
 __forceinline unsigned short Read16() {
  flag=0; if (end-pos < 2) FUN_00915C40(2);
  unsigned short v=(data[pos+1]<<8)|data[pos]; pos+=2; return v;
 }
};
struct Input { char pad[0x30]; FUN_00916630_Stream stream; char pad2[0x310-0x30-sizeof(FUN_00916630_Stream)]; FUN_00916630_Stream* other; };
struct ResourceId { unsigned int id; __forceinline ResourceId(unsigned int n):id(n) {} __forceinline ResourceId(const ResourceId& n):id(n.id) {} };
struct Result { unsigned int id; GFxResource* resource; };
void FUN_00910540(FUN_00916630_Stream*, const char*, ...);
void FUN_00910350(Result*, Input*, ResourceId, char*, char*, unsigned short, unsigned short, unsigned short);
// Reads external image metadata and creates its resource.

class ScaleformState {
public:
 char pad[0x15]; unsigned char unk15; char pad16[0x12]; int pos, end; char pad30[4]; unsigned char* data;
 __forceinline unsigned short Read16() { unsigned short v = data[pos] | (data[pos+1] << 8); pos += 2; return v; }
 bool FUN_00915C40(int); void FUN_009165C0(float*); bool FUN_00915AF0();
};
struct ResourceEntry { int type; GFxResource* resource; };
struct ResourceKey { unsigned value; ResourceKey(unsigned v) : value(v) {} };
class ResourceTable { public: bool FUN_0091A880(ResourceEntry*, ResourceKey); };
class Holder : public GFxResource { public: void FUN_009100F0(float*); void FUN_00910130(float*); };
struct Context { char pad[0x1c]; char log[12]; ResourceTable* table; char pad2c[4]; ScaleformState stream; char pad64[0x310-0x30-sizeof(ScaleformState)]; ScaleformState* current; };
void FUN_009105B0(char*, const char*, ...);
void FUN_009105E0(char*, const char*, ...);
// Reads a scaling grid and applies it to a matching resource.

struct Object;
struct Unnamed { unsigned char* current; unsigned remaining; void* head; void* FUN_00917640(unsigned); void FUN_009585D0(Object*, int); };
struct Allocator { char pad0[0x10]; Unnamed pool; };
template<class T> struct GArrayDataBase { T* data; unsigned size; unsigned capacity; void Resize(unsigned); };
struct Object { char pad0[0x1c]; char unk1C[0xc]; Allocator* unk28; char pad2C[0x2b8]; unsigned unk2E4; char pad2E8[4]; GArrayDataBase<GFxPlaceObject2*> unk2EC[1]; };
void FUN_009105E0(char*, const char*, ...);
// Reads a placement object and appends it to the current array.

// From src/ThirdParty_Scaleform/0x00910240_FUN_00910240.cpp
// FUNCTION: 0x00910240
void GFxResourceHandle::Assign(const GFxResourceHandle& other) {
    if (other.kind == 0 && other.resource)
        reinterpret_cast<GFxResource*>(other.resource)->AddRef();
    if (kind == 0 && resource)
        resource->Release();
    kind = other.kind;
    index = other.index;
}

// From src/ThirdParty_Scaleform/0x009109A0_FUN_009109A0.cpp
// FUNCTION: 0x009109A0
void __stdcall FUN_009109A0(Loader* loader, int arg) {
    Stream* stream = loader->unk310;
    if (!stream) stream = &loader->stream;
    stream->unk15 = 0;
    if (stream->unk2C - stream->unk28 < 2) stream->FUN_00915C40(2);
    unsigned char* base = stream->unk34;
    int pos = stream->unk28;
    unsigned char* p = base + pos;
    pos += 2;
    unsigned short id = p[0] | (p[1] << 8);
    stream->unk28 = pos;
    FUN_009105E0(loader->unk1C, "  ShapeMorphLoader: id = %d\n", id);
    void* mem = GMemory::Alloc(0xe4);
    GFxMorphCharacterDef* shape = mem ? ::new(mem) GFxMorphCharacterDef() : 0;
    shape->FUN_0095D310(loader, arg, 1);
    if (!loader->unk2E4) { Key key(id); loader->unk28->FUN_0091BB70(key, shape); }
    if (shape) shape->Release();
}

// From src/ThirdParty_Scaleform/0x009110D0_FUN_009110D0.cpp
// FUNCTION: 0x009110D0
void __stdcall FUN_009110D0(Input* input, int* tag) {
 FUN_00916630_Stream* stream = !input->other ? &input->stream : input->other;
 Result result; result.id=(input->other ? input->other : &input->stream)->Read16();
 unsigned short fmt=(input->other ? input->other : &input->stream)->Read16();
 unsigned short w=(input->other ? input->other : &input->stream)->Read16();
 unsigned short h=(input->other ? input->other : &input->stream)->Read16();
 char* exp=stream->FUN_009160B0();
 char* name=stream->FUN_009160B0();
 FUN_00910540(stream,"  DefineExternalImage: tagInfo.TagType = %d, id = 0x%X, fmt = %d, name = '%s', exp = '%s', w = %d, h = %d\n",*tag,result.id,fmt,name,exp,w,h);
 FUN_00910350(&result,input,ResourceId(result.id),name,exp,fmt,w,h);
 if (!result.id && result.resource) result.resource->Release();
 if (name) GMemory::Free(name);
 if (exp) GMemory::Free(exp);
}

// From src/ThirdParty_Scaleform/0x009113E0_FUN_009113E0.cpp
// FUNCTION: 0x009113E0
void __stdcall FUN_009113E0(Context* ctx, int unused) {
 ScaleformState* s = ctx->current;
 if (!s) s = &ctx->stream;
 s->unk15 = 0;
 if (s->end - s->pos < 2) s->FUN_00915C40(2);
 unsigned id = s->Read16();
 float rect[4];
 s->FUN_009165C0(rect);
 if (s->FUN_00915AF0()) FUN_009105E0(ctx->log, "Scale9GridLoader, id=%d, x=%d, y=%d, w=%d, h=%d\n", id, (int)rect[0], (int)rect[1], (int)rect[2], (int)rect[3]);
 if (rect[0] >= rect[2]) { FUN_009105B0(ctx->log, "Scale9Grid has negative width %f\n", (rect[2]-rect[0])/20.0); return; }
 if (rect[1] >= rect[3]) { FUN_009105B0(ctx->log, "Scale9Grid has negative height %f\n", (rect[3]-rect[1])/20.0); return; }
 ResourceEntry entry = {0, 0};
 if (ctx->table->FUN_0091A880(&entry, id)) {
  if (entry.type) return;
  Holder* h = (Holder*)entry.resource;
  if (!h) return;
  if ((h->GetResourceTypeCode() & 0xff00) == 0x8400) h->FUN_00910130(rect);
  else if ((h->GetResourceTypeCode() & 0xff00) == 0x8100) h->FUN_009100F0(rect);
 }
 if (!entry.type && entry.resource) entry.resource->Release();
}

// From src/ThirdParty_Scaleform/0x00911A70_FUN_00911A70.cpp
// FUNCTION: 0x00911A70
void __stdcall FUN_00911A70(Object* object, int* tag) {
 if (*tag == 4) FUN_009105E0(object->unk1C, "  PlaceObject\n");
 else if (*tag == 0x1a) FUN_009105E0(object->unk1C, "  PlaceObject2\n");
 else if (*tag == 0x46) FUN_009105E0(object->unk1C, "  PlaceObject3\n");
 Unnamed* pool = &object->unk28->pool;
 void* p;
 if (pool->remaining >= 0x6c) { p = pool->current; pool->current += 0x6c; pool->remaining -= 0x6c; }
 else p = pool->FUN_00917640(0x6c);
 GFxPlaceObject2* placement = p ? &static_cast<GFxPlaceObject2*>(p)->GFxPlaceObject2::GFxPlaceObject2() : 0;
 reinterpret_cast<Unnamed*>(placement)->FUN_009585D0(object, *tag);
 GArrayDataBase<GFxPlaceObject2*>* array = &object->unk2EC[object->unk2E4];
 unsigned size = array->size + 1;
 array->Resize(size);
 array->data[size - 1] = placement;
}

// From src/ThirdParty_Scaleform/0x00913280_FUN_00913280.cpp
// FUNCTION: 0x00913280
int FUN_00913280(GFile* file)
{
    if (file == 0)
        return 0;

    int pos = (*reinterpret_cast<int (__thiscall***)(GFile*)>(file))[4](file);
    int format = 1;
    void** __restrict vtable = *reinterpret_cast<void***>(file);
    unsigned char buf[4];
    buf[0] = 0; buf[1] = 0; buf[2] = 0; buf[3] = 0;
    int bytesRead = reinterpret_cast<int (__thiscall*)(GFile*, unsigned char*, int)>(vtable[10])(file, buf, 4);
    if (bytesRead <= 0)
        return 1;

    switch (buf[0])
    {
    case 'C':
    case 'F':
        if (buf[1] == 'W')
        {
            if (buf[2] == 'S')
                format = 2;
        }
        else if (buf[1] == 'F' && buf[2] == 'X')
        {
            format = 3;
        }
        break;
    case 0xFF:
        if (buf[1] == 0xD8)
            format = 10;
        break;
    case 0x89:
        if (buf[1] == 'P' && buf[2] == 'N' && buf[3] == 'G')
            format = 11;
        break;
    case 'G':
        if (buf[1] == 'I')
        {
            if (buf[2] == 'F' && buf[3] == '8')
                format = 12;
        }
        else if (buf[1] == 'F' && buf[2] == 'X')
        {
            format = 3;
        }
        break;
    case 'D':
        if (buf[1] == 'D' && buf[2] == 'S')
            format = 14;
        break;
    }

    (*reinterpret_cast<int (__thiscall***)(GFile*, int, int)>(file))[14](file, pos, 0);

    if (format == 1)
    {
        const char* path = (*reinterpret_cast<const char* (__thiscall***)(GFile*)>(file))[1](file);
        if (path != 0)
        {
            const char* ext = strrchr(path, '.');
            if (FUN_0090F000(ext, ".tga") == 0)
                format = 13;
        }
    }

    return format;
}

// From src/ThirdParty_Scaleform/0x00913AE0_FUN_00913AE0.cpp
// FUNCTION: 0x00913AE0
GImageInfo* FUN_00913AE0() {
 GImage* image = new GImage(GImageBase::Image_ARGB_8888,0x39,0x24);
 if (image) {
  int y=0;
  const char* pattern = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaarr#rrrrrrrrrrrrrrrrrrrrrrrrrrrrrrrr##rg##gg##g#ggg###g##ggg#gg#g#g#g#gg#ggggbb#bb#b#b#b#bb#b##bbb#bb#b#b#bb###b##by###y#y#y#yyyy#yyyyyyyyyyyyyyy###yyyyycccccccccccccccccccccccccccccccccccccc";
  for (; y<12; ++y) {
   int x=0;
   do {
    unsigned color=0;
    switch (pattern[y*19+x]) { default: break; case '#': color=0xff000000; break; case 'r': color=0x80ff2020; break; case 'g': color=0x8020ff20; break; case 'b': color=0x802020ff; break; case 'y': color=0x80ffff00; break; case 'a': color=0x80ff00ff; break; case 'c': color=0x8000ffff; break; }
    for(int j=0;j<3;j++) for(int i=0;i<3;i++) image->SetPixelRGBA(3*x+i,3*y+j,color);
    ++x;
   } while(x<19);
  }
 }
 void* storage = GImage::operator new(sizeof(GImageInfo));
 GImageInfo* info = storage ? ::new(storage) GImageInfo(image,false) : 0;
 if(image) image->Release();
 return info;
}
