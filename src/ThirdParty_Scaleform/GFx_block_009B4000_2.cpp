#include <windows.h>
#include <string.h>

struct Buffer { unsigned size; int unk4; long refs; int data[1]; };
int** __fastcall FUN_0090F280(int**);
struct Array { Buffer* p; void FUN_0090F450(unsigned); };
struct RefObj { char pad[12]; volatile int refs; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[3]; RefObj* object; void FUN_00983360(); };
struct Span { int* data; unsigned count; };
struct Pool { RefObj* FUN_009803E0(Span); };
struct Context { char pad[0x78]; struct Inner* inner; };
struct Inner { char pad[0x23c]; Pool pool; };
struct State { char* FUN_00983430(unsigned); char pad[4]; Value* value; char pad8[0x10]; Context* context; int count; };
char* __fastcall FUN_00983430(State*, void*, unsigned);
struct Number { double FUN_00983A20(Context*); };
struct GMemory { static void __stdcall Free(void*); };
__forceinline RefObj* Build(Inner* inner, Buffer* buffer, unsigned count) { Span span; span.count = count & 0x7fffffff; span.data = buffer->data; return inner->pool.FUN_009803E0(span); }
// Converts the arguments to integers and stores the resulting object.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int*, int*); int pad[3]; };
class GASStringObject;
class GASEnvironment;
extern int DAT_00C1A8C0;
class GASStringProto : public GASPrototype<GASStringObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASStringProto(int*, int*, int*);
    void FUN_009AC430(int*, int*, int*);
};

struct Entry {
    char pad[12];
    int refs;
    void FUN_009808A0();
    void FUN_009802B0();
};
struct Table {
    Entry* FUN_00980310(const char*, unsigned, unsigned);
};
extern const char* DAT_00C1A930[139];
// Replaces each string in the table with a reference-counted entry.

struct RefCounted {
    int pad[17]; int refCount;
    char* FUN_009B5F30(int* value, int* delimiter);
};
// Holds a RefCounted for the duration of a call; released by FUN_009B5D80 (no destructor, so no EH frame).
struct FUN_009B5D70 {
    RefCounted* value;
    FUN_009B5D70(RefCounted* p);
};
__declspec(noinline) void __fastcall FUN_009B5D80(FUN_009B5D70* value) {
    --value->value->refCount;
}
bool __fastcall FUN_009B6520(int param_1);
extern int DAT_00AE32F0;
extern char DAT_00ADFF52;
struct GASArrayObject {
    char* vfunction2(int* param);
};

class GArrayDataBase { public: unsigned int* data; unsigned int size; void Resize(unsigned int newSize); };
struct SourceArray { int pad0[13]; unsigned int* data; unsigned int size; };
class FUN_009B6870_Class { public: int pad0[13]; GArrayDataBase array; void CopyFrom(const SourceArray& source); };
// Copies the source array into this array after resizing it.

// From src/ThirdParty_Scaleform/0x009B5450_FUN_009B5450.cpp
// FUNCTION: 0x009B5450
void FUN_009B5450(State* state) {
 Array a;
 FUN_0090F280((int**)&a);
 for (int i=0; i<state->count; ++i) {
  unsigned n = (unsigned)((Number*)state->FUN_00983430(i))->FUN_00983A20(state->context); a.FUN_0090F450(n);
 }
 Inner* inner = state->context->inner; Buffer* buffer = a.p; unsigned count = buffer->size; RefObj* obj = Build(inner, buffer, count);
 ++obj->refs;
 Value* v = state->value;
 if (v->type >= 5) v->FUN_00983360();
 v->type = 5;
 v->object = obj;
 ++obj->refs;
 if (--obj->refs == 0) obj->FUN_009802B0();
 Buffer* p = a.p;
 if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
}

// From src/ThirdParty_Scaleform/0x009B5A60_GASStringProto_GASStringProto.cpp
// FUNCTION: 0x009B5A60
GASStringProto::GASStringProto(int* a, int* b, int* c)
    : GASPrototype<GASStringObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASStringProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASStringProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00C1A8C0, b);
}

// From src/ThirdParty_Scaleform/0x009B5C80_FUN_009B5C80.cpp
// FUNCTION: 0x009B5C80
void __fastcall FUN_009B5C80(Entry** entries) {
    ptrdiff_t offset = (char*)entries - (char*)DAT_00C1A930;
    Table* table = (Table*)(entries + 139);
    unsigned i = 0;
    do {
        const char* s = *(const char**)((char*)DAT_00C1A930 + i);
        Entry* e = table->FUN_00980310(s, strlen(s), 0x80000000);
        ++e->refs;
        *(Entry**)((char*)DAT_00C1A930 + i + offset) = e;
        ++e->refs;
        e->FUN_009808A0();
        if (--e->refs == 0) e->FUN_009802B0();
        i += 4;
    } while (i < 0x22c);
}

// From src/ThirdParty_Scaleform/0x009B6640_FUN_009B6640.cpp
// FUNCTION: 0x009B6640
char* GASArrayObject::vfunction2(int* param) {
    RefCounted* value = (RefCounted*)((char*)this - 0x10);
    FUN_009B5D70 temporary(value);
    if (FUN_009B6520((int)value)) {
        FUN_009B5D80(&temporary);
        return &DAT_00ADFF52;
    }
    char* result = value->FUN_009B5F30(param, &DAT_00AE32F0);
    FUN_009B5D80(&temporary);
    return result;
}

// From src/ThirdParty_Scaleform/0x009B6870_FUN_009B6870.cpp
// FUNCTION: 0x009B6870
void FUN_009B6870_Class::CopyFrom(const SourceArray& source) {
    FUN_009B6870_Class* self = this;
    GArrayDataBase* destination = &self->array;
    destination->Resize(source.size);
    unsigned int count = self->array.size;
    for (unsigned int i = 0; i < count; ++i)
        destination->data[i] = source.data[i];
}
