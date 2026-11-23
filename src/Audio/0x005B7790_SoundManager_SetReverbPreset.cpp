#include "SoundManager.h"
#include "SoundEventInstance.h"
#include "EclipsePrivate/CContentRenderer.h"

// FUNCTION: 0x005B7790
bool SoundManager::SetReverbPreset(const ECBase::ECString& name, float unused, float time)
{
    if (renderer != 0) {
        bool ok = renderer->SetReverb((void*)&name, unused, time);
        if (ok) {
            const ECBase::ECDynArray<SoundEventInstance*>& instances = liveInstances;
            unsigned int count = instances.size();
            for (unsigned int i = 0; i < count; ++i) {
                SoundEventInstance* instance = instances[i];
                if (instance != 0)
                    instance->ApplyReverbInstance();
            }
            listenerReverbPreset = name;
        }
        return ok;
    }
    return false;
}
