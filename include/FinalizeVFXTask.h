#pragma once
#include "Multithreading/Task.h"
#include "SmartData/Attribute.h"

class EffectObj {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> attr;
    char pad1[0x44c - 4 - sizeof(SmartData::Attribute<unsigned int>)];
    unsigned int cacheKey;
};

class FinalizeVFXTask : public Multithreading::Task {
public:
    FinalizeVFXTask() : Multithreading::Task(0) {}
    virtual int Execute(float unused);  // override slot 2, matched, 0x0079ED50
    EffectObj* holder;
    unsigned int ownerId;
    bool loaded;
};
