#include "Animation/ModelAnimationTree.h"
#include "Animation/ModelAnimation.h"
#include "GraphicsStructures/Object.h"
#include <math.h>

using namespace Animation;

// From src/Animation/0x0054E7E0_Animation_ModelAnimationTree_Entry_Entry.cpp
// FUNCTION: 0x0054E7E0
ModelAnimationTree::Entry::Entry(bool flag, float time) : Multithreading::SynchSafePointer<int>(0)
{
    alive = flag;
    double t = time * 65535.0;
    rate = (float)(t / GetClipLength());
    previousTime = 0;
    playhead = 0;
    clipId = 0xffff;
    eventIndex = -1;
    notifyTime = -1.0f;
}
