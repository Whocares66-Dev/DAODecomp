#pragma pack(push, 1)
struct Copy99 {
    unsigned int words[24];
    unsigned short tailWord;
    unsigned char tailByte;
};
#pragma pack(pop)

// Copies a 99-byte block to the object at +0x118.
struct ObjectAtThis {
    void FUN_004281A0(const Copy99& source);
};
// FUNCTION: 0x004281A0
void ObjectAtThis::FUN_004281A0(const Copy99& source)
{
    *(Copy99*)((char*)this + 0x118) = source;
}
