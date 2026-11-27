#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC { namespace Cutscene {
class Actor::ActionPlayMovie : public Actor::Action {
public:
    ActionPlayMovie(void* reader, void* actor);
    virtual ~ActionPlayMovie();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void vf18();
    ECBase::ECString path;
    unsigned char unk44;
};
} }
