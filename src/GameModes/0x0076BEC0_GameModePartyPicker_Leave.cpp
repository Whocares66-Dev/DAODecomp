// Supply the wide-string constructor omitted from the shared declaration.
#include "InputModes.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"  // verified class header (tools/adopt.py)

// The input mode names are the caller's temporaries (no /GS buffer cookie, as the original): inline helpers
// taking them by const reference (AGENTS.md's string rules).
__forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString& name)
{
    int slot = slotIndex;
    static_cast<InputModes*>(InputModes::Get())->Deactivate(&slot, name);
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class CCWayPoint {
public:
    virtual ~CCWayPoint();
};

class CCCreature {
public:
    virtual ~CCCreature();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66();
};

namespace SmartData { template<class T> class Attribute; }
typedef SmartData::Attribute<unsigned int> AttrU;

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    __forceinline unsigned Count() { _ReadWriteBarrier(); T* p = first; if (!p) return 0; return last - p; }
    __forceinline T& At(unsigned i) { if (i < Count()) { _ReadWriteBarrier(); return first[i]; } return s_default; }
    void Clear(bool release);
    static T s_default;
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9();
    char pad[0x1c - 4];
};

}

class Stub {
public:
    ECBase::ECDynArray<AttrU>* GetAddress_0xC();
};

class SoundManager {
public:
    static SoundManager* Get();
    void SetCategoryPaused(const ECBase::ECString* name, bool paused);
};

class CCArea {
public:
    void RestorePreviousActive();
};

class CCModule {
public:
    char pad0[0x388];
    CCArea* overrideArea;
};

class IGUISystem {
public:
    virtual void unkSlot0(); virtual void unkSlot1(); virtual void unkSlot2(); virtual void unkSlot3();
    virtual void unkSlot4(); virtual void unkSlot5(); virtual void unkSlot6(); virtual void unkSlot7();
    virtual void unkSlot8(); virtual void unkSlot9(); virtual void unkSlotA(); virtual void unkSlotB();
    virtual void unkSlotC(); virtual void unkSlotD();
    virtual void unkSlotE(int code);
};

class CClientExoApp {
public:
    CCModule* GetModule();
    char pad0[0x158];
    IGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class CameraRig {
public:
    void ClearBehaviours();
    void SetPosition(const Math::Vector4f* pos, float seconds, int easeKind);
    void SetOrientation(const Quaternion* orient, float seconds, int easeKind);
    void SetFOV(float fov, float seconds, int easeKind);
};

class GameMode {
public:
    char pad0[0x58];
    CameraRig* cameraRig;
    char pad1[0x84 - 0x5c];
    void Leave(int arg);
};

class GameModePartyPicker : public GameMode {
public:
class StageEntry {
public:
    int unk0;
    CCCreature* clone;
    char pad8[0x34 - 8];
};


    void* stageScene;
    ECBase::ECDynArray<StageEntry> v88;
    bool finished;
    char pad9c[0x9c - 0x99];
    StageEntry* hoveredEntry;
    bool showing;
    bool leaving;
    short chosenCount;
    char padA4[0xb0 - 0xa4];
    Math::Vector4f savedCameraPosition;
    Quaternion savedCameraOrientation;
    float savedCameraFov;
    float phaseTimer;
    double lastSoundTime;
    CCWayPoint* scratchWaypoint;
    ECBase::ECDynArray<unsigned int> v0e4;
    ECBase::ECDynArray<unsigned int> v0f4;
    ECBase::ECDynArray<unsigned int> v104;
    ECBase::ECDynArray<unsigned int> v114;
    char pad124[0x190 - 0x124];
    SmartData::Attribute<ECBase::ECDynArray<AttrU> > lockedPartyMembers;
    void Leave(int arg);
};

// The category names are the caller's temporaries too.
__forceinline void ResumeSoundCategory(const ECBase::ECString& name)
{
    SoundManager::Get()->SetCategoryPaused(&name, false);
}

// FUNCTION: 0x0076BEC0
void GameModePartyPicker::Leave(int arg)
{
    if (scratchWaypoint) {
        delete scratchWaypoint;
        scratchWaypoint = 0;
    }
    g_clientExoApp->guiSystem->unkSlotE(0x22);
    unsigned i;
    i = 0;
    ECBase::ECDynArray<StageEntry>& entries = v88;
    while (i < entries.Count()) {
        entries.At(i).clone->v66();
        StageEntry* e = &entries.At(i);
        if (e->clone) { delete e->clone; e->clone = 0; }
        ++i;
    }
    entries.Clear(0);
    ((Stub*)&lockedPartyMembers)->GetAddress_0xC()->Clear(0);
    lockedPartyMembers.s9();
    cameraRig->ClearBehaviours();
    cameraRig->SetPosition(&savedCameraPosition, 0.0f, 0);
    cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
    cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
    CCModule* mod = g_clientExoApp->GetModule();
    mod->overrideArea->RestorePreviousActive();
    v0e4.Clear(0);
    v0f4.Clear(0);
    v104.Clear(0);
    v114.Clear(0);
    ResumeSoundCategory(L"ambient");
    ResumeSoundCategory(L"vfxamb_combat");
    {
        DeactivateInputMode(0, L"GameModePartyPicker");
    }
    GameMode::Leave(arg);
}

