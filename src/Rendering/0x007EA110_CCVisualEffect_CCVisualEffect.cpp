#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// These inherited implementations are concrete in the visual-effect table.
class SoundEventInstance { public: ~SoundEventInstance(); };


class CCVisualEffect : public CCObject { public: 
    virtual void ResetVisualState();
    virtual void AddToScene(void*scene);
    virtual int AIUpdate(float arg);
virtual ~CCVisualEffect(); void UnloadModel(); unsigned char crustBound; int phase; int placement; int row; unsigned int owner; unsigned int crustTarget; SoundEventInstance* durationSound; };
// FUNCTION: 0x007EA110
CCVisualEffect::~CCVisualEffect() {
    UnloadModel();
    SoundEventInstance* snd = durationSound;
    if (snd != 0) {
        snd->~SoundEventInstance();
        ::operator delete(snd);
        durationSound = 0;
    }
}
