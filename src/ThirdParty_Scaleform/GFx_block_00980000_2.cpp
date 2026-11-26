#include <windows.h>
#include <string.h>

namespace GMemory { void __stdcall Free(void*); }
int** __fastcall FUN_0090F280(int**);
void FUN_0090F7A0();
void FUN_009803E0();

// Converts a wide string and looks up its bytes, then releases the temporary.

namespace GMemory { void __stdcall Free(void* ptr); }
struct Data { unsigned length; unsigned capacity; volatile long refs; char text[1]; };
struct Str { Data* data; Str* FUN_0090F2A0(const char*); };
struct Obj {
    void* FUN_0090FC70(void* param_1);
};
struct Entry { int a, b, c; volatile int refs; };
struct Table { Entry* FUN_009803E0(const char* text, unsigned len); };
struct Inner { const char* name; Table* table; };
struct Holder { Inner* inner; Data** FUN_00980750(Data** volatile out); };

static __forceinline void Release(Data* d)
{
    if (InterlockedExchangeAdd(&d->refs, -1) - 1 == 0)
        GMemory::Free(d);
}

// Builds an uppercased copy of the name and interns it in the table, returning the entry.

struct Node { int unk0; Node* unk4; int pad8[3]; int unk14; int* FUN_00980540(int, int, const char*, int); };
struct X { Node* unk0; int* FUN_00980830(int*, const char*); };
// Finds or creates an entry for a string and increments its reference count.

struct Object;
struct Methods {
    void (__thiscall *addRef)(Object*);
    void (__fastcall *release)(Object*, int);
};
struct Object { int unk0; int unk4; Methods* unk8; };
struct FUN_00980C80_owner {
    int unk0;
    Object* unk4;
    unsigned char unk8;
    void FUN_00980C80(Object* value, bool flag);
};
// Replaces the retained object and updates its ownership flag.

namespace GMemory { void __stdcall Free(void*); }
struct ScaleformTarget;
struct TargetVTable { void (__fastcall *first)(ScaleformTarget*); void (__fastcall *second)(ScaleformTarget*, int); };
struct ScaleformTarget { int unk0, unk4; TargetVTable* unk8; };
struct ScaleformOwner { int Method(ScaleformTarget*); };
struct Ref { int count; char unk4; };
// Releases a stale reference and processes the remaining target.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }
template<class T> class GArrayDataBase {
public:
    T* data;
    unsigned int count;
    void Resize(unsigned int newSize);
};
class GArrayDataBase_Outer {
public:
    int* first;
    void* second;
    int* third;
    int fourth;
    GArrayDataBase<int*> array;
    int pad18[1];
    int* freeList;
    void FUN_00981420();
};
// Returns a recycled element, or allocates and appends a new element.

namespace GMemory { void* __stdcall Alloc(unsigned int size); }

class GASCFunctionObject {
public:
    int pad[7];
    GASCFunctionObject(int);
    int unk30;
};

__forceinline void* operator new(unsigned int, void* where) { return where; }

// Allocates a 0x34-byte GASCFunctionObject, stamps two tag words, constructs it and returns it (0 on allocation failure).

struct ScaleformObject {
    unsigned char type;
    void FUN_00980BA0(void* object, unsigned char flags);
    void FUN_00980E00(void* object, unsigned char flags);
    ScaleformObject* FUN_00982CD0(ScaleformObject* param);
};

class GFxHolder { public: void Forward(); };
class FUN_00982E00_type { public: int pad[6]; GFxHolder* holder; void Forward(); };
// Forwards to GFxHolder::Forward through the pointer at +0x18.

struct GASValue {
    void FUN_00980BA0(void* object, unsigned char flags);
    void FUN_00982D40(GASValue* dst, unsigned int flags);
    void FUN_00980E00(const GASValue* src, unsigned char flags);
    GASValue* FUN_00983020(GASValue* dst, unsigned int flags);
};

struct State { int a,b,c; };
void __fastcall FUN_00980BF0(State*) throw();
struct Log;
struct Object;
struct Value { unsigned int tagword; int data; int rest[2]; void FUN_00983360() throw(); int FUN_00983120(Log*); State FUN_00982D40(Log*); };
struct Dispatch { void (__fastcall *acquire)(void*); void (__fastcall *release)(void*, int); };
struct Context { char pad[8]; Dispatch* table; char padC[0x60]; int unk6C; };
struct Log { char pad[0x74]; Context* context; };
bool __fastcall FUN_00983070(Value*, void*, Log*, int, Value*);
// Resolves a value to its associated object.

// From src/ThirdParty_Scaleform/0x009804E0_FUN_009804E0.cpp
// FUNCTION: 0x009804E0
int __fastcall FUN_009804E0(void* self, void*, const wchar_t* text)
{
    int* data;
    FUN_0090F280(&data);
    ((void (__thiscall *)(int**, const wchar_t*))FUN_0090F7A0)(&data, text);
    unsigned length = *data & 0x7fffffff;
    const char* bytes = (const char*)(data + 3);
    int result = ((int (__thiscall *)(void*, const char*, unsigned))FUN_009803E0)(self, bytes, length);
    int* p = data;
    if (InterlockedExchangeAdd((LONG*)(p + 2), -1) - 1 == 0)
        GMemory::Free(p);
    return result;
}

