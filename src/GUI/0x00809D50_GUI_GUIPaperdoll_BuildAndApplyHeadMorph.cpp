#include <windows.h>
#include "GUI/ComposeMorphTask.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/Object.h"
#include "Quaternion.h"

class CAppearance {
public:
    char pad0[0x1e4];
    Multithreading::SynchSafePointer<GraphicsStructures::Morph> morph1e4;
};

class CCObject {
public:
    Graphics::IBaseObject* GetModelObject();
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

namespace GUI {
class GUIPaperdoll {
public:
    void BuildAndApplyHeadMorph(int unused);
    void BuildMorphRecipe(HeadPreset* recipe);
    void RefreshPaperCreature(CAppearance* app);
    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char field_0xD8;
    char pad1[0x120 - 0xd9];
    Quaternion field120;
    float field130[4];
    int field140;
    char pad2[0x1d0 - 0x144];
    GraphicsStructures::Object* field1D0;
    ECBase::ECDynArray<ECBase::ECString> field1D4;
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
            GraphicsStructures::Object** model = &field1D0;
            field_0xD8 = 0;
            ComposeMorphTask::ReloadPartModel(model, &preset.names, &field1D4);
            GraphicsStructures::GraphicsStructuresManager::Get()->AddObjectMorphTargets(static_cast<Graphics::IBaseObject*>(*model), L"Head_Morph", &preset);
            CCObject* o1 = attr5c.Get();
            CAppearance* app = o1->appearance7b0;
            app->morph1e4 = *(*model)->GetMorphSafePointer();
            CCObject* o2 = attr5c.Get();
            RefreshPaperCreature(o2->appearance7b0);
            {
                Multithreading::SynchSafePointer<GraphicsStructures::Morph> tmp(0);
                CCObject* o3 = attr5c.Get();
                CAppearance* app3 = o3->appearance7b0;
                app3->morph1e4 = tmp;
            }
            (*model)->ClearMorph();
            if (field140 == 1) {
                CCObject* o4 = attr5c.Get();
                GraphicsStructures::Object* x = static_cast<GraphicsStructures::Object*>(o4->GetModelObject());
                x->SetPlaceXYZ(field130);
                x->SetOrientation(&field120);
            }
}
