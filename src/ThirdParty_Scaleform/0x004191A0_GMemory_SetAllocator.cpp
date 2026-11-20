extern void* DAT_00BF0DDC;
extern char DAT_00C1D430;
class GMemory {
public:
    static void __stdcall SetAllocator(void* allocator);
};
// FUNCTION: 0x004191A0
void __stdcall GMemory::SetAllocator(void* allocator)
{
    DAT_00BF0DDC = allocator;
    if (allocator == 0) {
        DAT_00BF0DDC = &DAT_00C1D430;
    }
}
