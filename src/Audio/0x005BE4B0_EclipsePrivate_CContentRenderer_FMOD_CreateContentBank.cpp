// The standalone base header describes a second layout with a field at 0x4c.
// Keep its declarations distinct from the base embedded by the FMOD header.
#define CContentBank CContentBankStandalone
#define wstring StandaloneBankWstring
#include "EclipsePrivate/CContentBank.h"
#undef wstring
#undef CContentBank

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
// Supply the construction declarations omitted by the FMOD header.
#define CContentBank_data CContentBank_data; CContentBank()
#define handle handle; CContentBank_FMOD() : handle(0) {}
#include "EclipsePrivate/CContentBank_FMOD.h"
#undef handle
#undef CContentBank_data
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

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
