template<class T> __forceinline void FxSwap(T& a, T& b) { T t = a; a = b; b = t; }
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct FxTicker { int unk0, unk4, unk8, unkC, unk10; unsigned GetDword_0x10(); FxTicker* FUN_00A0E2E0(void*); FxTicker* FUN_00A0E350(void*); };
void __cdecl FUN_00A11620(FxTicker*, void*);
struct FxArray {
    int* data; unsigned capacity, size;
    FxTicker* FUN_00A159B0(FxTicker*);
};
struct FxArrayTemp {
    int* data; unsigned capacity, size;
    __forceinline FxArrayTemp(unsigned n) { if (n == 0) data = 0; else data = (int*)OC3Ent::Face::FxAlloc(n * 4); capacity = n; size = 0; }
    ~FxArrayTemp() { OC3Ent::Face::FxFree(data, capacity * 4); }
};
__forceinline bool FxWrite(FxArray* a, FxTicker* stream, unsigned& count) { if (stream->unk4 == 4 || stream->unk4 == 2 || stream->unk4 == 3) { for (unsigned i = 0; i < count; ++i) FUN_00A11620(stream, a->data + i); return true; } return false; }
// Serializes a four-byte element array through the supplied stream.
// FUNCTION: 0x00A159B0
FxTicker* FxArray::FUN_00A159B0(FxTicker* stream) {
    if (stream->GetDword_0x10() < 0x6a4 && (stream->unk4 == 0 || stream->unk4 == 1)) {
        int version = 0;
        stream->FUN_00A0E2E0(&version);
    }
    unsigned count = size;
    stream->FUN_00A0E350(&count);
    if (!FxWrite(this, stream, count))     {
        unsigned initial = count;
        FxArrayTemp temp(initial);
        for (unsigned i = 0; i < count; ++i) FUN_00A11620(stream, temp.data + i);
        FxSwap(data, temp.data); FxSwap(capacity, temp.capacity); size = count;
    }
    return stream;
}
