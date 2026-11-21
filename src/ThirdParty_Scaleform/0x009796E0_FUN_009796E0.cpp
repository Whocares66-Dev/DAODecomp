namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData {
    void* data;
    unsigned size, capacity;
    void __fastcall FUN_00979560(void*, unsigned);
    void __fastcall FUN_009796E0(void*, unsigned);
};
// Resizes the allocation when its requested size leaves the permitted range.
// FUNCTION: 0x009796E0
void __fastcall GFxArrayData::FUN_009796E0(void*, unsigned count)
{
    unsigned flags = ((volatile GFxArrayData*)this)->capacity;
    unsigned cap = flags & 0x3fffffff;
    size = count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || cap <= count) && !(mode & 1)) {
            capacity = flags & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
    } else if (count > cap || count <= (cap >>= 1)) {
        FUN_00979560((void*)cap, count + (count >> 2));
    }
}
