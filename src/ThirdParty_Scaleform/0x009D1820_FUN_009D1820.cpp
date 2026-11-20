namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_009D0CD0(unsigned*, void*, unsigned);
// Resizes the allocation when its requested size leaves the permitted range.
// FUNCTION: 0x009D1820
void __fastcall FUN_009D1820(unsigned* self, void*, unsigned count)
{
    unsigned flags = ((volatile unsigned*)self)[2];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || capacity <= count) && !(mode & 1)) {
            self[2] = flags & 0xc0000000;
            if (self[0]) GMemory::Free((void*)self[0]);
            self[0] = 0;
        }
    } else if (count > capacity || count <= (capacity >>= 1)) {
        FUN_009D0CD0(self, (void*)capacity, count + (count >> 2));
    }
}
