#pragma once
// Drafted by tools/gen_headers.py for Animation::IModelAnimationTree: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Animation {
class IModelAnimationTree {
public:

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
}
typedef char Animation__IModelAnimationTree_size[sizeof(Animation::IModelAnimationTree) == 0x1 ? 1 : -1];
