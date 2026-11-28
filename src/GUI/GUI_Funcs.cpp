#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "PopupData.h"
#include "CCArea.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Stub.h"

// From src/GUI/0x004B2C00_GUI_ShowDialogBoxOk.cpp
// Candidate for 0x004B2C00 GUI::ShowDialogBoxOk.

// ECString supplies the VC8 standard wide-string definition.

extern CClientExoApp *g_clientExoApp;

namespace GUI
{
// FUNCTION: 0x004B2C00
void __stdcall ShowDialogBoxOk(unsigned int param_1)
{
    PopupData popup;
    popup.first.SetStringId(param_1);
    *(volatile char *)&popup.pad138 = 0;
    popup.locs28[0].SetStringId(0x4f76b);
    ((ECBase::ECString &)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (gui != 0)
    {
        gui->ShowPopup(&popup);
    }
}
} // namespace GUI

// From src/GUI/0x005108E0_GUI_InstallScaleformAllocators.cpp
// Candidate for 0x005108E0 GUI::InstallScaleformAllocators. Check: python
// tools/daocheck.py <this file>

namespace GMemory
{
void __stdcall SetAllocator(void *allocator);
void __stdcall SetDebugAllocator(void *allocator);
void __stdcall SetSystemAllocator(void *allocator);
} // namespace GMemory

namespace GUI
{
extern int g_scaleformAllocator;
extern int g_scaleformDebugAllocator;

// FUNCTION: 0x005108E0
void __cdecl InstallScaleformAllocators()
{
    GMemory::SetAllocator(&g_scaleformAllocator);
    GMemory::SetSystemAllocator(&g_scaleformAllocator);
    GMemory::SetDebugAllocator(&g_scaleformDebugAllocator);
}
} // namespace GUI

// From src/GUI/0x00523170_GUI_ReplaceExtension.cpp
namespace GUI
{
// FUNCTION: 0x00523170
ECBase::ECString __stdcall ReplaceExtension(const ECBase::ECString &path, const ECBase::ECString &ext)
{
    ECBase::ECString result(path);
    result = result.Left(result.length() - 4);
    result.append(ext);
    return result;
}
} // namespace GUI

// From src/GUI/0x00526430_GUI_RegisterMessageFactories.cpp
// Candidate for 0x00526430 GUI::RegisterMessageFactories.

namespace GUI
{
class PrintToConsoleMessage;
class PrintToLogMessage;
class PrintToLogWindowMessage;
class RunConsoleCommandMessage;
class RunClientScriptMessage;
class RunScriptMessage;
class SetCursorMessage;
} // namespace GUI

template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const ECBase::ECString &name);
template <> void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const ECBase::ECString &name);

namespace GUI
{

// FUNCTION: 0x00526430
void RegisterMessageFactories()
{
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToConsoleMessage>(L"PrintToConsoleMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogMessage>(L"PrintToLogMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogWindowMessage>(L"PrintToLogWindowMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunConsoleCommandMessage>(L"RunConsoleCommandMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunClientScriptMessage>(L"RunClientScriptMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunScriptMessage>(L"RunScriptMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<SetCursorMessage>(L"SetCursorMessage");
    }
}

} // namespace GUI

// From src/GUI/0x0060CA10_GUI_WorldToMapPosition.cpp
extern CClientExoApp *g_clientExoApp;

namespace GUI
{

// FUNCTION: 0x0060CA10
float *__stdcall WorldToMapPosition(float *out, float x, float y)
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    float a = area->minimapLeft.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float b = area->minimapTop.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float c = area->minimapRight.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float d = area->minimapBottom.Get();
    area = g_clientExoApp->GetControlledCreatureArea();
    float e = area->mapPixelsX;
    area = g_clientExoApp->GetControlledCreatureArea();
    float t = (x - a) / (c - a);
    float *o = out;
    o[0] = t * e;
    float t2 = (y - b) / (d - b);
    o[1] = t2 * area->mapPixelsY;
    o[2] = 0.0f;
    return o;
}

} // namespace GUI

// From src/GUI/0x007294F0_GUI_IntToStaticString.cpp
// FUNCTION: 0x007294F0
namespace GUI
{
void *__stdcall IntToStaticString(int unused, int value)
{
    static ECBase::ECString s_buffer;
    ((ECBase::ECString *)&s_buffer)->IntToWide(value);
    return &s_buffer;
}
} // namespace GUI

#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "VfxManager.h"
#include "CCVisualEffect.h"
#include "CCCreature.h"
#include "CAppearance.h"
#include "CRules.h"
#include "Graphics/IRenderableNode.h"
extern CRules *g_rules;
namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *, GraphicsStructures::Object *, CCCreature *);
}
static __forceinline GraphicsStructures::Object *GetEffectObject(CCVisualEffect *effect)
{
    return static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(effect->CCObject::GetModelObject()));
}
template <> void std::vector<CCVisualEffect *>::resize(unsigned int);

