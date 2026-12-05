#include "Animation/AnimationManager.h"

// From src/Animation/0x00810A60_Animation_AnimationManager_NameMap_operator.cpp
// FUNCTION: 0x00810A60 std::map<ECBase::ECString,Multithreading::SynchSafePointer<?>>::operator[]
template class std::map<ECBase::ECString, Multithreading::SynchSafePointer<Animation::AnimationTree> >;