// From src/ThirdParty_Scaleform/0x00980750_FUN_00980750.cpp
// FUNCTION: 0x00980750
Data** Holder::FUN_00980750(Data** volatile out)
{
    Str tmp;
    Data* up;
    ((Obj*)tmp.FUN_0090F2A0(inner->name))->FUN_0090FC70(&up);
    Release(tmp.data);
    Table* t = inner->table;
    unsigned len = up->length & 0x7fffffff;
    const char* text = up->text;
    Entry* e = t->FUN_009803E0(text, len);
    Data** dest = out;
    e->refs++;
    *dest = (Data*)e;
    Release(up);
    return dest;
}

// From src/ThirdParty_Scaleform/0x00980830_FUN_00980830.cpp
// FUNCTION: 0x00980830
int* X::FUN_00980830(int* out, const char* s) {
    int n = (int)strlen(s);
    Node* p = unk0;
    Node* target = p->unk4;
    int* v = target->FUN_00980540(p->unk0, p->unk14, s, n);
    ++v[3]; *out = (int)v; return out;
}

// From src/ThirdParty_Scaleform/0x00980C80_FUN_00980C80.cpp
// FUNCTION: 0x00980C80
void FUN_00980C80_owner::FUN_00980C80(Object* value, bool flag) {
    if (unk4 && !(unk8 & 1))
        unk4->unk8->release(unk4, 0);
    unk4 = value;
    if (flag) unk8 |= 1; else unk8 &= ~1;
    if (value && !(unk8 & 1))
        value->unk8->addRef(value);
}

// From src/ThirdParty_Scaleform/0x00981120_FUN_00981120.cpp
// FUNCTION: 0x00981120
int __fastcall FUN_00981120(void* p) {
    Ref*& ref = *(Ref**)((char*)p + 0x30);
    ScaleformTarget*& target = *(ScaleformTarget**)((char*)p + 0x34);

    if (target && !ref->unk4) {
        Ref* r = ref;
        if (r && --r->count == 0) GMemory::Free(r);
        ref = 0;
        target = 0;
    }
    ScaleformTarget* t = target;
    if (t) {
        t->unk8->first(t);
        t->unk8->first(t);
        t->unk8->second(t, 0);
        int result = (*(ScaleformOwner**)((char*)p + 0x38))->Method(t);
        t->unk8->second(t, 0);
        return result;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00981420_FUN_00981420.cpp
// FUNCTION: 0x00981420
void GArrayDataBase_Outer::FUN_00981420() {
    int* item = freeList;
    if (item != 0) {
        freeList = (int*)item[0x20];
    } else {
        item = (int*)GMemory::Alloc(0x84);
    }
    if (item != 0) {
        GArrayDataBase<int*>* a = &array;
        unsigned int newSize = a->count;
        ++newSize;
        a->Resize(newSize);
        a->data[newSize - 1] = item;
        int* oldThird = third;
        second = item;
        fourth = (int)((char*)oldThird - 4);
        third = item + 0x20;
        first = item;
        return;
    }
    --first;
}

// From src/ThirdParty_Scaleform/0x00982850_FUN_00982850.cpp
// FUNCTION: 0x00982850
GASCFunctionObject* __stdcall FUN_00982850(int)
{
    GASCFunctionObject* p = (GASCFunctionObject*)GMemory::Alloc(0x34);
    if (p != 0) {
        ((unsigned int*)p)[1] = 0x56471e89;
        ((unsigned int*)p)[2] = 0x9fe1234a;
        return new (p) GASCFunctionObject(0);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00982CD0_FUN_00982CD0.cpp
// FUNCTION: 0x00982CD0
ScaleformObject* ScaleformObject::FUN_00982CD0(ScaleformObject* param)
{
    if (type == 0x0c)
        param->FUN_00980E00((char*)this + 4, 0);
    else
        param->FUN_00980BA0(0, 0);
    return param;
}

// From src/ThirdParty_Scaleform/0x00982E00_FUN_00982E00.cpp
// FUNCTION: 0x00982E00
void FUN_00982E00_type::Forward()
{
    holder->Forward();
}

// From src/ThirdParty_Scaleform/0x00983020_FUN_00983020.cpp
// FUNCTION: 0x00983020
GASValue* GASValue::FUN_00983020(GASValue* dst, unsigned int flags)
{
    unsigned char type = *(unsigned char*)this;
    if (type != 8 && type != 11) {
        dst->FUN_00980BA0(0, 0);
        return dst;
    }
    if (type == 11) {
        this->FUN_00982D40(dst, flags);
        return dst;
    }
    dst->FUN_00980E00((const GASValue*)((char*)this + 4), 0);
    return dst;
}

// From src/ThirdParty_Scaleform/0x00983120_FUN_00983120.cpp
// FUNCTION: 0x00983120
int Value::FUN_00983120(Log* log) {
 switch(*(unsigned char*)&tagword) {
 case 6: return data;
 case 8: if (data) return data; break;
 case 11: { State state = FUN_00982D40(log); int result=state.a; FUN_00980BF0(&state); if(result) return result; break; }
 case 9: if (*(unsigned char*)&tagword == 9 && log->context) { Context* p=log->context; p->table->acquire(p); Value value; *(unsigned char*)&value.tagword=0; if(FUN_00983070(this,(void*)&p->unk6C,log,(int)&p->unk6C,&value)) { int result=value.FUN_00983120(log); if(*(unsigned char*)&value.tagword>=5) value.FUN_00983360(); p->table->release(p,0); return result; } if(*(unsigned char*)&value.tagword>=5) value.FUN_00983360(); p->table->release(p,0); } break;
 }
 return 0;
}
