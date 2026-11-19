namespace Gff4 {
class Block {
public:
    unsigned int unkC;
    static float* __cdecl ReadFloatVector4At(float* out, void* structPtr, unsigned int offset);
    static void* __cdecl ReadQuaternion(void* out, void* file, int offset);
};
}

// FUNCTION: 0x006969D0
void* __cdecl Gff4::Block::ReadQuaternion(void* out, void* file, int offset)
{
    ReadFloatVector4At((float*)out, file, offset);
    return out;
}
