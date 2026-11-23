#pragma once

#include "Multithreading/SynchSafePointer.h"
#include "Animation/WeightTween.h"

namespace Animation {
namespace ModelAnimationTree {

class Entry : public Multithreading::SynchSafePointer<int> {
public:
    Entry(bool flag, float time);
    Entry(const Entry& other);
    ~Entry();
    Entry& operator=(const Entry& other);

    WeightTween tween;
    float rate;
    float unk24;
    int unk28;
    unsigned short clipId;
    unsigned short playhead;
    unsigned short previousTime;
    bool alive;
};

}
}
