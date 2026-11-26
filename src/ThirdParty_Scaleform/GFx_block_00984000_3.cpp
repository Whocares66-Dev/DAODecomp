#include <intrin.h>
#include <string.h>

int FUN_00985290(int, int, int);

struct GASEnvironment;
struct RefObj { char pad[12]; int refs; void FUN_009802B0() throw(); __forceinline void Release() { if(--refs==0) FUN_009802B0(); } };
namespace Multithreading { template<class T> struct SynchSafePointer { int p; bool operator==(const SynchSafePointer&) const; }; }
#pragma pack(push, 4)
struct GASValue {
 unsigned char type; unsigned char pad1, pad2, pad3; union { double number; int integer; RefObj* object; Multithreading::SynchSafePointer<int> safe; }; int unkC;
 GASValue() throw() { type=0; }
 GASValue(double d) throw() { number=d; type=3; }
 ~GASValue() throw() { if(type>=5) FUN_00983360(); }
 void FUN_00983360() throw();
 bool FUN_00982910() throw();
 double FUN_00983A20(GASEnvironment*) throw();
 int FUN_00983C00(GASEnvironment*) throw();
 int* FUN_00982D00(GASEnvironment*) throw();
 int* FUN_00983980(int*, GASEnvironment*, int) const;
 GASValue FUN_00983FA0(GASEnvironment*, int) throw();
 void Set(double) throw();
 bool FUN_00984420(GASEnvironment*, GASValue*) throw();
};
#pragma pack(pop)
struct GFxTagByte { bool IsTag8Or11() const; };
bool __fastcall FUN_0092FA40(const unsigned char*);
bool FUN_0092A970(double x)
{
    union { double d; __int64 q; } u;
    u.d = x;
    if ((u.q & 0x7ff0000000000000LL) == 0x7ff0000000000000LL && (u.q & 0xfffffffffffffLL) != 0)
        return 1;
    return 0;
}

template<class T> __forceinline bool EqualValues(const T& a,const T& b) { return a==b; }
__forceinline bool EqualNumbers(const double& a,const double& b) { return a==b; }
// Compares two tagged values, coercing them where necessary.

struct Entry { int unk0; int unk4; unsigned char unk8[16]; };
struct Record { int unk0; int flags; int unk8; Entry entries[1]; };
struct Output { void FUN_00983480(const unsigned char*); };
struct Object {
    Record* record;
    int FUN_00984160(void*, int);
    bool FUN_00984D40(void* key, Output* out);
};

// Looks up key in the record table; on hit copies the entry's 16-byte key part to out and its flag byte to out+1.

struct Buffer {
    int pad0[6];
    void* data;
    unsigned int capacity;
    unsigned int used;
    void Write(unsigned int value);
};
namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }
void __stdcall FUN_0090EA90(void* dest, unsigned int* written, unsigned int value);

namespace GMemory { void* __stdcall Realloc(void* ptr, unsigned int newSize); }

class FUN_00985840_Class {
public:
    int pad[6];
    void* data;
    unsigned int capacity;
    unsigned int count;
    void Append(unsigned short value);
};

// Appends one 16-bit value, growing the buffer by six elements when needed.

#pragma intrinsic(_ReadWriteBarrier)
struct Ref;
struct RefVtable {
    void (__thiscall *addRef)(Ref*);
    void (__fastcall *release)(Ref*, int);
};
struct Ref { int unk0, unk4; RefVtable* unk8; };
struct State { int pad0[6]; Ref* unk18; int pad1C[3]; unsigned short unk28, unk2A; };
// Assigns a reference and marks the state dirty.

struct ScaleformObject { int value; int FUN_00984D90(const ScaleformObject*); };
struct Unnamed00984DB0 { bool FUN_00984DB0(const Unnamed00984DB0&); };
struct FUN_00985930_Type { bool FUN_00985930(const FUN_00985930_Type&) const; };
struct FUN_0091FB50_type {
 char pad0[16]; ScaleformObject unk10, unk14; Unnamed00984DB0* unk18; FUN_00985930_Type* unk1C;
 int unk20; unsigned short unk24, unk26; unsigned char unk28, unk29; unsigned short unk2A;
 bool Test() const;
 int FUN_00985BA0(const FUN_0091FB50_type& other);
};
// Compares the fields and optional referenced objects.

namespace GMemory {
void* __stdcall Alloc(unsigned int);
void* __stdcall Realloc(void*, unsigned int);
void __stdcall Free(void*);
}
struct Data { void* ptr; unsigned int unk4; unsigned int unk8; };
// Resizes the buffer subject to its stored flags.

namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); void __stdcall Free(void*); }
// Resizes the allocation according to the flags in its capacity field.

struct RefOps { void (__thiscall *addRef)(void*); };
struct RefObject { int unk0, unk4; RefOps* unk8; };
struct Pair { int a, b; };
struct FUN_00986030_Data {
    Pair unk0;
    RefObject* unk8;
    FUN_00986030_Data(const FUN_00986030_Data& other);
};
// Copies two values and retains the referenced object.

