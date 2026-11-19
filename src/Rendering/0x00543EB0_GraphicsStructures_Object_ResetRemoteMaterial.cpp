namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace GraphicsStructures {
class Stub {
public:
    void* GetDword_0x0();
};

class RemoteMaterial {
public:
    Math::Vector4f value;
    int pad10[(0x2c - 0x10) / 4];
    float f2c;
    int pad30;
    float f34;
};

class Object {
public:
    void ResetRemoteMaterial();
private:
    int pad0[0x38 / 4];
    unsigned int groupsMask;
    int pad1[(0x2ec - 0x3c) / 4];
    RemoteMaterial* remoteMaterial;
};
}

// FUNCTION: 0x00543EB0
void GraphicsStructures::Object::ResetRemoteMaterial()
{
    RemoteMaterial* m = remoteMaterial;
    if (m == 0) {
        return;
    }
    Stub* s = reinterpret_cast<Stub*>(&groupsMask);
    if (((char*)s->GetDword_0x0())[0x90] == 0) {
        return;
    }
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    Math::Vector4f* p = (Math::Vector4f*)((char*)s->GetDword_0x0() + 0xa0);
    if (&v != p) {
        v = *p;
    }
    if (m != (RemoteMaterial*)&v) {
        m->value = v;
    }
    char* a = (char*)s->GetDword_0x0();
    remoteMaterial->f2c = *(float*)(a + 0x94);
    char* b = (char*)s->GetDword_0x0();
    remoteMaterial->f34 = *(float*)(b + 0xcc);
}
