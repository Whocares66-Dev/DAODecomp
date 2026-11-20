namespace GMemory { void* __stdcall Alloc(unsigned int); }
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxMovieDataDefFileKeyData {
    int unk0; unsigned int unk4; unsigned int unk8;
    GFxMovieDataDefFileKeyData(int,int,int,int,int,int);
};
struct GFxResourceData {
    struct DataInterface { virtual void vf0(); virtual void FUN_009CED30(void*); };
    DataInterface* iface;
    GFxMovieDataDefFileKeyData* key;
    GFxResourceData(DataInterface* i, GFxMovieDataDefFileKeyData* p) : iface(i), key(p) {}
};
extern GFxResourceData::DataInterface DAT_00C17B80;
// Allocates a file key and packages it as resource data.
// FUNCTION: 0x00917AE0
GFxResourceData FUN_00917AE0(int a, int b, int c, int d, int e, int f) {
    GFxMovieDataDefFileKeyData* mem = (GFxMovieDataDefFileKeyData*)GMemory::Alloc(0x28);
    GFxMovieDataDefFileKeyData* p;
    if (mem) {
        mem->unk4 = 0x56471e89;
        mem->unk8 = 0x9fe1234a;
        p = new (mem) GFxMovieDataDefFileKeyData(a,b,c,d,e,f);
    }
    else p = 0;
    GFxResourceData::DataInterface* i = &DAT_00C17B80;
    i->FUN_009CED30(p);
    GFxResourceData result(i,p);
    if (p) ((void (__fastcall *)(void*, int))((unsigned int*)p->unk8)[1])(p,0);
    return result;
}

