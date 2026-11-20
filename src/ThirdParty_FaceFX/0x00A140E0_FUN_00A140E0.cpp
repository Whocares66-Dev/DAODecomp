namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
// Destroys the elements and frees their backing storage.
// FUNCTION: 0x00A140E0
void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = (unsigned*)data;
    char* end = (char*)fields[0] + fields[2] * 32;
    for (char* p = (char*)fields[0]; p != end; p += 32) {
        if (p) ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    OC3Ent::Face::FxFree((void*)fields[0], fields[1] * 32);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}
