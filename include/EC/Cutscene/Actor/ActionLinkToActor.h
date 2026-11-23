#pragma once
#include <string>
#include <list>
#include "Gff4/TemplateView.h"
#include "Gff4/StructReader.h"
// Complete locally used methods without duplicating other sources' supplements.
#include "CRules.h"  // verified class header (tools/adopt.py)
#define Equals(a, b) Equals(a, b); void* FromHomogeneous(void* v)
#define Cross(out, a, b) Cross(out, a, b); void* NormalizedW(float* source); static void* __cdecl AddHomogeneous(void* result, void* lhs, void* rhs)
#include "Quaternion.h"
#undef Cross
#undef Equals
namespace EC { namespace Cutscene { class Actor; } }
typedef Quaternion LinkQuaternion;
#define SnapToWalkmesh(arg) SnapToWalkmesh(arg); class ModelHandle; class HookItem; class ActionLinkToActor; void* GetModelHandle(); float* GetStageLocalPosition(float*); float* GetStageLocalOrientation(float*); void SetModelPlace(Math::Vector4f*, unsigned char); void SetOrientation(const LinkQuaternion&, bool)
#define stageOrientation stageOrientation; EC::Cutscene::Actor* FindActorById(int)
#define resize(arg) resize(arg); void* begin(void*)
#define Vec4 CutsceneStageVector
#define Quaternion CutsceneRotationHelper
#include "EC/Cutscene/Actor/Action.h"
#undef Quaternion
#undef Vec4
#undef resize
#undef stageOrientation
#undef SnapToWalkmesh


class EC::Cutscene::Actor::ActionLinkToActor : public EC::Cutscene::Actor::Action {
public:
    ActionLinkToActor(Gff4::StructReader* reader, Actor* actor);
    virtual ~ActionLinkToActor();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void CollectDependencies(void* actorList);
    void Unlink();
private:
    int actorId;
    std::wstring name;
    bool flag48;
    bool flag49;
    int field4C;
};
