#pragma once

#include <xmmintrin.h>

class IRoomLayout;
namespace EC
{
class ChunkManager;
}

#include "../ILayoutPolicy.h"

#include "IRoomLayout.h"

namespace EC
{
class IndoorStreamPolicy : public ILayoutPolicy
{
  public:
    virtual ~IndoorStreamPolicy(); // slot 0, body 0x005D3F70, deleting 0x005D3F80
    virtual void Decide(ChunkManager *a, ChunkViewer *b, IRoomLayout *c,
                        int *out); // override slot 1, matched, 0x005D3FA0
    IndoorStreamPolicy(float nearDistance, float farDistance);
    float nearSq;     // +0x8
    float farInnerSq; // +0xC
    float farOuterSq; // +0x10
};
} // namespace EC
