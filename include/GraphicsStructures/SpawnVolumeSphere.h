#pragma once

namespace GraphicsStructures {
class SpawnVolume {
public:
    virtual ~SpawnVolume();
    virtual void vf04();
    virtual void Sample(float* outPosition, float* outNormal, bool within, bool invertNormals, bool normalsAsDirection) = 0;
};

class SpawnVolumeSphere : public SpawnVolume {
public:
    float radius;
    virtual void Sample(float* outPosition, float* outNormal, bool within, bool invertNormals, bool normalsAsDirection);
};
}
