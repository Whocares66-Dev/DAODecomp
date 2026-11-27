#pragma once

struct Vector3;

namespace GraphicsStructures {
class SpawnVolume {
public:
  virtual ~SpawnVolume(); // slot 0, 0x0058C5A0
  virtual void vf04();    /* new slot 1, not yet matched */
  virtual void Sample(Vector3 *outPosition, Vector3 *outNormal, bool within,
                      bool invertNormals,
                      bool normalsAsDirection) = 0; // slot 2
};
} // namespace GraphicsStructures
