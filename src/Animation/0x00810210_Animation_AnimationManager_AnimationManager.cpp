#include "Animation/AnimationManager.h"

// FUNCTION: 0x00810210
Animation::AnimationManager::AnimationManager()
    : animations(Multithreading::SynchSafePointer<ModelAnimation>(0)),
      trees(Multithreading::SynchSafePointer<AnimationTree>(0)),
      unk90(0),
      listA0(0),
      listB0(0),
      mutexC0(true, 6),
      mutexE0(true, 6)
{
    time70 = 0.0;
    paused = 0;
    time78 = 0.0;
    lastTime = 0.0;
    timeScale = 1.0;
}
