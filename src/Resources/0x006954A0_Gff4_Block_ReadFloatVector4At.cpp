namespace Gff4 {
void* __cdecl CopyFloatVector4At(void* out, void* data, int offset);

class Block {
public:
    int unk0;
    int unk4;
    unsigned char* data;   // +0x08
    static float* __cdecl ReadFloatVector4At(float* out, void* structPtr, unsigned int offset);
};

// FUNCTION: 0x006954A0
float* __cdecl Block::ReadFloatVector4At(float* out, void* structPtr, unsigned int offset)
{
    CopyFloatVector4At(out, ((Block*)structPtr)->data, offset);
    return out;
}
}
