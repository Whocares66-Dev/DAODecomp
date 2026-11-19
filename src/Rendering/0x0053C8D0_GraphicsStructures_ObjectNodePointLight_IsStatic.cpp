// Candidate for 0x0053C8D0 GraphicsStructures::ObjectNodePointLight::IsStatic. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class ObjectNodePointLightBlueprint {
public:
    int pad0[0x15c / 4];
    bool isStatic;
};

class ObjectNodePointLight {
public:
    char pad0[0x174];
    ObjectNodePointLightBlueprint *blueprint;
    bool IsStatic() const;
};

}

// FUNCTION: 0x0053C8D0
bool GraphicsStructures::ObjectNodePointLight::IsStatic() const
{
    return blueprint->isStatic;
}
