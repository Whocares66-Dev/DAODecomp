#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    char pad1[0x4c];
    unsigned char notWanted;
    bool Resume();
};

// FUNCTION: 0x005B6690
bool SoundEventInstance::Resume()
{
    if (content != 0) {
        notWanted = 0;
        return content->Resume();
    }
    return false;
}