struct IndexCollection {
    int unk0;
    int count;
};

struct IndexRef {
    IndexCollection* collection;
    int index;
};

// Checks whether this index is outside its collection.

struct Obj;
struct ObjVt {
    void (__thiscall *AddRef)(Obj* self);
    void (__fastcall *Release)(Obj* self, int flags);
};
struct Obj {
    int unk0;
    int unk4;
    ObjVt* vt;
};
struct Ptr {
    Obj* p;
};
struct Table {
    int unk0;
    unsigned mask;
};
struct Hasher {
    unsigned Hash(Obj* o);
};
struct HashSet {
    Table* table;
    int FUN_00985640(const Ptr* key, unsigned hash);
    int Find(const Ptr* key);
};

// From src/ThirdParty_Scaleform/0x00984420_FUN_00984420.cpp
// FUNCTION: 0x00984420
bool GASValue::FUN_00984420(GASEnvironment* env, GASValue* other) throw() {
 union { double n; RefObj* temp; };
 unsigned char leftType=type;
 bool a=leftType==0 || leftType==1;
 unsigned char rightType=other->type;
 bool b=rightType==0 || rightType==1;
 if (a || b) { return a==b; }
 switch(leftType) {
 case 5:
  if(FUN_0092FA40(&other->type)) { return GASValue(FUN_00983A20(env)).FUN_00984420(env,other); }
  if(rightType==2) { return FUN_00984420(env,&GASValue(other->FUN_00983A20(env))); }
  if(!((GFxTagByte*)other)->IsTag8Or11() && rightType!=6) {
   RefObj* p=object; ++p->refs; RefObj** q=(RefObj**)other->FUN_00983980((int*)&temp,env,-1); bool eq=p==*q;
   p->Release(); temp->Release(); return eq;
  } else { GASValue t=other->FUN_00983FA0(env,0); if(t.FUN_00982910()) return FUN_00984420(env,&t); return false; }
 case 3:
  if(rightType==2) { n=other->FUN_00983A20(env); }
  else if(!((GFxTagByte*)other)->IsTag8Or11() && rightType!=6) { n=other->FUN_00983A20(env); }
  else { GASValue t=other->FUN_00983FA0(env,0); if(t.FUN_00982910()) return FUN_00984420(env,&t); return false; }
  if(FUN_0092A970(number) && FUN_0092A970(n)) return true;
  if(FUN_0092A970(number) || FUN_0092A970(n)) return false;
  return EqualNumbers(number,n);
 case 4: {
  if(rightType==3) { GASValue t; t.Set((double)integer); return t.FUN_00984420(env,other); }
  int converted;
  if(rightType==2) converted=other->FUN_00983C00(env);
  else if(!((GFxTagByte*)other)->IsTag8Or11() && rightType!=6) converted=other->FUN_00983C00(env);
  else { GASValue t=other->FUN_00983FA0(env,0); if(t.FUN_00982910()) return FUN_00984420(env,&t); return false; }
  return integer==converted;
 }
 case 2: { return GASValue(FUN_00983A20(env)).FUN_00984420(env,other); }
 case 6: case 8:
  if(!FUN_0092FA40(&other->type) && rightType!=5 && rightType!=2) {
   if(type==6 && rightType==6) return integer==other->integer;
   if(type==8 && rightType==8) return safe==other->safe;
   return false;
  } else { GASValue t=FUN_00983FA0(env,0); if(t.FUN_00982910()) return t.FUN_00984420(env,other); return false; }
 case 7:
  if(rightType!=7) return false;
  if(object && other->object) { int* p=other->FUN_00982D00(env); return *FUN_00982D00(env)==*p; }
  return EqualValues(object,other->object);
 default: return leftType==rightType;
 }
}

