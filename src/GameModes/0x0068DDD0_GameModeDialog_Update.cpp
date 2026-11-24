#define wstring LibraryWideString
#include <xstring>
#undef wstring
#include <xmmintrin.h>
#include "Renderer/FBFloat32Resource.h"
#include <LocString.h>
#include <math.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#define wstring LibraryWideString
#include <vector>
#undef wstring
template<> std::vector<unsigned>::size_type std::vector<unsigned>::size() const;
// The library records the template method as Core::VectorAt<?>.
// Retain the evidenced ECDynArray owner and use the recorded method name.
namespace ECBase {
    template<class T> class ECDynArray : public std::vector<T> {
    public:
        __forceinline unsigned InlineSize() const { return this->_Myfirst ? unsigned(this->_Mylast - this->_Myfirst) : 0; }
        void* VectorAt(unsigned);
    };
}
class Conversation {
public:
    LocString GetLineLocString(unsigned);
    void OfferReplies(int);
};
class CutscenePlayer {
public:
    bool IsFinished();
    bool Update(float);
};
class AnimBase {
public:
    bool HasVoice();
    bool IsVoiceFinished();
};
#define V(n) virtual void vf##n();
namespace Math {
    struct Vector4f {
        float x,y,z,w;
    };
}
class CCObject;
class CCObject {
public:
    V(0) int pad4[(0x70-4)/4];
    unsigned char effects[sizeof(SEffectsHolder)];
    unsigned char padEffects[0x120-0x70-sizeof(SEffectsHolder)];
    Math::Vector4f position;
    void SetFade(float,bool);
};
class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int);
    CCObject* GetObjectById(unsigned);
};
extern CClientExoApp* g_clientExoApp;
class GameModeDialog;
// The call at +0x2E5 passes the dialog in ECX.
namespace GUI {
    void __fastcall InvokeConversationOnNPCLineFinished(GameModeDialog* dialog);
}
class CameraRig {
public:
    int pad0[0x70/4];
    Math::Vector4f finalPosition;
};
class __declspec(align(16)) Vector3 {
public:
    float x,y,z;
    Vector3() {
    }
    Vector3(const Math::Vector4f& p) : x(p.x),y(p.y),z(p.z) {
    }
    static float Magnitude(const Vector3&);
};
__forceinline Vector3 operator-(const Vector3& a, const Vector3& b) {
    Vector3 v;
    *(__m128*)&v=_mm_sub_ps(*(__m128*)&a,*(__m128*)&b);
    return v;
}
// Exact out-of-line body from the already matched 0x00451990.
// Its visibility lets VC8 reuse the distance and focus string stack slots.
float Vector3::Magnitude(const Vector3& v) {
    return sqrt(v.x*v.x+v.y*v.y+v.z*v.z);
}
namespace Renderer {
    class FrameBufferEffect {
    public:
        FrameBufferResource* FindResource(const ECBase::ECString*);
    };
}
// The resource name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline Renderer::FrameBufferResource* FindEffectResource(Renderer::FrameBufferEffect* effect, const ECBase::ECString& name)
{
    return effect->FindResource(&name);
}
class GameMode {
public:
    int pad0[0x58/4];
    CameraRig* cameraRig;
    int pad5C[(0x84-0x5c)/4];
    void Update(float);
};
class GameModeDialog : public GameMode {
public:
    int pad84[(0x16c-0x84)/4];
    int speakerId;
    int pad170[(0x1a4-0x170)/4];
    ECBase::ECDynArray<unsigned> offeredReplies;
    bool continueWaitsForClick;
    unsigned char unk1B5;
    unsigned char unk1B6;
    unsigned char unk1B7;
    std::vector<unsigned> deactivatedHostiles;
    Conversation* conversation;
    int pad1CC[(0x208-0x1cc)/4];
    CutscenePlayer* lineCutscene;
    bool lineHasCut;
    bool forced;
    unsigned char unk20E;
    unsigned char unk20F;
    int pad210[(0x254-0x210)/4];
    int queuedReply;
    float inputLockout;
    int pad25C[(0x2bc-0x25c)/4];
    bool finished;
    bool guiShown;
    bool began;
    unsigned char unk2BF;
    int npcLine;
    float lineTimer;
    bool revertAnim;
    bool skipped;
    unsigned char unk2CA;
    unsigned char unk2CB;
    Renderer::FrameBufferEffect* depthOfFieldEffect;
    __forceinline bool CanTakeFinishedCutReply();
    __forceinline bool IsSpeakerVoiceFinished();
    void Update(float);
    void TakeReply(unsigned);
    bool QueueReply(unsigned);
    CCObject* GetCameraPartner();
    void PlaceDialogueCamera();
};
__forceinline bool GameModeDialog::CanTakeFinishedCutReply() {
    if (lineTimer >= 0.0f) {
        conversation->OfferReplies(npcLine);
        lineTimer=-1.0f;
        return !finished && lineHasCut && lineCutscene != 0 && lineCutscene->IsFinished();
    }
    return true;
}
__forceinline bool GameModeDialog::IsSpeakerVoiceFinished() {
    CGameObject* obj=g_clientExoApp->GetGameObjectById(speakerId);
    if (obj) {
        CCObject* creature=reinterpret_cast<CCObject*>(obj->vf18());
        if (creature) {
            AnimBase* anim=reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(creature->effects)->GetAnimation());
            return anim->HasVoice() && anim->IsVoiceFinished();
        }
    }
    return false;
}
// FUNCTION: 0x0068DDD0
void GameModeDialog::Update(float dt) {
    if (queuedReply != -1) {
        TakeReply(queuedReply);
        queuedReply = -1;
    }
    if (!finished) {
        inputLockout -= dt;
        CCObject* partner = GetCameraPartner();
        if (lineHasCut) {
            if (partner) partner->SetFade(1.0f,false);
            if (lineCutscene) {
                if (lineCutscene->IsFinished()) {
                    if (CanTakeFinishedCutReply() && offeredReplies.size()==1 && !continueWaitsForClick && (*static_cast<unsigned*>(offeredReplies.VectorAt(0))==-1 || conversation->GetLineLocString(*static_cast<unsigned*>(offeredReplies.VectorAt(0))).GetText()->size()==0)) {
                        TakeReply(0);
                        inputLockout=1.0f;
                    }
                }
                if (lineCutscene) lineCutscene->Update(dt);
            }
        }
        else {
            bool empty = offeredReplies.InlineSize()==1 && (*static_cast<unsigned*>(offeredReplies.VectorAt(0))==-1 || conversation->GetLineLocString(*static_cast<unsigned*>(offeredReplies.VectorAt(0))).GetText()->size()==0);
            if (empty) {
                if (IsSpeakerVoiceFinished()) {
                    QueueReply(0);
                    inputLockout=1.0f;
                }
            }
            else {
                if (IsSpeakerVoiceFinished()) GUI::InvokeConversationOnNPCLineFinished(this);
            }
            if (partner) partner->SetFade(0.0f,false);
            PlaceDialogueCamera();
            CCObject* obj=g_clientExoApp->GetObjectById(speakerId);
            if (obj != 0 && cameraRig != 0 && depthOfFieldEffect != 0) {
                const float distance=Vector3::Magnitude(Vector3(cameraRig->finalPosition)-Vector3(obj->position));
                Renderer::FrameBufferResource* resource=FindEffectResource(depthOfFieldEffect, L"focus");
                if (resource) dynamic_cast<Renderer::FBFloat32Resource*>(resource)->SetValue(distance);
            }
        }
        if (!finished && lineTimer>=0.0f) {
            lineTimer-=dt;
            if (lineTimer<=0.0f && conversation) {
                conversation->OfferReplies(npcLine);
                lineTimer=-1.0f;
            }
        }
    }
    GameMode::Update(dt);
}
