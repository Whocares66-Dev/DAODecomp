__forceinline bool High(unsigned mode) { return (mode >> 1) & 1; }
namespace GMemory { void __stdcall Free(void*); }
void __fastcall FUN_009104C0(void**, void*, unsigned);
// Updates the element count and adjusts or releases the allocation.
// FUNCTION: 0x00911590
void __fastcall FUN_00911590(void** self, void*, unsigned count)
{
    unsigned flags = (unsigned)self[2];
    unsigned capacity = flags & 0x3fffffff;
    self[1] = (void*)count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || (!High(mode) || capacity <= 0) && !(mode & 1)) {
            self[2] = (void*)(flags & 0xc0000000);
            if (self[0]) GMemory::Free(self[0]);
            self[0] = 0;
        }
    } else if (count > capacity || count <= (capacity >>= 1)) {
        FUN_009104C0(self, (void*)capacity, count + (count >> 2));
    }
}



