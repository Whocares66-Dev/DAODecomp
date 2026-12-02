#include "CCObject.h"

namespace Lod
{
// FUNCTION: 0x007C4970
unsigned char IsModelLevelAtMost2OrNull(CCObject *object)
{
    if (object && object->GetModelLodLevel() > 2)
        return 0;
    return 1;
}

// FUNCTION: 0x007C4990
unsigned char IsModelLevelAtMost2(void *object)
{
    return static_cast<CCObject *>(object)->GetModelLodLevel() <= 2;
}
} // namespace Lod
