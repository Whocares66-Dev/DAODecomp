// Candidate for 0x005108E0 GUI::InstallScaleformAllocators. Check: python tools/daocheck.py <this file>

namespace GMemory {
void __stdcall SetAllocator(void* allocator);
void __stdcall SetDebugAllocator(void* allocator);
void __stdcall SetSystemAllocator(void* allocator);
}

namespace GUI {
extern int g_scaleformAllocator;
extern int g_scaleformDebugAllocator;

// FUNCTION: 0x005108E0
void __cdecl InstallScaleformAllocators()
{
    GMemory::SetAllocator(&g_scaleformAllocator);
    GMemory::SetSystemAllocator(&g_scaleformAllocator);
    GMemory::SetDebugAllocator(&g_scaleformDebugAllocator);
}
}
