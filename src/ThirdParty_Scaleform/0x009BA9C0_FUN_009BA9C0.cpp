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
struct GASButtonObject; struct GASEnvironment; template<class T, class E> struct GASPrototype;
template<> struct GASPrototype<GASButtonObject, GASEnvironment> { char pad[0x40]; ArrayData* unk40; void FUN_009BA9C0(Argument*, unsigned, Interface*); };
// Initializes the array or resolves and stores a referenced object.
// FUNCTION: 0x009BA9C0
void GASPrototype<GASButtonObject, GASEnvironment>::FUN_009BA9C0(Argument* arg, unsigned count, Interface* iface) {
    if (!(unk40 || iface)) {
        ArrayData* p = (ArrayData*)GMemory::Alloc(12);
        if (p) { p->entries = 0; p->unk4 = 0; p->unk8 = 0; p->FUN_00924580(count); } else p = 0;
        unk40 = p;
        return;
    }
    Value v; v.type = 0; Argument* a = arg; char* name = a->unk0 + 0x11c;
    if (((Interface*)((char*)iface + 0x10))->f34(a, name, &v)) {
        RefThing* obj = v.FUN_00983120(0);
        if (obj) obj->unk8->addref(obj);
        ArrayEntry* entry = &unk40->entries[count];
        entry->Assign(obj);
        if (obj) obj->unk8->release(obj, 0);
    }
    if (v.type >= 5) v.FUN_00983360();
}




