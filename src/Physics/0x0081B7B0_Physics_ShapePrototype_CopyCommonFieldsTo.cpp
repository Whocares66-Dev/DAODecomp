#include <xmmintrin.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad0[7];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public:
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    void CopyCommonFieldsTo(void* dest);
    int unk4;
    std::wstring name8;
    int pad1[3];
    int pad30[4];
    int pad40[4];
    int pad50[4];
    int pad60[4];
    bool b70;
    bool b71;
    std::wstring name74;
    int pad90[16];
    int unkD0;
    int unkD4;
};
}

// FUNCTION: 0x0081B7B0
void Physics::ShapePrototype::CopyCommonFieldsTo(void* dest)
{
    char* s = (char*)this;
    char* d = (char*)dest;
    *(int*)(d + 4) = *(int*)(s + 4);
    ((std::wstring*)(d + 8))->operator=(*(std::wstring*)(s + 8));
    int* sp = (int*)(s + 0x30);
    int* dp = (int*)(d + 0x30);
    if (dp != sp) {
        dp[0] = sp[0];
        dp[1] = sp[1];
        dp[2] = sp[2];
        dp[3] = sp[3];
    }
    *(float*)(d + 0x40) = *(float*)(s + 0x40);
    int* sp50 = (int*)(s + 0x50);
    int* dp50 = (int*)(d + 0x50);
    *(float*)(d + 0x44) = *(float*)(s + 0x44);
    *(float*)(d + 0x48) = *(float*)(s + 0x48);
    *(float*)(d + 0x4c) = *(float*)(s + 0x4c);
    if (dp50 != sp50) {
        dp50[0] = sp50[0];
        dp50[1] = sp50[1];
        dp50[2] = sp50[2];
        dp50[3] = sp50[3];
    }
    *(float*)(d + 0x60) = *(float*)(s + 0x60);
    *(float*)(d + 0x64) = *(float*)(s + 0x64);
    *(float*)(d + 0x68) = *(float*)(s + 0x68);
    *(float*)(d + 0x6c) = *(float*)(s + 0x6c);
    *(unsigned char*)(d + 0x70) = *(unsigned char*)(s + 0x70);
    *(unsigned char*)(d + 0x71) = *(unsigned char*)(s + 0x71);
    ((std::wstring*)(d + 0x74))->operator=(*(std::wstring*)(s + 0x74));
    *(__m128*)(d + 0x90) = *(__m128*)(s + 0x90);
    *(__m128*)(d + 0xa0) = *(__m128*)(s + 0xa0);
    *(__m128*)(d + 0xb0) = *(__m128*)(s + 0xb0);
    *(__m128*)(d + 0xc0) = *(__m128*)(s + 0xc0);
    *(int*)(d + 0xd0) = *(int*)(s + 0xd0);
    *(int*)(d + 0xd4) = *(int*)(s + 0xd4);
}
