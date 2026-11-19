class IObjectStandIn {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual unsigned int vfA0(); virtual unsigned int vfA4();
};

namespace Renderer {
class IGenericMeshFrustumCuller {
public:
    virtual ~IGenericMeshFrustumCuller();
    int pad04[4];
    unsigned int flagsMask;
    bool MatchesCategory(IObjectStandIn* object);
};
}

// FUNCTION: 0x00A247B0
bool Renderer::IGenericMeshFrustumCuller::MatchesCategory(IObjectStandIn* object)
{
    unsigned int flags = flagsMask;
    unsigned int objFlags = object->vfA4();
    if ((flags & 1) && (objFlags & 0x400))
        return true;
    if ((flags & 2) && (objFlags & 0x800))
        return true;
    return false;
}
