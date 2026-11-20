extern void* DAT_00BF0DE4;
extern char DAT_00C1D3E8;
class GMemory {
public:
    static void __stdcall SetSystemAllocator(void* allocator);
};
// FUNCTION: 0x004191F0
void __stdcall GMemory::SetSystemAllocator(void* allocator)
{
    DAT_00BF0DE4 = allocator;
    if (allocator == 0) {
        DAT_00BF0DE4 = &DAT_00C1D3E8;
    }
}
