#include <string.h>
#include <windows.h>

extern double DAT_00AF0E48;
struct Curve { float x0,y0,x1,y1,x2,y2; };
extern bool FUN_00944630(float,float,float,float,float,float,float,float);
// Splits a quadratic curve at the given interpolation parameter.

void FUN_00945EC0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float* a, float* b)
{
    float y1copy = y1;
    float ax = x0 + t * (x1 - x0);
    float ay = y0 + t * (y1copy - y0);
    x1 = (x2 - x1) * t + x1;
    y1copy = (y2 - y1copy) * t + y1copy;
    float bx = ax + t * (x1 - ax);
    float by = ay + (y1copy - ay) * t;
    a[0] = x0; a[1] = y0; a[2] = ax; a[3] = ay; a[4] = bx; a[5] = by;
    b[0] = bx; b[1] = by; b[2] = x1; b[3] = y1copy; b[4] = x2; b[5] = y2;
}

// Splits a quadratic curve at its vertical extremum and compares the two crossings.

struct ScaleformObject {
    int unk0;
    int unk4;
    int pad[6];
    unsigned char state;
    void FUN_00946A30();
    ScaleformObject* FUN_00946A50(ScaleformObject* object);
};

// Stores a Scaleform object and conditionally invokes its wrapped operation.

struct Data {
    int pad0[8];
    unsigned char unk20;
};

struct Context {
    Data* unk0;
    int unk4;
    void FUN_009459B0(int* out);
    int FUN_00946A80();
};

__forceinline int ShouldProcessStatus(unsigned char status)
{
    if (status == 1)
        return 0;
    if (status & 0x80)
        return 1;
    return 0;
}

// Processes negative status values and returns the stored result.

namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
typedef struct { int first, last; int* data; int single; int* FUN_00946E50(int index); } Storage;
// Expands the indexed storage and returns the requested slot.

namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
struct GFxArrayData { void* data; unsigned unk4; unsigned capacity; void FUN_00946FD0(unsigned); };
// Resizes the allocation according to the capacity flags.

namespace GMemory { void* __stdcall Alloc(unsigned int); void __stdcall Free(void*); }
typedef struct { int unk0; unsigned unk4; unsigned unk8; void** unkC; unsigned unk10; } ArrayData;
// Allocates an indexed block, growing the pointer array when needed.

struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct GThread {
    bool GetExitFlag() const;
    Logger* GetDword_0x4();
};

// Forwards a message and its arguments through the object at offset 4 when enabled.

class GRefCountedObject {
public:
    void AddRef();
    char pad0[0x18];
    volatile LONG refCount;
};

struct Object { virtual ~Object(); };
struct Array { int first, last; Object** FUN_00946E50(int); };
struct State { int pad[5]; int unk14; int unk18; Array unk1C; };
// Releases the objects in the indexed range and resets the limit.

// From src/ThirdParty_Scaleform/0x00945FE0_FUN_00945FE0.cpp
// FUNCTION: 0x00945FE0
bool FUN_00945FE0(float x0,float y0,float x1,float y1,float x2,float y2,float x,float y)
{
    if (y1 >= y0 && y1 <= y2)
        return FUN_00944630(x0,y0,x1,y1,x2,y2,x,y);
    float t = y1+y1-y0-y2;
    if (t == 0.0f) t = (float)DAT_00AF0E48;
    else t = (y1-y0)/t;
    Curve a,b;
    FUN_00945EC0(x0,y0,x1,y1,x2,y2,t,&a.x0,&b.x0);
    if (a.y0 > a.y2) {
        float tmp=a.x0; a.x0=a.x2; a.x2=tmp;
        tmp=a.y0; a.y0=a.y2; a.y2=tmp;
    }
    if (b.y0 > b.y2) {
        float tmp=b.x0; b.x0=b.x2; b.x2=tmp;
        tmp=b.y0; b.y0=b.y2; b.y2=tmp;
    }
    bool c=FUN_00944630(b.x0,b.y0,b.x1,b.y1,b.x2,b.y2,x,y);
    bool d=FUN_00944630(a.x0,a.y0,a.x1,a.y1,a.x2,a.y2,x,y);
    return d != c;
}

// From src/ThirdParty_Scaleform/0x00946A50_FUN_00946A50.cpp
// FUNCTION: 0x00946A50
ScaleformObject* ScaleformObject::FUN_00946A50(ScaleformObject* object) {
    unk0 = (int)object;
    unk4 = 0;
    if (!(object->state & 0x80) && object->state != 1)
        object->FUN_00946A30();
    return this;
}

