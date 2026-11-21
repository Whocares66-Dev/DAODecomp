#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
namespace EclipsePrivate {


class CContent_FMOD : public CContent {
public:
    int pad0[4];
    float directOcclusion;
    float reverbOcclusion;
    void SetCallback(bool flag);
    void RemoveCallbackAndStop();
};
}

// FUNCTION: 0x005BF110
void EclipsePrivate::CContent_FMOD::RemoveCallbackAndStop()
{
    SetCallback(false);
    Stop(false);
}
