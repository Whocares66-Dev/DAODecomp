namespace Gff4 {
void __cdecl CopyVector4At(void* out, unsigned char* base, int offset);

// FUNCTION: 0x0058CA80
void* __cdecl ReadVector4At(void* out, unsigned char* base, int offset)
{
    CopyVector4At(out, base, offset);
    return out;
}
}
