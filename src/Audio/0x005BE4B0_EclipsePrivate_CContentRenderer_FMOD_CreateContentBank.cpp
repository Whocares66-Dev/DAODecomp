#include "EclipsePrivate/CContentBank_FMOD.h"

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    CContentBank* CreateContentBank();
};
}

// FUNCTION: 0x005BE4B0
EclipsePrivate::CContentBank* EclipsePrivate::CContentRenderer_FMOD::CreateContentBank()
{
    return new CContentBank_FMOD;
}
