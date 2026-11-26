
extern char DAT_00B51770[];
struct DateValue { double FUN_00983A20(void*); };
struct GASDate { void FUN_009C0E00(__int64); };
struct DateArg {
    int pad0[2];
    int* date;
    int padC[3];
    void* env;
    int count;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
    DateValue* FUN_00983430(unsigned);
};
class GASDateProto { public: static void setTime(DateArg*); };

struct State;
void __fastcall FUN_00980BF0(State*);
struct GASValue {
    unsigned char type; unsigned char pad1; unsigned short pad2; int pad4, pad8, padC;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
struct GASObject { void vfunction13(void*, void*, GASValue*, void*); };
union Arg { GASValue* value; unsigned char type; };
// Copies a value and invokes the object operation with a temporary value.

namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Log;
struct RefThing;
struct RefVtable { void (__thiscall *addref)(RefThing*); void (__fastcall *release)(RefThing*, int); };
struct RefThing { int unk0, unk4; RefVtable* unk8; int* FUN_00419080(); };
struct Value { unsigned char type; unsigned char pad1, pad2, pad3; int unk4, unk8, index; RefThing* FUN_00983120(Log*); void FUN_00983360(); };
struct ArrayEntry { int* ref; RefThing* object; __forceinline void Assign(RefThing* obj) {
        object = obj;
        if (obj) {
            int* newRef = obj->FUN_00419080();
            int* old = ref; if (old && --*old == 0) GMemory::Free(old);
            ref = newRef;

        } else {
            int* old = ref; if (old && --*old == 0) GMemory::Free(old);
            ref = 0;
        }
} };
struct ArrayData { ArrayEntry* entries; int unk4, unk8; void FUN_00924580(unsigned); };
struct Interface { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual bool f34(void*, void*, Value*); };
struct Argument { char* unk0; };
struct GASDate; struct GASEnvironment; template<class T, class E> struct GASPrototype { char pad[0x68]; ArrayData* unk68; void FUN_009C33C0(Argument*, unsigned, Interface*); };
// Initializes the array or resolves and stores a referenced object.

// From src/ThirdParty_Scaleform/0x009C19A0_GASDateProto_setTime.cpp
// FUNCTION: 0x009C19A0
void GASDateProto::setTime(DateArg* arg) {
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    GASDate* date = arg->date ? (GASDate*)(arg->date - 4) : 0;
    if (arg->count >= 1)
        date->FUN_009C0E00((__int64)arg->FUN_00983430(0)->FUN_00983A20(arg->env));
}

// From src/ThirdParty_Scaleform/0x009C2C20_FUN_009C2C20.cpp
// FUNCTION: 0x009C2C20
bool __fastcall FUN_009C2C20(char* self, void*, int** context, Arg arg)
{
    GASValue temp;
    ((GASValue*)(self + 0x60))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &temp, &arg);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x009C33C0_FUN_009C33C0.cpp
// FUNCTION: 0x009C33C0
template<class T, class E> void GASPrototype<T,E>::FUN_009C33C0(Argument* arg, unsigned count, Interface* iface) {
    if (!(unk68 || iface)) {
        ArrayData* p = (ArrayData*)GMemory::Alloc(12);
        if (p) { p->entries = 0; p->unk4 = 0; p->unk8 = 0; p->FUN_00924580(count); } else p = 0;
        unk68 = p;
        return;
    }
    Value v; v.type = 0; Argument* a = arg; char* name = a->unk0 + 0x11c;
    if (((Interface*)((char*)iface + 0x10))->f34(a, name, &v)) {
        RefThing* obj = v.FUN_00983120(0);
        if (obj) obj->unk8->addref(obj);
        ArrayEntry* entry = &unk68->entries[count];
        entry->Assign(obj);
        if (obj) obj->unk8->release(obj, 0);
    }
    if (v.type >= 5) v.FUN_00983360();
}



template struct GASPrototype<GASDate,GASEnvironment>;

// From src/ThirdParty_Scaleform/0x009C3800_FUN_009C3800.cpp
// FUNCTION: 0x009C3800
bool __fastcall FUN_009C3800(char* self, void*, int** context, Arg arg)
{
    GASValue temp;
    ((GASValue*)(self + 0x48))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &temp, &arg);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}
