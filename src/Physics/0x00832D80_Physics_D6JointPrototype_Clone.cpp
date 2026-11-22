#include <windows.h>
#include <xmmintrin.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& o);
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace Physics {
class JointPrototype {
public:
    virtual ~JointPrototype() {}
    char pad0[0x7c - 4];
    void CopyCommonFieldsTo(void* dest);
};

class D6JointPrototype : public JointPrototype {
public:
    virtual ~D6JointPrototype() {}
    virtual void GetMemoryFootprint(unsigned int* size, unsigned int* other);
    virtual void CreateJoint();
    virtual D6JointPrototype* Clone();
    D6JointPrototype* ScalarDelete(unsigned char flags);
    D6JointPrototype(const std::wstring& name);
    char pad1[0x1d0 - 0x7c];
};
}

// FUNCTION: 0x00832D80
Physics::D6JointPrototype* Physics::D6JointPrototype::Clone()
{
    D6JointPrototype* dest = new D6JointPrototype(L"");
    CopyCommonFieldsTo(dest);
    int* di = (int*)dest;
    const int* si = (const int*)this;
    di[0xa0/4] = si[0xa0/4];
    di[0xa4/4] = si[0xa4/4];
    di[0xa8/4] = si[0xa8/4];
    di[0xac/4] = si[0xac/4];
    di[0xb0/4] = si[0xb0/4];
    di[0xb4/4] = si[0xb4/4];
    di[0xb8/4] = si[0xb8/4];
    di[0xbc/4] = si[0xbc/4];
    di[0xc0/4] = si[0xc0/4];
    di[0xc4/4] = si[0xc4/4];
    di[0xc8/4] = si[0xc8/4];
    di[0xcc/4] = si[0xcc/4];
    di[0xd0/4] = si[0xd0/4];
    di[0xd4/4] = si[0xd4/4];
    di[0xd8/4] = si[0xd8/4];
    di[0xdc/4] = si[0xdc/4];
    di[0xe0/4] = si[0xe0/4];
    di[0xe4/4] = si[0xe4/4];
    di[0xe8/4] = si[0xe8/4];
    di[0xec/4] = si[0xec/4];
    di[0xf0/4] = si[0xf0/4];
    di[0xf4/4] = si[0xf4/4];
    di[0xf8/4] = si[0xf8/4];
    di[0xfc/4] = si[0xfc/4];
    di[0x100/4] = si[0x100/4];
    di[0x104/4] = si[0x104/4];
    di[0x108/4] = si[0x108/4];
    di[0x10c/4] = si[0x10c/4];
    di[0x110/4] = si[0x110/4];
    di[0x114/4] = si[0x114/4];
    di[0x118/4] = si[0x118/4];
    di[0x11c/4] = si[0x11c/4];
    di[0x120/4] = si[0x120/4];
    di[0x124/4] = si[0x124/4];
    di[0x128/4] = si[0x128/4];
    di[0x12c/4] = si[0x12c/4];
    di[0x130/4] = si[0x130/4];
    di[0x134/4] = si[0x134/4];
    di[0x138/4] = si[0x138/4];
    di[0x13c/4] = si[0x13c/4];
    di[0x140/4] = si[0x140/4];
    di[0x144/4] = si[0x144/4];
    di[0x148/4] = si[0x148/4];
    di[0x14c/4] = si[0x14c/4];
    di[0x150/4] = si[0x150/4];
    di[0x154/4] = si[0x154/4];
    di[0x158/4] = si[0x158/4];
    di[0x15c/4] = si[0x15c/4];
    di[0x160/4] = si[0x160/4];
    di[0x164/4] = si[0x164/4];
    *(__m128*)((char*)dest + 0x170) = *(const __m128*)((const char*)this + 0x170);
    *(float*)((char*)dest + 0x180) = *(const float*)((const char*)this + 0x180);
    const char* s7 = (const char*)this + 0x7c;
    *(float*)((char*)dest + 0x184) = *(const float*)(s7 + 0x108);
    *(float*)((char*)dest + 0x188) = *(const float*)(s7 + 0x10c);
    *(float*)((char*)dest + 0x18c) = *(const float*)(s7 + 0x110);
    *(__m128*)((char*)dest + 0x190) = *(const __m128*)(s7 + 0x114);
    *(__m128*)((char*)dest + 0x1a0) = *(const __m128*)(s7 + 0x124);
    di[0x1b0/4] = *(const int*)(s7 + 0x134);
    *(float*)((char*)dest + 0x1b4) = *(const float*)(s7 + 0x138);
    *(float*)((char*)dest + 0x1b8) = *(const float*)(s7 + 0x13c);
    *(float*)((char*)dest + 0x1bc) = *(const float*)(s7 + 0x140);
    di[0x1c0/4] = *(const int*)(s7 + 0x144);
    char* d7 = (char*)dest + 0x7c;
    ((std::wstring*)d7)->operator=(*(const std::wstring*)s7);
    ((std::wstring*)d7)->operator=(*(const std::wstring*)s7);
    ((std::wstring*)d7)->operator=(*(const std::wstring*)s7);
    ((std::wstring*)d7)->operator=(*(const std::wstring*)s7);
    return dest;
}

