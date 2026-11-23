#include "EC/Cutscene/Actor/ActionAutoAdjustHeight.h"
#include "EC/Cutscene/Actor/ActionCameraFOV.h"
#include "EC/Cutscene/Actor/ActionChangeVisibility.h"
#include "EC/Cutscene/Actor/ActionHeadtracking.h"
#include "EC/Cutscene/Actor/ActionLightColor.h"
#include "EC/Cutscene/Actor/ActionLightRadius.h"
#include "EC/Cutscene/Actor/ActionMakeActiveCamera.h"
#include "EC/Cutscene/Actor/ActionOrientationFollowsCurve.h"
#include "EC/Cutscene/Actor/ActionPlayMovie.h"
#include "EC/Cutscene/Actor/ActionRotate.h"
#include "EC/Cutscene/Actor/ActionSetFog.h"
#include "EC/Cutscene/Actor/ActionSkipMarker.h"
#include "EC/Cutscene/Actor/ActionSnapToWalkmesh.h"
#include "EC/Cutscene/Actor/ActionSound.h"
#include "EC/Cutscene/Actor/ActionTogglePhysics.h"

namespace EC { namespace Cutscene {
class Actor::ActionMoveSpline : public Actor::Action { public: ActionMoveSpline(Gff4::StructReader*, Actor*); };
class Actor::ActionShake : public Actor::Action { public: char pad[0x54 - sizeof(Actor::Action)]; ActionShake(Gff4::StructReader*, Actor*); };
class Actor::ActionLightIntensity : public Actor::Action { public: ActionLightIntensity(Gff4::StructReader*, Actor*); };
class Actor::ActionPlayAnimation : public Actor::Action { public: char pad[0xd0 - sizeof(Actor::Action)]; ActionPlayAnimation(Gff4::StructReader*, Actor*); };
class Actor::ActionLinkToActor : public Actor::Action { public: char pad[0x50 - sizeof(Actor::Action)]; ActionLinkToActor(Gff4::StructReader*, Actor*); };
class Actor::ActionFrameBufferEffect : public Actor::Action { public: char pad[0x54 - sizeof(Actor::Action)]; ActionFrameBufferEffect(Gff4::StructReader*, Actor*); };
class Actor::ActionSpeakLine : public Actor::Action { public: char pad[0x98 - sizeof(Actor::Action)]; ActionSpeakLine(Gff4::StructReader*, Actor*); };
class Actor::ActionJumpToCamera : public Actor::Action { public: char pad[0x80 - sizeof(Actor::Action)]; ActionJumpToCamera(Gff4::StructReader*, Actor*); };
class Actor::ActionJumpToPlace : public Actor::Action { public: char pad[0x90 - sizeof(Actor::Action)]; ActionJumpToPlace(Gff4::StructReader*, Actor*); };
class Actor::ActionDrawWeapon : public Actor::Action { public: char pad[0x2c - sizeof(Actor::Action)]; ActionDrawWeapon(Gff4::StructReader*, Actor*); };
class Actor::ActionAnimateFace : public Actor::Action { public: char pad[0x90 - sizeof(Actor::Action)]; ActionAnimateFace(Gff4::StructReader*, Actor*); };
class Actor::ActionSetGore : public Actor::Action { public: char pad[0x2c - sizeof(Actor::Action)]; ActionSetGore(Gff4::StructReader*, Actor*); };
} }
// FUNCTION: 0x007DDAA0
EC::Cutscene::Actor::Action* EC::Cutscene::Actor::CreateAction(Gff4::StructReader* reader) {
 int view[4]; unsigned char def = 0; Action* action = 0;
 void* field = reader->GetTemplateView(view)->FindFieldById(0x14b4);
 unsigned char type = reader->ReadByte(field, &def);
 switch(type) {
 case 31: action = new ActionSound(reader, this); break;
 case 11: action = new ActionMakeActiveCamera(reader, this); break;
 case 17: action = new ActionMoveSpline(reader, this); break;
 case 18: action = new ActionRotate(reader, this); break;
 case 20: action = new ActionShake(reader, this); break;
 case 28: action = new ActionHeadtracking(reader, this); break;
 case 13: action = new ActionCameraFOV(reader, this); break;
 case 33: action = new ActionLightRadius(reader, this); break;
 case 34: action = new ActionLightIntensity(reader, this); break;
 case 35: action = new ActionLightColor(reader, this); break;
 case 4: action = new ActionPlayAnimation(reader, this); break;
 case 27: action = new ActionLinkToActor(reader, this); break;
 case 32: action = new ActionChangeVisibility(reader, this); break;
 case 19: action = new ActionFrameBufferEffect(reader, this); break;
 case 23: action = new ActionSpeakLine(reader, this); break;
 case 24: action = new ActionJumpToCamera(reader, this); break;
 case 25: action = new ActionJumpToPlace(reader, this); break;
 case 36: action = new ActionTogglePhysics(reader, this); break;
 case 38: action = new ActionSnapToWalkmesh(reader, this); break;
 case 39: action = new ActionOrientationFollowsCurve(reader, this); break;
 case 41: action = new ActionDrawWeapon(reader, this); break;
 case 42: action = new ActionPlayMovie(reader, this); break;
 case 43: action = new ActionAutoAdjustHeight(reader, this); break;
 case 44: action = new ActionAnimateFace(reader, this); break;
 case 45: action = new ActionSetGore(reader, this); break;
 case 46: action = new ActionSetFog(reader, this); break;
 case 47: action = new ActionSkipMarker(reader, this); break;
 }
 return action;
}
