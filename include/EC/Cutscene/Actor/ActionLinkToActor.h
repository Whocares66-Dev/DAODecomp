#pragma once
#include <string>
#include <list>
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
#include "CRules.h" // verified class header (tools/adopt.py)
#include "Quaternion.h"
#include "EC/Cutscene/Actor/Action.h"

class EC::Cutscene::Actor::ActionLinkToActor : public EC::Cutscene::Actor::Action
{
  public:
    ActionLinkToActor(Gff4::StructReader *reader, Actor *actor);
    virtual ~ActionLinkToActor();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void CollectDependencies(void *actorList);
    void Unlink();

  private:
    int actorId;
    ECBase::ECString name;
    bool flag48;
    bool flag49;
    int field4C;
};
