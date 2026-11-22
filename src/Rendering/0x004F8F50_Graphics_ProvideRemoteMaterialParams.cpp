// Candidate for 0x004F8F50 Graphics::ProvideRemoteMaterialParams.

#include "Math/VectorUA4f.h"
namespace Math { struct Vector4f { float x,y,z,w; }; }

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* first;
    T* last;
    T* end;
    vector(unsigned int count = 0);
    ~vector();
    void resize(unsigned int n);
};
}

class ColorParameter {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();
    virtual void vf4();  virtual void vf5();  virtual void vf6();  virtual void vf7();
    virtual void SetValues(void* values, int count, int arg);
};

class Graphics {
public:
    static bool __cdecl ProvideRemoteMaterialParams(int usageId, void* renderContext, void* parameter, int arg4);
};

__forceinline float* ConstAt0(std::vector<Math::Vector4f>& v)
{
    if (v.first == 0 || v.last - v.first == 0)
        return (float*)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
    if (!((unsigned int)(v.last - v.first) > 0u))
        _invalid_parameter_noinfo();
    return (float*)v.first;
}

__forceinline float* ConstAt1(std::vector<Math::Vector4f>& v)
{
    unsigned n = v.first == 0 ? 0 : v.last - v.first;
    return n > 1 ? (float*)(v.first + 1)
                 : (float*)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
}

// Return the first constant through the checked iterator when the array is nonempty.
__forceinline Math::Vector4f* Data(std::vector<Math::Vector4f>& v)
{
    unsigned n = v.first == 0 ? 0 : v.last - v.first;
    if (n) {
        Math::Vector4f* ptr = v.first;
        if (ptr > v.last)
            _invalid_parameter_noinfo();
        if (ptr >= v.last)
            _invalid_parameter_noinfo();
        return ptr;
    } else {
        return 0;
    }
}

// FUNCTION: 0x004F8F50
bool __cdecl Graphics::ProvideRemoteMaterialParams(int usageId, void* renderContext, void* parameter, int arg4)
{
    static std::vector<Math::Vector4f> s_constants;
    if (usageId != 0x1f)
        return false;

    char* src = *(char**)(*(char**)(*(char**)((char*)renderContext + 0xe4) + 0x154) + 0x2f8);

    Math::VectorUA4f local_1c(1.0f, 1.0f, 1.0f, 1.0f);
    Math::VectorUA4f local_2c(1.0f, 1.0f, 1.0f, 1.0f);
    float f08 = 1.0f;
    float& f40 = *(float*)&renderContext;
    float& f3c = *(float*)&usageId;
    f40 = 0.0f;
    f08 = 1.0f;
    f3c = 0.0f;
    if (src != 0) {
        if (*(char**)(src + 0x38) != 0)
            local_2c.Math::VectorUA4f::VectorUA4f(*(char**)(src + 0x38) + 0x2d4);
        local_1c.Math::VectorUA4f::VectorUA4f(src);
        f40 = *(float*)(src + 0x34);
        f08 = *(float*)(src + 0x2c);
        if (*(src + 0x30) != 0)
            f3c = 1.0f;
        else
            f3c = 0.0f;
    }

    s_constants.resize(2);

    ConstAt0(s_constants)[0] = local_1c.x * local_2c.x;
    ConstAt0(s_constants)[1] = local_1c.y * local_2c.y;
    ConstAt0(s_constants)[2] = local_1c.z * local_2c.z;
    ConstAt0(s_constants)[3] = local_2c.w;
    ConstAt1(s_constants)[0] = f40;
    ConstAt1(s_constants)[1] = f08;
    ConstAt1(s_constants)[2] = f3c;
    ConstAt1(s_constants)[3] = 1.0f;

    Math::Vector4f* ptr = Data(s_constants);
    ((ColorParameter*)parameter)->SetValues(ptr, 0x20, arg4);
    return true;
}

