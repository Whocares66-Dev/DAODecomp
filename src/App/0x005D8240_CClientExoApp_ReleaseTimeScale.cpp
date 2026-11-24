#include "ECBase/ECDynArray.h"

// The exe calls empty() out of line (0x0086BEE0, one folded COMDAT for vectors of 4-byte elements).
template<> bool std::vector<unsigned int>::empty() const;

class CClientExoApp {
public:
    char pad0[0x2DC];
    ECBase::ECDynArray<unsigned int> timeScaleHolds;
    void SetTimeScale(float scale, float duration, int unk);
    void ReleaseTimeScale(unsigned int id);
};

// FUNCTION: 0x005D8240
void CClientExoApp::ReleaseTimeScale(unsigned int id)
{
    if (timeScaleHolds.VectorContains(id)) {
        timeScaleHolds.RemoveValue(id);
        if (timeScaleHolds.empty()) {
            SetTimeScale(1.0f, 0.0f, -1);
        }
    }
}
