#include "GraphicsStructures/RemoteMaterial.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
class Stub {
public:
    void* GetDword_0x0();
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
    __declspec(align(16)) float initial[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    __declspec(align(16)) Math::Vector4f v(*reinterpret_cast<Math::Vector4f*>(initial));
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    Math::Vector4f* p = (Math::Vector4f*)((char*)s->GetDword_0x0() + 0xa0);
    if (&v != p) {
        v = *p;
    }
    if (m != (RemoteMaterial*)&v) {
        m->tint = v;
    }
    char* a = (char*)s->GetDword_0x0();
    remoteMaterial->fresnelFalloff = *(float*)(a + 0x94);
    char* b = (char*)s->GetDword_0x0();
    remoteMaterial->alpha = *(float*)(b + 0xcc);
}

