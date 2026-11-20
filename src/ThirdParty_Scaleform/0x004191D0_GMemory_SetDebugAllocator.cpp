extern void* PTR_PTR_00bf0de0;
extern int PTR_vftable_00bf0de8;
class GMemory {
public:
    static void __stdcall SetDebugAllocator(void* allocator);
};
// FUNCTION: 0x004191D0
void __stdcall GMemory::SetDebugAllocator(void* allocator)
{
    PTR_PTR_00bf0de0 = allocator;
    if (allocator == 0)
        PTR_PTR_00bf0de0 = &PTR_vftable_00bf0de8;
}
