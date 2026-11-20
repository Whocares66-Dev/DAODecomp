#include <string.h>

struct FeslBuffer
{
    char data[0x3f];
    char unk3F;
    int unk40;
    int unk44;
    char unk48;

    void FUN_00431710(int a, int b);
    void* Set(const char* text, char flag, int a, int b);
};

// FUNCTION: 0x00432360
void* FeslBuffer::Set(const char* text, char flag, int a, int b)
{
    unk48 = flag;
    unk40 = 0;
    unk44 = 0;
    if (text != 0)
    {
        strncpy(data, text, 0x3f);
        unk3F = 0;
    }
    FUN_00431710(a, b);
    return this;
}
