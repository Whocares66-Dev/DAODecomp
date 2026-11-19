namespace Gff4 {
void* __cdecl CopyFloatVector4At(void* out, void* data, int offset);

// FUNCTION: 0x00589CE0
void* __cdecl ReadFloatVector4At(void* out, void* data, int offset)
{
    CopyFloatVector4At(out, data, offset);
    return out;
}
}
