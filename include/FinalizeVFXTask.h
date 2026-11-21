#pragma once

namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual Task* RemoveFromQueue(void* owner);
    virtual int GetStageCount();
    int unk04, unk08, unk0C, unk10, unk14;
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class EffectObj {
public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x44c - 8];
    unsigned int cacheKey;
};

class FinalizeVFXTask : public Multithreading::Task {
public:
    virtual int Execute(float unused);  // override slot 2, matched, 0x0079ED50
    EffectObj* holder;
    unsigned int ownerId;
    bool loaded;
};


