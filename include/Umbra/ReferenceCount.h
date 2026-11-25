#pragma once
// Drafted by tools/gen_headers.py for Umbra::ReferenceCount: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace Umbra {
class ReferenceCount {
public:

    char pad_0000[0x1];  // +0x0 to the end, nothing proves a field
};
}
typedef char Umbra__ReferenceCount_size[sizeof(Umbra::ReferenceCount) == 0x1 ? 1 : -1];
