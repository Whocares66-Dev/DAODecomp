void* __stdcall FUN_0041FC40(void*);
namespace DirtySDK { void __cdecl TagFieldGetString(void*, void*, void*, const char*); }
// Forwards a tag field lookup to DirtySDK and clears the output on failure.
// FUNCTION: 0x0041FDE0
bool __stdcall FUN_0041FDE0(void* field, char* out, void* tag)
{
    void* value = FUN_0041FC40(field);
    if (value) {
        DirtySDK::TagFieldGetString(value, out, tag, (const char*)0x00ADFF52);
        return true;
    }
    *out = 0;
    return false;
}

