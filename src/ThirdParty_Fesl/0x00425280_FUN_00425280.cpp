struct FeslContext { int FUN_0041FC40(const char* value); };
extern const char* PTR_s_localizedMessage_00bf1488;
namespace DirtySDK { void __cdecl TagFieldGetString(void*, void*, void*, const char*); }

// Looks up the localized message field and copies it into the output buffer.
// FUNCTION: 0x00425280
bool __stdcall FUN_00425280(FeslContext* context, char* out, void* tag)
{
    int value = context->FUN_0041FC40(PTR_s_localizedMessage_00bf1488);
    if (value) {
        DirtySDK::TagFieldGetString((void*)value, out, tag, (const char*)0x00ADFF52);
        return true;
    }
    *out = 0;
    return false;
}
