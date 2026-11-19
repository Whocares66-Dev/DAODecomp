namespace Physics {
class ISimulatable {
public:
    virtual ~ISimulatable();
};
}

namespace Graphics {
class IAnimatable {
public:
    virtual ~IAnimatable();
};
class IRenderable {
public:
    virtual ~IRenderable();
};
class IBaseObject {
public:
    virtual ~IBaseObject();
};
}

namespace FacialAnimation {
class IFaceAnimatable {
public:
    virtual ~IFaceAnimatable();
};
}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable, public FacialAnimation::IFaceAnimatable {
public:
    void* AsSimulatable();
};
}

// FUNCTION: 0x0054F770
void* GraphicsStructures::Object::AsSimulatable()
{
    if ((char*)this - 8 != 0) {
        return (char*)this + 4;
    }
    return 0;
}
