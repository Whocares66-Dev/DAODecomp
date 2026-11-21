#include <xmmintrin.h>
extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
struct wstring {
    ~wstring();
};
}

namespace GraphicsStructures {

class StreamDataXMLBuilder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18();
    char pad0[0x55];
    bool unk59;
    static void ClearFullPrecisionPositions();
};

class TransformBuilder {
public:
    void ApplyToMatrix(float* matrix, float* quatOut, float* vec4Out, const float* vec);
};

struct Vec4 {
    float x, y, z, w;
};

class MorphNodeXMLBuilder {
public:
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    char pad0[0x10];
    float unk14;
    float unk18;
    float unk1C;
    char pad1[0x10];
    int unk30;
    char pad2[0x1c];
    std::vector<unsigned int> list;
};

}

// FUNCTION: 0x00588490
bool GraphicsStructures::MorphNodeXMLBuilder::EndChildElement(const wchar_t* name, void* child, bool* done)
{
    if (_wcsicmp(name, L"Data") == 0) {
        StreamDataXMLBuilder* sb = child ? (StreamDataXMLBuilder*)((char*)child - 8) : 0;
        bool flag = sb->unk59;
        unsigned int obj = (unsigned int)sb;
        if (!flag && sb->vf18()) {
            list.push_back(obj);
            *done = false;
        } else {
            *done = true;
        }
        StreamDataXMLBuilder::ClearFullPrecisionPositions();
        return true;
    }
    if (_wcsicmp(name, L"Translation") == 0) {
        float pad50[16];
        __declspec(align(16)) float pad60[4];
        Vec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        float pad70[4];
        ((TransformBuilder*)child)->ApplyToMatrix(pad50, pad60, (float*)&t, pad70);
        unk14 = t.x;
        unk18 = t.y;
        unk1C = t.z;
        *done = true;
        return true;
    }
    if (_wcsicmp(name, L"MaterialObjectParameters") == 0) {
        unk30 = *(int*)((char*)child + 0x10);
        *done = true;
        return true;
    }
    return false;
}
