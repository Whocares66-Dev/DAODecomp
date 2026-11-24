#include "SoundManager.h"
#include "SoundEventInstance.h"
#include "EclipsePrivate/CContentRenderer.h"

// FUNCTION: 0x005B7540
bool SoundManager::SetCategoryPaused(const ECBase::ECString& categoryName, bool paused)
{
    bool result;
    if (renderer) {
        ECBase::ECString& name = const_cast<ECBase::ECString&>(categoryName);
        int voice = name.Find(L"VO", 0);
        bool ambient = name == L"ambient";
        if (!ambient) {
            ambient = name == L"vfxamb_combat";
        }
        if (ambient || voice == 0) {
            unsigned count = liveInstances.size();
            for (unsigned i = 0; i < count; ++i) {
                SoundEventInstance* instance = liveInstances[i];
                if (instance) {
                    ECBase::ECString category;
                    instance->GetCategoryName(category);
                    if (category == name) {
                        if (paused) {
                            instance->Pause();
                        } else {
                            instance->Resume();
                        }
                    }
                }
            }
        }
        result = renderer->SetCategoryPaused(categoryName, paused);
    } else {
        result = false;
    }
    return result;
}
