#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ScriptVariableKey.h"
#include "Stub.h"
#include "CClientExoApp.h"
#include "CGameEffect.h"
#include "CCModule.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "GameModeController.h"
#include "Resources.h" // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include "Gff4/ImageView.h"    // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include "ScriptArray.h"
#include "GameModeCutsceneData.h"
#include "CommandPool.h" // verified class header (tools/adopt.py)

class GameObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual int vf1c();
    int pad[4];
    unsigned char type;
};

#undef GetObject

class CCCombatData
{
  public:
    void StoreImpactEffect(CGameEffect *effect);
};

class CCObject
{
  public:
    int GetCurrentCommand();
};

class CCCreature : public CCObject
{
  public:
    int *GetMainHandAttackRecord();
    int *GetOffHandAttackRecord();
    int pad0[0xc60 / 4];
    CCCombatData *combatData;
};

class CCParty
{
  public:
    void SetApprovalEnabled(int obj, bool enabled);
};

class WorldMap
{
  public:
    void ForScript_SetWorldMapSecondary(void *object);
};

class ArmyControl
{
  public:
    void ForScript_SetPlotActionState(int, int);
};

void __cdecl _invalid_parameter_noinfo();

extern CVirtualMachine *g_pVirtualMachine;

class CCItem
{
  public:
    int pad0[0x4bc / 4];
    Stub runeSlots;
    void SetMaterialType(int type);
};

extern CClientExoApp *g_clientExoApp;

__forceinline bool ContainsRune(ECBase::ECDynArray<unsigned int> *a, unsigned int count, unsigned int i)
{
    for (; i < count; ++i)
    {
        if ((*a)[i] != 0xffffffff)
            return true;
    }
    return false;
}

// Keep the SDK declarations distinct from the compiler intrinsics.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
// StructReader carries older declarations of these shared types.

// out of line in the exe (0x00A2DAB0, 0x005C1770)
template <> void *ECBase::ECDynArray<ECBase::PoolString *>::At(unsigned int n);
template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int n);

extern CVirtualMachine *g_pVirtualMachine;
extern CClientExoApp *g_clientExoApp;
extern int DAT_00AF046C;

struct EngineStructure
{
    int unk0;
    CDataArrays *arrays;
};

// From src/Scripting/0x00656A50_ScriptCommand_SETLOCALOBJECT.cpp
// FUNCTION: 0x00656A50
int ScriptCommand::SETLOCALOBJECT(int, int)
{
    struct
    {
        wchar_t keyStorage[4];
        ECBase::ECString name;
    } locals;
    ECBase::ECString &name = locals.name;
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    GameObject *obj = (GameObject *)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->type == 4)
        {
            int r = obj->vf08();
            backend = (ScriptVariableTable *)(r + 0x260);
        }
        else if (obj->type == 3)
        {
            int r = obj->vf1c();
            backend = (ScriptVariableTable *)(r + 0x394);
        }
        else
        {
            if (obj->vf18() == 0)
                backend = 0;
            else
            {
                int r = obj->vf18();
                backend = (ScriptVariableTable *)(r + 0x2e0);
            }
        }
        if (backend != 0)
        {
            ScriptVariableKey &key = *(ScriptVariableKey *)locals.keyStorage;
            key.ScriptVariableKey_wstring(((Stub *)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalObject(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x0065DE40_ScriptCommand_SETATTACKRESULT.cpp
// FUNCTION: 0x0065DE40
int ScriptCommand::SETATTACKRESULT(int, int)
{
    int creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return -639;
    int resultMain = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultMain) == 0)
        return -639;
    CGameEffect *effectMain = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&effectMain) == 0)
        return -639;
    int resultOff = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultOff) == 0)
        return -639;
    CGameEffect *effectOff = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&effectOff) == 0)
        return -639;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        int cmd = creature->GetCurrentCommand();
        int obj = 0;
        CDataArrays *array = 0;
        if (cmd != 0 && (array = *(CDataArrays **)(cmd + 4), (obj = array->GetObject(0)) != -1))
        {
            int *rec = creature->GetMainHandAttackRecord();
            rec[1] = obj;
            rec[0] = resultMain;
            if (resultMain != 3 && effectMain != 0 && effectMain->effectType != 0)
            {
                int id = effectMain->id;
                rec[2] = id;
                CGameEffect *e = new CGameEffect(*effectMain);
                creature->combatData->StoreImpactEffect(e);
            }
            rec = creature->GetOffHandAttackRecord();
            rec[1] = obj;
            rec[0] = resultOff;
            if (resultOff != 3 && effectOff != 0 && effectOff->effectType != 0)
            {
                int id = effectOff->id;
                rec[2] = id;
                CGameEffect *e = new CGameEffect(*effectOff);
                creature->combatData->StoreImpactEffect(e);
            }
        }
    }
    if (effectMain != 0)
        delete effectMain;
    if (effectOff != 0)
        delete effectOff;
    return 0;
}

