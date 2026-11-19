namespace GraphicsStructures {

class ObjectSubPart {
public:
    virtual void UpdateTransforms(int force);
};

class Object {
public:
    virtual void vfunction0();
    void EnsureTransformsUpdated();
private:
    ObjectSubPart subPart;  // at +0x04
    int pad1[(0xEC - 8) / 4];
    bool placeChanged;        // +0xEC
    bool transformsPending;   // +0xED
};

}

// FUNCTION: 0x00542700
void GraphicsStructures::Object::EnsureTransformsUpdated()
{
    subPart.UpdateTransforms(0);
    placeChanged = true;
    transformsPending = true;
}
