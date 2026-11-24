#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


namespace Renderer {
class ShaderParameter {
public:
    ShaderParameter(std::wstring n, int a7, int a8, int a9, int a10, int a11, int a12, int a13,
                    unsigned char a14, int a15);
    std::wstring name;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    unsigned char unk38;
    int unk3C;
};
}

// FUNCTION: 0x005279D0
Renderer::ShaderParameter::ShaderParameter(std::wstring n, int a7, int a8, int a9, int a10, int a11, int a12, int a13,
                                           unsigned char a14, int a15)
    : name(n)
{
    unk1C = a9;
    unk20 = a10;
    unk24 = a11;
    unk28 = a12;
    unk2C = a7;
    unk30 = a8;
    unk34 = a13;
    unk38 = a14;
    unk3C = a15;
}
