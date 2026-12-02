#pragma once
// Drafted by tools/gen_headers.py for CSpeedWind: verify and fix; every line is
// from what matched files prove.
#include <stddef.h>

class CSpeedWind
{
  public:
    CSpeedWind();
    ~CSpeedWind();
    unsigned int GetNumWindMatrices() const;                                                     // 0x0090A464
    unsigned int GetNumLeafAngleMatrices() const;                                                // 0x0090A41C
    void Advance(float time, bool updateMatrices, bool updateAngles, float x, float y, float z); // 0x0090A46A
    bool GetRockAngles(float *out) const;                                                        // 0x0090A458
    bool GetRustleAngles(float *out) const;                                                      // 0x0090A452
    float GetFinalStrength();                                                                    // 0x0090A44C
    float *GetWindMatrix(unsigned int index) const;                                              // 0x0090A45E
    void Load(const char *data, unsigned len);
    void SetWindStrengthAndDirection(float a, float b, float c, float d);
    void SetGusting(float a, float b, float c, float d, float e);

    int unk0; // +0x0
};
typedef char CSpeedWind_off_unk0[offsetof(CSpeedWind, unk0) == 0x0 ? 1 : -1];
