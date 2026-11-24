#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// The consolidated headers still carry independent dependency declarations.
#include <vector>
#include <hash_map>
// These inherited entries have concrete implementations in IAttribute.cpp.
class SoundEventInstance;

class CCVisualEffect : public CCObject { public: 
    virtual void ResetVisualState();
    virtual void AddToScene(void*scene);
    virtual int AIUpdate(float arg);
CCVisualEffect(unsigned int); virtual ~CCVisualEffect(); unsigned char crustBound; int phase; int placement; int row; unsigned int owner; unsigned int crustTarget; SoundEventInstance* durationSound; };
// FUNCTION: 0x007E9860
CCVisualEffect::CCVisualEffect(unsigned int ownerId) : CCObject(0x12, ownerId), owner(ownerId), crustTarget(-1)
{
    crustBound = 0;
    row = 0;
    phase = 0;
    durationSound = 0;
    CreateAnimBase(0x10);
}
