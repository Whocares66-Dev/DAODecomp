#pragma once

class FloatRamp {
public:
    void Begin(float* from, float* to, float duration);
    void Advance(float dt);
    float from;  // +0x0 own, 2 files [type?]; also: float from (structs.csv, 1 files)
    float to;  // +0x4 own, 2 files
    float duration;  // +0x8 own, 2 files
    float current;  // +0xC own, 2 files
    char pad_0010[0x4];  // +0x10 unproven
    float elapsed;  // +0x14 own, 2 files
    volatile float t;  // +0x18 own, 1 files [width from tsv]; also: float t (structs.csv, 1 files)
    unsigned char active;  // +0x1C own, 2 files; also: uint8_t active (structs.csv, 1 files)
    char pad_001D[0x3];  // +0x1D to the end, unproven
};
