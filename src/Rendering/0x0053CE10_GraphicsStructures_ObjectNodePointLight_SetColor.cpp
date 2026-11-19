namespace GraphicsStructures {
class Object {
public:
    void* FindExportValueByTarget(float* target);
};

struct Quad {
    unsigned int c[4];
};

class ObjectNodePointLight {
public:
    virtual ~ObjectNodePointLight();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void RefreshBrightness();
    char pad0[0x154 - 0x4];
    Object* object154;
    char pad1[0x1a0 - 0x158];
    float color[4];
    void SetColor(const float* colour);
};
}

// FUNCTION: 0x0053CE10
void GraphicsStructures::ObjectNodePointLight::SetColor(const float* colour)
{
    if (object154->FindExportValueByTarget(color) == 0) {
        *(Quad*)color = *(const Quad*)colour;
    }
    RefreshBrightness();
}
