namespace GMemory { void __stdcall Free(void*); }
template<class T> struct GArrayDataBase { void Clear(); };
void __fastcall FUN_009D1890(unsigned*, void*, unsigned);
void __fastcall FUN_009D38E0(unsigned*, void*, unsigned);
void __fastcall FUN_009D3A40(unsigned*, void*, unsigned);
void __fastcall FUN_009E33D0(void*);
struct GFxArrayData { void* data; void FUN_009D1930(unsigned); };
// The unused fastcall edx parameter in earlier declarations is a placeholder.
// These explicit-this function pointers express the actual ecx/stack ABI.
struct Array1 { unsigned* data; int a,b; ~Array1() throw() { ((void (__thiscall*)(unsigned*, unsigned))FUN_009D38E0)((unsigned*)this,0); if (data) GMemory::Free(data); } };
struct Array2 { unsigned* data; int a,b; ~Array2() throw() { ((void (__thiscall*)(unsigned*, unsigned))FUN_009D3A40)((unsigned*)this,0); if (data) GMemory::Free(data); } };
struct Array3 { char pad[16]; ~Array3() throw() { FUN_009E33D0(this); } };
struct Heap { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void release(void*,int); };
struct Ref { Heap* heap; int x; __forceinline void clear() { if(heap) heap->release(this,1); heap=0; x=0; } };
struct Array4 { unsigned* data; int a,b; ~Array4() throw() { ((void (__thiscall*)(unsigned*, unsigned))FUN_009D1890)((unsigned*)this,0); if(data) GMemory::Free(data); } };
class GFxMeshSet { public: virtual ~GFxMeshSet() throw(); char pad[0x18]; Array1 a; Array2 b; Array3 c; Ref ref; Array4 d; void* p58; int p5c; GArrayDataBase<int>* p60; GFxArrayData* p64; };
// Destroys the mesh set and its owned arrays.
// FUNCTION: 0x009D41C0
GFxMeshSet::~GFxMeshSet() throw()
{
    ref.clear();
    if (p58)
        GMemory::Free(p58);

    GArrayDataBase<int>* q60 = p60;
    if (q60) {
        q60->Clear();
        GMemory::Free(q60);
    }

    GFxArrayData* q64 = p64;
    if (q64) {
        q64->FUN_009D1930(0);
        if (q64->data)
            GMemory::Free(q64->data);
        GMemory::Free(q64);
    }
}
