#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatableNode.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatableNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {


}

namespace Physics {

}

namespace FacialAnimation {

}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    int pad[(0x180 - 0x10) / 4];
    void* GetExportValue(int id, unsigned char *found);
};

class ILight {
public:
    virtual ~ILight();
};

class ObjectNodeLight : public GraphicsStructures::ObjectNode, public GraphicsStructures::ILight {
public:
    virtual ~ObjectNodeLight();
    void* GetExportValue(int tag, unsigned char *outOwnerValue);
};

class ObjectNodePointLight : public GraphicsStructures::ObjectNodeLight {
public:
    virtual ~ObjectNodePointLight();
    int pad[(0x1A0 - 0x184) / 4];
    float color[4];
    float radius;
    void* GetExportValue(int tag, unsigned char *outOwnerValue);
};
}

// FUNCTION: 0x0053C890
void* GraphicsStructures::ObjectNodePointLight::GetExportValue(int tag, unsigned char *outOwnerValue)
{
    void* result;
    if (tag == 0x18) {
        result = &this->color;
    } else if (tag == 0x19) {
        result = &this->radius;
    } else {
        result = ObjectNodeLight::GetExportValue(tag, outOwnerValue);
    }
    if (outOwnerValue != 0) {
        *outOwnerValue = 0;
    }
    return result;
}
