namespace Graphics { class IAnimatableNode { public: virtual ~IAnimatableNode(); }; }
namespace Physics { class ISimulatableNode { public: virtual ~ISimulatableNode(); }; }
namespace FacialAnimation { class IFaceAnimatableNode { public: virtual ~IFaceAnimatableNode(); }; }
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint(); }; }
namespace GraphicsStructures { class ILight { public: virtual ~ILight(); }; }

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    int pad0[0x170 / 4];
};

class ObjectNodeLight : public GraphicsStructures::ObjectNode, public GraphicsStructures::ILight {
public:
    virtual ~ObjectNodeLight();
};

class ObjectNodePointLight : public GraphicsStructures::ObjectNodeLight {
public:
    virtual ~ObjectNodePointLight();
};
}

// FUNCTION: 0x0053CD60
GraphicsStructures::ObjectNodePointLight::~ObjectNodePointLight()
{
}
