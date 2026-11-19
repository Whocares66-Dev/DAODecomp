// Candidate for 0x00616A90 Console::Command_RefreshModuleResources. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECResMan {
void __cdecl ReloadChangedResources(bool flag);
}

namespace Console {

// FUNCTION: 0x00616A90
void* __cdecl Command_RefreshModuleResources()
{
    ECResMan::ReloadChangedResources(false);
    return (void*)L"Module Resources Refreshed";
}

}
