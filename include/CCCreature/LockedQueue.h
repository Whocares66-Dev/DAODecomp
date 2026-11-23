#pragma once

#include <ChunkPool.h>

namespace CCCreature {
class LockedQueue : public ChunkPool<8> {
public:
    LockedQueue(unsigned int capacity);
};
}