// From src/ThirdParty_Scaleform/0x00946A80_FUN_00946A80.cpp
// FUNCTION: 0x00946A80
int Context::FUN_00946A80()
{
    int local_14[5];
    while (ShouldProcessStatus(unk0->unk20) != 0)
        FUN_009459B0(local_14);
    return unk4;
}

// From src/ThirdParty_Scaleform/0x00946E50_FUN_00946E50.cpp
// FUNCTION: 0x00946E50
int* Storage::FUN_00946E50(int index) {

 int last=this->last, first=this->first;
 if(index>last) {
  if(first>last) { this->last=index; this->first=index; return &this->single; }
  int oldCount=last-first+1;
  int count=index-first+1;
  if(count<oldCount+5) count=oldCount+5;
  int* p=(int*)GMemory::Alloc(count*4);
  if(this->data) { memcpy(p,this->data,oldCount*4); if(this->data) GMemory::Free(this->data); }
  else { *p=this->single; this->single=0; }
  memset(p+oldCount,0,(count-oldCount)*4);
  this->data=p; this->last=this->first+count-1;
  return p+(index-this->first);
 }
 if(index<first) {
  int oldCount=last-first+1;
  int count=last-index+1;
  if(count<oldCount+5) count=oldCount+5;
  int* p=(int*)GMemory::Alloc(count*4);
  if(this->data) { memcpy(p+(count-oldCount),this->data,oldCount*4); if(this->data) GMemory::Free(this->data); }
  else { p[count-1]=this->single; this->single=0; }
  memset(p,0,(count-oldCount)*4);
  this->first=this->last-count+1; this->data=p;
  return p+(index-this->first);
 }
 if(first<last) return this->data+(index-first);
 return &this->single;
}

// From src/ThirdParty_Scaleform/0x00946FD0_FUN_00946FD0.cpp
// FUNCTION: 0x00946FD0
void GFxArrayData::FUN_00946FD0(unsigned n) {
 unsigned flags = capacity >> 30;
 if (flags) {
  if ((unsigned char)(flags >> 1) & 1) { if (n < (capacity & 0x3fffffff)) return; }
  if ((flags & 1) && !n) return;
 }
 capacity = (capacity & 0xc0000000) | n;
 if (!n) { if (data) GMemory::Free(data); data = 0; }
 else if (data) data = GMemory::Realloc(data, n * 24);
 else { unsigned size = n * 24; data = GMemory::Alloc(size); memset(data, 0, size); }
}

// From src/ThirdParty_Scaleform/0x00947070_FUN_00947070.cpp
// FUNCTION: 0x00947070
void __fastcall FUN_00947070(ArrayData* self, void*, unsigned index) {
    if (index >= self->unk8) {
        unsigned n = self->unk10 + self->unk8;
        void** p = (void**)GMemory::Alloc(n * sizeof(void*));
        if (self->unkC) {
            memcpy(p, self->unkC, self->unk4 * 4);
            if (self->unkC) GMemory::Free(self->unkC);
        }
        self->unk8 += self->unk10;
        self->unkC = p;
    }
    self->unkC[index] = GMemory::Alloc(0x800);
    ++self->unk4;
}

// From src/ThirdParty_Scaleform/0x009470E0_FUN_009470E0.cpp
// FUNCTION: 0x009470E0
void FUN_009470E0(GThread* thread, int msg, ...)
{
    if (thread->GetExitFlag()) {
        Logger* logger = thread->GetDword_0x4();
        if (logger)
            logger->Log(0x31, msg, (&msg) + 1);
    }
}

// From src/ThirdParty_Scaleform/0x009471C0_FUN_009471C0.cpp
// FUNCTION: 0x009471C0
void GRefCountedObject::AddRef()
{
    InterlockedExchangeAdd(&refCount, 1);
}

// From src/ThirdParty_Scaleform/0x009471D0_FUN_009471D0.cpp
// FUNCTION: 0x009471D0
void __fastcall FUN_009471D0(State* state) {
    int i = state->unk1C.first;
    Array* array = &state->unk1C;
    for (; i <= state->unk1C.last; ++i) {
        Object* p = *array->FUN_00946E50(i);
        if (p) delete p;
        *array->FUN_00946E50(i) = 0;
    }
    state->unk14 = 0x7fffffff;
}
