class NxControllerDesc {
public:
    virtual bool isValid() const;
    int pad0[10];
    float slopeLimit;
    float skinWidth;
    float stepOffset;
};

// FUNCTION: 0x00820EE0 NxControllerDesc::isValid
bool NxControllerDesc::isValid() const {
    if (slopeLimit < 0.0f) return false;
    if (stepOffset < 0.0f) return false;
    if (skinWidth < 0.0f) return false;
    return true;
}
