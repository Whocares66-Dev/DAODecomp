#include <xmmintrin.h>

namespace std {
class wstring {
public:
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[6];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int* a, int* b);
    void CopyCommonFieldsTo(void* dest);
    int pad0[0x1e];
    std::wstring name;
    int pad1[0x10];
};
}

// FUNCTION: 0x00832C70
void Physics::JointPrototype::CopyCommonFieldsTo(void* dest)
{
    char* s = (char*)this;
    char* d = (char*)dest;
    *(__m128*)(d + 0x10) = *(__m128*)(s + 0x10);
    *(__m128*)(d + 0x20) = *(__m128*)(s + 0x20);
    *(__m128*)(d + 0x30) = *(__m128*)(s + 0x30);
    *(__m128*)(d + 0x40) = *(__m128*)(s + 0x40);
    *(__m128*)(d + 0x50) = *(__m128*)(s + 0x50);
    *(__m128*)(d + 0x60) = *(__m128*)(s + 0x60);
    *(float*)(d + 0x70) = *(float*)(s + 0x70);
    *(float*)(d + 0x74) = *(float*)(s + 0x74);
    *(unsigned char*)(d + 0x78) = *(unsigned char*)(s + 0x78);
    ((std::wstring*)(d + 0x7c))->operator=(*(std::wstring*)(s + 0x7c));
}
