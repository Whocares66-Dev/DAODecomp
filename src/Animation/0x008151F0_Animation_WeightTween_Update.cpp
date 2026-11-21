#include <math.h>
namespace Animation {
class WeightTween {
public:
    float Update(float dt);
    void SetImmediate(float value);
    int unk0;
    float unk4;
    void* curve;
    float unkC;
    union { unsigned char fadeIn; float unk10; };

    volatile float unk14;

};
}


__forceinline float Abs(float x) { return (float)fabs(x); }
struct Seg { float lo, loT, hiS, hiT; double thr; };

void Animation::WeightTween::SetImmediate(float value) {
    unk0 = 0;
    unk4 = value;
}

// FUNCTION: 0x008151F0
float Animation::WeightTween::Update(float dt) {
    static float s_curveSearchThreshold = 0.03333333507180214f;
    int mode = unk0;
    if (mode != 0) {
        float sum = unk14 + dt;
        unk14 = sum;
        if (mode == 1 || mode == 2) {
            float x = sum * unk10;
            if (!(x <= 0.0f)) {
                if (x >= 1.0f) {
                    SetImmediate(unkC);
                    return (volatile float&)unk4;
                }
                if (mode == 2) x = x * x * (3.0 - 2.0 * x);
                unk4 = (1.0f - x) * *(float*)&curve + unkC * x;
            }
            return (volatile float&)unk4;
        }
        else if (mode == 3 && sum > 0.0f) {
            float* p = (float*)curve;
            if (p[6] <= sum) {
                if (fadeIn != 0) {
                    SetImmediate(1.0f - p[7]);
                    return (volatile float&)unk4;
                }
                SetImmediate(p[7]);
                return (volatile float&)unk4;
            }
            float s = unkC;
            Seg g;
            g.lo = s;
            g.hiS = 1.0f;
            g.loT = sum - dt;
            g.hiT = p[6];
            g.thr = s_curveSearchThreshold;
            while (g.thr < (float)fabs(dt)) {
                s = (unk14 - g.loT) / (g.hiT - g.loT);
                s = (1.0f - s) * g.lo + g.hiS * s;
                
                float v = (1.0-s)*(1.0-s)*(1.0-s)*p[0] + s*3.0*(1.0-s)*(1.0-s)*p[2] + s*3.0*s*(1.0-s)*p[4] + s*s*s*p[6];
                dt = unk14 - v;
                if (dt > 0.0f) {
                    g.lo = s;
                    g.loT = v;
                } else {
                    g.hiS = s;
                    g.hiT = v;
                }
            }
            
            unk4 = (1.0-s)*(1.0-s)*(1.0-s)*p[1] + s*3.0*(1.0-s)*(1.0-s)*p[3] + s*3.0*s*(1.0-s)*p[5] + s*s*s*p[7];
            if (fadeIn != 0) {
                unk4 = 1.0f - unk4;
                return (volatile float&)unk4;
            }
        }
    }
    return (volatile float&)unk4;
}

