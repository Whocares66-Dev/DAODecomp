#pragma once
// Drafted by tools/gen_headers.py for CSpeedWind: verify and fix; every line is from what matched files prove.
#include <stddef.h>

class CSpeedWind {
public:
    int GetNumWindMatrices();

    int unk0;  // +0x0
};
typedef char CSpeedWind_off_unk0[offsetof(CSpeedWind, unk0) == 0x0 ? 1 : -1];
