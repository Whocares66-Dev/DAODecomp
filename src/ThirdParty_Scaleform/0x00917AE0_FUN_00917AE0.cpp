#include "GFxMovieDataDefFileKeyData.h"  // verified class header (tools/adopt.py)
#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned int); }
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxResourceDataValue {
    GFxResourceData::DataInterface* iface;
    GFxMovieDataDefFileKeyData* key;
    GFxResourceDataValue(GFxResourceData::DataInterface* i, GFxMovieDataDefFileKeyData* p) : iface(i), key(p) {}
};
extern unsigned char DAT_00C17B80[];
// Allocates a file key and packages it as resource data.
// FUNCTION: 0x00917AE0
GFxResourceDataValue FUN_00917AE0(char* a, int b, int c, RefObject* d, RefObject* e, RefObject* f) {
    GFxMovieDataDefFileKeyData* mem = (GFxMovieDataDefFileKeyData*)GMemory::Alloc(0x28);
    GFxMovieDataDefFileKeyData* p;
    if (mem) {
        mem->unk4 = 0x56471e89;
        mem->unk8 = 0x9fe1234a;
        p = new (mem) GFxMovieDataDefFileKeyData(a,b,c,d,e,f);
    }
    else p = 0;
    GFxResourceData::DataInterface* i = (GFxResourceData::DataInterface*)DAT_00C17B80;
    i->FUN_009CED30(p);
    GFxResourceDataValue result(i,p);
    if (p) ((void (__fastcall *)(void*, int))((unsigned int*)p->unk8)[1])(p,0);
    return result;
}

