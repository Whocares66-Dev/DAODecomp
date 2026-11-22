#pragma once

#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {
class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned int ReadDword(void* field, unsigned int* out);
};
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Actor;
}
}
}

namespace EC {
namespace Cutscene {
namespace Actor {
class Action {
public:
    Action(void* reader, void* actor);
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    unsigned short pad0E;
    Actor* actor;
    bool firstFrame;
    int curves[4];
};
}
}
}

class CutscenePlayer {
public:
    __declspec(noinline) void* FindActorById(int id);
    int pad0[4];
    EC::Cutscene::Actor::Actor** actorsBegin;
    EC::Cutscene::Actor::Actor** actorsEnd;
    int pad18[(0x1d8 - 0x18) / 4];
    void* field_0x1d8;
};

namespace EC {
namespace Cutscene {
namespace Actor {
class Actor {
public:
    int id;
    int pad4[(0x150 - 4) / 4];
    ::CutscenePlayer* player;
};
}
}
}

namespace EC {
namespace Cutscene {
namespace Actor {
class ActionMakeActiveCamera : public EC::Cutscene::Actor::Action {
public:
    virtual void Update(float dt, float tLocal);  // override slot 1, matched, 0x007D11E0
    ActionMakeActiveCamera(void* gffStruct, void* actor);
    int field_0x28;  // +0x28 own, 2 files
};
}
}
}

