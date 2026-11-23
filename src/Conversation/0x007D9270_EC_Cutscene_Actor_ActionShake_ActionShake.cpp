#include "EC/Cutscene/Actor/Action.h"  // verified class header (tools/adopt.py)

template<> void std::vector<void*>::_Tidy() throw();

namespace EC {
namespace Cutscene {
class Actor::ActionShake : public Actor::Action {
public:
    virtual ~ActionShake();
    virtual void Update(float dt, float tLocal);
    int pad28[(0x44 - 0x28) / 4];
    std::vector<void*> shakeList;
};
}
}

// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    ((ECBase::ECDynArray<void*>*)&shakeList)->DeleteAll(false);
}
