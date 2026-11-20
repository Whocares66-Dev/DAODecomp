namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned, void* p) { return p; }
class GFxImageFileInfoKeyData {
public:
    int unk0, unk4, unk8;
    GFxImageFileInfoKeyData(int, int, int);
};
class GFxResourceData {
public:
    class DataInterface { public: virtual void vfunction0(); virtual void vfunction1(void*); };
    DataInterface* unk0;
    GFxImageFileInfoKeyData* unk4;
};
extern GFxResourceData::DataInterface DAT_00C19848;
struct KeyVtable { void* unk0; void (__fastcall *unk4)(GFxImageFileInfoKeyData*, int); };
// Creates resource data for image file information.
// FUNCTION: 0x0097AEE0
GFxResourceData* FUN_0097AEE0(GFxResourceData* out, int a, int b, int c) {
    GFxImageFileInfoKeyData* mem = (GFxImageFileInfoKeyData*)GMemory::Alloc(0x1c);
    GFxImageFileInfoKeyData* p;
    if (mem) {
        mem->unk4 = 0x56471e89;
        mem->unk8 = 0x9fe1234a;
        p = new (mem) GFxImageFileInfoKeyData(a,b,c);
    } else p = 0;
    GFxResourceData::DataInterface* iface = &DAT_00C19848;
    (*(void (__thiscall ***)(GFxResourceData::DataInterface*, void*))iface)[1](iface, p);
    out->unk0 = &DAT_00C19848;
    out->unk4 = p;
    if (p) ((KeyVtable*)p->unk8)->unk4(p,0);
    return out;
}

