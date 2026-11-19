// Candidate for 0x005D4740 Resources::BuildPackagePath.

void FUN_004C35F0(void* out, const wchar_t* text, void* name);

// FUNCTION: 0x005D4740
void* __stdcall BuildPackagePath(void* out, void* name)
{
    volatile int state = 0;
    FUN_004C35F0(out, L"PACKAGES:", name);
    return out;
}
