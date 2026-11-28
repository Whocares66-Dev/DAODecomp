// PhysX NxBoxControllerDesc::isValid: the base's inline isValid (slope, step,
// skin >= 0), then extents x, y, z > 0.
class NxControllerDesc
{
  public:
    virtual bool isValid() const;
    int pad0[10];
    float slopeLimit;
    float skinWidth;
    float stepOffset;
    void *callback;
    int interactionFlag;
    void *userData;
};

inline bool NxControllerDesc::isValid() const
{
    if (slopeLimit < 0.0f)
        return false;
    if (stepOffset < 0.0f)
        return false;
    if (skinWidth < 0.0f)
        return false;
    return true;
}

class NxBoxControllerDesc : public NxControllerDesc
{
  public:
    virtual bool isValid() const;
    int pad1;
    float extentX;
    float extentY;
    float extentZ;
};

// FUNCTION: 0x008219F0 NxBoxControllerDesc::isValid
bool NxBoxControllerDesc::isValid() const
{
    if (!NxControllerDesc::isValid())
        return false;
    if (extentX <= 0.0f)
        return false;
    if (extentY <= 0.0f)
        return false;
    if (extentZ <= 0.0f)
        return false;
    return true;
}