// FUNCTION: 0x007B8950
void GUI::CopyEquipmentToPaperCreature(GraphicsStructures::Object *src, GraphicsStructures::Object *prev,
                                       CCCreature *creature)
{
    if (src && prev && creature)
    {
        ECBase::ECDynArray<CCVisualEffect *> effects(0);
        VfxManager::Get()->CollectEffectsOfObject(src->slot15(), &effects);
        if (effects.size() > 0)
        {
            C2DASource *table = g_rules->gdaStore->FindTable(8);
            if (table)
            {
                ECBase::ECDynArray<unsigned> ids(0);
                unsigned hash = ECBase::ECString(L"ShowInPaperdoll").ToLowerAscii().Crc32();
                for (unsigned i = 0; i < effects.size(); ++i)
                {
                    unsigned char flag;
                    unsigned rowId = effects[i]->row;
                    if (table->GetBoolByRowId(rowId, hash, &flag) && flag)
                    {
                        CCVisualEffect *fx = *static_cast<CCVisualEffect **>(effects.At(i));
                        unsigned id = fx->row;
                        ids.push_back(id);
                    }
                }
                if (creature->appearance->appearanceType == 0x1c)
                {
                    ids.push_back(10);
                }
                if (ids.size() > 0)
                {
                    int obj = creature->CGameObject_data.Get();
                    VfxManager::Get()->DuplicateAttachedEffects(src, prev, obj, &ids);
                    effects.resize(0);
                    VfxManager::Get()->CollectEffectsOfObject(prev->slot15(), &effects);
                    for (unsigned i = 0; i < effects.size(); ++i)
                    {
                        if (effects[i]->CCObject::GetModelObject())
                        {
                            CCVisualEffect **p = i < effects.size() ? effects.RawFirst() + i
                                                                    : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                            Graphics::IBaseObject *model =
                                static_cast<Graphics::IBaseObject *>((*p)->CCObject::GetModelObject());
                            model->SetFlagBits(0x3020);
                            for (unsigned j = 0;; ++j)
                            {
                                p = i < effects.size() ? &effects.ElementAt(i)
                                                       : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                                if (j >= GetEffectObject(*p)->emitters.size())
                                    break;
                                p = i < effects.size() ? effects.RawFirst() + i
                                                       : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                                GraphicsStructures::ObjectNodeEmitter *emitter = GetEffectObject(*p)->emitters[j];
                                if (emitter->emitType == 1)
                                {
                                    if (emitter->vf2C())
                                    {
                                        Graphics::IRenderableNode *node = emitter->vf2C();
                                        unsigned flags = node->flags;
                                        node->flags = flags | 0x200;
                                        if (node->flags != flags)
                                            node->SyncUmbraProperties(flags);
                                    }
                                }
                                else
                                    emitter->Update(true, 2.0f);
                            }
                        }
                    }
                }
            }
        }
    }
}
