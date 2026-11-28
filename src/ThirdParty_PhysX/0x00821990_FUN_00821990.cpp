// PhysX NxCapsuleControllerDesc::isValid: the base's inline isValid (slope,
// step, skin >= 0), then radius > 0 and height > 0.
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

class NxCapsuleControllerDesc : public NxControllerDesc
{
  public:
    virtual bool isValid() const;
    int pad1;
    float radius;
    float height;
};

// FUNCTION: 0x00821990 NxCapsuleControllerDesc::isValid
bool NxCapsuleControllerDesc::isValid() const
{
    if (!NxControllerDesc::isValid())
        return false;
    if (radius <= 0.0f)
        return false;
    if (height <= 0.0f)
        return false;
    return true;
}
