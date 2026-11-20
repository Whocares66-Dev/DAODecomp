namespace Fesl { struct Allocator { static void Shutdown(); }; }
extern void* DAT_00C1D9E0;
extern void* DAT_00C1DA08;
// FUNCTION: 0x004269C0
void Fesl::Allocator::Shutdown()
{
    if (DAT_00C1D9E0) {
        if (DAT_00C1DA08) {
            ((void (__thiscall *)(void*, int))(*(void***)DAT_00C1DA08)[15])(DAT_00C1DA08, 1);
            DAT_00C1DA08 = 0;
        }
        ((void (__cdecl *)(void*, int))((void**)DAT_00C1D9E0)[2])(DAT_00C1D9E0, 0);
        DAT_00C1D9E0 = 0;
    }
}
