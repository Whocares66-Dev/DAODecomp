// Candidate for 0x005B9250 SoundEventInstance::OnStop.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SoundDuck.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"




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

    void OnStop();
};

// FUNCTION: 0x005B9250
void SoundEventInstance::OnStop()
{
    unsigned n = ducks.size();
    for (unsigned i = 0; i < n; ++i)
        (*ducks.GetOrDefault(i))->OnStop();
    unsigned m = pauseCategories.size();
    for (unsigned j = 0; j < m; ++j)
        SoundManager::Get()->SetCategoryPaused(*pauseCategories.GetOrDefault(j), false);
    pauseCategories.Clear(false);
}
