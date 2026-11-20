#include <stddef.h>
int __cdecl FUN_0090B0D0(char* dst, size_t size, const char* format, ...);
class GMatrix2D {
public:
    float M00;
    float unk4;
    float unk8;
    float M10;
    float unk10;
    float unk14;
    void Format(char* dst) const;
};

// FUNCTION: 0x00977A80
void GMatrix2D::Format(char* dst) const
{
    FUN_0090B0D0(dst, 0x200,
        "| %4.4f %4.4f %4.4f |\n| %4.4f %4.4f %4.4f |\n",
        (double)M00, (double)unk4, (double)(unk8 / 20.0f),
        (double)M10, (double)unk10, (double)(unk14 / 20.0f));
}
