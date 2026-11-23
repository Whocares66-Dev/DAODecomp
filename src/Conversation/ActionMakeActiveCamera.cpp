#include "../../include/EC/Cutscene/Actor/ActionMakeActiveCamera.h"
#include "Gff4/StructReader.h"

void* CutscenePlayer::FindActorById(int id)
{
    pad0[0] = id;
    return 0;
}

struct TemplateViewHolder {
    int pad[4];
    ~TemplateViewHolder() {}
};

// From src/Conversation/0x007D11E0_EC_Cutscene_Actor_ActionMakeActiveCamera_Update.cpp
// FUNCTION: 0x007D11E0
void EC::Cutscene::Actor::ActionMakeActiveCamera::Update(float dt, float tLocal)
{
    if (this->field_0x28 != -1) {
        this->actor->player->field_0x1d8 = this->actor->player->FindActorById(this->field_0x28);
    }
}

// From src/Conversation/0x007DC940_EC_Cutscene_Actor_ActionMakeActiveCamera_ActionMakeActiveCamera.cpp
// FUNCTION: 0x007DC940
EC::Cutscene::Actor::ActionMakeActiveCamera::ActionMakeActiveCamera(void* gffStruct, void* actor)
    : Action(gffStruct, actor)
{
    TemplateViewHolder buf;
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    actor = (void*)0xffffffff;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&buf))->FindFieldById(0x15ea);
    this->field_0x28 = reader->ReadDword(field, (unsigned int*)&actor);
}
