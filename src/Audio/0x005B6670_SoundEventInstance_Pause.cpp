#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    char pad1[0xC0 - 0x74];
    unsigned char notWanted;
    bool Pause();
};

// FUNCTION: 0x005B6670
bool SoundEventInstance::Pause()
{
    if (content != 0) {
        notWanted = 1;
        return content->Pause();
    }
    return false;
}
