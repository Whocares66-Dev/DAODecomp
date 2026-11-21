namespace GMemory { void __stdcall Free(void* ptr); }
void __fastcall FUN_009B04D0(void* ptr);
// Destroys and frees a non-null allocation.
// FUNCTION: 0x009B0530
void __stdcall FUN_009B0530(void* ptr)
{
    if (ptr) {
        FUN_009B04D0(ptr);
        GMemory::Free(ptr);
    }
}
