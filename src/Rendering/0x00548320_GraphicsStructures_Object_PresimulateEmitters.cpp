#include "ECBase/ECDynArray.h"
namespace GraphicsStructures {
class ObjectNodeEmitter {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void Update(int a, float dt);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);



class Stub {
public:
    void* GetDword_0x0();
};

namespace GraphicsStructures {
class Object {
public:
    void PresimulateEmitters();
private:
    int pad0[0x38 / 4];
    int blueprintRef;
    int pad1[(0x98 - 0x3C) / 4];
    // +0x98: the emitters (begin at +0x9C, as the exe reads it)
    ECBase::ECDynArray<ObjectNodeEmitter*> emitters;
};
}

extern float DAT_00ae2e00;

template<> GraphicsStructures::ObjectNodeEmitter* ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter*>::s_default;

// FUNCTION: 0x00548320
void GraphicsStructures::Object::PresimulateEmitters()
{
    if (blueprintRef != 0) {
        float* p = (float*)((Stub*)&blueprintRef)->GetDword_0x0();
        float zero = 0.0f;
        if (p[0xd0 / 4] > zero) {
            unsigned int count = emitters.size();
            unsigned int i = 0;
            if (i < count) {
                do {
                    (*emitters.GetOrDefault(i))->Update(1, DAT_00ae2e00);
                    ++i;
                } while (i < count);
            }
        }
    }
}
