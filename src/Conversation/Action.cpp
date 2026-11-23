#include "../../include/EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"

void* operator_new(unsigned int size);

// From src/Conversation/0x007D30B0_EC_Cutscene_Actor_Action_EvalCurve.cpp
// FUNCTION: 0x007D30B0
float EC::Cutscene::Actor::Action::EvalCurve(int curveIndex, float tLocal)
{
    Curve*& c = curves[curveIndex];
    float time = start + tLocal;
    return c->ValueAt(time);
}

// From src/Conversation/0x007D9040_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007D9040
EC::Cutscene::Actor::Action::~Action()
{
    ((ECBase::ECDynArray<void*>*)&curves)->DeleteAll(false);
}

// From src/Conversation/0x007D90A0_EC_Cutscene_Actor_Action_LoadCurves.cpp
// FUNCTION: 0x007D90A0
void EC::Cutscene::Actor::Action::LoadCurves(void* gffStruct)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)gffStruct;
    Gff4::ListReader list;
    struct { int a, b, c, d; } view;
    struct { int a, b, c, d; } elemBuf;
    reader->ReadList(&list, ((Gff4::TemplateView*)reader->GetTemplateView(&view))->FindFieldById(0x14b7));
    curves.resize(list.GetCount());
    for (unsigned int i = 0; i < list.GetCount(); ++i) {
        curves[i] = new Curve(list.GetStructElement(&elemBuf, i));
    }
}

// From src/Conversation/0x007DA530_EC_Cutscene_Actor_Action_Action.cpp
// FUNCTION: 0x007DA530
EC::Cutscene::Actor::Action::Action(Gff4::StructReader* reader, EC::Cutscene::Actor* actor)
    : start(0.0f), stop(0.0f), type(0xff), curves(0)
{
    Gff4::StructReader* const sr = *(Gff4::StructReader* volatile*)&reader;
    unsigned char b1 = 0;
    int buf[4];
    void* f = sr->GetTemplateView(buf)->FindFieldById(0x14b4);
    type = sr->ReadByte(f, &b1);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b5);
    start = sr->ReadFloat(f, (float*)&reader);
    *(float*)&reader = 0.0f;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b6);
    stop = sr->ReadFloat(f, (float*)&reader);
    *(unsigned char*)&reader = 0xff;
    f = sr->GetTemplateView(buf)->FindFieldById(0x14b8);
    category = sr->ReadByte(f, (unsigned char*)&reader);
    firstFrame = true;
    LoadCurves(sr);
    this->actor = actor;
}

// From src/Conversation/0x007DC890_EC_Cutscene_Actor_Action_GetGroundDelta.cpp
// FUNCTION: 0x007DC890
float EC::Cutscene::Actor::Action::GetGroundDelta(void* placePosition)
{
    Vec4* sp = &actor->player->stagePosition;
    Vec4 place;
    Vec4 rot;
    void* pp = actor->GetStagePlacePosition(&place, placePosition);
    Vec4* r = (Vec4*)Quaternion::RotateVector(&rot, &actor->player->stageOrientation, pp);
    *(__m128*)&place = _mm_add_ps(*(__m128*)r, *(__m128*)sp);
    rot.x = place.x;
    rot.y = place.y;
    rot.z = place.z;
    if (actor->SnapToWalkmesh(&rot.x)) {
        return rot.z - place.z;
    }
    return 0.0f;
}

