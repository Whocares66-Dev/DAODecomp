#include "ECBase/ECString.h"
#include "SoundManager.h"

extern wchar_t DAT_00aebf7c[];

#include "SoundEventInstance.h"


// FUNCTION: 0x005BAF30
void SoundEventInstance::PinProject(bool pin)
{
    if (ownedByManager == 0 && holdsProject == 0 && pin) {
        ECBase::ECString path;
        if (GetEventPath(&path)) {
            int n = (int)path.find_first_of(DAT_00aebf7c, 0);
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
