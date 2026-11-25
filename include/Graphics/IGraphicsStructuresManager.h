#pragma once
// Drafted by tools/gen_headers.py for Graphics::IGraphicsStructuresManager: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Graphics {
class IGraphicsStructuresManager {
public:

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
}
typedef char Graphics__IGraphicsStructuresManager_size[sizeof(Graphics::IGraphicsStructuresManager) == 0x1 ? 1 : -1];
