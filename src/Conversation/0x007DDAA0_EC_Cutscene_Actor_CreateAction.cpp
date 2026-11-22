#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {  class StructReader { public: TemplateView* GetTemplateView(void*); unsigned char ReadByte(void*, unsigned char*); }; }
namespace EC { namespace Cutscene { class Actor { public:
class Action {};
class ActionSound : public Action { public: char pad[0x4c]; ActionSound(Gff4::StructReader*, Actor*); };
class ActionMakeActiveCamera : public Action { public: char pad[0x2c]; ActionMakeActiveCamera(Gff4::StructReader*, Actor*); };
class ActionMoveSpline : public Action { public: char pad[0x28]; ActionMoveSpline(Gff4::StructReader*, Actor*); };
class ActionRotate : public Action { public: char pad[0x28]; ActionRotate(Gff4::StructReader*, Actor*); };
class ActionShake : public Action { public: char pad[0x54]; ActionShake(Gff4::StructReader*, Actor*); };
class ActionHeadtracking : public Action { public: char pad[0x38]; ActionHeadtracking(Gff4::StructReader*, Actor*); };
class ActionCameraFOV : public Action { public: char pad[0x28]; ActionCameraFOV(Gff4::StructReader*, Actor*); };
class ActionLightRadius : public Action { public: char pad[0x28]; ActionLightRadius(Gff4::StructReader*, Actor*); };
class ActionLightIntensity : public Action { public: char pad[0x28]; ActionLightIntensity(Gff4::StructReader*, Actor*); };
class ActionLightColor : public Action { public: char pad[0x28]; ActionLightColor(Gff4::StructReader*, Actor*); };
class ActionPlayAnimation : public Action { public: char pad[0xd0]; ActionPlayAnimation(Gff4::StructReader*, Actor*); };
class ActionLinkToActor : public Action { public: char pad[0x50]; ActionLinkToActor(Gff4::StructReader*, Actor*); };
class ActionChangeVisibility : public Action { public: char pad[0x2c]; ActionChangeVisibility(Gff4::StructReader*, Actor*); };
class ActionFrameBufferEffect : public Action { public: char pad[0x54]; ActionFrameBufferEffect(Gff4::StructReader*, Actor*); };
class ActionSpeakLine : public Action { public: char pad[0x98]; ActionSpeakLine(Gff4::StructReader*, Actor*); };
class ActionJumpToCamera : public Action { public: char pad[0x80]; ActionJumpToCamera(Gff4::StructReader*, Actor*); };
class ActionJumpToPlace : public Action { public: char pad[0x90]; ActionJumpToPlace(Gff4::StructReader*, Actor*); };
class ActionTogglePhysics : public Action { public: char pad[0x2c]; ActionTogglePhysics(Gff4::StructReader*, Actor*); };
class ActionSnapToWalkmesh : public Action { public: char pad[0x28]; ActionSnapToWalkmesh(Gff4::StructReader*, Actor*); };
class ActionOrientationFollowsCurve : public Action { public: char pad[0x28]; ActionOrientationFollowsCurve(Gff4::StructReader*, Actor*); };
class ActionDrawWeapon : public Action { public: char pad[0x2c]; ActionDrawWeapon(Gff4::StructReader*, Actor*); };
class ActionPlayMovie : public Action { public: char pad[0x48]; ActionPlayMovie(Gff4::StructReader*, Actor*); };
class ActionAutoAdjustHeight : public Action { public: char pad[0x40]; ActionAutoAdjustHeight(Gff4::StructReader*, Actor*); };
class ActionAnimateFace : public Action { public: char pad[0x90]; ActionAnimateFace(Gff4::StructReader*, Actor*); };
class ActionSetGore : public Action { public: char pad[0x2c]; ActionSetGore(Gff4::StructReader*, Actor*); };
class ActionSetFog : public Action { public: char pad[0x50]; ActionSetFog(Gff4::StructReader*, Actor*); };
class ActionSkipMarker : public Action { public: char pad[0x28]; ActionSkipMarker(Gff4::StructReader*, Actor*); };
Action* CreateAction(Gff4::StructReader*); }; }}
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

