#pragma once

namespace Math
{
class Vector4f;
}

namespace GraphicsStructures
{
class SpawnVolume
{
  public:
    virtual ~SpawnVolume()
    {
    }                    // slot 0, 0x0058C5A0
    virtual bool vf04(); // slot 1, 0x005C5E80 (ReturnFalse)
    virtual void Sample(Math::Vector4f *outPosition, Math::Vector4f *outNormal, bool within, bool invertNormals,
                        bool normalsAsDirection) = 0; // slot 2
};
} // namespace GraphicsStructures
