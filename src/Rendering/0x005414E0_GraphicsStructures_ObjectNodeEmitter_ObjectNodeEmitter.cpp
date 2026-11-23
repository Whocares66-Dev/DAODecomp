#include <windows.h>
#include "Math/AABB.h"
inline Math::CollisionObject::~CollisionObject() {}
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)

#include <string>
#include <vector>
// Preserve the executable's out-of-line STL calls.
template<> std::basic_string<wchar_t>::~basic_string();
template<> void std::vector<void*>::_Tidy() throw();

namespace Math {
class Sphere {
public:
    virtual ~Sphere() {}
    int pad[(0xa4 / 4) - 1];
};
}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};

class IRenderableNode {
public:
    virtual ~IRenderableNode();
    int pad[(0x30 / 4) - 1];
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
};
}

namespace GraphicsStructures {

class EmitterRenderData {
public:
    ~EmitterRenderData();
};

class UpdateTask {
public:
    virtual ~UpdateTask() {}
};

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    int pad0[(0x180 - 0x10) / 4];
};

class ObjectNodeEmitter : public ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeEmitter();
    // The bounds occupy +0x1B0..+0x2F0; text starts at +0x314.
    Math::AABB collision;
    int collisionTail[0x24/4];
    std::wstring text;
    int pad1[(0x420 - 0x330) / 4];
    Math::Sphere sphere;
    std::vector<void*> shapes;
    int pad2;
    EmitterRenderData* emitterRenderData;
    int pad3[(0x4e8 - 0x4dc) / 4];
    UpdateTask* updateTask;
};

}

// FUNCTION: 0x005414E0
GraphicsStructures::ObjectNodeEmitter::~ObjectNodeEmitter()
{
    if (updateTask)
        delete updateTask;
    if (emitterRenderData)
        delete emitterRenderData;
}
