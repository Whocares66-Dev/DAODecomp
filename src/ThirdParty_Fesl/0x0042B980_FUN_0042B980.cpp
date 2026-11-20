#include <stdio.h>
struct Arg { const void* p; };
struct Num { unsigned n; };
struct FeslTagField { void FUN_00424580(const char*, unsigned); void FUN_00424690(const char*, const char*); };
struct Entry { __int64 value; unsigned unk8; unsigned unkC; };
struct Buffer32 { int data[8]; };
struct Buffer64 { int data[16]; };
// Formats entries and writes their count and metadata.
// FUNCTION: 0x0042B980
void __stdcall FUN_0042B980(FeslTagField* target, Entry* entries, unsigned count, const char* name, const char* metadata)
{
    Buffer32 value;
    Buffer64 countName, itemName;
    sprintf((char*)&countName, "%s.[]", name);
    Arg a = { &countName }; Num n = { count };
    target->FUN_00424580((const char*)a.p, n.n);
    for (unsigned i = 0; i < count; ++i) {
        sprintf((char*)&itemName, "%s.%d", name, i);
        sprintf((char*)&value, "%I64d", entries[i].value);
        Arg b = { &itemName }; Arg c = { &value };
        target->FUN_00424690((const char*)b.p, (const char*)c.p);
    }
    if (count > 0) { Num e = { entries->unk8 }; Arg d = { metadata }; target->FUN_00424580((const char*)d.p, e.n); }
}

