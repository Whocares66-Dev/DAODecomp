#include "ECBase/ECDynArray.h"

// The exe calls empty() out of line (0x0086BEE0, one folded COMDAT for vectors of 4-byte elements).
template<> bool std::vector<unsigned int>::empty() const;

#include "CClientExoApp.h"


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
