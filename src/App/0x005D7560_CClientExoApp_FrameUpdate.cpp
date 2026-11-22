#include "EC/WorldTimer.h"

struct __declspec(align(16)) Vec3 { float x, y, z; };
// Conjugate has a hidden return pointer: its caller consumes eax as that pointer.
class Quaternion {
public:
    float x,y,z,w;
    Quaternion() {}
    Quaternion(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
    Quaternion& operator=(const Quaternion& o) { x=o.x;y=o.y;z=o.z;w=o.w;return *this; }
    static Quaternion FromYawPitchRoll(float,float,float);
    static Quaternion Multiply(const Quaternion&,const Quaternion&);
    Quaternion Conjugate();
};
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute { public: int unk0,unk4,unk8; T value; T Get(); };
class TokenStringObserver { public: void UpdateAll(float); };
class TokenManager : public TokenStringObserver { public: static TokenManager* Get(); };
}
class EclipseGame { public: int pad0[0xb4/4]; EC::ITimer* frameTimer; static EclipseGame* Get(); __forceinline float FrameDeltaSeconds() { return frameTimer->GetDeltaSeconds(); } };
namespace Math { class SineFade { public: float unk0,unk4,unk8,current,unk10,unk14,unk18,unk1C; void Advance(float); }; }
class GameModeController { public: void Update(float); };
class CameraRig {
public:
 int pad0[9]; float unk24; int pad28[(0x70-0x28)/4];
 Vec3 finalPosition; int pad80[4]; Quaternion orientation; float fieldOfViewDegrees;
 float* GetShakeOffset(); bool HasOrbit();
};
namespace Graphics {
class ICamera { public:
 virtual void v0(); virtual void SetPositionOrientation(Vec3*,Quaternion*); virtual void v2();
 virtual void SetFieldOfView(float); virtual void SetVec120(float*);
 virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void SetFloat138(float);
};
class ISceneInstance { public: ICamera* GetCamera(); };
}
namespace Eclipse { class IGraphicsInternal { public:
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual Graphics::ISceneInstance* GetCurrentScene();
}; }
extern Eclipse::IGraphicsInternal* g_graphics;
namespace Animation { class AnimationManager { public: static AnimationManager* Get(); virtual void s0();virtual void s1();virtual void s2();virtual void s3();virtual void s4();virtual void s5();virtual void SetTimeScale(double); }; }
namespace Physics { class PhysicsManager { public: static PhysicsManager* Get(); virtual void s0();virtual void s1();virtual void s2();virtual void s3();virtual void s4();virtual void s5();virtual void s6();virtual void s7();virtual void s8();virtual void s9();virtual void s10();virtual void s11();virtual void s12();virtual void s13();virtual void s14();virtual void s15();virtual void s16();virtual void s17();virtual void SetDebugRenderOrigin(Vec3*); }; }
class CClientExoApp {
public:
 int pad0[0xd4/4]; EC::WorldTimer* worldTimer;
 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> pausedFlag;
 int padE8[(0x114-0xe8)/4]; GameModeController* gameModeController; int pad118[(0x2bc-0x118)/4]; Math::SineFade timeScale;
 CameraRig* GetCamera(); Vec3 GetCameraPosition(); int GetGameMode(); void UpdateSound(float); void UpdateSoundListener(); bool FrameUpdate();
};
// FUNCTION: 0x005D7560
bool CClientExoApp::FrameUpdate() {
 if (!pausedFlag.Get()) worldTimer->Advance();
 float dt=EclipseGame::Get()->FrameDeltaSeconds();
 UpdateSoundListener();
 if (gameModeController) gameModeController->Update(dt);
 CameraRig* cam=GetCamera();
 __declspec(align(16)) Vec3 pos;
 pos.x=cam->finalPosition.x;pos.y=cam->finalPosition.y;pos.z=cam->finalPosition.z;
 __declspec(align(16)) Quaternion orient;
 orient.x=cam->orientation.x;orient.y=cam->orientation.y;orient.z=cam->orientation.z;orient.w=cam->orientation.w;
 float* shake=cam->GetShakeOffset();
 __declspec(align(16)) Quaternion rotation=Quaternion::Multiply(Quaternion::Multiply(orient,Quaternion::FromYawPitchRoll((float)(shake[0]*50.0),(float)(shake[1]*50.0),0.0f)),Quaternion::FromYawPitchRoll(0.0f,90.0f,0.0f));
 rotation=rotation.Conjugate();
 Graphics::ICamera* renderer=g_graphics->GetCurrentScene()->GetCamera();
 if (renderer) {
  renderer->SetPositionOrientation(&pos,&rotation);
  renderer->SetFieldOfView((float)(cam->fieldOfViewDegrees*0.017453279346227646));
  renderer->SetVec120(cam->GetShakeOffset());
  if (GetGameMode()==5 || GetGameMode()==4) renderer->SetFloat138(0.0f);
  else if (cam->HasOrbit()) renderer->SetFloat138(1.0f-cam->unk24);
 }
 UpdateSound(dt);
 float scaleDt=dt;
 if (worldTimer->GetDeltaSeconds()==0.0f) scaleDt=0.0f;
 timeScale.Advance(scaleDt);
 float scale=timeScale.current;
 if (scale>=0.0f) worldTimer->timeScale=scale;
 Animation::AnimationManager::Get()->SetTimeScale(scale);
 __declspec(align(16)) Vec3 origin=GetCameraPosition();
 Physics::PhysicsManager::Get()->SetDebugRenderOrigin(&origin);
 SmartData::TokenManager::Get()->UpdateAll(dt);
 return false;
}
