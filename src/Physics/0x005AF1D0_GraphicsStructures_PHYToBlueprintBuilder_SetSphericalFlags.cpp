namespace GraphicsStructures {
class SphericalShape {
public:
    int pad0[0x3f];
    int sphericalFlags;
};

class PHYToBlueprintBuilder {
public:
    void SetSphericalFlags(int flags);
private:
    int pad0[0xa];
    SphericalShape* shape;
};
}

// FUNCTION: 0x005AF1D0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalFlags(int flags)
{
    if (shape)
        shape->sphericalFlags = flags;
}
