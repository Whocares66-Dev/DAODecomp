// Candidate for 0x005B9170 SoundEventInstance::OnStart.

#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SoundDuck.h"

class SoundManager {
public:
    static SoundManager* Get();
    bool SetCategoryPaused(const ECBase::ECString& categoryName, bool paused);
};

class SoundEventInstance {
public:
    char pad0[0x78];
    ECBase::ECDynArray<SoundDuck*> ducks;
    ECBase::ECDynArray<ECBase::ECString> pauseCategories;

    void OnStart();
};

// FUNCTION: 0x005B9170
void SoundEventInstance::OnStart()
{
    unsigned n = ducks.size();
    for (unsigned i = 0; i < n; ++i)
        ducks[i]->OnStart();
    unsigned m = pauseCategories.size();
    for (unsigned j = 0; j < m; ++j)
        SoundManager::Get()->SetCategoryPaused(pauseCategories[j], true);

}
