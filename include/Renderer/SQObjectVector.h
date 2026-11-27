#pragma once

namespace Graphics {
class IRenderableNode;
}

namespace Renderer {
struct CameraDistanceLess {
  char dummy;
  bool operator()(Graphics::IRenderableNode *a,
                  Graphics::IRenderableNode *b) const;
};
} // namespace Renderer

namespace Renderer {
class SQObjectVector {
public:
  void SortNearestFirst(const CameraDistanceLess &pred);
  char pad_0000[0x4];                // +0x0 unproven
  Graphics::IRenderableNode **begin; // +0x4 own, 1 files
  Graphics::IRenderableNode **end;   // +0x8 own, 1 files
};
} // namespace Renderer
