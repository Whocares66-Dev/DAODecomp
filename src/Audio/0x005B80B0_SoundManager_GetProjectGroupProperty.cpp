#include "SoundManager.h"
#include "EclipsePrivate/CContentBank.h"

// FUNCTION: 0x005B80B0
bool SoundManager::GetProjectGroupProperty(const ECBase::ECString& project, ECBase::ECString* group,
                                           ECBase::ECString* property, int* out)
{
    WStringMap<EclipsePrivate::CContentBank*>::FindResult r = projects->map.Find(project);
    if (r.found) {
        EclipsePrivate::CContentBank* bank = r.it->second;
        if (bank != 0) {
            return bank->GetGroupProperty(group, property, out);
        }
    }
    return false;
}
