struct CopyData { unsigned int a[8]; unsigned short b; unsigned short c; };
CopyData* FUN_009DD220();
// Copies 32 bytes and two trailing 16-bit fields into the buffer returned by FUN_009DD220.\n// FUNCTION: 0x009DF170
void __stdcall FUN_009DF170(const CopyData* other)
{
    CopyData* out = FUN_009DD220();
    out->a[0] = other->a[0]; out->a[1] = other->a[1]; out->a[2] = other->a[2]; out->a[3] = other->a[3];
    out->a[4] = other->a[4]; out->a[5] = other->a[5]; out->a[6] = other->a[6]; out->a[7] = other->a[7];
    unsigned int c = other->c;
    unsigned short b = other->b;
    out->b = b;
    out->c = (unsigned short)c;
}

