class FUN_00990B70_Context {
public:
    int pad[0x14d / 4];
    unsigned char pad14c;
    unsigned char flags;
    unsigned char flags2;
    void SetFlag();
};

// FUNCTION: 0x00990B70
void FUN_00990B70_Context::SetFlag()
{
    if ((flags & 8) == 0) {
        flags |= 8;
        flags2 |= 2;
    }
}
