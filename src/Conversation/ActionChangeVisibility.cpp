#include "EC/Cutscene/Actor/ActionChangeVisibility.h"
#include "CCCreature.h"

// From
// src/Conversation/0x007D44C0_EC_Cutscene_Actor_ActionChangeVisibility_Update.cpp
// FUNCTION: 0x007D44C0
void EC::Cutscene::Actor::ActionChangeVisibility::Update(float dt,
                                                         float tLocal) {
  this->actor->SetVisible(this->visible);
}

// From
// src/Conversation/0x007D44D0_EC_Cutscene_Actor_ActionChangeVisibility_Reset.cpp
namespace EC {
namespace Cutscene {
// FUNCTION: 0x007D44D0
void Actor::ActionChangeVisibility::Reset() {
  CCCreature *creature = this->actor->GetMappedCreature();
  if (creature != 0) {
    typedef bool(__thiscall * IsActiveFn)(SEffectsHolder *);
    SEffectsHolder *holder = static_cast<SEffectsHolder *>(creature);
    this->actor->SetVisible(
        (*reinterpret_cast<IsActiveFn **>(holder))[27](holder));
    return;
  }
  this->actor->SetVisible(true);
}

} // namespace Cutscene
} // namespace EC

// From
// src/Conversation/0x007DBA50_EC_Cutscene_Actor_ActionChangeVisibility_ActionChangeVisibility.cpp
// FUNCTION: 0x007DBA50
EC::Cutscene::Actor::ActionChangeVisibility::ActionChangeVisibility(
    void *gffStruct, void *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct),
                                  static_cast<Actor *>(actor)) {
  Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
  int buf[4];
  unsigned int dflt = 0;
  *(unsigned char *)&actor = 0;
  void *field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))
                    ->FindFieldById(0x1630);
  unsigned char v = reader->ReadByte(field, (unsigned char *)&actor);
  this->visible = v != 0;
}

// From
// src/Conversation/0x007DBAE0_EC_Cutscene_Actor_ActionChangeVisibility_ActionChangeVisibility.cpp
// FUNCTION: 0x007DBAE0
EC::Cutscene::Actor::ActionChangeVisibility::~ActionChangeVisibility() {
  this->Reset();
}
