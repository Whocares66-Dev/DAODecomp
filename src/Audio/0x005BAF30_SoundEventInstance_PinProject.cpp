#include "ECBase/ECString.h"

extern wchar_t DAT_00aebf7c[];

class SoundManager {
public:
    static SoundManager* Get();
    bool LoadProject(void* name, bool precache);
};

class SoundEventInstance {
public:
    char pad0[0x38];
    ECBase::ECString projectName;
    ECBase::ECString reverbPreset;
    char pad1[0xbc - 0x70];
    unsigned char holdsProject;
    char pad2;
    unsigned char ownedByManager;

    bool GetEventPath(ECBase::ECString* outName);
    void PinProject(bool pin);
};

#pragma strict_gs_check(on)

// FUNCTION: 0x005BAF30
void SoundEventInstance::PinProject(bool pin)
{
    if (ownedByManager == 0 && holdsProject == 0 && pin) {
        ECBase::ECString path;
        if (GetEventPath(&path)) {
            int n = path.FUN_004C1090(DAT_00aebf7c, 0);
            if (n >= 0)
                {
                typedef ECBase::ECString& (ECBase::ECString::*CopyAssignment)(const ECBase::ECString&);
                const CopyAssignment copy = &ECBase::ECString::operator=;
                (projectName.*copy)(path.Left(n));
            }
            holdsProject = SoundManager::Get()->LoadProject(&projectName, false);
        }
    }
    ownedByManager = 1;
}
