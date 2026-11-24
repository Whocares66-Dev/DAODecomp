#include <stdlib.h>
#include "SoundManager.h"
#include "EclipsePrivate/CContentBank.h"

// FUNCTION: 0x005B8890
int SoundManager::PickRandomSoundSetEntry(const ECBase::ECString& project, int set)
{
    if (projects == 0) {
        return -1;
    }
    EclipsePrivate::CContentBank* bank = projects->map.FindValue(project);
    if (bank == 0) {
        return -1;
    }
    Map<int, ECBase::ECDynArray<int>*>::Iterator it = bank->soundSets.TryFind(set);
    if (!it.valid) {
        return -1;
    }
    ECBase::ECDynArray<int>* entries = bank->soundSets.ValueOrDefault(it);
    unsigned int count = entries->Count();
    if (count != 0) {
        unsigned int index = (unsigned int)rand() % count;
        int entry = *(int*)entries->At(index);
        entries->RemoveAt(index);
        bank->lastPlayed.entries[set] = entry;
        return entry;
    }
    bank->soundSets.Erase(it);
    delete entries;
    return -1;
}
