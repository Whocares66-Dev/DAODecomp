namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

struct LightSourceObject {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual int vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual LightSourceObject* vf0e();
    virtual void vf0f();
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
    virtual void vf1a();
    virtual void vf1b();
    virtual void vf1c();
    virtual void vf1d();
    virtual void vf1e();
    virtual void vf1f();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned vf29();
    int pad0[8];
    int flags24;
};

namespace Renderer {
class LightManagerDefault {
public:
    int pad0[0x3c];
    Math::Vector4f sunDirection;
    Math::Vector4f sunColorLevel;
    Math::Vector4f sunColorFigures;
    void ChooseForLevel(LightSourceObject** obj, Math::Vector4f* dir, Math::Vector4f* level, bool a, bool b);
    void ChooseForMoving(LightSourceObject** obj, Math::Vector4f* dir, Math::Vector4f* figures, bool f);
    void ChooseLightsOf(LightSourceObject* volatile obj);
};
}

// FUNCTION: 0x004654E0
void Renderer::LightManagerDefault::ChooseLightsOf(LightSourceObject* volatile obj)
{
    LightSourceObject* o = obj;
    int kind = o->vf07();
    if (kind == 1 || kind == 10 || kind == 8) {
        if ((o->flags24 & 0x4000) == 0) {
            bool a = false;
            bool b = false;
            o = o->vf0e();
            if (o != 0) {
                if (o->vf29() & 0x10000) {
                    a = true;
                    b = true;
                }
            }
            ChooseForLevel((LightSourceObject**)&obj, &sunDirection, &sunColorLevel, a, b);
            return;
        }
        ChooseForMoving((LightSourceObject**)&obj, &sunDirection, &sunColorFigures, false);
    }
}