// From src/Scripting/0x006611F0_ScriptCommand_SETFOLLOWERAPPROVALENABLED.cpp
// FUNCTION: 0x006611F0
int ScriptCommand::SETFOLLOWERAPPROVALENABLED(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetApprovalEnabled(obj, flag != 0);
    return 0;
}

// From src/Scripting/0x00664F90_ScriptCommand_SETWORLDMAPSECONDARY.cpp
// FUNCTION: 0x00664F90
int ScriptCommand::SETWORLDMAPSECONDARY(int, int)
{
    void *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    WorldMap *worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap != 0)
    {
        worldMap->ForScript_SetWorldMapSecondary(obj);
    }
    return 0;
}

// From src/Scripting/0x00665980_ScriptCommand_SETPLOTACTIONSTATE.cpp
// FUNCTION: 0x00665980
int ScriptCommand::SETPLOTACTIONSTATE(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCModule *m = g_clientExoApp->GetModule();
    if (m->armyControl != 0)
        m->armyControl->ForScript_SetPlotActionState(a, b);
    return 0;
}

// From src/Scripting/0x00669F90_ScriptCommand_SETITEMMATERIALTYPE.cpp
// FUNCTION: 0x00669F90
int ScriptCommand::SETITEMMATERIALTYPE(int, int)
{
    unsigned int i = 0;
    int obj = -1;
    int mat = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mat) == 0)
        return -639;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    ECBase::ECDynArray<unsigned int> *a = (ECBase::ECDynArray<unsigned int> *)item->runeSlots.GetAddress_0xC();
    if (ContainsRune(a, a->size(), i))
        return 0;
    item->SetMaterialType(mat);
    return 0;
}

// From src/Scripting/0x0066D230_ScriptCommand_LOADCUTSCENE.cpp
// FUNCTION: 0x0066D230
int ScriptCommand::LOADCUTSCENE(int, int)
{
    ECBase::ECString name;
    int args[3];
    args[2] = -1;
    args[1] = 1;
    ScriptArray *arrays[2];
    arrays[0] = 0;
    arrays[1] = 0;
    args[0] = 0;
    int buf[6];
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    ECBase::ECString copy(name);
    if (g_pVirtualMachine->StackPopObject(&args[2]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopArray(&arrays[0]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopArray(&arrays[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;

    Resources res = Resources::Find(&copy, DAT_00AF046C);
    if (res.resource == 0)
        return 0;
    {
        int size = res.Size();
        Gff4::StructReader *reader = (Gff4::StructReader *)buf;
        reader->image = (Gff4::ImageHeader *)res.Data();
        reader->imageSize = size;
        if ((unsigned char)reader->HasGff4Header())
        {
            if (*((char *)EclipseGame::Get() + 0x208) != 0)
            {
                Gff4::ImageView *view = (Gff4::ImageView *)buf;
                Gff4::StructReader *root = (Gff4::StructReader *)((char *)buf + 8);
                view->GetRootStructReader(root);
                void *dflt = 0;
                const wchar_t *s = (const wchar_t *)root->ReadStringById(0x1389, &dflt);
                ECBase::ECString text(s);
                if (!text.empty())
                    g_pVirtualMachine->RunScript(&text, -1, 0, -1);
            }
            else
            {
                GameModeCutsceneData *cd = (GameModeCutsceneData *)GameModeCutsceneData::Create(&copy);
                if (cd != 0)
                {
                    (*(GameModeController **)((char *)g_clientExoApp + 0x114))->SetGameMode(5, 1, cd);
                    unsigned int n = arrays[0]->Size();
                    ScriptArray::StringArray *strs = arrays[0]->GetStringVector();
                    ScriptArray::ObjectArray *objs = arrays[1]->GetObjectVector();
                    for (unsigned int i = 0; i < n; ++i)
                    {
                        ECBase::ECString s(**(ECBase::PoolString **)strs->At(i));
                        int id = *(int *)objs->At(i);
                        CutscenePlayer *player = cd->player4;
                        player->BindObjectIdToActorByTag(s, id, true);
                    }
                }
            }
            delete arrays[0];
            delete arrays[1];
        }
    }

    return 0;
}

// From src/Scripting/0x0066EDB0_ScriptCommand_GETCOMMANDFLOAT.cpp
// FUNCTION: 0x0066EDB0
int ScriptCommand::GETCOMMANDFLOAT(int, int)
{
    float result = 0.0f;
    EngineStructure *obj = 0;
    int index = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)(int *)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    if (obj != 0)
        result = obj->arrays->GetFloat(index);
    if (g_pVirtualMachine->StackPushFloat(result) == 0)
        return -638;
    ((CommandPool *)(this))->ReleaseCommand(&obj);
    return 0;
}
