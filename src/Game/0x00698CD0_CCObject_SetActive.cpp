#include "SmartData/Attribute.h"
// Candidate for 0x00698CD0 CCObject::SetActive.



#include <vector>
#include "EffectsHolder.h"
#include "ObjectTimer.h"

class Journal {
public:
    void RebuildPlotDestinations();
    void RebuildPlotGivers();
};

class CClientExoApp {
public:
    Journal* GetJournal();
    bool IsObjectInDialogOrCutscene(unsigned int objectId);
};
extern CClientExoApp* g_clientExoApp;

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
    template<class T> void VectorRemoveValue(T value);
};
namespace std {
template<> class vector<unsigned int> {
public:
    void push_back(const unsigned int& value);
};
}
extern std::vector<unsigned int> DAT_00C33C6C;

struct LodManager {
    int pad0[9];
    float bandPassTimer;
};
extern LodManager g_lodManager;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void SetVisible(unsigned char visible);
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void UpdateAILevel();
    void ResumeEffects();
    void ForScript_ClearAllCommands(int a, int b);

    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;
    int pad0[23];
    EffectsHolder effects70;
    int pad1[(0x23C - 0x70 - sizeof(EffectsHolder)) / 4];
    unsigned char unk23C;
    unsigned char unk23D;
    unsigned char sceneControlled;
    unsigned char unk23F;
    int pad2[6];
    unsigned char unk258;
    unsigned char isPlotDestination;
    unsigned char isPlotGiver;
    unsigned char unk25B;
    int pad3[23];
    ObjectTimer* objectTimer;
    unsigned char unk2BC;
    unsigned char unk2BD;
    unsigned char unk2BE;
    unsigned char unk2BF;
    int unk2C0;
    unsigned char plot;
    unsigned char active;
    unsigned char unk2C6;
    unsigned char unk2C7;
    int pad4[(0x420 - 0x2C8) / 4];
    unsigned char manualPlacement;
    unsigned char deactivationPending;
};

// FUNCTION: 0x00698CD0
void CCObject::SetActive(unsigned char active)
{
    if (active != 0 && this->active != 0 && this->deactivationPending != 0) {
        this->deactivationPending = 0;
        return;
    }
    bool changed = this->active != active;
    this->active = active;
    this->deactivationPending = 0;
    if (changed) {
        if (this->isPlotDestination != 0) {
            Journal* j = g_clientExoApp->GetJournal();
            j->RebuildPlotDestinations();
        }
        if (this->isPlotGiver != 0) {
            Journal* j = g_clientExoApp->GetJournal();
            j->RebuildPlotGivers();
        }
    }
    this->UpdateAILevel();
    if (active != 0) {
        if (this->sceneControlled != 0) {
            unsigned int id = attr4.Get();
            if (!g_clientExoApp->IsObjectInDialogOrCutscene(id)) goto lab;
        }
        this->SetVisible(1);
    } else {
        this->SetVisible(0);
    }
lab:
    if (this->sceneControlled != 0) {
        if (active != 0) {
            unsigned int id = attr4.Get();
            int idx = ((Core*)&DAT_00C33C6C)->VectorIndexOf(&id);
            if (idx == -1) {
                DAT_00C33C6C.push_back(id);
            }
            g_lodManager.bandPassTimer = -1.0f;
        } else {
            this->SetModelLodLevel(3);
            unsigned int id = attr4.Get();
            ((Core*)&DAT_00C33C6C)->VectorRemoveValue<void*>(&id);
        }
    }
    if (changed) {
        if (this->objectTimer != 0) {
            this->objectTimer->Update();
        }
        if (active != 0) {
            this->ResumeEffects();
            return;
        }
        this->RemoveVisualEffects();
        effects70.RemoveSyncEffects();
        this->ForScript_ClearAllCommands(1, 1);
    }
}
