// Candidate for 0x007F6350 LookAt::GetPartConfig. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct LookAt {
    static void __cdecl EnsureConfigsLoaded();
    static unsigned char s_partConfigs[0x9C];
    static void * __cdecl GetPartConfig(int row);
};

// FUNCTION: 0x007F6350
void * __cdecl LookAt::GetPartConfig(int row)
{
    EnsureConfigsLoaded();
    return &s_partConfigs[0] + row * 0x34;
}
