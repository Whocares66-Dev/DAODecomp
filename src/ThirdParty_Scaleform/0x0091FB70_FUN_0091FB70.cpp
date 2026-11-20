// Scaleform helper that marks a slot present and copies its 13-byte payload.
struct Scaleform_0091FB70 {
    void FUN_0091FB70(int index, const void* source);
};

// FUNCTION: 0x0091FB70
void Scaleform_0091FB70::FUN_0091FB70(int index, const void* source)
{
    unsigned char mask = 1;
    mask = (unsigned char)(mask << index);
    *(unsigned char*)((char*)this + 0x50) |= mask;

    char* destination = (char*)this + index * 16;
    const char* bytes = (const char*)source;
    *(int*)(destination + 0) = *(const int*)(bytes + 0);
    *(int*)(destination + 4) = *(const int*)(bytes + 4);
    *(int*)(destination + 8) = *(const int*)(bytes + 8);
    destination[12] = bytes[12];
}
