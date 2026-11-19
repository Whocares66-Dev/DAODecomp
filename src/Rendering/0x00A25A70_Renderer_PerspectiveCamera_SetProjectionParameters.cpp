namespace Renderer {
class PerspectiveCamera {
public:
    int pad0[12];
    bool projectionDirty;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    int pad1[63];
    float nearDistance;
    float farDistance;
    int pad2[2];
    float fieldOfView;
    float aspectRatio;
    void SetProjectionParameters(float fieldOfView, float aspect, float nearDistance, float farDistance);
};
}

// FUNCTION: 0x00A25A70
void Renderer::PerspectiveCamera::SetProjectionParameters(float fieldOfView, float aspect, float nearDistance, float farDistance)
{
    this->projectionDirty = true;
    this->fieldOfView = fieldOfView;
    this->aspectRatio = aspect;
    this->nearDistance = nearDistance;
    this->farDistance = farDistance;
}
