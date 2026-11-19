namespace GraphicsStructures {

class ExportValue {
public:
    char pad0[0x10];
    float *value;
};

class Object {
public:
    ExportValue *FindExportValueByTarget(float *target);
};

class ObjectNodePointLight {
public:
    char pad0[0x154];
    Object *object154;
    char pad1[0x1b0 - 0x158];
    float radius;
    void SetRadius(float radius);
};

}

// FUNCTION: 0x0053D0E0
void GraphicsStructures::ObjectNodePointLight::SetRadius(float radius)
{
    GraphicsStructures::ExportValue *ev = this->object154->FindExportValueByTarget(&this->radius);
    if (ev != 0) {
        *ev->value = radius;
        return;
    }
    this->radius = radius;
}
