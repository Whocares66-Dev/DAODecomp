namespace GraphicsStructures {
class ObjectAttachDependency {
public:
    char pad0[0x40];
    float offsetRotation[4];
    void SetOffsetRotation(float x, float y, float z, float w);
};
}

// FUNCTION: 0x00542ED0
void GraphicsStructures::ObjectAttachDependency::SetOffsetRotation(float x, float y, float z, float w)
{
    offsetRotation[0] = x;
    offsetRotation[1] = y;
    offsetRotation[2] = z;
    offsetRotation[3] = w;
}
