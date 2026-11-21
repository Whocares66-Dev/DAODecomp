namespace GMemory { void* __stdcall Alloc(unsigned); }
struct GMatrix2D { float v[6]; __forceinline GMatrix2D& operator=(const GMatrix2D& x) { v[0]=x.v[0]; v[1]=x.v[1]; v[2]=x.v[2]; v[3]=x.v[3]; v[4]=x.v[4]; v[5]=x.v[5]; return *this; } };
struct Entry { int unk[4]; GMatrix2D value; };
struct Source { Entry* entries; unsigned count; };
struct GFxArrayData { GMatrix2D* data; unsigned count, capacity; void FUN_009D1930(unsigned); };
struct GFxMeshSet { int pad0[0x19]; GFxArrayData* array; void FUN_009D3710(Source*); };

// Copies the six floating-point values from each source entry into the array.
// FUNCTION: 0x009D3710
void GFxMeshSet::FUN_009D3710(Source* src) {
    if (!array) {
        GFxArrayData* p = (GFxArrayData*)GMemory::Alloc(12);
        if (p) { p->data = 0; p->count = 0; p->capacity = 0; } else p = 0;
        array = p;
    }
    array->FUN_009D1930(src->count);
    for (unsigned i = 0; i < src->count; ++i) {
        array->data[i] = src->entries[i].value;
    }
}



