#include <windows.h>
#include "ResourceHandle.h"
// ComposeMorphTask.h also declares a legacy, partial ResourceHandle.
#define ResourceHandle ComposeMorphResourceHandle
#include "GUI/ComposeMorphTask.h"
#undef ResourceHandle

class CAppearance {
public:
    char pad0[0x1e4];
    ResourceHandle handle1e4;
};

class CCObject {
public:
    void* GetModelObject();
    char pad0[0x7b0];
    CAppearance* appearance7b0;
};

namespace SmartData {
class Attribute {
public:
    CCObject* Get();
    char pad[0x7c];
};
}

class SubObj8 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4();
    virtual void Slot5(void* p);
    virtual void s6();
    virtual void Slot7(void* p);
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50();
    virtual void Slot51();
};

class MorphModel {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56();
    virtual void* Slot57();
    int pad4;
    SubObj8 sub8;
};

namespace GUI {
class GUIPaperdoll {
public:
    void BuildAndApplyHeadMorph(int unused);
    void BuildMorphRecipe(void* recipe);
    void RefreshPaperCreature(CAppearance* app);
    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char field_0xD8;
    char pad1[0x120 - 0xd9];
    char field120[0x10];
    char field130[0x10];
    int field140;
    char pad2[0x1d0 - 0x144];
    MorphModel* field1D0;
    void* field1D4;
};
}

// FUNCTION: 0x00809D50
void GUI::GUIPaperdoll::BuildAndApplyHeadMorph(int unused)
{
    if (!attr5c.Get()) return;
    if (!attr5c.Get()->GetModelObject()) return;
    if (field_0xD8) return;
            field_0xD8 = 1;
            HeadPreset preset;

            BuildMorphRecipe(&preset);
            MorphModel** model = &field1D0;
            field_0xD8 = 0;
            ComposeMorphTask::ReloadPartModel(model, &preset, &field1D4);
            {
                std::wstring name(L"Head_Morph");
                void* puVar5 = *model ? (char*)*model + 8 : 0;
                GraphicsStructuresManager* mgr = GraphicsStructuresManager::Get();
                mgr->vf40((int)puVar5, name, &preset);
            }
            CCObject* o1 = attr5c.Get();
            CAppearance* app = o1->appearance7b0;
            app->handle1e4 = *(const ResourceHandle*)(*model)->Slot57();
            CCObject* o2 = attr5c.Get();
            RefreshPaperCreature(o2->appearance7b0);
            {
                Multithreading::SynchSafePointer tmp((void*)0);
                CCObject* o3 = attr5c.Get();
                CAppearance* app3 = o3->appearance7b0;
                app3->handle1e4.operator=(*(const ResourceHandle*)&tmp);
            }
            (*model)->sub8.Slot51();
            if (field140 == 1) {
                CCObject* o4 = attr5c.Get();
                void* p = o4->GetModelObject();
                MorphModel* x = p ? (MorphModel*)((char*)p - 8) : 0;
                x->sub8.Slot5(field130);
                x->sub8.Slot7(field120);
            }
}