// From src/ThirdParty_Scaleform/0x00984D40_FUN_00984D40.cpp
// FUNCTION: 0x00984D40
bool Object::FUN_00984D40(void* key, Output* out) {
    Record* r = record;
    if (r) {
        int index = FUN_00984160(key, r->flags & ((int*)key)[1]);
        if (index >= 0) {
            Entry* entry = &r->entries[index];
            if (entry) {
                if (out) {
                    unsigned char* p = (unsigned char*)&entry->unk4;
                    out->FUN_00983480(p);
                    ((unsigned char*)out)[1] = p[1];
                }
                return true;
            }
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009856F0_FUN_009856F0.cpp
// FUNCTION: 0x009856F0
void Buffer::Write(unsigned int value)
{
    if (used + 6 > capacity) {
        unsigned int newSize = capacity + 6;
        capacity = newSize;
        data = GMemory::Realloc(data, newSize);
    }
    unsigned int written = 0;
    FUN_0090EA90((char*)data + used, &written, value);
    used += written;
}

// From src/ThirdParty_Scaleform/0x00985840_FUN_00985840.cpp
// FUNCTION: 0x00985840
void FUN_00985840_Class::Append(unsigned short value) {
    if (count + 6 > capacity) {
        capacity += 6;
        data = GMemory::Realloc(data, capacity * 2);
    }
    ((unsigned short*)data)[count] = value;
    count++;
}

// From src/ThirdParty_Scaleform/0x00985B10_FUN_00985B10.cpp
// FUNCTION: 0x00985B10
void __fastcall FUN_00985B10(State* self, void*, Ref* value) {
    if (value) value->unk8->addRef(value);
    if (self->unk18) self->unk18->unk8->release(self->unk18, 0);
    self->unk18 = value; _ReadWriteBarrier();
    self->unk2A |= 0x200;
}

// From src/ThirdParty_Scaleform/0x00985BA0_FUN_00985BA0.cpp
// FUNCTION: 0x00985BA0
int FUN_0091FB50_type::FUN_00985BA0(const FUN_0091FB50_type& other) {
 unsigned short y = other.unk2A; unsigned short x = unk2A;
 if (x != y || unk28 != other.unk28 || unk20 != other.unk20 || unk26 != other.unk26) return false;
 unsigned char a = (x >> 2) & 1, b = (y >> 2) & 1;
 if (a != b) return false;
 if (a && unk10.FUN_00984D90(&other.unk10)) return false;
 if (unk24 != other.unk24) return false;
 a = (unk2A >> 11) & 1; b = (other.unk2A >> 11) & 1;
 if (a != b) return false;
 if (a && unk1C != other.unk1C && (!unk1C || !other.unk1C || !unk1C->FUN_00985930(*other.unk1C))) return false;
 if (Test() != other.Test()) return false;
 if (Test() && unk14.FUN_00984D90(&other.unk14)) return false;
 Unnamed00984DB0* p = unk18;
 if ((p && other.unk18 && p->FUN_00984DB0(*other.unk18)) || p == other.unk18) return 1;
 
 return 0;
}

// From src/ThirdParty_Scaleform/0x00985E80_FUN_00985E80.cpp
// FUNCTION: 0x00985E80
void __fastcall FUN_00985E80(Data* self, void*, unsigned int n) {
    unsigned int value = self->unk8;
    unsigned int flags = value >> 30;
    if (flags) {
        if ((unsigned char)(flags >> 1) & 1) {
            if (n < (value & 0x3fffffff)) return;
        }
        if ((flags & 1) && !n) return;
    }
    self->unk8 = (value & 0xc0000000) | n;
    void* p = self->ptr;
    if (!n) {
        if (p) GMemory::Free(p);
        self->ptr = 0;
    } else if (p) {
        self->ptr = GMemory::Realloc(p, n * 4);
    } else {
        unsigned int size = n * 4;
        self->ptr = GMemory::Alloc(size);
        memset(self->ptr, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00985F50_FUN_00985F50.cpp
// FUNCTION: 0x00985F50
void __fastcall FUN_00985F50(unsigned* self, void*, unsigned count) {
    unsigned value = self[2];
    unsigned flags = value >> 30;
    if (flags) {
        if (((unsigned char)(flags >> 1)) & 1) {
            if (count < (value & 0x3fffffff)) return;
        }
        if ((flags & 1) && !count) return;
    }
    self[2] = (value & 0xc0000000) | count;
    if (!count) {
        if (*(void**)self) GMemory::Free(*(void**)self);
        *(void**)self = 0;
    } else if (*(void**)self) {
        *(void**)self = GMemory::Realloc(*(void**)self, count * 12);
    } else {
        unsigned size = count * 12;
        *(void**)self = GMemory::Alloc(size);
        memset(*(void**)self, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00986000_FUN_00986000.cpp
// FUNCTION: 0x00986000
int FUN_00986000(int param_1, int param_2, int param_3)
{
    int result = FUN_00985290(param_1, param_2, param_3);
    if (result != *(int *)(param_1 + 4))
        return result;
    return result + -1;
}

// From src/ThirdParty_Scaleform/0x00986030_FUN_00986030.cpp
// FUNCTION: 0x00986030
FUN_00986030_Data::FUN_00986030_Data(const FUN_00986030_Data& other) {
    int a = other.unk0.a; int b = other.unk0.b; unk0.a = a; unk0.b = b;
    RefObject* p = other.unk8;
    if (p) p->unk8->addRef(p);
    unk8 = other.unk8;
}

// From src/ThirdParty_Scaleform/0x00986060_FUN_00986060.cpp
// FUNCTION: 0x00986060
int __fastcall FUN_00986060(IndexRef* ref) {
    if (ref->index < 0 || (unsigned)ref->index >= (unsigned)ref->collection->count)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00986110_FUN_00986110.cpp
// FUNCTION: 0x00986110
int HashSet::Find(const Ptr* key)
{
    if (!table)
        return -1;
    Hasher hf;
    Obj* o = key->p;
    if (o)
        o->vt->AddRef(o);
    unsigned hv = hf.Hash(o);
    unsigned h = table->mask & hv;
    if (o)
        o->vt->Release(o, 0);
    return FUN_00985640(key, h);
}
