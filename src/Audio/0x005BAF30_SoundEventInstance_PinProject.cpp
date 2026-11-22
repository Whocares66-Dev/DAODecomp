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
    std::wstring projectName;
    std::wstring reverbPreset;
    char pad1[0xbc - 0x70];
    unsigned char holdsProject;
    char pad2;
    unsigned char ownedByManager;

    bool GetEventPath(std::wstring* outName);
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
                typedef std::wstring& (std::wstring::*CopyAssignment)(const std::wstring&);
                const CopyAssignment copy = &std::wstring::operator=;
                (projectName.*copy)(path.Left(n));
            }
            holdsProject = SoundManager::Get()->LoadProject(&projectName, false);
        }
    }
    ownedByManager = 1;
}
