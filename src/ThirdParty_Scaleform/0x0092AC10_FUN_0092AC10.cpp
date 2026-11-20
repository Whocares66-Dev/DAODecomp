typedef unsigned (__thiscall *GetFlags)(void*);
typedef void* (__thiscall *GetObject)(void*);
typedef void* (__thiscall *FindObject)(void*, int);
typedef void (__fastcall *ReleaseObject)(void*, int);

// Updates a flag from a queried object's flags and releases the object.
// FUNCTION: 0x0092AC10
void __fastcall FUN_0092AC10(unsigned char* p)
{
    void* owner = p - 0xd4;
    void* parent = ((GetObject)(*(void***)owner)[16])(owner);
    void* iface = (char*)parent + 0x10;
    void* object = ((FindObject)(*(void***)iface)[3])(iface, 3);
    union { unsigned value; struct { unsigned : 3; unsigned flag : 1; }; } flags;
    if (object && ((flags.value = ((GetFlags)(*(void***)object)[1])(object)), flags.flag ? true : false))
        p[0x10] |= 1;
    else
        p[0x10] &= ~1;
    if (object)
        ((ReleaseObject)(*(void***)( (char*)object + 8))[1])(object, 0);
}

