#include "SoundManager.h"
#include "SoundEmitter.h"

// FUNCTION: 0x005B9490
SoundEmitter::~SoundEmitter()
{
    instances.Clear(true);
    if (registered != 0) {
        SoundEmitter* self = this;
        SoundManager* mgr = SoundManager::Get();
        mgr->emitters.RemoveValue(self);
    }
}
