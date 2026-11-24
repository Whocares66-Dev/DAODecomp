#include "SoundManager.h"
#include "EclipsePrivate/CContentBank.h"

// FUNCTION: 0x005B8970
unsigned char SoundManager::AddSoundSetEntries(const ECBase::ECString& project, int set,
                                               ECBase::ECDynArray<int>* entries)
{
    if (projects == 0) {
        return 0;
    }
    EclipsePrivate::CContentBank* bank = projects->map.FindValue(project);
    if (bank == 0) {
        return 0;
    }
    {
        Map<int, ECBase::ECDynArray<int>*>::Iterator found = bank->soundSets.TryFind(set);
        if (found.valid) {
            return 0;
        }
    }
    ECBase::ECDynArray<int>* list = new ECBase::ECDynArray<int>(0);
    int last = -1;
    bank->soundSets.entries[set] = list;
    {
        Map<int, int>::Iterator found = bank->lastPlayed.TryFind(set);
        if (found.valid) {
            last = bank->lastPlayed.ValueOrDefault(found);
        }
    }
    for (unsigned int i = 0; i < entries->size(); i++) {
        const int entry = *entries->GetOrDefault(i);
        if (entry != last) {
            list->push_back(entry);
        }
    }
    return 1;
}
