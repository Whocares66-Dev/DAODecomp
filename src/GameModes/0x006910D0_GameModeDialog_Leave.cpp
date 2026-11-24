// Candidate for 0x006910D0 GameModeDialog::Leave. Check: python tools/daocheck.py <this file>

// Preserve the SDK basic_string specialization for the iterator, but leave
// the wstring spelling available for the game's out-of-line constructors.
#define wstring SDKWString
#include <map>
#include <string>
#include <vector>
#undef wstring
#include "StdWString.h"
#include <windows.h>
#include "Quaternion.h"

// Each layout header describes its own subset of the VC8 containers.
// Keep these private views distinct from the SDK containers used below.
namespace GroupContainers { using ECBase::ECString; }
#define std GroupContainers
#include "InputModeGroup.h"
#undef std
#include <utility>
namespace InputContainers { using ::std::pair; }
#define std InputContainers
#define InputModeGroup InputModesGroupLayout
#include "InputModes.h"
#undef InputModeGroup
#undef std

#define std MovementContainers
#define Vector3 MovementVector3
#include "MovementPath.h"
#undef Vector3
#undef std

#include "Eclipse/IGraphics.h"
namespace Renderer {
class FrameBufferEffect;
}

namespace General {
class SafePointer {
public:
    void* ptr;
    void* Assign(void* target);
};
}

class CutscenePlayer {
public:
    ~CutscenePlayer();
};

class Conversation {
public:
    ~Conversation();
};

namespace Math { struct Vector4f; }
struct Quaternion;

class CameraRig {
public:
    void ClearBehaviours();
    void SetPosition(const Math::Vector4f* pos, float seconds, int ease);
    void SetOrientation(Quaternion* ori, float seconds, bool ease);
    void SetFOV(float fov, float seconds, int ease);
};

class GameModeController {
public:
    void ShowRoofsForScene(bool restore);
};

class CCParty {
public:
    void CatchUpMembers();
};

class SoundManager {
public:
    static SoundManager* Get();
    unsigned char UnloadProject(void* name, unsigned char force);
};

class IGUISystem {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void NoOp_8C();
    virtual void v36(); virtual void NoOp_94();
};

class CCCreature { public: MovementPath* Movement(); };
class CCObject { public: virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual CCCreature* AsCreature(); };

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    IGUISystem* guiSystem;
    CCParty* GetParty();
    CCObject* GetObjectById(unsigned id);
    void SetPaused(int paused, unsigned char force);
};

class Core {
public:
    template<class T> void VectorRemoveValue(const T& value);
};

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual void vf54(const ECBase::ECString& value);
};
}



class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    char pad1[0x84 - 0x5c];
    void Leave(int arg);
};



namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
    static T s_default;
    T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class GameModeDialog : public GameMode {
public:
    char pad1[0x104 - 0x84];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> picture;
    char pad2[0x180 - 0x108];
    __declspec(align(16)) Math::Vector4f savedCameraPosition;
    Quaternion savedCameraOrientation;
    float savedCameraFov;
    char pad3[0x1c8 - 0x1a4];
    Conversation* conversation;
    char pad4[0x1ec - 0x1cc];
    ECBase::ECString soundProjectName;
    CutscenePlayer* lineCutscene;
    char pad5[0x235 - 0x20c];
    bool wasPaused;
    char pad6[0x254 - 0x236];
    int queuedReply;
    char pad7[0x2bd - 0x258];
    bool guiShown;
    bool began;
    char pad8[0x2cc - 0x2bf];
    Renderer::FrameBufferEffect* depthOfFieldEffect;
    Vector4f boundsMin;
    Vector4f boundsMax;
    ECBase::ECDynArray<unsigned int> keptCreatures;
    General::SafePointer safe300;
    char pad10[0x308 - 0x304];
    bool leaving;

    void ReactivateHostiles();
    void Leave(int arg);
};

extern Eclipse::IGraphics* g_graphics;
extern CClientExoApp* g_clientExoApp;
extern Core g_screenFrameBufferEffects;

// The mode name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline void DeactivateInputMode(int* slot, const ECBase::ECString& name)
{
    *slot = 0;
    ((InputModes*)InputModes::Get())->Deactivate(slot, (void*)&name);
}

// FUNCTION: 0x006910D0
void GameModeDialog::Leave(int arg)
{
    void* slot;
    leaving = true;
    g_graphics->EndPillarbox();
    CutscenePlayer* p = lineCutscene;
    if (p != 0) {
        delete p;
        lineCutscene = 0;
    }
    queuedReply = -1;
    if (depthOfFieldEffect != 0) {
        slot = depthOfFieldEffect;
        g_screenFrameBufferEffects.VectorRemoveValue(slot);
    }
    picture.vf54("");
    if (g_clientExoApp != 0 && g_clientExoApp->GetParty() != 0) {
        g_clientExoApp->GetParty()->CatchUpMembers();
    }
    g_clientExoApp->guiSystem->NoOp_94();
    g_clientExoApp->guiSystem->NoOp_8C();
    guiShown = false;
    if (began) {
        began = false;
        ReactivateHostiles();
        DeactivateInputMode((int*)&slot, L"GameModeDialog");
        cameraRig->ClearBehaviours();
        cameraRig->SetPosition(&savedCameraPosition, 0.0f, 0);
        cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
        cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
        g_clientExoApp->gameModeController->ShowRoofsForScene(true);
    }
    if (conversation != 0) {
        SoundManager::Get()->UnloadProject(&soundProjectName, 0);
        Conversation* c = conversation;
        if (c != 0) {
            delete c;
            conversation = 0;
        }
    }
    {
        Vector4f zero;
        boundsMin = zero;
        zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
        boundsMax = zero;
    }
    for (unsigned int i = 0; i < keptCreatures.size(); ++i) {
        CCObject* obj = g_clientExoApp->GetObjectById(keptCreatures[i]);
        if (obj) {
            CCCreature* creature = obj->AsCreature();
            if (creature) {
                MovementPath* movement = creature->Movement();
                if (movement) movement->inTheWayTimerMs = 0;
            }
        }
    }
    if (arg == -1) {
        safe300.Assign(0);
    }
    if (wasPaused) {
        g_clientExoApp->SetPaused(1, 0);
    }
    GameMode::Leave(arg);
    leaving = false;
}
