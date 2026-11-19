#include <intrin.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};

template<class T>
class vector {
public:
    int pad[4];
    vector(unsigned int count = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer(void* object = 0);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct Quad {
    int a, b, c, d;
};
namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
struct Vector4fZero : public Vector4f {
    Vector4fZero() : Vector4f(0.0f, 0.0f, 0.0f, 0.0f) {}
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    int pad0[(0x120 - 4) / 4];
    void* drawBatch;
};

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeMeshBlueprint();
    virtual ~ObjectNodeMeshBlueprint();
    int pad1[(0x130 - 0x124) / 4];
    std::wstring name130;
    void* boundingShape;
    int unk150;
    int unk154;
    std::wstring name158;
    Multithreading::SynchSafePointer<int> unk174;
    Multithreading::SynchSafePointer<int> unk17C;
    Multithreading::SynchSafePointer<int> unk184;
    Multithreading::SynchSafePointer<int> unk18C;
    Multithreading::SynchSafePointer<int> unk194;
    int pad3[2];
    unsigned char unk1A4;
    unsigned char unk1A5;
    unsigned char unk1A6;
    unsigned char unk1A7;
    unsigned char unk1A8;
    unsigned char unk1A9;
    unsigned char unk1AA;
    unsigned char unk1AB;
    unsigned char unk1AC;
    unsigned char unk1AD;
    unsigned char unk1AE;
    unsigned char unk1AF;
    Math::Vector4fZero unk1B0;
    std::vector<void*> unk1C0;
};
}

// FUNCTION: 0x0057D7D0
GraphicsStructures::ObjectNodeMeshBlueprint::ObjectNodeMeshBlueprint()
{
    boundingShape = 0;
    unk150 = 0;
    unk1A4 = 0;
    unk1A5 = 0;
    unk1A6 = 0;
    unk1A7 = 0;
    unk1A8 = 0;
    unk1A9 = 0;
    unk154 = 0;
    unk1AC = 0;
    Math::Vector4f one(1.0f, 1.0f, 1.0f, 1.0f);
    {
        unsigned int* s = (unsigned int*)&one;
        volatile unsigned int* d = (volatile unsigned int*)&unk1B0;
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    unk1AA = 0;
    unk1AB = 0;
}
