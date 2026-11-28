#include "EC/Cutscene/Actor/ActionJumpToPlace.h"

extern const wchar_t DAT_00adef14;

// From
// src/Conversation/0x007CD3C0_EC_Cutscene_Actor_ActionJumpToPlace_OnBind.cpp
// FUNCTION: 0x007CD3C0
void EC::Cutscene::Actor::ActionJumpToPlace::OnBind()
{
    if (this->start <= 0.0f)
    {
        this->Update(0.0f, 0.0f);
    }
}

// FUNCTION: 0x007DC580
EC::Cutscene::Actor::ActionJumpToPlace::ActionJumpToPlace(Gff4::StructReader *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(gffStruct, actor)
{
    int buf[4];
    Gff4::StructReader *sr = gffStruct;
    this->field_0x70[0] = 0.0f;
    this->field_0x70[1] = 0.0f;
    this->field_0x70[2] = 0.0f;
    this->field_0x80[0] = 0.0f;
    this->field_0x80[1] = 0.0f;
    this->field_0x80[2] = 0.0f;
    this->field_0x8C = 1.0f;
    *(const wchar_t **)&actor = &DAT_00adef14;
    void *field = ((Gff4::TemplateView *)sr->GetTemplateView(buf))->FindFieldById(1);
    field_0x28.Assign((const wchar_t *)sr->ReadStringPtr(field, &actor));
    *(const wchar_t **)&actor = &DAT_00adef14;
    field = ((Gff4::TemplateView *)sr->GetTemplateView(buf))->FindFieldById(0x15cc);
    field_0x44.Assign((const wchar_t *)sr->ReadStringPtr(field, &actor));
    this->field_0x60 = 0;
}

// FUNCTION: 0x007DC690 EC::Cutscene::Actor::ActionJumpToPlace::~ActionJumpToPlace
void EmitActionJumpToPlaceDestructor(EC::Cutscene::Actor::ActionJumpToPlace *action)
{
    action->EC::Cutscene::Actor::ActionJumpToPlace::~ActionJumpToPlace();
}
