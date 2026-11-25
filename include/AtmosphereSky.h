#pragma once
// Drafted by tools/gen_headers.py for AtmosphereSky: verify and fix; every line is from what matched files prove.
// sizeof 0x1 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class AtmosphereSky {
public:
    void SetDefaults(int preset);  // 0x0055C910

    char pad_0000[0x170];  // +0x0 to the end, nothing proves a field (Recompute 0x0055BFA0 writes a float at +0x16C: extent at least 0x170)
};
typedef char AtmosphereSky_size[sizeof(AtmosphereSky) == 0x170 ? 1 : -1];
