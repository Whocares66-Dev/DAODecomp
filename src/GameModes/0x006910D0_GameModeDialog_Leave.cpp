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

#include "InputModeGroup.h"
#include "InputModes.h"

#define std MovementContainers
#define Vector3 MovementVector3
#include "MovementPath.h"
#undef Vector3
#undef std

namespace Eclipse {
// Leftover private view: this file still carries its own stand-ins for std/ECBase, so it cannot take the real header.
class IGraphicsInternal {
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void EndPillarbox();
};
}
namespace Renderer {
class FrameBufferEffect;
}

#include "Multithreading/SynchSafePointer.h"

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
    Pathfinding::Vector4f boundsMin;
    Pathfinding::Vector4f boundsMax;
    ECBase::ECDynArray<unsigned int> keptCreatures;
    Multithreading::SynchSafePointer<void> safe300;  // +0x300, 8 bytes
    bool leaving;

    void ReactivateHostiles();
    void Leave(int arg);
};

extern Eclipse::IGraphicsInternal* g_graphics;
extern CClientExoApp* g_clientExoApp;
extern Core g_screenFrameBufferEffects;

// The mode name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline void DeactivateInputMode(int* slot, const ECBase::ECString& name)
{
    *slot = 0;
    ((InputModes*)InputModes::Get())->Deactivate(slot, name);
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
    boundsMin = Vector4f(0.0f, 0.0f, 0.0f);
    boundsMax = Vector4f(0.0f, 0.0f, 0.0f);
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
        safe300 = (void*)0;
    }
    if (wasPaused) {
        g_clientExoApp->SetPaused(1, 0);
    }
    GameMode::Leave(arg);
    leaving = false;
}
