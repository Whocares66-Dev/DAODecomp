namespace GraphicsStructures {
void* __cdecl ReadMatrix4x4(void* out, unsigned char* base, int offset);
}

namespace Gff4 {
// FUNCTION: 0x0058C660
void* __cdecl ReadMatrix4At(void* out, unsigned char* base, int offset)
{
    GraphicsStructures::ReadMatrix4x4(out, base, offset);
    return out;
}
}
