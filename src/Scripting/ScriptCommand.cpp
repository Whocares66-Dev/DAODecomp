#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Command.h"
#include "CommandPool.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CSCommandHandler.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "SmartData/Attribute.h"
#include "DetachRuneFromItemMessage.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "Stub.h"
#include "CGameObject.h"
#include <new>
#include "ItemMove.h"
#include "GameModeDialogData.h"
#include "CCParty.h"
#include "CRules.h"
#include <LocString.h>
#include "ResRef.h"
#include "CDataArrays.h"
#include "CScriptLocation.h"
#include "Math/Vector4f.h"
#include "CCObject.h"
#include "CCModule.h"
#include "Console/Console.h"
#include "OnlineFeatures.h"
#include "CClientOptions.h"
#include "CCItem.h"
#include "CScriptEvent.h"
#include "CResRef.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "GameModeController.h"
#include "PlotManager.h"
#include "PartyTacticEntry.h"
#include "PartyTactics.h"
#include "FloatyLayer.h"
#include "Journal.h"
#include "MapLocation.h"
#include "SaveGame.h"
#include "CGameEffect.h"
#include "ThreatTable.h"
#include "CCCombatData.h"
#include "Store.h"
#include "CAppearance.h"
#include "Pathfinding/World.h"
#include "MovementParameters.h"
#include "MovementPath.h"
#include "Math/Vector3.h"
#include <xmmintrin.h>
#include "ECMemory/ECMemory.h"
#include "CCSoundObject.h"
#include "EffectList.h"
#include "CCWayPoint.h"
#include "CCPlaceable.h"
#include "SaveGameMessage.h"
#include "MessageRegistry.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIPaperdoll.h"
#include "IGUISystem.h"
#include "SetFullScreenGUIMessage.h"
#include "C2DASource.h"
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICharacterRecord.h"
#include "CCPlayer.h"
#include "EC/ChunkManager.h"
#include "MapObject.h"
#include "Equipment.h"
#include "ItemPossessor.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "ScriptStackValue.h"
#include "SoundManager.h"
#include "MusicController.h"
#include "Inventory.h"
#include "Money.h"
#include "Backpack.h"
#include "MeleeRings.h"
#include "ThreatEntry.h"
#include "Geometry.h"
#include "EffectMatcherVector.h"
#include "EffectsHolder.h"
#include "ItemIteratorHandle.h"
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "ItemIteratorImpl.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ScriptArray.h"
#include "CCAreaOfEffectObject.h"
#include "AnimBase.h"
#include "IniFile.h"
#include "ListItemLocation.h"
#include <math.h>
#include <stdlib.h>
#include "BuyDownloadMessage.h"
#include "AddInsManager.h"
#include "ContentManager.h"
#include "GUI/GUIGeneralScoreboard.h"
#include "Notifications.h"
#include "WorldMap.h"

template<> void* ECBase::ECDynArray<unsigned int>::At(unsigned int n);
template<> void* ECBase::ECDynArray<float*>::At(unsigned int index);
template<> void std::vector<int>::push_back(const int& value);
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
template<> void std::vector<unsigned int>::resize(size_type newSize);
template<> std::vector<void*>::size_type std::vector<void*>::size() const;

namespace Geometry {
char InCone2D(const Math::Vector4f*, float, const Math::Vector4f*, const Math::Vector4f*, float, float);
}

extern unsigned char DAT_00B593FC;
extern unsigned char DAT_00B59400;
extern unsigned char DAT_00B59403;
extern float g_lineOfSightEyeHeight;
extern int g_invalidTeamId;

extern CClientOptions* g_ClientOptions;
extern CRules* g_rules;

class CreatureProperties
{
public:
    int ForScript_GetCreaturePropertyType(int prop);
};

__forceinline ScriptVariableTable* TableAt(int base, int offset)
{
    return (ScriptVariableTable*)(base + offset);
}

static __forceinline ResRef CopyResRef(const void* p)
{
    return *reinterpret_cast<const ResRef*>(p);
}

class CCCreatureStats {
public:
    int ForScript_CanUseConditionedAbility(int a, int b, int c);
};

void __cdecl SetFacing(CCObject* object, Vector3* facing);




// These address getters are out of line in the three inventory commands.
template<> inline __declspec(noinline)
Inventory** SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}
template<> inline __declspec(noinline)
Backpack** SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}
template<> inline __declspec(noinline)
Money** SmartData::Attribute<Money*, SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &value;
}

// From src/Scripting/0x0064E990_ScriptCommand_CONSOLECOMMAND.cpp
// FUNCTION: 0x0064E990
int ScriptCommand::CONSOLECOMMAND(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    Console::Console* c = (Console::Console*)Console::Console::Get();
    b = c->ExecuteCommand(a, false);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}

// FUNCTION: 0x006503F0
int ScriptCommand::SUBSTRING(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    int pos;
    int count;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&count) == 0)
        return -639;
    dst = src.CheckedSubstring(pos, count);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00651CF0_ScriptCommand_GetHasAchievement.cpp
// FUNCTION: 0x00651CF0
int ScriptCommand::GetHasAchievement(int cmd, int argc)
{
    bool found = false;
    ECBase::ECString name;
    int idx;
    if (cmd == 0x275) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
        if (EclipseGame::Get() != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(name) != 0)
                found = true;
        }
    } else if (cmd == 0x25b) {
        if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
            return -639;
        if (EclipseGame::Get() != 0) {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(idx) != 0)
                found = true;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(found) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00652050_ScriptCommand_GETSTAT.cpp
// FUNCTION: 0x00652050
int ScriptCommand::GETSTAT(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
    {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
    {
        return -639;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_GetOnlineStatistic(s, v);
    }
    if (g_pVirtualMachine->StackPushFloat(0.0f) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00652170_ScriptCommand_SENDTELEMTRY.cpp
// FUNCTION: 0x00652170
int ScriptCommand::SENDTELEMTRY(int, int)
{
    ECBase::ECString s;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (EclipseGame::Get() != 0)
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, &s, 0);
    return 0;
}

// From src/Scripting/0x00654CE0_ScriptCommand_GETGRAPHICSDETAILLEVEL.cpp
// FUNCTION: 0x00654CE0
int ScriptCommand::GETGRAPHICSDETAILLEVEL(int, int)
{
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00654F30_ScriptCommand_REMOVEITEMSUBITEM.cpp
// FUNCTION: 0x00654F30
int ScriptCommand::REMOVEITEMSUBITEM(int, int)
{
    int itemId;
    int rune;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rune) == 0)
        return -639;
    CCItem* item = (CCItem*)((CClientExoApp*)g_clientExoApp)->GetItemById(itemId);
    if (item != 0) {
        DetachRuneFromItemMessage msg;
        msg.slotIndex = rune;
        item->HandleMessage_DetachRuneFromItemMessage(&msg);
    }
    return 0;
}

// From src/Scripting/0x006556B0_ScriptCommand_SETFACINGPOSITION.cpp
// FUNCTION: 0x006556B0
int ScriptCommand::SETFACINGPOSITION(int, int)
{
    int id;
    Math::Vector4f tmp;
    Math::Vector4f diff;
    Math::Vector4f pos;
    CGameObject* obj;
    Vector3* n;

    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    diff.x = 0.0;
    diff.y = 0.0;
    diff.z = 0.0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    obj = g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    if (obj->vf18() == 0)
        return 0;
    obj = reinterpret_cast<CGameObject*>(obj->vf18());
    if (obj == 0)
        return 0;
    if (obj->vf18() == 0)
        return 0;
    *(__m128*)&diff = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&reinterpret_cast<CCObject*>(obj)->position);
    n = Vector3::Normalized(reinterpret_cast<Vector3*>(&tmp), reinterpret_cast<const Vector3*>(&diff));
    *(__m128*)&diff = *(__m128*)n;
    SetFacing(reinterpret_cast<CCObject*>(obj), reinterpret_cast<Vector3*>(&diff));
    return 0;
}

// From src/Scripting/0x00655790_ScriptCommand_SETFACINGOBJECT.cpp
// FUNCTION: 0x00655790
int ScriptCommand::SETFACINGOBJECT(int, int argc)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    int id1;
    int id2;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -639;
    flag = 1;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    CGameObject* a = g_clientExoApp->GetGameObjectById(id1);
    CGameObject* b = g_clientExoApp->GetGameObjectById(id2);
    if (a != 0 && a->vf18() != 0 && b != 0 && b->vf18() != 0) {
        CCObject* self = (CCObject*)a->vf18();
        CCObject* other = (CCObject*)b->vf18();
        if (self != 0 && self->vf18() != 0 && other != 0 && other->vf18() != 0) {
            __m128 d = _mm_sub_ps(_mm_load_ps(&other->position.x), _mm_load_ps(&self->position.x));
            _mm_store_ps(&v.x, d);
            Math::Vector4f tmp;
            Vector3* n = Vector3::Normalized(reinterpret_cast<Vector3*>(&tmp), reinterpret_cast<const Vector3*>(&v));
            _mm_store_ps(&v.x, _mm_load_ps(&n->x));
            if (flag == 0) {
                tmp.x = -v.x;
                tmp.y = -v.y;
                tmp.z = -v.z;
                _mm_store_ps(&v.x, _mm_load_ps(&tmp.x));
            }

            SetFacing(self, reinterpret_cast<Vector3*>(&v));
        }
    }
    return 0;
}

// From src/Scripting/0x00655910_ScriptCommand_GETANGLEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655910
int ScriptCommand::GETANGLEBETWEENOBJECTS(int, int)
{
    int a;
    int b;
    float angle;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCObject* p1 = g_clientExoApp->GetObjectById(a);
    CCObject* p2 = g_clientExoApp->GetObjectById(b);
    angle = 0.0f;
    if (p1 != 0 && p2 != 0) {

        struct { Math::Vector4f pa; Math::Vector4f pb; Math::Vector4f dir; } pair;

        pair.pa.x = p1->position.x;
        pair.pa.y = p1->position.y;
        pair.pa.z = p1->position.z;
        pair.pb.x = p2->position.x;
        pair.pb.y = p2->position.y;
        pair.pb.z = p2->position.z;
        *(__m128*)&pair.pb = _mm_sub_ps(*(__m128*)&pair.pa, *(__m128*)&pair.pb);
        pair.dir.x = p1->orientation.x;
        pair.dir.y = p1->orientation.y;
        pair.dir.z = p1->orientation.z;
        Vector3::Normalized(reinterpret_cast<Vector3*>(&pair.pa), reinterpret_cast<const Vector3*>(&pair.pb));
        angle = Vector3::SignedAngleBetween(&pair.dir, &pair.pa) + 180.0;
    }
    return g_pVirtualMachine->StackPushFloat(angle) ? 0 : -638;
}

// From src/Scripting/0x00655FA0_ScriptCommand_GETLOCALINT.cpp
// FUNCTION: 0x00655FA0
int ScriptCommand::GETLOCALINT(int, int)
{
    unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;

    ScriptVariableTable* backend = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->objectType == 4) {
            int base = obj->vf08();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->objectType == 3) {
            int base = obj->vf1C();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf18() != 0) {
                int base = obj->vf18();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
    }

    int value = 0;
    if (backend != 0) {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalInt(&key);
    }

    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00656120_ScriptCommand_SETLOCALINT.cpp
// FUNCTION: 0x00656120
int ScriptCommand::SETLOCALINT(int, int)
{
    ECBase::ECString name;
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&name) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0) {
        return -639;
    }
    CGameObject* go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        ScriptVariableTable* b = 0;
        if (go->objectType == 4) {
            char* p = (char*)go->vf08();
            b = (ScriptVariableTable*)(p + 0x260);
        } else if (go->objectType == 3) {
            char* p = (char*)go->vf1C();
            b = (ScriptVariableTable*)(p + 0x394);
        } else if (go->vf18() != 0) {
            char* p = (char*)go->vf18();
            b = (ScriptVariableTable*)(p + 0x2e0);
        }
        if (b != 0) {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey& key = *reinterpret_cast<ScriptVariableKey*>(keyStorage);
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            b->ForScript_SetLocalInt(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656750_ScriptCommand_SETLOCALSTRING.cpp
// FUNCTION: 0x00656750
int ScriptCommand::SETLOCALSTRING(int, int)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int id;
    struct {
        ScriptVariableNames* table;
        unsigned mode;
    } keyStorage;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&value) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            backend = TableAt(obj->vf08(), 0x260);
        } else if (obj->objectType == 3) {
            backend = TableAt(obj->vf1C(), 0x394);
        } else {
            if (obj->vf18() == 0)
                return 0;
            backend = TableAt(obj->vf18(), 0x2e0);
        }
        if (backend != 0) {

            reinterpret_cast<ScriptVariableKey*>(&keyStorage)
                ->ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalString((const ScriptVariableKey*)&keyStorage, &value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656EF0_ScriptCommand_GETLOCALPLAYER.cpp
// FUNCTION: 0x00656EF0
int ScriptCommand::GETLOCALPLAYER(int, int)
{
    int id;
    unsigned int keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned int)];
    ScriptVariableKey* key = reinterpret_cast<ScriptVariableKey*>(keyStorage);
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    ScriptVariableTable* backend = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj) {
        if (obj->objectType == 4) backend = TableAt(obj->vf08(), 0x260);
        else if (obj->objectType == 3) backend = TableAt(obj->vf1C(), 0x394);
        else if (obj->vf18()) backend = TableAt(obj->vf18(), 0x2e0);
    }
    unsigned int result = 0xffffffff;
    if (backend != 0) {
        key->ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
        result = backend->ForScript_GetLocalPlayer(key);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(5, (void*)result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006571F0_ScriptCommand_GETLOCALEVENT.cpp
// FUNCTION: 0x006571F0
int ScriptCommand::GETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    CScriptEvent* b = 0;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* sb = 0;
        if (obj->objectType == 4) {
            unsigned int p = (unsigned int)obj->vf08();
            sb = (ScriptVariableTable*)(p + 0x260);
        } else if (obj->objectType == 3) {
            unsigned int p = (unsigned int)obj->vf1C();
            sb = (ScriptVariableTable*)(p + 0x394);
        } else {
            if (obj->vf18() != 0) {
                unsigned int p = (unsigned int)obj->vf18();
                sb = (ScriptVariableTable*)(p + 0x2e0);
            }
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEvent(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void*)(int)b) == 0)
        return -638;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x00657380_ScriptCommand_SETLOCALEVENT.cpp
// FUNCTION: 0x00657380
int ScriptCommand::SETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    CScriptEvent* st;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&st) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* backend;
        if (obj->objectType == 4) {
            int base = obj->vf08();
            backend = (ScriptVariableTable*)(base + 0x260);
        } else if (obj->objectType == 3) {
            int base = obj->vf1C();
            backend = (ScriptVariableTable*)(base + 0x394);
        } else {
            if (obj->vf18() == 0) {
                backend = 0;
            } else {
                int base = obj->vf18();
                backend = (ScriptVariableTable*)(base + 0x2e0);
            }
        }
        if (backend != 0) {
            unsigned int keyStorage[2];
            ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
            key.ScriptVariableKey_wstring(((Stub*)g_pVirtualMachine)->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEvent(&key, (CScriptEvent*)(const CScriptEvent*)st, 0, true);
        }
    }
    if (st != 0) {
        delete st;
    }
    return 0;
}

// From src/Scripting/0x00657670_ScriptCommand_GETLOCALEFFECT.cpp
// FUNCTION: 0x00657670
int ScriptCommand::GETLOCALEFFECT(int, int)
{
    ECBase::ECString name;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey& key = *(ScriptVariableKey*)keyStorage;
    CGameEffect* b = 0;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        ScriptVariableTable* sb = 0;
        if (obj->objectType == 4) {
            unsigned int p = (unsigned int)obj->vf08();
            sb = (ScriptVariableTable*)(p + 0x260);
        } else if (obj->objectType == 3) {
            unsigned int p = (unsigned int)obj->vf1C();
            sb = (ScriptVariableTable*)(p + 0x394);
        } else {
            if (obj->vf18() != 0) {
                unsigned int p = (unsigned int)obj->vf18();
                sb = (ScriptVariableTable*)(p + 0x2e0);
            }
        }
        if (sb != 0) {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEffect(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, (void*)(int)b) == 0)
        return -638;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x006580D0_ScriptCommand_EVENT.cpp
// FUNCTION: 0x006580D0
int ScriptCommand::EVENT(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CScriptEvent* ev = new CScriptEvent();
    ev->type = value;
    ev->creator = this->selfId;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void*)(int)ev) == 0)
        return -638;
    delete ev;
    return 0;
}

// From src/Scripting/0x00658210_ScriptCommand_GETCURRENTEVENT.cpp
// FUNCTION: 0x00658210
int ScriptCommand::GETCURRENTEVENT(int, int)
{
    int target = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(selfId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* p = (CCObject*)obj->vf18();
            if (p != 0)
                target = (int)p->currentScriptEvent;
        }
        else if (obj->objectType == 4) {
            CCArea* p = (CCArea*)obj->vf08();
            if (p != 0)
                target = (int)p->currentEvent;
        }
        else if (obj->objectType == 3) {
            CCModule* p = (CCModule*)obj->vf1C();
            if (p != 0)
                target = (int)p->currentEvent;
        }
    }
    return g_pVirtualMachine->StackPushEngineStructure(0, (void*)target) != 0 ? 0 : -638;
}

// From src/Scripting/0x006583F0_ScriptCommand_SETEVENTTYPE.cpp
// FUNCTION: 0x006583F0
int ScriptCommand::SETEVENTTYPE(int, int)
{
    CScriptEvent* obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (obj != 0)
        obj->type = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void *)(int)obj) == 0)
        return -638;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658AA0_ScriptCommand_SETEVENTSCRIPT.cpp
// FUNCTION: 0x00658AA0
int ScriptCommand::SETEVENTSCRIPT(int, int)
{
    struct ObjectId { int value; ObjectId() {} };
    ObjectId id;
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopObject(&id.value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return -639;
    ECBase::ECString script(resource);
    script = script.Left(script.find(L'.', 0));
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id.value);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* p = (CCObject*)obj->vf18();
            p->eventScriptName = script;
            p->eventScriptSet = 1;
        } else {
            if (obj->objectType == 4) {
                CCArea* p = (CCArea*)obj->vf08();
                p->eventScriptName = script;
            } else if (obj->objectType == 3) {
                CCModule* p = (CCModule*)obj->vf1C();
                p->eventScriptName = script;
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00659030_ScriptCommand_GETEVENTTARGET.cpp
// FUNCTION: 0x00659030
int ScriptCommand::GETEVENTTARGET(int, int)
{
    CScriptEvent* s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&s) == 0)
        return -639;
    int id = s->target;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return -638;
    if (s != 0)
        delete s;
    return 0;
}

// From src/Scripting/0x006593C0_ScriptCommand_ISOBJECTVALID.cpp
// FUNCTION: 0x006593C0
int ScriptCommand::ISOBJECTVALID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        if (obj->vf18() != 0)
            value = obj->vf18() != 0;
        else if (obj->objectType == 4)
            value = obj->vf08() != 0;
        else if (obj->objectType == 3)
            value = obj->vf1C() != 0;
        else if (obj->objectType == 0x13)
            value = ((void* (__thiscall*)(CGameObject*))(*(void***)obj)[18])(obj) != 0;
        else if (obj->objectType == 0x11)
            value = ((void* (__thiscall*)(CGameObject*))(*(void***)obj)[19])(obj) != 0;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// FUNCTION: 0x006594E0
int ScriptCommand::GETRESREF(int, int)
{
    ECBase::ECString result;
    int objId;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            result = *reinterpret_cast<ECBase::ECString*>(obj->vf18() + 0x1cc);
        } else {
            if (obj->objectType == 4) {
                char* p = reinterpret_cast<char*>(obj->vf08()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            } else if (obj->objectType == 3) {
                char* p = reinterpret_cast<char*>(obj->vf1C()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006596A0_ScriptCommand_GETTAG.cpp
// FUNCTION: 0x006596A0
int ScriptCommand::GETTAG(int, int)
{
    int id;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        const ECBase::ECString* p;
        if (obj->vf18() != 0) {
            p = &((CCObject*)obj->vf18())->tagText;
        }
        else if (obj->objectType == 4) {
            p = &((CCArea*)obj->vf08())->tag;
        }
        else if (obj->objectType == 3) {
            p = &((CCModule*)obj->vf1C())->unk24C;
        }
        else if (obj->objectType == 0x11) {
            MapLocation* h = ((MapLocation* (__thiscall*)(CGameObject*))(*(void***)obj)[19])(obj);
            p = h->tag.Get();
        }
        else
            goto push;
        s = *p;
    }
push:
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}

struct CResRefPlace {};
__forceinline void* __cdecl operator new(size_t, void* p, CResRefPlace) throw() { return p; }

// From src/Scripting/0x006598D0_ScriptCommand_CREATEPOOL.cpp
// FUNCTION: 0x006598D0
int ScriptCommand::CREATEPOOL(int, int)
{
    struct {
        char pad[3];
        char name[0x41];
        ECBase::ECString s;
    } locals;
    bool created = false;
    if (g_pVirtualMachine->StackPopResource(&locals.s) == 0)
        return -639;
    int size = 0;
    if (g_pVirtualMachine->StackPopInteger(&size) == 0)
        return -639;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        new (locals.name, CResRefPlace()) CResRef(locals.s);
        created = area->CreatePool((ResRef*)locals.name, size);
    }
    if (g_pVirtualMachine->StackPushInteger(created) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006599E0_ScriptCommand_DESTROYOBJECT.cpp
// FUNCTION: 0x006599E0
int ScriptCommand::DESTROYOBJECT(int, int)
{
    int obj;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return -639;
    CCObject* p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
        p->ForScript_DestroyObject(val);
    return 0;
}

// From src/Scripting/0x00659A50_ScriptCommand_ISDESTROYABLE.cpp
// FUNCTION: 0x00659A50
int ScriptCommand::ISDESTROYABLE(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    unsigned char flag = 0;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        flag = o->destroyable;
    return g_pVirtualMachine->StackPushInteger(flag) != 0 ? 0 : -638;
}

// From src/Scripting/0x00659AB0_ScriptCommand_SETDESTROYABLE.cpp
// FUNCTION: 0x00659AB0
int ScriptCommand::SETDESTROYABLE(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->destroyable = flag != 0;
    return 0;
}

// From src/Scripting/0x00659B10_ScriptCommand_ISPLOT.cpp
// FUNCTION: 0x00659B10
int ScriptCommand::ISPLOT(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    unsigned char b = 0;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        b = o->plot;
    return g_pVirtualMachine->StackPushInteger((int)b) ? 0 : -638;
}

// From src/Scripting/0x00659E40_ScriptCommand_SETAILEVEL.cpp
// FUNCTION: 0x00659E40
int ScriptCommand::SETAILEVEL(int, int)
{
    int objId;
    int level;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        if (level == -1) {
            obj->aiLevelLock = 0;
            obj->UpdateAILevel();
            return 0;
        }
        g_clientExoApp->aiMaster->ForScript_SetAILevel(obj, level);
        obj->aiLevelLock = 1;
    }
    return 0;
}

// From src/Scripting/0x00659EE0_ScriptCommand_UPDATETHREATTABLE.cpp
// FUNCTION: 0x00659EE0
int ScriptCommand::UPDATETHREATTABLE(int, int)
{
    int a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int c = -1;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return -639;
    float b = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&b) == 0)
        return -639;
    CCCreature* cr = g_clientExoApp->GetCreatureById(a);
    if (cr != 0) {
        cr->combatData->threatTable.ForScript_UpdateThreatTable(c, b);
    }
    return 0;
}

// From src/Scripting/0x0065A000_ScriptCommand_GETTHREATENEMY.cpp
// FUNCTION: 0x0065A000
int ScriptCommand::GETTHREATENEMY(int, int)
{
    int obj = -1;
    unsigned int value = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int idx = 0;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        CCCombatData* o = c->combatData;
        value = ((ThreatTable*)((char*)o + 0xc))->ForScript_GetThreatEnemy(idx);
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065A0A0_ScriptCommand_GETTHREATVALUEBYINDEX.cpp
// FUNCTION: 0x0065A0A0
int ScriptCommand::GETTHREATVALUEBYINDEX(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int idx = 0;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    float result = 0.0f;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        CCCombatData* t = c->combatData;
        result = ((ThreatTable*)((char*)t + 0xc))->ForScript_GetThreatValueByIndex(idx);
    }
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A2C0_ScriptCommand_GETMAXHEALTH.cpp
// FUNCTION: 0x0065A2C0
int ScriptCommand::GETMAXHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int result = -1;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        result = obj->GetMaxHealth();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065A400_ScriptCommand_GETCREATUREGENDER.cpp
// FUNCTION: 0x0065A400
int ScriptCommand::GETCREATUREGENDER(int, int)
{
    int obj;
    int gender = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0) {
        CCCreature* c = go->GetCreature();
        if (c != 0)
            gender = c->appearance->gender;
    }
    if (g_pVirtualMachine->StackPushInteger(gender) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065A980_ScriptCommand_STOREGETMONEY_STORESETMONEY.cpp
// FUNCTION: 0x0065A980
int ScriptCommand::STOREGETMONEY_STORESETMONEY(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int money = -1;
    CGameObject* o = (CGameObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        Store* s = o->vf50();
        if (s != 0)
            money = s->money;
    }
    return g_pVirtualMachine->StackPushInteger(money) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065A9F0_ScriptCommand_STOREGETMAXBUYPRICE.cpp
// FUNCTION: 0x0065A9F0
int ScriptCommand::STOREGETMAXBUYPRICE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = -1;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        Store* info = obj->vf50();
        if (info != 0)
            value = info->maxBuyPrice;
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : -638;
}

// From src/Scripting/0x0065AA60_ScriptCommand_STORESETMAXBUYPRICE.cpp
// FUNCTION: 0x0065AA60
int ScriptCommand::STORESETMAXBUYPRICE(int, int)
{
    int value;
    int objId;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        Store* p = obj->vf50();
        if (p != 0) {
            p->maxBuyPrice = value;
        }
    }
    return 0;
}

// From src/Scripting/0x0065AAD0_ScriptCommand_STORESETMARKUP.cpp
// FUNCTION: 0x0065AAD0
int ScriptCommand::STORESETMARKUP(int, int)
{
    int obj;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    val = 100;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return -639;
    CGameObject* o = (CGameObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        Store* h = o->vf50();
        if (h != 0)
            h->markUp.Set(val);
    }
    return 0;
}

// From src/Scripting/0x0065AB50_ScriptCommand_STOREGETMARKUP_STOREGETMARKDOWN.cpp
// FUNCTION: 0x0065AB50
int ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 100;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        Store* s = obj->vf50();
        if (s != 0)
            value = s->maxBuyPrice;
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

static __forceinline Math::Vector4f LocPos(const CScriptLocation* l) { return Math::Vector4f(l->position.x, l->position.y, l->position.z); }
static __forceinline Math::Vector4f LocOri(const CScriptLocation* l) { return Math::Vector4f(l->orientation.x, l->orientation.y, l->orientation.z); }
static __forceinline void AssignVec16(Math::Vector4f& dst, const Math::Vector4f& src) { *(__m128*)&dst = *(const __m128*)&src; }

// From src/Scripting/0x0065AE20_ScriptCommand_ISLOCATIONVALID.cpp
// FUNCTION: 0x0065AE20
int ScriptCommand::ISLOCATIONVALID(int, int)
{
    CScriptLocation* local = 0;
    unsigned result = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)(int*)&local) == 0)
        return -639;
    if (local != 0) {
        unsigned areaId = local->area;
        result = 1;
        if (g_clientExoApp->GetAreaById(areaId) == 0)
            result = 0;
        Math::Vector4f a;
        AssignVec16(a, LocPos(local));
        {
            Math::Vector4f b;
            AssignVec16(b, LocOri(local));
            float zero = 0.0f;
            if ((a.x == zero && a.y == zero && a.z == zero) && Vector3::Magnitude(*(const Vector3*)&b) == 0.0f)
                result = 0;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(result) == 0)
        return -638;
    if (local != 0) {
        delete local;
    }
    return 0;
}

// From src/Scripting/0x0065AF40_ScriptCommand_ISLOCATIONSAFE.cpp
// FUNCTION: 0x0065AF40
int ScriptCommand::ISLOCATIONSAFE(int, int)
{
    class LocalMovementParameters {
        void* storage[sizeof(MovementParameters) / sizeof(void*)];
    public:
        __forceinline LocalMovementParameters() { new (storage, CResRefPlace()) MovementParameters; }
        __forceinline ~LocalMovementParameters() { get()->~MovementParameters(); }
        __forceinline MovementParameters* get() { return (MovementParameters*)storage; }
    };
    class LocalMovementPath {
        void* storage[sizeof(MovementPath) / sizeof(void*)];
    public:
        __forceinline LocalMovementPath(Pathfinding::World* world, MovementParameters* params) {
            new (storage, CResRefPlace()) MovementPath(world, params);
        }
        __forceinline ~LocalMovementPath() { get()->Free(); }
        __forceinline MovementPath* get() { return (MovementPath*)storage; }
    };
    CScriptLocation* p = 0;
    int value = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&p) == 0)
        return -639;
    unsigned areaId = p->area;
    CCArea* area = g_clientExoApp->GetAreaById(areaId);
    if (area != 0) {
        Math::Vector4f pos;
        LocalMovementParameters params;
        Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
        LocalMovementPath path(world, params.get());
        path.get()->SetRadius(0.5f, -1);
        pos.x = p->position.x;
        pos.y = p->position.y;
        pos.z = p->position.z;
        value = area->IsLocationSafe(&pos, path.get(), false);
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    if (p != 0) {
        delete p;
    }
    return 0;
}

// From src/Scripting/0x0065B0D0_ScriptCommand_GETSAFELOCATION.cpp
// FUNCTION: 0x0065B0D0
int ScriptCommand::GETSAFELOCATION(int, int)
{
    class LocalMovementParameters {
        int storage[sizeof(MovementParameters) / sizeof(int)];
    public:
        __forceinline LocalMovementParameters() { new (storage, CResRefPlace()) MovementParameters; }
        __forceinline ~LocalMovementParameters() { get()->~MovementParameters(); }
        __forceinline MovementParameters* get() { return reinterpret_cast<MovementParameters*>(storage); }
    };
    class LocalMovementPath {
        int storage[sizeof(MovementPath) / sizeof(int)];
    public:
        __forceinline LocalMovementPath(Pathfinding::World* w, MovementParameters* p) {
            new (storage, CResRefPlace()) MovementPath(w, p);
        }
        __forceinline ~LocalMovementPath() { get()->Free(); }
        __forceinline MovementPath* get() { return reinterpret_cast<MovementPath*>(storage); }
    };
    CScriptLocation* obj = 0;
    struct { Math::Vector4f out; Vector3 pos; } locals;
    locals.out.x = 0.0f;
    locals.out.y = 0.0f;
    locals.out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&obj) == 0)
        return -639;
    unsigned areaId = obj->area;
    CClientExoApp* app = g_clientExoApp;
    CCArea* area = app->GetAreaById(areaId);
    if (area != 0) {
        LocalMovementParameters params;
        Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
        LocalMovementPath path(world, params.get());
        path.get()->SetRadius(0.5f, -1);
        locals.pos.x = obj->position.x;
        locals.pos.y = obj->position.y;
        locals.pos.z = obj->position.z;
        if (area->GetSafeLocation((const Math::Vector4f*)&locals.pos, 20.0f, path.get(), 1, &locals.out, true, 0, 0.0f) == 0)
            _mm_store_ps((float*)obj, _mm_load_ps((float*)&locals.out));
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj) delete obj;
    return 0;
}

// From src/Scripting/0x0065B2A0_ScriptCommand_GETLOCATION.cpp
// FUNCTION: 0x0065B2A0
int ScriptCommand::GETLOCATION(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CScriptLocation* loc = new CScriptLocation();
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        loc->area = obj->areaId;
        *(__m128*)&loc->position = *(__m128*)&obj->position;
        *(__m128*)&loc->orientation = *(__m128*)&obj->orientation;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    if (loc != 0) {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x0065B3B0_ScriptCommand_SETLOCATION.cpp
// FUNCTION: 0x0065B3B0
int ScriptCommand::SETLOCATION(int, int)
{
    int objId;
    CScriptLocation* p = 0;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)(int*)&p) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        Math::Vector4f v;
        if (obj->areaId != (unsigned int)p->area)
        {
            CCArea* area = g_clientExoApp->GetAreaById(p->area);
            if (area != 0)
            {
                v.x = p->position.x;
                v.y = p->position.y;
                v.z = p->position.z;
                obj->SetLocation(area, &v, 0);
            }
        }
        v.x = p->position.x;
        v.y = p->position.y;
        v.z = p->position.z;
        obj->SetPosition(&v, false);
        v.x = p->orientation.x;
        v.y = p->orientation.y;
        v.z = p->orientation.z;
        obj->SetOrientation((const __m128*)&v);
    }
    if (p != 0)
    {
        delete p;
    }
    return 0;
}

// From src/Scripting/0x0065B7B0_ScriptCommand_GETORIENTATIONFROMLOCATION.cpp
// FUNCTION: 0x0065B7B0
int ScriptCommand::GETORIENTATIONFROMLOCATION(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    CScriptLocation* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&p) == 0)
        return -639;
    Math::Vector4f t;
    t.x = p->orientation.x;
    t.y = p->orientation.y;
    t.z = p->orientation.z;
    *(__m128*)&v = *(__m128*)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) == 0)
        return -638;
    if (p)
        delete p;
    return 0;
}

// From src/Scripting/0x0065BAA0_ScriptCommand_GETGROUPID.cpp
// FUNCTION: 0x0065BAA0
int ScriptCommand::GETGROUPID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = -1;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        value = obj->groupId;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065BB70_ScriptCommand_SETREACTIONOVERRIDE.cpp
// FUNCTION: 0x0065BB70
int ScriptCommand::SETREACTIONOVERRIDE(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCObject* p = g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        p->reactionOverrideSet = 1;
        p->reactionOverrideValue = value;
    }
    return 0;
}

// From src/Scripting/0x0065BBE0_ScriptCommand_RESETREACTION.cpp
// FUNCTION: 0x0065BBE0
int ScriptCommand::RESETREACTION(int, int)
{
    int object;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(object);
    if (obj != 0) {
        obj->reactionOverrideSet = 0;
        obj->reactionOverrideValue = 0;
    }
    return 0;
}

// From src/Scripting/0x0065BC30_ScriptCommand_SETTEAMID.cpp
// FUNCTION: 0x0065BC30
int ScriptCommand::SETTEAMID(int, int)
{
    int id = 0xffffffff;
    int team;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return -639;
    CCObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        CCArea* area = object->GetArea();
        if (area != 0) {
            area->RemoveObjectFromTeam(object, object->teamId);
            area->AddObjectToTeam(object, team);
            object->teamId = team;
        }
    }
    return 0;
}

// From src/Scripting/0x0065BCD0_ScriptCommand_GETTEAMID.cpp
// FUNCTION: 0x0065BCD0
int ScriptCommand::GETTEAMID(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int team = g_invalidTeamId;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        team = obj->teamId;
    return g_pVirtualMachine->StackPushInteger(team) ? 0 : -638;
}

// From src/Scripting/0x0065BD40_ScriptCommand_SOUNDOBJECTPLAY.cpp
// FUNCTION: 0x0065BD40
int ScriptCommand::SOUNDOBJECTPLAY(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        CCSoundObject* snd = ((CCSoundObject* (__thiscall*)(CGameObject*))(*(void***)obj)[16])(obj);
        if (snd != 0)
            snd->Play();
    }
    return 0;
}

// From src/Scripting/0x0065C0B0_ScriptCommand_SETCOMMANDRESULT.cpp
// FUNCTION: 0x0065C0B0
int ScriptCommand::SETCOMMANDRESULT(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        o->commandResult = value;
    return 0;
}

// From src/Scripting/0x0065C580_ScriptCommand_SETINDIVIDUALIMPACTAOEEVENT.cpp
// FUNCTION: 0x0065C580
int ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT(int, int argc)
{
    CScriptLocation* location;
    int delay;
    int impact;
    int target;
    int source;
    delay = 0;
    if (g_pVirtualMachine->StackPopObject(&source) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&target) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&impact) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&location) == 0)
        return -639;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopInteger(&delay) == 0)
            return -639;
    }
    __declspec(align(16)) CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x42a;
    ev->creator = this->selfId;
    CDataArrays* d = ev;
    d->SetInteger(0, impact);
    d->SetObject(1, target);
    d->SetObject(0, source);
    if (location != 0) {
        d->SetObject(2, location->area);
        d->SetFloat(2, location->position.z);
        d->SetFloat(1, location->position.y);
        d->SetFloat(0, location->position.x);
    }
    d->SetString(0, &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name);
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        int t = this->selfId;
        ai->AddEventDeltaTime(0, rand() % 0x96 + delay, t, t, 0x1d, (int)d);
    }
    return 0;
}

// From src/Scripting/0x0065CA20_ScriptCommand_APPLYEFFECTONOBJECT.cpp
// FUNCTION: 0x0065CA20
int ScriptCommand::APPLYEFFECTONOBJECT(int, int argumentCount)
{
    int durationType;
    CGameEffect* effect;
    unsigned int targetId;
    float duration;
    unsigned int creatorId = 0xFFFFFFFF;
    int ability = 0;

    if (!g_pVirtualMachine->StackPopInteger(&durationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(3, (void**)&effect) ||
        !g_pVirtualMachine->StackPopObject((int*)&targetId) ||
        !g_pVirtualMachine->StackPopFloat(&duration) ||
        !g_pVirtualMachine->StackPopObject((int*)&creatorId) ||
        (argumentCount >= 6 && !g_pVirtualMachine->StackPopInteger(&ability))) {
        return -639;
    }

    if (effect == 0) {
        return 0;
    }

    CCObject* obj = g_clientExoApp->GetObjectById(targetId);
    if (obj != 0 && (obj->objectType == 6 || obj->objectType == 10 || obj->objectType == 12 || obj->objectType == 4)) {
        Prepare(effect, durationType, duration, creatorId, ability);
        if (effect->effectType == 7) {
            if (obj->IsImmortal() != 0) {
                obj->ForScript_Engine_SetImmortal(0);
            }
        }
        obj->AddEffect(effect);
    } else {
        if (effect != 0) {
            delete effect;
        }
    }
    return 0;
}

// From src/Scripting/0x0065CDA0_ScriptCommand_EquipOrUnequipItem.cpp
// FUNCTION: 0x0065CDA0
int ScriptCommand::EquipOrUnequipItem(int param_2, int param_1)
{
    int local_70;
    int local_6c;
    int local_68;
    int local_64;
    int local_60[0x18];
    unsigned int uVar5 = 0;
    local_6c = 0;
    local_70 = -1;
    if (g_pVirtualMachine->StackPopObject(&local_68) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopObject(&local_64) == 0)
        return -0x27f;
    if (param_2 == 0x188) {
        if (!PopEquipSlotAndWeaponSet(&local_6c, &local_70))
            return -0x27f;
    }
    CCCreature* self = g_clientExoApp->GetCreatureById(local_68);
    if (self != 0) {
        CCItem* item = g_clientExoApp->GetItemById(local_64);
        if (item != 0) {
            if (param_2 == 0x188) {
                uVar5 = self->Equip(item, local_6c, local_70) & 0xff;
            } else {
                uVar5 = self->Unequip((ItemMove*)local_60, item)->success;
                ((ItemMove*)local_60)->~ItemMove();
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(uVar5);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x0065D4A0_ScriptCommand_ADDITEMVFX.cpp
// FUNCTION: 0x0065D4A0
int ScriptCommand::ADDITEMVFX(int, int)
{
    int objectId;
    int duration;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&duration) == 0) {
        return -639;
    }
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0) {
        effect->durationType = 3;
        effect->SetInteger(0, duration);
        CGameEffect::SetCreatorFromObjectId(effect, objectId);
        CCObject* obj = g_clientExoApp->GetObjectById(objectId);
        if (obj != 0) {
            void* item = ((void* (__thiscall*)(CCObject*))(*(void***)obj)[5])(obj);
            if (item != 0) {
                if (*(int*)((char*)item + 0x4a8) != -1) {
                    ((SEffectsHolder*)((char*)obj + 0x70))->AddEffect(effect);
                } else {
                    EffectList* list = *(EffectList**)((char*)item + 0x158);
                    list->AddEffect(effect);
                }
                return 0;
            }
        }
        delete effect;
    }
    return 0;
}

// From src/Scripting/0x0065DB60_ScriptCommand_HASCONVERSATION.cpp
// FUNCTION: 0x0065DB60
int ScriptCommand::HASCONVERSATION(int, int)
{
    int result = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCObject* go = g_clientExoApp->GetObjectById(obj);
    if (go != 0) {
        result = (reinterpret_cast<CResRef*>(&go->resRef)->IsNotEmpty() != 0);
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065DC30_ScriptCommand_BEGINSLIDESHOW.cpp
// FUNCTION: 0x0065DC30
int ScriptCommand::BEGINSLIDESHOW(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return -639;
    ECBase::ECString name(s);
    name = ((ECBase::ECString*)&name)->Left(name.find(0x2e, 0));
    void* dlg = GameModeDialogData::Create(0xffffffff, 0xffffffff, &name, 1);
    if (dlg != 0)
        g_clientExoApp->gameModeController->SetGameMode(4, 1, (GameModeData*)dlg);
    return 0;
}

// From src/Scripting/0x0065DDD0_ScriptCommand_GETCOMBATSTATE.cpp
// FUNCTION: 0x0065DDD0
int ScriptCommand::GETCOMBATSTATE(int, int)
{
    int state = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        state = c->combatData->combatState;
    if (g_pVirtualMachine->StackPushInteger(state) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065EE00_ScriptCommand_GETMAPPINSTATE.cpp
// FUNCTION: 0x0065EE00
int ScriptCommand::GETMAPPINSTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCWayPoint* wp = (CCWayPoint*)g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        state = wp->mapNoteEnabled;
    return g_pVirtualMachine->StackPushInteger(state) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065EFC0_ScriptCommand_GETPLACEABLEBASETYPE.cpp
// FUNCTION: 0x0065EFC0
int ScriptCommand::GETPLACEABLEBASETYPE(int, int)
{
    int obj;
    int base = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        base = p->baseType;
    return g_pVirtualMachine->StackPushInteger(base) ? 0 : -638;
}

// From src/Scripting/0x0065F020_ScriptCommand_GETPLACEABLEAUTOREMOVEKEY.cpp
// FUNCTION: 0x0065F020
int ScriptCommand::GETPLACEABLEAUTOREMOVEKEY(int, int)
{
    int id;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        result = p->autoRemoveKey;
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065F080_ScriptCommand_GETPLACEABLEKEYREQUIRED.cpp
// FUNCTION: 0x0065F080
int ScriptCommand::GETPLACEABLEKEYREQUIRED(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        result = p->keyRequired;
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}

// From src/Scripting/0x0065F1C0_ScriptCommand_GETPLACEABLEPICKLOCKLEVEL.cpp
// FUNCTION: 0x0065F1C0
int ScriptCommand::GETPLACEABLEPICKLOCKLEVEL(int, int)
{
    int obj;
    int level = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        level = p->pickLock;
    return g_pVirtualMachine->StackPushInteger(level) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065F220_ScriptCommand_GETPLACEABLETREASURERANK.cpp
// FUNCTION: 0x0065F220
int ScriptCommand::GETPLACEABLETREASURERANK(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->treasureRank;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065F280_ScriptCommand_GETPLACEABLETREASURECATEGORY.cpp
// FUNCTION: 0x0065F280
int ScriptCommand::GETPLACEABLETREASURECATEGORY(int, int)
{
    int obj;
    int category = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        category = p->treasureCategory;
    return g_pVirtualMachine->StackPushInteger(category) != 0 ? 0 : -638;
}

// From src/Scripting/0x0065F430_ScriptCommand_GETCREATURETREASURECATEGORY.cpp
// FUNCTION: 0x0065F430
int ScriptCommand::GETCREATURETREASURECATEGORY(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = c->treasureCategory;
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065F590_ScriptCommand_GETPLACEABLESTATE.cpp
// FUNCTION: 0x0065F590
int ScriptCommand::GETPLACEABLESTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        state = p->state;
    if (g_pVirtualMachine->StackPushInteger(state) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0065FFB0_ScriptCommand_GETPLOTFLAGNAME.cpp
// FUNCTION: 0x0065FFB0
int ScriptCommand::GETPLOTFLAGNAME(int, int)
{
    ECBase::ECString name;
    int flag;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    ECBase::ECString out;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        out = party->plotManager->GetFlagName(&name, flag);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006604D0_ScriptCommand_GETCURRENTEFFECT.cpp
// FUNCTION: 0x006604D0
int ScriptCommand::GETCURRENTEFFECT(int, int)
{
    unsigned int b = 0;
    CScriptEvent* ev = 0;
    CGameObject* o = g_clientExoApp->GetGameObjectById(selfId);
    if (o == 0)
        goto done;
    if (o->vf18() != 0) {
        CCObject* p = (CCObject*)o->vf18();
        if (p == 0)
            goto done;
        ev = p->currentScriptEvent;
    } else {
        if (o->objectType == 4) {
            CCArea* p = (CCArea*)o->vf08();
            if (p == 0)
                goto done;
            ev = p->currentEvent;
        } else {
            if (o->objectType != 3)
                goto done;
            CCModule* p = (CCModule*)o->vf1C();
            if (p == 0)
                goto done;
            ev = p->currentEvent;
        }
    }
    if (ev != 0) {
        int t = ev->type;
        if (t == 0x21 || t == 0x22)
            b = ev->GetIntegerAt(0);
    }
done:
    int r = g_pVirtualMachine->StackPushEngineStructure(3, (void*)b);
    return r ? 0 : -638;
}

// From src/Scripting/0x00660B20_ScriptCommand_AUTOSAVE.cpp
// FUNCTION: 0x00660B20
int ScriptCommand::AUTOSAVE(int, int)
{
    if (g_ClientOptions->attrC8.Get()) {
        SaveGameMessage msg;
        msg.saveField4 = -1;
        msg.saveField8 = 1;
        msg.name.Assign(L"");
        Messages::MessageReceiver* proxy = (Messages::MessageReceiver*)g_clientExoApp->saveLoadProxy;
        Messages::Send(&msg, proxy);
    }
    return 0;
}

// From src/Scripting/0x00660BE0_ScriptCommand_SAVEGAMEPOSTCAMPAIGN.cpp
// FUNCTION: 0x00660BE0
int ScriptCommand::SAVEGAMEPOSTCAMPAIGN(int, int)
{
    SaveGameMessage msg;
    msg.saveField4 = -1;
    msg.saveField8 = 3;
    msg.name.Assign(L"");
    Messages::MessageReceiver* proxy = (Messages::MessageReceiver*)g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    return 0;
}

// From src/Scripting/0x00661490_ScriptCommand_GETPACKAGEAI.cpp
// FUNCTION: 0x00661490
int ScriptCommand::GETPACKAGEAI(int, int)
{
    int handle;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&handle) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(handle);
    if (c != 0)
        value = c->packageAI;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x006615F0_ScriptCommand_SETTACTICENTRY.cpp
// FUNCTION: 0x006615F0
int ScriptCommand::SETTACTICENTRY(int, int)
{
    struct {
        int a0, idx, v08, v0c, v10, a14, a18, a1c, a20, obj, v28;
        C2DASource* t8d;
        int v30;
    } x;
    if (g_pVirtualMachine->StackPopObject(&x.obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.idx) == 0)
        return -639;
    x.idx = x.idx - 1;
    if (g_pVirtualMachine->StackPopInteger(&x.v30) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v08) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v0c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v10) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&x.v28) == 0)
        return -639;
    x.a18 = 0;
    x.a1c = 0;
    x.a20 = 0;
    x.a0 = 0;
    x.a14 = 0;
    C2DASource* t89 = g_rules->gdaStore->FindTable(0x89);
    C2DASource* t8b = g_rules->gdaStore->FindTable(0x8b);
    C2DASource* t8c = g_rules->gdaStore->FindTable(0x8c);
    x.t8d = g_rules->gdaStore->FindTable(0x8d);
    if (t89 != 0) {
        t89->GetIntByRowId(x.v0c, 0x2a1af533, &x.a18);
        t89->GetIntByRowId(x.v0c, 0x56bb2ec7, &x.a14);
        if (t8b != 0 && x.a14 >= 0)
            t8b->GetIntByRowId(x.a14, 0x2a1af533, &x.a0);
    }
    if (t8c != 0)
        t8c->GetIntByRowId(x.v08, 0x2a1af533, &x.a1c);
    if (x.t8d != 0)
        x.t8d->GetIntByRowId(x.v10, 0x2a1af533, &x.a20);
    bool ok = PartyTactics::IsCommandValid(x.obj, x.v08, x.a0, x.v10, x.v28, -1);
    if (x.a18 != 0 && x.a1c != 0 && x.a20 != 0 && x.a0 != 0 && ok) {
        PartyTacticEntry* p = (PartyTacticEntry*)PartyTactics::EntryOf(x.obj, x.idx);
        if (p != 0) {
            p->enabled.Set(x.v30 != 0);
            p->target.Set(x.v08);
            p->condition.Set(x.v0c);
            p->command.Set(x.v10);
            p->commandParam.Set(x.v28);
        }
    }
    return 0;
}

// From src/Scripting/0x006618B0_ScriptCommand_SETACTIVE.cpp
// FUNCTION: 0x006618B0
int ScriptCommand::SETACTIVE(int, int argc)
{
    int mode = 0;
    unsigned int objectId;
    if (g_pVirtualMachine->StackPopObject((int*)&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    int a = 0;
    if (argc >= 3) {
        if (g_pVirtualMachine->StackPopInteger(&a) == 0)
            return -639;
    }
    int b = 0;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopInteger(&b) == 0)
            return -639;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    bool modeSet = mode != 0;
    int pri = obj->GetTopEffectAnimationPriority();
    if (modeSet) {
        if ((unsigned char)obj->IsActive())
            return 0;
        if (obj->deactivationPending != 0)
            obj->ForScript_ClearAllCommands(1, 1);
        obj->SetActive(1);
        if (a != 0 && pri <= 0) {
            obj->Play(a, 1.0f, -1.0f, 1);
            AIMaster* aiMaster = g_clientExoApp->aiMaster;
            CSCommandHandler* pool = aiMaster->commandHandler;
            Command* cmd = pool->NewCommand();
            int len = obj->AnimationLength(a);
            int blend = len - obj->BlendLength(len, -2.0f);
            CDataArrays* d = new CDataArrays();
            d->SetInteger(0, blend);
            cmd->SetType(0xd);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
        }
    }
    if (!modeSet) {
        if (!(unsigned char)obj->IsActive())
            return 0;
        if (a != 0 && pri <= 0) {
            AIMaster* aiMaster = g_clientExoApp->aiMaster;
            CSCommandHandler* pool = aiMaster->commandHandler;
            Command* cmd = pool->NewCommand();
            CDataArrays* d = new CDataArrays();
            d->SetInteger(0, a);
            cmd->SetType(0xe);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
            obj->deactivationPending = 1;
            obj->SetObjectInteractive(0);
        } else {
            obj->SetActive(0);
        }
    }
    if (b != 0 && a != 0 && pri <= 0) {
        CGameEffect* eff = new CGameEffect(4);
        if (eff != 0) {
            int duration = 0;
            int type;
            if (a != 0) {
                duration = obj->AnimationLength(a);
                type = 2;
            } else {
                type = 1;
            }
            eff->durationType = type;
            eff->SetInteger(0, b);
            eff->duration = duration;
            CGameEffect::SetCreatorFromObjectId(eff, objectId);
            obj->AddEffect(eff);
        }
    }
    return 0;
}

// From src/Scripting/0x00661C00_ScriptCommand_SETFORCEVISIBLE.cpp
// FUNCTION: 0x00661C00
int ScriptCommand::SETFORCEVISIBLE(int, int)
{
    int flag = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->alwaysVisible = flag != 0;
    return 0;
}

// From src/Scripting/0x006624C0_ScriptCommand_PLAYSOUNDSET.cpp
// FUNCTION: 0x006624C0
int ScriptCommand::PLAYSOUNDSET(int, int argc)
{
    int soundSet = 0;
    ECBase::ECString s;
    float volume = 0.0;
    int objId;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&soundSet) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopFloat(&volume) == 0)
            return -639;
    }
    CCCreature* creature = g_clientExoApp->GetCreatureById(objId);
    if (creature != 0) {
        GUI::GUIInventory* h = (GUI::GUIInventory*)g_clientExoApp->guiSystem->Scene(8);
        if (h != 0 && h->shown != 0) {
            GUI::GUIPaperdoll* in = h->paperdoll;
            if (in != 0) {
                CCCreature* p = in->paperCreature.Get();
                if (p != 0 && creature == in->unk58)
                    creature = p;
            }
        }
        creature->PlaySoundSet(soundSet, volume, false);
    }
    return 0;
}

// From src/Scripting/0x00662DB0_ScriptCommand_SHOWFLOATYICON.cpp
// FUNCTION: 0x00662DB0
int ScriptCommand::SHOWFLOATYICON(int, int)
{
    int object = -1;
    ECBase::ECString icon;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&icon) == 0)
        return -639;
    CCObject* creature = (CCObject*)g_clientExoApp->GetCreatureById(object);
    if (creature != 0)
        FloatyLayer::Get()->ShowFloatyIcon(creature, &icon);
    return 0;
}

// From src/Scripting/0x00663030_ScriptCommand_SHOWGENERALSCOREBOARDGUI.cpp
// FUNCTION: 0x00663030
int ScriptCommand::SHOWGENERALSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"GeneralScoreboard"), (Messages::MessageReceiver*)g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x006630D0_ScriptCommand_SHOWCHAMPIONSHIPSCOREBOARDGUI.cpp
// FUNCTION: 0x006630D0
int ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ChampionshipScoreboard"), (Messages::MessageReceiver*)g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x00663170_ScriptCommand_SHOWTOURNAMENTSCOREBOARDGUI.cpp
// FUNCTION: 0x00663170
int ScriptCommand::SHOWTOURNAMENTSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"TournamentScoreboard"), (Messages::MessageReceiver*)g_clientExoApp->GetGUISystem());
    return 0;
}

// FUNCTION: 0x00663210
int ScriptCommand::ADDGENERALSCOREBOARDENTRY(int, int)
{
    ECBase::ECString name;
    int v[5];
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    v[3] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[3]) == 0)
        return -639;
    v[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[1]) == 0)
        return -639;
    v[0] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[0]) == 0)
        return -639;
    v[2] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[2]) == 0)
        return -639;
    v[4] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[4]) == 0)
        return -639;
    IGUISystem* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        GUI::GUIGeneralScoreboard* sb = static_cast<GUI::GUIGeneralScoreboard*>(gs->Scene(0x18));
        if (sb != 0)
            sb->ForScript_AddGeneralScoreboardEntry(name, v[3], v[1], v[0], v[2] != 0, v[4] != 0);
    }
    return 0;
}

// From src/Scripting/0x006636B0_ScriptCommand_GETPARTYPICKERGUISTATUS.cpp
// FUNCTION: 0x006636B0
int ScriptCommand::GETPARTYPICKERGUISTATUS(int, int)
{
    unsigned int v = g_clientExoApp->GetParty()->partyPickerGuiStatus.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)v);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00663810_ScriptCommand_SHOWPOPUP.cpp
// FUNCTION: 0x00663810
int ScriptCommand::SHOWPOPUP(int, int argc)
{
    int args[5];
    if (g_pVirtualMachine->StackPopInteger(&args[4]) == 0) return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0) return -639;
    if (g_pVirtualMachine->StackPopObject(&args[3]) == 0) return -639;
    args[2] = 0;
    if (argc >= 4 && g_pVirtualMachine->StackPopInteger(&args[2]) == 0) return -639;
    args[1] = 0;
    if (argc >= 5 && g_pVirtualMachine->StackPopInteger(&args[1]) == 0) return -639;
    if (args[0] != 0) {
        C2DASource* table = g_rules->gdaStore->FindTable(0xcf);
        if (table != 0) {
            PopupData popup;
            popup.first.SetStringId(args[4]);
            *(bool*)&popup.pad138 = args[2] != 0;
            popup.tail13c.SetStringId(args[1]);
            int out = 0;
            bool ok = table->GetIntByRowId(args[0], 0x335f4422, &out);
            popup.locs28[0].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x187217e1, &out);
            popup.locs28[1].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x16926a0, &out);
            popup.locs28[2].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x4e28b067, &out);
            popup.locs28[3].SetStringId(out);
            if (ok) {
                ECBase::ECString s;
                int i = 0;
                ECBase::ECString* p = popup.slots;
                do {
                    ECBase::ECString::Format(&s, L"GUIPopupLayer.ScriptDialogResult %d %d %d", args[0], i + 1, args[3]);
                    *p = s;
                    p = p + 1;
                    ++i;
                } while (i < 4);
            }
            GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem*)g_clientExoApp->guiSystem;
            if (gui != 0)
                gui->ShowPopup(&popup);
        }
    }
    return 0;
}

// From src/Scripting/0x00663BD0_ScriptCommand_SHOWAREAUNLOCKEDNOTIFICATION.cpp
// FUNCTION: 0x00663BD0
int ScriptCommand::SHOWAREAUNLOCKEDNOTIFICATION(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopString(&b) == 0)
            return -639;
    }
    CCParty* party = g_clientExoApp->GetParty();
    party->notifications.ForScript_ShowAreaUnlockedNotification((int)&a, (int)&b);
    return 0;
}

// From src/Scripting/0x00663CD0_ScriptCommand_SETGAMECOMPLETIONPERCENTAGE.cpp
// FUNCTION: 0x00663CD0
int ScriptCommand::SETGAMECOMPLETIONPERCENTAGE(int, int)
{
    float v = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    IGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUICharacterRecord* rec = (GUI::GUICharacterRecord*)gui->Scene(0);
        if (rec != 0)
            rec->ForScript_SetGameCompletionPercentage(v);
    }
    return 0;
}

// From src/Scripting/0x00663D30_ScriptCommand_HIGHLIGHTGUIELEMENT.cpp
// FUNCTION: 0x00663D30
int ScriptCommand::HIGHLIGHTGUIELEMENT(int param_1, int param_2)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    b = 0;
    if (param_2 > 1) {
        if (g_pVirtualMachine->StackPopInteger(&b) == 0)
            return -639;
    }
    GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem*)g_clientExoApp->guiSystem;
    if (gui != 0)
        gui->SetGuiHighlight((unsigned int)a, true, b);
    return 0;
}

// From src/Scripting/0x00663DA0_ScriptCommand_SETSTORYPLOT.cpp
// FUNCTION: 0x00663DA0
int ScriptCommand::SETSTORYPLOT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        PlotManager* pm = party->plotManager;
        Journal* j = g_clientExoApp->GetJournal();
        if (j != 0 && pm != 0) {
            j->SetStoryPlot(pm->GetPlotResRef(&s));
        }
    }
    return 0;
}

// From src/Scripting/0x00663E90_ScriptCommand_SETPLOTGIVER.cpp
// FUNCTION: 0x00663E90
int ScriptCommand::SETPLOTGIVER(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        o->SetPlotGiver(value != 0);
    }
    return 0;
}

// From src/Scripting/0x00663F00_ScriptCommand_CLOSEQUESTGROUP.cpp
// FUNCTION: 0x00663F00
int ScriptCommand::CLOSEQUESTGROUP(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (j->IsInPlotGroups(&s))
            j->CompletePlotGroup(s, false);
        else
            j->CompletePlot(s, false);
    }
    return 0;
}

static __forceinline int StackPushString(const ECBase::ECString& s)
{
    return g_pVirtualMachine->StackPushString(const_cast<ECBase::ECString*>(&s));
}

// From src/Scripting/0x006640B0_ScriptCommand_GETPLOTSUMMARY.cpp
// FUNCTION: 0x006640B0
int ScriptCommand::GETPLOTSUMMARY(int commandId, int argumentCount)
{
    ECBase::ECString plotGuid;
    int flagId;
    if (!g_pVirtualMachine->StackPopString(&plotGuid))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&flagId))
        return -639;

    ECBase::ECString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party && party->plotManager) {
        result = *party->plotManager->GetFlagJournalText(&plotGuid, flagId).GetText();
    }

    static ECBase::ECString g_plotSummaryOpenTag(L"<summary>");
    static ECBase::ECString g_plotSummaryCloseTag(L"</summary>");

    unsigned int open = result.find(g_plotSummaryOpenTag, 0);
    unsigned int close = result.find(g_plotSummaryCloseTag, 0);
    if (open == (unsigned int)-1 || close == (unsigned int)-1) {
        if (!StackPushString(L""))
            return -638;
        return 0;
    } else {
        open += g_plotSummaryOpenTag.size();
        result = result.CheckedSubstring(open, close - open);
        if (!StackPushString(result))
            return -638;
        return 0;
    }
}

// From src/Scripting/0x00664520_ScriptCommand_SETCREATURERANK.cpp
// FUNCTION: 0x00664520
int ScriptCommand::SETCREATURERANK(int, int)
{
    int obj = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->rank.Set(rank);
    return 0;
}

// From src/Scripting/0x006645A0_ScriptCommand_GETCANDIEPERMANENTLY.cpp
// FUNCTION: 0x006645A0
int ScriptCommand::GETCANDIEPERMANENTLY(int, int)
{
    int id = 0xffffffff;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        value = (c->canDiePermanently == 0);
        if (value == 1) {
            CCPlayer* p = g_clientExoApp->player;
            if (p != 0) {
                CCParty* party = p->party;
                if (party != 0)
                    value = (party->IsInPartyPool(id) == 0);
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r ? 0 : -638;
}

// From src/Scripting/0x00664640_ScriptCommand_GETCOMBATANTTYPE.cpp
// FUNCTION: 0x00664640
int ScriptCommand::GETCOMBATANTTYPE(int, int)
{
    int obj = 0xffffffff;
    int type = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        type = c->combatantType;
    return g_pVirtualMachine->StackPushInteger(type) != 0 ? 0 : -638;
}

// From src/Scripting/0x006646B0_ScriptCommand_GETVISUALEFFECTLOCATION.cpp
// FUNCTION: 0x006646B0
int ScriptCommand::GETVISUALEFFECTLOCATION(int, int)
{
    CScriptLocation* loc = new CScriptLocation();
    CGameEffect* arr;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&arr) == 0)
        return -639;
    if (arr != 0 && arr->effectType == 4) {
        unsigned id = arr->GetObject(0);
        __m128 pos;
        __m128 dir;
        if (g_clientExoApp->GetAreaById(id) != 0) {
            pos = *(__m128*)arr->GetVector(0);
            dir = *(__m128*)arr->GetVector(1);
        } else {
            CGameObject* o = g_clientExoApp->GetGameObjectById(id);
            if (o == 0)
                goto push;
            CCObject* d = (CCObject*)o->vf18();
            if (d == 0)
                goto push;
            pos = *(__m128*)&d->position;
            dir = *(__m128*)&d->orientation;
            id = d->areaId;
        }
        if (id != 0) {
            loc->area = id;
            *(__m128*)&loc->orientation = dir;
            *(__m128*)&loc->position = pos;
        }
    }
push:
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    if (loc != 0) {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x00664D60_ScriptCommand_SETATMOSPHERE_RGB.cpp
// FUNCTION: 0x00664D60
int ScriptCommand::SETATMOSPHERE_RGB(int, int)
{
    int type;
    Vector3 color;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&color.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&color.y) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&color.z) == 0)
        return -639;
    CCArea* area = g_clientExoApp->GetParty()->GetControlledArea();
    if (area != 0) {
        AtmosphereConstants* atmo = &area->chunkManager_658->liveAtmosphere;
        switch (type) {
        case 0x14:
            atmo->m28 = color.x;
            atmo->m2c = color.y;
            atmo->m30 = color.z;
            break;
        case 0x15:
            atmo->m68 = color.x;
            atmo->m6c = color.y;
            atmo->m70 = color.z;
            break;
        case 0x17:
            atmo->m00 = color.x;
            atmo->m04 = color.y;
            atmo->m08 = color.z;
            break;
        default:
            return -640;
        }
        *(volatile int*)&atmo->unk84 = 1;
    }
    return 0;
}

// From src/Scripting/0x00664EB0_ScriptCommand_SETWORLDMAPGUISTATUS.cpp
// FUNCTION: 0x00664EB0
int ScriptCommand::SETWORLDMAPGUISTATUS(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    WorldMap* wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapGuiStatus(value);
    return 0;
}

// From src/Scripting/0x00664EF0_ScriptCommand_SETWORLDMAPPLAYERLOCATION.cpp
// FUNCTION: 0x00664EF0
int ScriptCommand::SETWORLDMAPPLAYERLOCATION(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((int*)(unsigned int*)&b) == 0)
        return -639;
    MapObject* m = (MapObject*)g_clientExoApp->GetMapObjectById(a);
    if (m != 0)
        m->SetPlayerLocationByPinId(b);
    return 0;
}

// From src/Scripting/0x006651C0_ScriptCommand_SETWORLDMAPLOCATIONLOCNAME.cpp
// FUNCTION: 0x006651C0
int ScriptCommand::SETWORLDMAPLOCATIONLOCNAME(int, int)
{
    int objId;
    unsigned int locId;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&locId) == 0)
        return -639;
    MapLocation* loc = (MapLocation*)g_clientExoApp->GetMapLocationById(objId);
    if (loc != 0) {
        LocString name(locId);
        loc->SetLocName(&name);
    }
    return 0;
}

// From src/Scripting/0x00665410_ScriptCommand_GETITEMEQUIPSLOT.cpp
// FUNCTION: 0x00665410
int ScriptCommand::GETITEMEQUIPSLOT(int, int)
{
    int slot = 0xff;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0 && item->wearerId != 0xffffffff) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0) {
            slot = ((ItemLocation*)creature->equipment.Get())->FindItemLocationOrInvalid(item).slot;
        }
    }
    return g_pVirtualMachine->StackPushInteger(slot) != 0 ? 0 : -638;
}

// From src/Scripting/0x00665890_ScriptCommand_SETCHEATUSEDFLAG.cpp
// FUNCTION: 0x00665890
int ScriptCommand::SETCHEATUSEDFLAG(int, int)
{
    SaveGame* s = g_clientExoApp->saveGame;
    if (s != 0) {
        SaveGame::ForScript_SetCheatUsedFlag(s);
    }
    return 0;
}

// From src/Scripting/0x00665C80_ScriptCommand_SETCANCHANGEEQUIPMENT.cpp
// FUNCTION: 0x00665C80
int ScriptCommand::SETCANCHANGEEQUIPMENT(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->canChangeEquipment.Set(flag != 0);
    return 0;
}

// From src/Scripting/0x00665CF0_ScriptCommand_STOREPARTYINVENTORY.cpp
// FUNCTION: 0x00665CF0
int ScriptCommand::STOREPARTYINVENTORY(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(obj);
    if (party != 0 && placeable != 0)
        party->ForScript_StorePartyInventory(placeable);
    return 0;
}

// From src/Scripting/0x00665D50_ScriptCommand_STOREFOLLOWERINVENTORY.cpp
// FUNCTION: 0x00665D50
int ScriptCommand::STOREFOLLOWERINVENTORY(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    CCCreature* creature = g_clientExoApp->GetCreatureById(a);
    CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(b);
    if (party != 0 && creature != 0 && placeable != 0) {
        party->ForScript_StoreFollowerInventory(creature, placeable);
    }
    return 0;
}

// From src/Scripting/0x00665DF0_ScriptCommand_RESTOREPARTYINVENTORY.cpp
// FUNCTION: 0x00665DF0
int ScriptCommand::RESTOREPARTYINVENTORY(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(obj);
    if (party != 0 && placeable != 0)
        party->ForScript_RestorePartyInventory(placeable);
    return 0;
}

// From src/Scripting/0x00665E50_ScriptCommand_RESTOREFOLLOWERINVENTORY.cpp
// FUNCTION: 0x00665E50
int ScriptCommand::RESTOREFOLLOWERINVENTORY(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    CCCreature* creature = g_clientExoApp->GetCreatureById(a);
    CCPlaceable* placeable = g_clientExoApp->GetPlaceableById(b);
    if (party != 0 && creature != 0 && placeable != 0) {
        party->ForScript_RestoreFollowerInventory(creature, placeable);
    }
    return 0;
}

// From src/Scripting/0x00666210_ScriptCommand_COUNTITEMSBYTAG.cpp
// FUNCTION: 0x00666210
int ScriptCommand::COUNTITEMSBYTAG(int, int)
{
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    ECBase::ECString tag;
    value = 0;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    ItemPossessor* p = g_clientExoApp->GetItemPossessorById(id);
    if (p != 0)
        value = p->CountItemsByTag(&tag);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00666300_ScriptCommand_GETAUTOLEVELFOLLOWERS.cpp
// FUNCTION: 0x00666300
int ScriptCommand::GETAUTOLEVELFOLLOWERS(int, int)
{
    unsigned char b = g_clientExoApp->GetParty()->autoLevelDefault.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00666340_ScriptCommand_GETSHOWSPECIALMOVEFLOATIES.cpp
// FUNCTION: 0x00666340
int ScriptCommand::GETSHOWSPECIALMOVEFLOATIES(int, int)
{
    unsigned char b = g_ClientOptions->attrF8.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00666450_ScriptCommand_GETISHUMANOID.cpp
// FUNCTION: 0x00666450
int ScriptCommand::GETISHUMANOID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    bool bl = false;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj) {
        if (obj->GetCreature()) {
            CCCreature* sb = obj->GetCreature();
            if (sb->ForScript_IsHumanoid())
                bl = true;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(bl);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x006664D0_ScriptCommand_SCALEEQUIPPEDITEMS.cpp
// FUNCTION: 0x006664D0
int ScriptCommand::SCALEEQUIPPEDITEMS(int, int)
{
    int level = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (obj->GetCreature() != 0)
            obj->GetCreature()->ForScript_ScaleEquippedItems(level);
    }
    return 0;
}

// From src/Scripting/0x00666550_ScriptCommand_ISMOVING.cpp
// FUNCTION: 0x00666550
int ScriptCommand::ISMOVING(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int moving = 0;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        moving = c->movementController.state != 0;
    return g_pVirtualMachine->StackPushInteger(moving) ? 0 : -638;
}

// From src/Scripting/0x006665C0_ScriptCommand_SHOWASALLYONMAP.cpp
// FUNCTION: 0x006665C0
int ScriptCommand::SHOWASALLYONMAP(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (c != 0)
        c->showAsAllyOnMap.Set(flag != 0);
    return 0;
}

// From src/Scripting/0x00666A10_ScriptCommand_SETROAMLOCATION.cpp
// FUNCTION: 0x00666A10
int ScriptCommand::SETROAMLOCATION(int, int)
{
    int objectId;
    CScriptLocation* data;
    Math::Vector4f v;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&data) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0) {
        v.x = data->position.x;
        v.y = data->position.y;
        v.z = data->position.z;
        *(__m128*)&creature->roamCenter = *(__m128*)&v;
    }
    if (data != 0) {
        Stub* p = (Stub*)data;
        p->NoOp();
        ::operator delete(p);
    }
    return 0;
}

// From src/Scripting/0x00666AB0_ScriptCommand_SETROAMRADIUS.cpp
// FUNCTION: 0x00666AB0
int ScriptCommand::SETROAMRADIUS(int, int)
{
    int id;
    float radius;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&radius) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->roamDistance = radius;
    return 0;
}

// From src/Scripting/0x00666B10_ScriptCommand_GETGAMEPLOTASSIST.cpp
// FUNCTION: 0x00666B10
int ScriptCommand::GETGAMEPLOTASSIST(int, int)
{
    int v = g_ClientOptions->attrA8.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}

// From src/Scripting/0x00666B80_ScriptCommand_BUYDOWNLOAD.cpp
// FUNCTION: 0x00666B80
int ScriptCommand::BUYDOWNLOAD(int, int)
{
    ECBase::ECString s;
    unsigned value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (s.size() != 0) {
        if (EclipseGame::Get() != 0) {
            EclipseGame* g = EclipseGame::Get();
            OnlineFeatures* f = g->GetOnlineFeatures();
            ContentManager* target = f->contentManager2;
            if (target) {
                BuyDownloadMessage m;
                m.name = s;
                Messages::Send(&m, target);
                value = 1;
            }
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x006688A0_ScriptCommand_LOGTRACE.cpp
// FUNCTION: 0x006688A0
int ScriptCommand::LOGTRACE(int, int)
{
    ECBase::ECString msg;
    int args[2];
    args[1] = 0;
    args[0] = -1;

    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return -639;

    if (g_pVirtualMachine->StackPopObject(&args[0]) == 0)
        return -639;
    ECBase::ECString a;
    ECBase::ECString b;
    CGameObject* go = g_clientExoApp->GetGameObjectById(args[0]);
    if (go)
        go->vf18();
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get()) {
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x10e6, 0x14, L"%ls", msg.c_str());
        }
    }
    return 0;
}

// From src/Scripting/0x00668DB0_ScriptCommand_CHECKLINEOFSIGHTOBJECT.cpp
// FUNCTION: 0x00668DB0
int ScriptCommand::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
{
    int idA;
    int idB;
    Math::Vector4f vB;
    Math::Vector4f vA; vA.x = 0; vA.y = 0; vA.z = 0; vB.x = 0; vB.y = 0; vB.z = 0;
    int los = 0;
    if (g_pVirtualMachine->StackPopObject(&idA) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopObject(&idB) == 0)
        return -0x27f;
    CGameObject *a, *b; a = g_clientExoApp->GetGameObjectById(idA); b = g_clientExoApp->GetGameObjectById(idB);
    if (a != 0 && ((CCObject*)a->vf18()) != 0 && b != 0 && ((CCObject*)b->vf18()) != 0) {
        CCArea* area = ((CCObject*)a->vf18())->Area();
        *(__m128*)&vA = *(__m128*)&((CCObject*)a->vf18())->position;
        if (area != 0 && area->CGameObject_data.Get() != ((CCObject*)b->vf18())->areaId)
            return g_pVirtualMachine->StackPushInteger(0) != 0 ? 0 : -0x27e;
        {
            *(__m128*)&vB = *(__m128*)&((CCObject*)b->vf18())->position;
            if (area != 0) {
                vA.z = vA.z + g_lineOfSightEyeHeight;
                vB.z = vB.z + g_lineOfSightEyeHeight;
                los = area->LineOfSight(&vA, &vB, 0, -1, 0x24) ? 1 : 0;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(los) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x00668F30_ScriptCommand_TOSTRING.cpp
// FUNCTION: 0x00668F30
int ScriptCommand::TOSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECString t;
    ScriptStackValue v = { (((Stub*)&v)->ZeroDwords_0_4_8(), v.tag), v.value, v.owner };
    if (!g_pVirtualMachine->StackPopValue(&v))
        return -639;
    if (v.tag == 3)
        s.IntToWide((int)v.value);
    else if (v.tag == 4)
        s.FloatToWide(*(float*)&v.value);
    else if (v.tag == 6) {
        CGameObject* o = g_clientExoApp->GetGameObjectById((int)v.value);
        if (o) {
            const wchar_t* p;
            if (o->vf18()) {
                CCObject* info = (CCObject*)o->vf18();
                p = info->tagText.c_str();
            } else {
                s.Assign(L"OBJECT_INVALID");
                goto push;
            }
            s.Assign(p);
        }
    } else
        s.Assign(L"(can not cast variable to string)");
push:
    if (!g_pVirtualMachine->StackPushString(&s))
        return -638;
    return 0;
}

// From src/Scripting/0x00669370_ScriptCommand_GETNAMESTRREF.cpp
// FUNCTION: 0x00669370
int ScriptCommand::GETNAMESTRREF(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        value = o->nameAttribute.GetValueAddress()->stringId;
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x006693E0_ScriptCommand_SETTAG.cpp
// FUNCTION: 0x006693E0
int ScriptCommand::SETTAG(int, int)
{
    int objId;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopObject((int*)&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (tag.size() > 0 && obj != 0 && module != 0) {
        if (obj->vf18() != 0) {
            int attr = obj->CGameObject_data.Get();
            CCObject* slot = (CCObject*)obj->vf18();
            module->RemoveNamedSlot(&slot->tagText, attr);
            ((CCObject*)obj->vf18())->SetTag(&tag);
            attr = obj->CGameObject_data.Get();
            slot = (CCObject*)obj->vf18();
            module->SetNamedSlot(&slot->tagText, attr);
        }
    }
    return 0;
}

// From src/Scripting/0x00669550_ScriptCommand_CREATEOBJECT.cpp
// FUNCTION: 0x00669550
int ScriptCommand::CREATEOBJECT(int, int argc)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return -639;
    CScriptLocation* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&p) == 0)
        return -639;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    int active = 1;
    if (g_pVirtualMachine->StackPopInteger(&active) == 0)
        return -639;
    int c4 = 0;
    if (argc > 5) {
        if (g_pVirtualMachine->StackPopInteger(&c4) == 0)
            return -639;
    }
    unsigned int result = (unsigned int)-1;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area) {
        a = (int)(log((double)a) / log(2.0)) + 1;
        __declspec(align(1)) CResRef ref(resource);
        Math::Vector4f pos;
        pos.x = p->position.x;
        pos.y = p->position.y;
        pos.z = p->position.z;
        CCObject* obj = (CCObject*)area->CreateObject(a, (ResRef*)&ref, &pos);
        if (obj) {
            Math::Vector4f ori;
            ori.x = p->orientation.x;
            ori.y = p->orientation.y;
            ori.z = p->orientation.z;
            obj->SetOrientation((const __m128*)&ori);
            obj->SetActive(active != 0);
            if (name.size() != 0)
                obj->SetEventScript(&name);
            CCCreature* c = obj->GetCreature();
            if (c && c->creaturePoolRef.ptr != 0) {
                c->ResetPooledCreature();
                if (c4 != 0)
                    c->canDiePermanently = c4;
            }
            result = obj->CGameObject_data.Get();
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    {
        if (p) {
            Stub* dead = (Stub*)p;
            dead->NoOp();
            ::operator delete(dead);
            p = 0;
        }
        return 0;
    }
}

// From src/Scripting/0x00669850_ScriptCommand_GETMODULE.cpp
// FUNCTION: 0x00669850
int ScriptCommand::GETMODULE(int, int)
{
    int value = -1;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->CGameObject_data.Get();
    int r = g_pVirtualMachine->StackPushObject(value);
    return (r != 0) ? 0 : -638;
}

// FUNCTION: 0x0066A3B0
int ScriptCommand::GetWeaponCombatStat(int which, int)
{
    float local_c = -0.1f;
    int value = -1;
    int local_8 = -1;
    int local_4 = -1;
    int local_10 = 1;
    int pushed;
    if (g_pVirtualMachine->StackPopObject(&local_8) == 0)
        return 0xfffffd81;
    CCCreature* self = g_clientExoApp->GetCreatureById(local_8);
    switch (which) {
    case 0x2b5:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        if (self != 0)
            local_c = self->GetWeaponCombatRating(local_10);
        break;
    case 699:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        if (self != 0)
            value = self->GetWeaponBaseDamage(local_10);
        pushed = g_pVirtualMachine->StackPushInteger(value);
        goto check;
    case 700:
        if (self != 0 && self->stats.Get() != 0)
            value = 0;
        pushed = g_pVirtualMachine->StackPushInteger(value);
        goto check;
    case 0x2bd: {
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        CCCreature* target = g_clientExoApp->GetCreatureById(0xffffffff);
        if (self != 0 && target != 0)
            local_c = self->GetHandWeaponStrengthModifier(local_10);
        break;
    }
    case 0x2bf:
        if (g_pVirtualMachine->StackPopObject(&local_4) == 0)
            return 0xfffffd81;
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        {
            void* target = (void*)g_clientExoApp->GetCreatureById(local_4);
            if (self != 0 && target != 0)
                local_c = self->GetHandWeaponArmourPenetration(target, local_10);
        }
        break;
    default:
        goto end;
    }
    pushed = g_pVirtualMachine->StackPushFloat(local_c);
check:
    if (pushed == 0)
        return 0xfffffd82;
end:
    return 0;
}

static __forceinline SmartData::Attribute<Money*, SmartData::PointerMemberLookup>& GetMoneyAttribute(CCCreature* c)
{
    return c->inventory.Get()->money;
}

static __forceinline int GetMoneyTotal(Money* m)
{
    return m->total.Get();
}

static __forceinline void SetShowCredits(MusicController* mc, bool enabled)
{
    mc->endOfGameCredits = enabled;
}

// From src/Scripting/0x0066A5A0_ScriptCommand_SHOWSTARTMENU.cpp
// FUNCTION: 0x0066A5A0
int ScriptCommand::SHOWSTARTMENU(int, int argc)
{
    int flag = 0;
    if (argc > 0) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    if (SoundManager::Get()->music != 0) {
        MusicController* controller = SoundManager::Get()->music;
        SetShowCredits(controller, flag != 0);
    }
    g_clientExoApp->ReturnToStartMenu(flag != 0);
    if (flag != 0) {
        if (EclipseGame::Get() != 0) {
            ECBase::ECString s;
            CCCreature* c = g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
            if (c != 0) {
                if (c->inventory.Get() != 0) {
                    if (GetMoneyAttribute(c).Get() != 0) {
                        ECBase::ECString::Format(&s, L"%d", GetMoneyTotal(GetMoneyAttribute(c).Get()));
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474d4e59, &s, 0);
                    }
                }
            }
            IGUISystem* gs = g_clientExoApp->guiSystem;
            if (gs != 0) {
                GUI::GUICharacterRecord* o = (GUI::GUICharacterRecord*)gs->Scene(0);
                if (o != 0) {
                    double f = o->attr.Get();
                    ECBase::ECString::Format(&s, L"%.2f", f);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x51534143, &s, 0);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0066AA00
int ScriptCommand::SETGOLD(int, int)
{
    int amount = 0;
    int flag = 1;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup>& inv = c->inventory;
        int old = inv.Get()->money.Get()->total.Get();
        (*inv.Get()->money.GetValueAddress())->Subtract(old);
        (*inv.Get()->money.GetValueAddress())->Add(amount);
        if (g_clientExoApp->GetParty()->IsInParty(c->CGameObject_data.Get()) != 0 && flag != 0 && amount != old) {
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddMoney(amount - old);
        }
    }
    return 0;
}

// FUNCTION: 0x0066AB30
int ScriptCommand::ADDGOLD(int, int)
{
    int amount = 0;
    int flag = 1;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        (*c->inventory.Get()->money.GetValueAddress())->Add(amount);
        if (g_clientExoApp->GetParty()->IsInParty(c->CGameObject_data.Get()) != 0 && flag != 0 && amount != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddMoney(amount);
        }
    }
    return 0;
}

// From src/Scripting/0x0066B050_ScriptCommand_GETTACTICCOMMANDPARAM.cpp
// FUNCTION: 0x0066B050
int ScriptCommand::GETTACTICCOMMANDPARAM(int, int)
{
    int value = 0;
    int obj;
    int index;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    index = index - 1;
    PartyTacticEntry* entry = static_cast<PartyTacticEntry*>(PartyTactics::EntryOf(obj, index));
    if (entry != 0) {
        value = entry->commandParam.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066B8A0_ScriptCommand_GETCANLEVELUP.cpp
// FUNCTION: 0x0066B8A0
int ScriptCommand::GETCANLEVELUP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -638;
    int value = 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        unsigned char b = creature->canLevelUp.Get();
        value = b;
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -639;
}

// From src/Scripting/0x0066BA00_ScriptCommand_SETNAME.cpp
// FUNCTION: 0x0066BA00
int ScriptCommand::SETNAME(int, int)
{
    int id = -1;
    ECBase::ECString text;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (obj->tagText.operator==(L"gen00fl_dog")) {
            CCParty* party = g_clientExoApp->GetParty();
            if (party != 0)
                party->dogName = text;
        }
        obj->nameAttribute.GetValueAddress()->SetText(text);
        obj->nameAttribute.NotifyObservers();
    }
    return 0;
}

// From src/Scripting/0x0066BB30_ScriptCommand_GETCREATURERANK.cpp
// FUNCTION: 0x0066BB30
int ScriptCommand::GETCREATURERANK(int, int)
{
    int id = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        rank = creature->rank.Get();
    }
    return g_pVirtualMachine->StackPushInteger(rank) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066BBA0_ScriptCommand_GETNAME.cpp
// FUNCTION: 0x0066BBA0
int ScriptCommand::GETNAME(int, int)
{
    int id = -1;
    ECBase::ECString result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        result = *obj->nameAttribute.GetValueAddress()->GetText();
    } else {
        CCArea* area = g_clientExoApp->GetAreaById(id);
        if (area != 0) {
            result = *area->areaName.GetText();
        } else {
            CCModule* mod = g_clientExoApp->GetModuleById(id);
            if (mod != 0) {
                result = mod->ForScript_GetName();
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0066C1F0_ScriptCommand_CANUSECONDITIONEDABILITY.cpp
// FUNCTION: 0x0066C1F0
int ScriptCommand::CANUSECONDITIONEDABILITY(int, int)
{
    int obj;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (creature != 0) {
        CCCreatureStats* stats
            = ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                   SmartData::ObserverNotification>*)((char*)creature + 0x7c4))
                  ->Get();
        value = (stats->ForScript_CanUseConditionedAbility(a, b, 0) == 1);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// FUNCTION: 0x0066C340
int ScriptCommand::SETMAXINVENTORYSIZE(int, int)
{
    int size = 0;
    if (!g_pVirtualMachine->StackPopInteger(&size))
        return -639;
    int creature = -1;
    if (!g_pVirtualMachine->StackPopObject(&creature))
        return -639;
    if (creature == -1)
        creature = g_clientExoApp->GetControlledCreatureId();
    size = (size < 125 ? size : 125) > 1 ? (size < 125 ? size : 125) : 1;
    CCCreature* obj = g_clientExoApp->GetCreatureById(creature);
    if (obj) {
        Backpack* backpack = *(*obj->inventory.GetValueAddress())->backpack.GetValueAddress();
        if (!backpack)
            return 0;
        backpack->SetMaxInventorySize(size);
    }
    return 0;
}

// From src/Scripting/0x0066CAC0_ScriptCommand_GETMELEERINGPOSITION.cpp
// FUNCTION: 0x0066CAC0
int ScriptCommand::GETMELEERINGPOSITION(int, int)
{
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject((int*)&objectId) == 0)
        return -639;
    unsigned int index = 0;
    if (g_pVirtualMachine->StackPopInteger((int*)&index) == 0)
        return -639;
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    CCCreature* c = g_clientExoApp->GetCreatureById(objectId);
    if (c != 0) {
        MeleeRings* r = &c->meleeRings;
        if (index < (c->meleeRings.rings.RawFirst() ? (unsigned)(r->rings.RawLast() - c->meleeRings.rings.RawFirst()) : 0)) {
            MeleeRing* p = r->At(index);
            Math::Vector4f tmp;
            tmp.x = p->centre.x;
            tmp.y = p->centre.y;
            tmp.z = p->centre.z;
            *(__m128*)&pos = *(__m128*)&tmp;
        }
    }
    return g_pVirtualMachine->StackPushVector((float*)&pos) != 0 ? 0 : -638;
}

// From src/Scripting/0x0066CBA0_ScriptCommand_GETTHREATTABLESIZE.cpp
// FUNCTION: 0x0066CBA0
int ScriptCommand::GETTHREATTABLESIZE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int count = 0;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        std::vector<ThreatEntry>* v = &c->combatData->threatTable.entries;
        int size = (int)v->size();
        count = size;
    }
    return g_pVirtualMachine->StackPushInteger(count) ? 0 : -638;
}

// From src/Scripting/0x0066D120_ScriptCommand_GETCREATUREPROPERTYTYPE.cpp
// FUNCTION: 0x0066D120
int ScriptCommand::GETCREATUREPROPERTYTYPE(int, int)
{
    int id;
    int prop;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return -639;
    int value;
    char* creature = (char*)g_clientExoApp->GetCreatureById(id);
    value = 0;
    if (creature != 0) {
        SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage,
            SmartData::ObserverNotification>* a = (SmartData::Attribute<char*, SmartData::NoMemberLookup,
            SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4);
        if (a->Get() != 0) {
            char* p = ((SmartData::Attribute<char*, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>*)(creature + 0x7c4))
                          ->Get();
            value = ((CreatureProperties*)(p + 0x190))->ForScript_GetCreaturePropertyType(prop);
        }
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0066D580_ScriptCommand_GETNUMTACTICS.cpp
// FUNCTION: 0x0066D580
int ScriptCommand::GETNUMTACTICS(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0 && t->enabled.Get() != 0) {
        ECBase::ECDynArray<PartyTacticEntry*>* entries = t->tacticsList.GetValueAddress();
        int n = entries->size();
        value = n;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}

// From src/Scripting/0x0066D600_ScriptCommand_SETNUMTACTICS.cpp
// FUNCTION: 0x0066D600
int ScriptCommand::SETNUMTACTICS(int, int argc)
{
    int obj;
    unsigned count;
    int extra;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&count) == 0)
        return -639;
    extra = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&extra) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0) {
        void* v = t->tacticsList.GetValueAddress();
        int old;
        if (*(int*)((char*)v + 4) == 0)
            old = 0;
        else
            old = (*(int*)((char*)v + 8) - *(int*)((char*)v + 4)) >> 2;
        int diff = (int)count - old;
        t->SetNumTactics(count);
        if (diff > 0 && extra != 0) {
            CCParty* p = g_clientExoApp->GetParty();
            p->notifications.AddTacticsSlotAlert(obj, diff);
        }
    }
    return 0;
}

// FUNCTION: 0x0066D6D0
int ScriptCommand::GETPRCENABLED(int, int)
{
    unsigned int value = 0;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    AddInsManager* mgr = EclipseGame::Get()->GetAddInManager();
    unsigned int i = 0;
    if (i < mgr->GetCount()) {
        do {
            AddInRecord* rec = &(*mgr)[i];
            if (rec->w1c == name) {
                value = (*mgr)[i].field15d;
                if ((*mgr)[i].b15e != 0) {
                    if ((*mgr)[i].b15f == 0)
                        value = 0;
                }
                if ((*mgr)[i].b175 != 0) {
                    if ((*mgr)[i].b176 != 0)
                        break;
                }
                value = 0;
                break;
            }
            ++i;
        } while (i < mgr->GetCount());
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0066DC90_ScriptCommand_SETWORLDMAPLOCATIONSTATUS.cpp
// FUNCTION: 0x0066DC90
int ScriptCommand::SETWORLDMAPLOCATIONSTATUS(int argc, int argCount)
{
    int obj;
    int status;
    int flagInt;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return -639;
    flagInt = 0;
    if (argCount > 2) {
        if (g_pVirtualMachine->StackPopInteger(&flagInt) == 0)
            return -639;
    }
    bool flag = flagInt != 0;
    MapLocation* loc = (MapLocation*)g_clientExoApp->GetMapLocationById(obj);
    if (loc != 0)
        loc->SetStatus(status, flag);
    return 0;
}

// From src/Scripting/0x0066DD80_ScriptCommand_ISMODALABILITYACTIVE.cpp
// FUNCTION: 0x0066DD80
int ScriptCommand::ISMODALABILITYACTIVE(int, int)
{
    int flags = 0x80000000;
    int obj = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flags) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a
            = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4);
        char* p = (char*)a->Get();
        unsigned int f = flags;
        bool b = ((ECBase::ECDynArray<unsigned int>*)(p + 0xf8))->VectorContains(f);
        value = (b == true);
    }
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return (pushed != 0) ? 0 : -638;
}

// From src/Scripting/0x0066E040_ScriptCommand_IsPerceivingOrInAOE.cpp
// FUNCTION: 0x0066E040
int ScriptCommand::IsPerceivingOrInAOE(int param_1, int)
{
    unsigned int creatureId;
    unsigned int targetId;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject((int*)&creatureId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject((int*)&targetId) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(creatureId);
    if (c != 0) {
        bool r;
        if (param_1 == 0xaa) {
            unsigned int k = targetId;
            r = c->perceivedIds.Contains((const int*)&k);
        } else {
            r = c->IsInsideTriggerOrAOE(targetId);
        }
        value = (unsigned int)r;
    }
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : -638;
}

// From src/Scripting/0x0066E1F0_ScriptCommand_COMMANDSTARTCONVERSATION.cpp
// FUNCTION: 0x0066E1F0
int ScriptCommand::COMMANDSTARTCONVERSATION(int, int argc)
{
    ECBase::ECString name;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopResource(&name) == 0)
            return -639;
    }
    ECBase::ECString s(name);
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = master->commandHandler->NewCommand();
    Command* held = cmd;
    if (selfValid == 1) {
        CDataArrays* arr = new CDataArrays;
        arr->SetObject(0, obj);
        arr->SetString(0, &s);
        cmd->SetType(0x12);
        cmd->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)cmd) == 0)
        return -638;
    AIMaster* master2 = g_clientExoApp->aiMaster;
    CSCommandHandler* p2 = master2->commandHandler;
    p2->pool.Release(reinterpret_cast<unsigned int*>(&held));
    return 0;
}

// FUNCTION: 0x0066E710
int ScriptCommand::COMMANDATTACK(int, int argc)
{
    int ival;
    Command* made = 0;
    Command* cmd = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ival = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&ival) == 0)
            return -639;
    }
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    if (handler != 0) {
        made = handler->NewCommand();
        cmd = made;
        if (made != 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetObject(0, obj);
            arr->SetInteger(2, ival);
            made->SetType(1);
            made->data = arr;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, made) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066E860_ScriptCommand_COMMANDDEATHBLOW.cpp
// FUNCTION: 0x0066E860
int ScriptCommand::COMMANDDEATHBLOW(int, int argc)
{
    CommandPool* self = (CommandPool*)this;
    int value = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -639;
    }
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* pool = master->commandHandler;
    Command* cmd = 0;
    argc = (int)cmd;
    if (pool != 0) {
        cmd = pool->NewCommand();
        argc = (int)cmd;
        if (cmd != 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, value);
            arr->SetObject(0, (unsigned int)obj);
            cmd->data = arr;
            cmd->SetType('&');
            cmd->isStatic = 1;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    self->ReleaseCommand(&argc);
    return 0;
}

// From src/Scripting/0x0066E9D0_ScriptCommand_COMMANDTURN.cpp
// FUNCTION: 0x0066E9D0
int ScriptCommand::COMMANDTURN(int, int)
{
    float angle = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* pool = ai->commandHandler;
    Command* cmd = 0;
    Command* held = 0;
    if (pool != 0) {
        cmd = pool->NewCommand();
        held = cmd;
        if (cmd != 0) {
            CDataArrays* d = new CDataArrays();
            Math::Vector4f v;
            Vector3::FromAngle(&v.x, angle);
            v.y = v.y * -1.0;
            d->SetVector(0, &v);
            cmd->data = d;
            cmd->SetType(0x29);
            cmd->isStatic = 0;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)cmd) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(reinterpret_cast<unsigned int*>(&held));
    return 0;
}

// From src/Scripting/0x0066F080_ScriptCommand_COMMANDMOVETOLOCATION.cpp
// FUNCTION: 0x0066F080
int ScriptCommand::COMMANDMOVETOLOCATION(int, int argc)
{
    struct Defaults { Command* command; int flag; };
    Defaults defaults = Defaults();
    Command* cmd = defaults.command;
    Command* held = cmd;
    int mode = 1;
    int flag = defaults.flag;
    CScriptLocation* args;
    CommandPool* self = (CommandPool*)this;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&args) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* pool = master->commandHandler;
    if (pool != 0) {
        cmd = pool->NewCommand();
        held = cmd;
        CDataArrays* arr = new CDataArrays();
        arr->SetFlag(1, mode);
        arr->SetFlag(10, flag);
        Math::Vector4f v1;
        v1.x = args->position.x;
        v1.y = args->position.y;
        v1.z = args->position.z;
        arr->SetVector(0, &v1);
        Math::Vector4f v2;
        v2.x = args->orientation.x;
        v2.y = args->orientation.y;
        v2.z = args->orientation.z;
        arr->SetVector(1, &v2);
        cmd->SetType(0x14);
        cmd->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    if (args != 0) {
        CScriptLocation* deleting = args;
        reinterpret_cast<Stub*>(deleting)->NoOp();
        ::operator delete(deleting);
        args = 0;
    }
    self->ReleaseCommand(&held);
    return 0;
}

// FUNCTION: 0x0066F260
int ScriptCommand::COMMANDMOVETOOBJECT(int, int)
{
    Command* command = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int flag1;
    if (g_pVirtualMachine->StackPopInteger(&flag1) == 0)
        return -639;
    float minDist;
    if (g_pVirtualMachine->StackPopFloat(&minDist) == 0)
        return -639;
    int flag5;
    if (g_pVirtualMachine->StackPopInteger(&flag5) == 0)
        return -639;
    float maxDist = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&maxDist) == 0)
        return -639;
    if (maxDist < minDist)
        maxDist = minDist;

    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    if (handler != 0) {
        command = handler->NewCommand();
        CDataArrays* data = new CDataArrays();
        data->SetObject(0, obj);
        data->SetFlag(1, flag1);
        data->SetFloat(0, maxDist);
        data->SetFloat(1, minDist);
        data->SetFlag(5, flag5);
        command->SetType(0x15);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x0066F430
int ScriptCommand::COMMANDMOVEAWAYFROMOBJECT(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    float dist = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&dist) == 0)
        return -639;
    int flag;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;

    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    Command* command = 0;
    if (handler != 0) {
        command = handler->NewCommand();
        CDataArrays* data = new CDataArrays();
        data->SetObject(0, obj);
        data->SetFlag(1, flag);
        data->SetFloat(0, 0.5f);
        data->SetFloat(1, 0.0f);
        data->SetFloat(4, dist);
        data->SetFlag(5, 1);
        command->SetType(0x15);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x0066F5C0
int ScriptCommand::COMMANDFLY(int, int argc)
{
    CScriptLocation* loc = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&loc) == 0)
        return -639;
    int flag = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = master->commandHandler;
    Command* command = handler->NewCommand();
    command->SetType(0x2a);
    command->isStatic = 1;
    CDataArrays* data = new CDataArrays();
    Math::Vector4f v1;
    v1.x = loc->position.x;
    v1.y = loc->position.y;
    v1.z = loc->position.z;
    data->SetVector(0, &v1);
    Math::Vector4f v2;
    v2.x = loc->orientation.x;
    v2.y = loc->orientation.y;
    v2.z = loc->orientation.z;
    data->SetVector(1, &v2);
    data->SetFlag(0, flag != 0);
    command->data = data;
    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    if (loc != 0) {
        CScriptLocation* p = loc;
        reinterpret_cast<Stub*>(p)->NoOp();
        ::operator delete(p);
        loc = 0;
    }
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x0066F770
int ScriptCommand::COMMANDUSEOBJECT(int, int)
{
    int objectId;
    int useOption;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&useOption) == 0)
        return -639;

    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    CDataArrays* data = 0;
    Command* command = 0;
    if (handler != 0) {
        command = handler->NewCommand();
        data = new CDataArrays();
        data->SetObject(0, objectId);
        data->SetInteger(0, useOption);
        command->SetType(0x1f);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066F8B0_ScriptCommand_CommandEquipOrUnequipItem.cpp
// FUNCTION: 0x0066F8B0
int ScriptCommand::CommandEquipOrUnequipItem(int argc, int unused)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* pool = master->commandHandler;
    CDataArrays* data = 0;
    Command* made = 0;
    Command* cmd = 0;
    if (pool) {
        Command* active = pool->NewCommand();
        cmd = active;
        data = new CDataArrays();
        data->SetObject(0, obj);
        if (argc == 0x232) {
            argc = 0;
            int slot = -1;
            if (!this->PopEquipSlotAndWeaponSet(&argc, &slot))
                return -639;
            data->SetInteger(0, argc);
            data->SetInteger(1, slot);
            active->SetType(0x1d);
        } else {
            active->SetType(0x1e);
        }
        active->data = data;
        made = active;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)made) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(reinterpret_cast<unsigned int*>(&cmd));
    return 0;
}

// From src/Scripting/0x0066FA20_ScriptCommand_COMMANDSWITCHWEAPONSET.cpp
// FUNCTION: 0x0066FA20
int ScriptCommand::COMMANDSWITCHWEAPONSET(int, int)
{
    CommandPool* pool = (CommandPool*)this;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = master->commandHandler->NewCommand();
    Command* ref = cmd;
    CDataArrays* arr = new CDataArrays();
    arr->SetInteger(0, value);
    cmd->SetType('(');
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)cmd) == 0)
        return -638;
    pool->ReleaseCommand(&ref);
    return 0;
}

// From src/Scripting/0x0066FB30_ScriptCommand_CommandSheatheOrUnsheatheWeapons.cpp
// FUNCTION: 0x0066FB30
int ScriptCommand::CommandSheatheOrUnsheatheWeapons(int param_1, int argc)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = master->commandHandler->NewCommand();
    Command* held = cmd;
    CDataArrays* arr = new CDataArrays();
    if (argc == 0) {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    } else {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    }
    cmd->SetType(0x27);
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&held);
    return 0;
}

struct CmdHolder { Command* value; };
static __forceinline CmdHolder EmptyCmdHolder() { return CmdHolder(); }

// From src/Scripting/0x0066FC20_ScriptCommand_COMMANDPLAYANIMATION.cpp
// FUNCTION: 0x0066FC20
int ScriptCommand::COMMANDPLAYANIMATION(int, int argc)
{
    int useDefault;
    int animation = 0;
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = master->commandHandler;
    Command* holder;
    CmdHolder command = EmptyCmdHolder();
    holder = command.value;
    if (g_pVirtualMachine->StackPopInteger(&animation) == 0)
        return -639;
    int animationOption = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&animationOption) == 0)
            return -639;
    }
    int animationFlag = 0;
    if (argc > 2) {
        CVirtualMachine* vm = g_pVirtualMachine;
        if (vm->StackPopInteger(&animationFlag) == 0)
            return -639;
    }
    useDefault = 1;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopInteger(&useDefault) == 0)
            return -639;
    }
    if (handler != 0) {
        command.value = handler->NewCommand();
        holder = command.value;
        CDataArrays* data = new CDataArrays();
        int flag = 0;
        if (useDefault == 0)
            flag = 2;
        data->SetInteger(0, animation);
        data->SetInteger(2, animationOption);
        data->SetInteger(7, flag);
        data->SetFlag(4, animationFlag);
        command.value->SetType(0x0e);
        command.value->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, command.value) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&holder);
    return 0;
}

// From src/Scripting/0x0066FDB0_ScriptCommand_COMMANDWAIT.cpp
// FUNCTION: 0x0066FDB0
int ScriptCommand::COMMANDWAIT(int, int)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = master->commandHandler;
    CmdHolder current = EmptyCmdHolder();
    Command* saved = current.value;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (handler != 0) {
        current.value = handler->NewCommand();
        saved = current.value;
        CDataArrays* data = new CDataArrays();
        if (f <= 0.0f)
            f = 0.0f;
        int ms = (int)(f * 1000.0);
        data->SetInteger(0, ms);
        current.value->SetType(13);
        current.value->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)current.value) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&saved);
    return 0;
}

// From src/Scripting/0x0066FEF0_ScriptCommand_COMMANDJUMPTOOBJECT.cpp
// FUNCTION: 0x0066FEF0
int ScriptCommand::COMMANDJUMPTOOBJECT(int, int)
{
    CSCommandHandler* pool;
    {
        AIMaster* master = g_clientExoApp->aiMaster;
        pool = master->commandHandler;
    }
    int obj;
    CmdHolder current = EmptyCmdHolder();
    Command* rel[1];
    ScriptCommand* self = this;
    rel[0] = current.value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (pool != 0) {
        current.value = pool->NewCommand();
        rel[0] = current.value;
        CDataArrays* arr = new CDataArrays();
        arr->SetObject(0, obj);
        current.value->SetType(9);
        current.value->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)current.value) == 0)
        return -638;
    ((CommandPool*)self)->ReleaseCommand(rel);
    return 0;
}

// From src/Scripting/0x00670010_ScriptCommand_COMMANDJUMPTOLOCATION.cpp
// FUNCTION: 0x00670010
int ScriptCommand::COMMANDJUMPTOLOCATION(int, int)
{
    CSCommandHandler* handler;
    {
        AIMaster* master = g_clientExoApp->aiMaster;
        handler = master->commandHandler;
    }
    CScriptLocation* params;
    Command* cmd = 0;
    Command* cmds[1];
    ScriptCommand* self = this;
    cmds[0] = cmd;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&params) == 0)
        return -639;
    if (handler != 0) {
        cmd = handler->NewCommand();
        cmds[0] = cmd;
        CDataArrays* arrays = new CDataArrays();
        Math::Vector4f v1;
        v1.x = params->position.x;
        v1.y = params->position.y;
        v1.z = params->position.z;
        arrays->SetVector(0, &v1);
        Math::Vector4f v2;
        v2.x = params->orientation.x;
        v2.y = params->orientation.y;
        v2.z = params->orientation.z;
        arrays->SetVector(1, &v2);
        arrays->SetFlag(0, 1);
        arrays->SetObject(0, params->area);
        cmd->SetType(10);
        cmd->data = arrays;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    if (params != 0) {
        Stub* p = (Stub*)params;
        p->NoOp();
        delete p;
        params = 0;
    }
    ((CommandPool*)self)->ReleaseCommand(reinterpret_cast<unsigned int*>(cmds));
    return 0;
}

// FUNCTION: 0x006703C0
int ScriptCommand::COMMANDDOFUNCTION(int, int)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = master->commandHandler;
    Command* command = 0;
    CVirtualMachineScript* script;
    if (!g_pVirtualMachine->StackPopCommand(&script))
        return -639;

    if (handler) {
        command = handler->NewCommand();
        CDataArrays* data = new CDataArrays();
        command->SetType(6);
        command->data = data;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(2, command))
        return -638;
    if (command)
        reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x006704D0_ScriptCommand_COMMANDDOEVENT.cpp
// FUNCTION: 0x006704D0
int ScriptCommand::COMMANDDOEVENT(int, int)
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    Command* command = 0;
    CScriptEvent* ev;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&ev) == 0)
        return -639;
    if (ev != 0) {
        delete ev;
        ev = 0;
    }
    if (handler != 0) {
        command = handler->NewCommand();
        new CDataArrays();
        command->SetType(0x24);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x00670BE0_ScriptCommand_GETITEMSUBITEMS.cpp
// FUNCTION: 0x00670BE0
int ScriptCommand::GETITEMSUBITEMS(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0) {
        ECBase::ECDynArray<unsigned int>* items = item->runeSlots.GetValueAddress();
        ScriptArray* arr = new ScriptArray(items);
        if (g_pVirtualMachine->StackPushArray(arr) == 0)
            return -638;
    } else {
        ECBase::ECDynArray<unsigned int> list;
        ScriptArray* arr2 = new ScriptArray(&list);
        if (g_pVirtualMachine->StackPushArray(arr2) == 0)
            return -638;
    }
    return 0;
}

// From src/Scripting/0x00670EB0_ScriptCommand_FilterOrGetObjectsInShape.cpp
// FUNCTION: 0x00670EB0
int ScriptCommand::FilterOrGetObjectsInShape(int command, int argc)
{
    ScriptArray* input = 0;
    if (command == 0xc5 && !g_pVirtualMachine->StackPopArray(&input))
        return -639;
    int mask = 0x80000000;
    if (!g_pVirtualMachine->StackPopInteger(&mask))
        return -639;
    int shape = 0x80000000;
    if (!g_pVirtualMachine->StackPopInteger(&shape))
        return -639;
    CScriptLocation* loc = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(1, (void**)&loc))
        return -639;
    float radius = 65505.0f, angle, length;
    if (!g_pVirtualMachine->StackPopFloat(&length))
        return -639;
    if (!g_pVirtualMachine->StackPopFloat(&angle))
        return -639;
    if (!g_pVirtualMachine->StackPopFloat(&radius))
        return -639;
    int alive = 0;
    if ((command == 0x2a1 && argc > 6) || (command == 0xc5 && argc > 7)) {
        if (!g_pVirtualMachine->StackPopInteger(&alive))
            return -639;
    }
    ECBase::ECDynArray<unsigned int>* objects = 0;
    if (input)
        objects = new ECBase::ECDynArray<unsigned int>(*input->GetObjectVector());
    else if (loc) {
        unsigned int areaId = loc->area;
        CCArea* area = g_clientExoApp->GetAreaById(areaId);
        if (area)
            objects = new ECBase::ECDynArray<unsigned int>(area->objectIds);
    }
    if (objects) {
        unsigned int index = 0;
        if (objects->size() > index) {
            do {
                CClientExoApp* app = g_clientExoApp;
                CCObject* obj = app->GetObjectById(*(unsigned int*)objects->At(index));
                char keep = 0;
                if (obj && (unsigned char)obj->IsActive() && obj->IsOfTypeMask(mask) && (!alive || !obj->ForScript_IsDead())) {
                    switch (shape) {
                    case 2: {
                        Math::Vector4f d, p;
                        d.x = loc->orientation.x;
                        d.y = loc->orientation.y;
                        d.z = loc->orientation.z;
                        p.x = loc->position.x;
                        p.y = loc->position.y;
                        p.z = loc->position.z;
                        keep = Geometry::InCone2D(&obj->position, obj->PersonalSpace(), &p, &d, length, angle);
                        break;
                    }
                    case 1: {
                        Math::Vector4f p;
                        p.x = loc->position.x;
                        p.y = loc->position.y;
                        p.z = loc->position.z;
                        keep = (char)Geometry::WithinRadius2D(&obj->position, obj->PersonalSpace(), &p, length);
                        break;
                    }
                    }
                }
                if (keep)
                    ++index;
                else
                    objects->RemoveAt(index);
            } while (index < objects->size());
        }
    } else
        objects = new ECBase::ECDynArray<unsigned int>();
    ScriptArray result(objects);
    if (!g_pVirtualMachine->StackPushArray(&result))
        return -638;
    if (input) {
        delete input;
        input = 0;
    }
    if (loc) {
        delete loc;
        loc = 0;
    }
    delete objects;
    return 0;
}

static __forceinline int GetLocationArea(const CScriptLocation* loc)
{
    return loc->area;
}

// From src/Scripting/0x00671510_ScriptCommand_GetNearestObjects.cpp
// FUNCTION: 0x00671510
int ScriptCommand::GetNearestObjects(int command, int argc)
{
    int object = -1;
    ECBase::ECString text;
    int filter = -1;
    int type = 0;
    CScriptLocation* location;
    ECBase::ECDynArray<unsigned int> found;
    ECBase::ECDynArray<unsigned int> result;
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    location = 0;

    if (command == 0x1b1 || command == 0x1b3 || command == 0x1b4 || command == 0x7f) {
        if (!g_pVirtualMachine->StackPopObject(&object))
            return -639;
    } else if (command == 0x1b2) {
        if (!g_pVirtualMachine->StackPopEngineStructure(1, (void**)&location))
            return -639;
    }
    if (command == 0x1b3) {
        if (!g_pVirtualMachine->StackPopString(&text))
            return -639;
    } else if (command == 0x1b4) {
        if (!g_pVirtualMachine->StackPopInteger(&filter))
            return -639;
    } else if (command == 0x7f) {
        if (!g_pVirtualMachine->StackPopInteger(&type))
            return -639;
    }

    int flags, count;
    if (!g_pVirtualMachine->StackPopInteger(&flags))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&count))
        return -639;
    if (count <= 0)
        count = 1;

    if (command == 0x1b1 || command == 0x1b3 || command == 0x1b4 || command == 0x7f) {
        int a = 0;
        if (!g_pVirtualMachine->StackPopInteger(&a))
            return -639;
        int b = 0;
        if (!g_pVirtualMachine->StackPopInteger(&b))
            return -639;
        int c = 0;
        if ((command == 0x1b1 && argc > 5) || argc > 6) {
            if (!g_pVirtualMachine->StackPopInteger(&c))
                return -639;
        }
        CCObject* obj = g_clientExoApp->GetObjectById(object);
        if (obj) {
            CCArea* area = obj->Area();
            if (area)
                found = area->GetNearestObjects(obj, flags, count, &text, filter, type, a, b, c);
        }
    } else if (command == 0x1b2) {
        CClientExoApp* app = g_clientExoApp;
        Math::Vector4f temp;
        temp.x = location->position.x;
        temp.y = location->position.y;
        temp.z = location->position.z;
        *(__m128*)&position = *(__m128*)&temp;
        CCArea* area = (CCArea*)app->GetGameObjectById(GetLocationArea(location));
        if (area)
            found = area->GetNearestObjectsToLocation((Vector3*)&position, flags, count);
    }

    int size = found.size();
    int n;
    if (size < count) {
        size = found.size();
        n = size;
    } else {
        n = count;
    }
    result.resize(n);
    for (int i = 0; i < n; ++i)
        *(unsigned int*)result.At(i) = *(unsigned int*)found.At(i);

    ScriptArray* array = new ScriptArray(&result);
    if (!g_pVirtualMachine->StackPushArray(array))
        return -638;
    delete array;
    if (location) {
        delete location;
        location = 0;
    }
    return 0;
}

// From src/Scripting/0x00672200_ScriptCommand_APPLYEFFECTONPARTY.cpp
// FUNCTION: 0x00672200
int ScriptCommand::APPLYEFFECTONPARTY(int, int)
{
    int abilityId = 0;
    int excludeCreator = 0;
    int creatorId = -1;
    int durationType;
    CGameEffect* effect;
    float duration;
    if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&effect) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&creatorId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&excludeCreator) == 0)
        return -639;
    if (effect != 0) {
        CCPlayer* player = g_clientExoApp->player;
        if (player != 0 && player->party != 0) {
            CCParty* party = player->party;
            reinterpret_cast<CGameEffect*>(this)->Prepare(effect, durationType, duration, (unsigned int)creatorId, abilityId);
            ECBase::ECDynArray<unsigned int> ids(0);
            ids = party->activePartyIds;
            for (unsigned int i = 0; i < ids.size(); ++i) {
                CClientExoApp* app = g_clientExoApp;
                CCObject* obj = app->GetObjectById(*(unsigned int*)ids.At(i));
                if (obj != 0) {
                    Stub::ReturnFalse();
                    if ((unsigned int)creatorId != *(unsigned int*)ids.At(i) || excludeCreator == 0) {
                        CGameEffect* copy = new CGameEffect(*effect);
                        obj->AddEffect(copy);
                    }
                }
            }
        }
        if (effect != 0)
            delete effect;
    }
    return 0;
}

// From src/Scripting/0x00672410_ScriptCommand_GETITEMSININVENTORY.cpp
// FUNCTION: 0x00672410
int ScriptCommand::GETITEMSININVENTORY(int commandId, int argumentCount)
{
    ECBase::ECDynArray<unsigned int> items;
    int filter = 0;
    int mode = 1;
    ECBase::ECString tag;
    int extra = 0;
    int object = -1;
    if (!g_pVirtualMachine->StackPopObject(&object))
        return -0x27f;
    if (!g_pVirtualMachine->StackPopInteger(&mode))
        return -0x27f;
    if (!g_pVirtualMachine->StackPopInteger(&filter))
        return -0x27f;
    if (!g_pVirtualMachine->StackPopString(&tag))
        return -0x27f;
    if (argumentCount > 4 && !g_pVirtualMachine->StackPopInteger(&extra))
        return -0x27f;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(object);
    if (obj) {
        if (obj->objectType == DAT_00B593FC) {
            CCCreature* creature = obj->GetCreature();
            if (creature && creature->equipment.Get()) {
                if (mode > 0) {
                    ItemIteratorHandle it((ItemContainer*)creature->equipment.Get());
                    for (;;) {
                        if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false))
                            break;
                        if (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
                            if ((!filter || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->baseItemRow == filter) &&
                                (!tag.size() || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->tagText == tag)) {
                                unsigned int id = it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1;
                                items.push_back(id);
                            }
                        }
                        if (it.handle)
                            ((ItemIteratorImpl*)it.handle)->Next();
                    }
                }
                if (mode != 2) {
                    ItemContainer* equipment = (ItemContainer*)creature->inventory.Get();
                    if (extra) {
                        equipment = (ItemContainer*)((char*)equipment + 8);
                        ItemIteratorHandle it(((SmartData::Attribute<ItemContainer*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)equipment)->Get());
                        for (;;) {
                            if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false))
                                break;
                            if (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
                                if ((!filter || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->baseItemRow == filter) &&
                                    (!tag.size() || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->tagText == tag)) {
                                    unsigned int id = it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1;
                                    items.push_back(id);
                                }
                            }
                            if (it.handle)
                                ((ItemIteratorImpl*)it.handle)->Next();
                        }
                    } else {
                        ItemIteratorHandle it(equipment);
                        for (;;) {
                            if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false))
                                break;
                            if (it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) {
                                if ((!filter || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->baseItemRow == filter) &&
                                    (!tag.size() || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->tagText == tag)) {
                                    unsigned int id = it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1;
                                    items.push_back(id);
                                }
                            }
                            if (it.handle)
                                ((ItemIteratorImpl*)it.handle)->Next();
                        }
                    }
                }
            }
        } else if (obj->objectType == DAT_00B59400) {
            CCPlaceable* placeable = obj->AsPlaceable();
            if (placeable && placeable->inventory.Get()) {
                ItemIteratorHandle it((ItemContainer*)placeable->inventory.Get());
                for (;;) {
                    if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false))
                        break;
                    if ((it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) &&
                        (!tag.size() || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->tagText == tag)) {
                        unsigned int id = it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1;
                        items.push_back(id);
                    }
                    if (it.handle)
                        ((ItemIteratorImpl*)it.handle)->Next();
                }
            }
        } else if (obj->objectType == DAT_00B59403) {
            Store* placeable = obj->vf50();
            if (placeable && placeable->inventory.Get()) {
                ItemIteratorHandle it((ItemContainer*)placeable->inventory.Get());
                for (;;) {
                    if (!(it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false))
                        break;
                    if ((it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0) &&
                        (!tag.size() || ((CCItem*)(it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0))->tagText == tag)) {
                        unsigned int id = it.handle ? ((ItemIteratorImpl*)it.handle)->CurrentId() : -1;
                        items.push_back(id);
                    }
                    if (it.handle)
                        ((ItemIteratorImpl*)it.handle)->Next();
                }
            }
        }
    }
    ScriptArray* arr = new ScriptArray(&items);
    if (!g_pVirtualMachine->StackPushArray(arr))
        return -0x27e;
    delete arr;
    return 0;
}

// From src/Scripting/0x00672AC0_ScriptCommand_GETPARTYPOOLLIST.cpp
// FUNCTION: 0x00672AC0
int ScriptCommand::GETPARTYPOOLLIST(int, int)
{
    ECBase::ECDynArray<unsigned int> list;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0)
        list = *pl->party->poolMembers.GetValueAddress();
    ScriptArray arr(&list);
    if (g_pVirtualMachine->StackPushArray(&arr) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x00672CC0_ScriptCommand_GetObjectsInAreaOrAOE.cpp
// FUNCTION: 0x00672CC0
int ScriptCommand::GetObjectsInAreaOrAOE(int id, int argc)
{
    int objectId;
    if (!g_pVirtualMachine->StackPopObject(&objectId))
        return -639;
    ECBase::ECDynArray<unsigned int>* objectVector = 0;
    ECBase::ECDynArray<unsigned int> objects;
    if (id == 0x2c3) {
        ECBase::ECString tag;
        if (argc > 1 && !g_pVirtualMachine->StackPopString(&tag))
            return -639;
        CCArea* area = g_clientExoApp->GetAreaById(objectId);
        if (area) {
            if (tag.empty())
                objectVector = &area->objectIds;
            else
                g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, (int)area, &objects);
        }
    } else {
        CCAreaOfEffectObject* aoe = (CCAreaOfEffectObject*)g_clientExoApp->GetAreaOfEffectObjectById(objectId);
        if (aoe)
            aoe->GetCreaturesInside(&objects);
    }
    if (!objectVector)
        objectVector = &objects;
    ScriptArray* param = new ScriptArray(objectVector);
    if (!g_pVirtualMachine->StackPushArray(param))
        return -638;
    delete param;
    return 0;
}

// From src/Scripting/0x00673030_ScriptCommand_CLEARTHREATTABLE.cpp
// FUNCTION: 0x00673030
int ScriptCommand::CLEARTHREATTABLE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->combatData->threatTable.Resize(0);
    return 0;
}

// From src/Scripting/0x00673280_ScriptCommand_COMMANDMOVETOMULTILOCATIONS.cpp
// FUNCTION: 0x00673280
int ScriptCommand::COMMANDMOVETOMULTILOCATIONS(int, int)
{
    CDataArrays* data = 0;
    ScriptArray* arr = 0;
    if (g_pVirtualMachine->StackPopArray(&arr) == 0)
        return -639;
    int b;
    ECBase::ECDynArray<float*>* elems;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    int c = 0;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;

    int count = arr->Size();
    elems = (ECBase::ECDynArray<float*>*)arr->GetStructureVector();
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = master->commandHandler;
    Command* cmd = 0;
    if (handler != 0) {
        Command* current = handler->NewCommand();
        cmd = current;
        data = new CDataArrays();
        current->SetType(0x16);
        current->data = data;
        for (int i = 0; i < count; ++i) {
            float* p = *static_cast<float**>(elems->At(i));
            if (p != 0) {
                Math::Vector4f v;
                v.x = p[0];
                v.y = p[1];
                v.z = p[2];
                data->SetVector(i + 5, &v);
            }
        }
        data->SetInteger(4, count);
        if (b >= count)
            b = count - 1;
        data->SetInteger(5, b);
        data->SetInteger(6, b);
        data->SetFlag(1, a);
        data->SetFlag(0xf, c);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void*)(int)cmd) == 0)
        return -638;
    if (elems != 0)
        elems->DeleteAll(false);
    if (arr != 0) {
        ScriptArray* old = arr;
        old->~ScriptArray();
        ::operator delete(old);
        arr = 0;
    }
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x006734B0_ScriptCommand_GETABILITIESDUETOAOES.cpp
// FUNCTION: 0x006734B0
int ScriptCommand::GETABILITIESDUETOAOES(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    ECBase::ECDynArray<int> list;
    if (creature != 0) {
        ECBase::ECDynArray<unsigned int>* triggers = &creature->triggerSet;
        if (triggers != 0) {
            for (unsigned int i = 0; i < triggers->size(); ++i) {
                CCAreaOfEffectObject* aoe = (CCAreaOfEffectObject*)g_clientExoApp->GetAreaOfEffectObjectById(*triggers->GetOrDefault(i));
                int ability;
                if (aoe != 0 && (ability = aoe->abilityId) != 0)
                    list.push_back(ability);
            }
        }
    }
    ScriptArray* param = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    delete param;
    return 0;
}

// From src/Scripting/0x00673D70_ScriptCommand_GetEffectsOrHasEffects.cpp
// FUNCTION: 0x00673D70
int ScriptCommand::GetEffectsOrHasEffects(int effectType, int argc)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int type;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    int flag;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopObject(&creator) == 0)
            return -639;
    }
    int durationType = 0;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
            return -639;
    }
    int effectId = -1;
    if (argc > 5) {
        if (g_pVirtualMachine->StackPopInteger(&effectId) == 0)
            return -639;
    }
    CGameObject* go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder* holder = 0;
    if (go != 0)
        holder = (EffectsHolder*)go->AsEffectsHolder();
    ScriptArray::StructureArray* vec = new ScriptArray::StructureArray();
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == 0x2c8) {
        ScriptArray* arr = new ScriptArray(3, vec);
        if (g_pVirtualMachine->StackPushArray(arr) == 0)
            return -638;
        delete arr;
    } else if (effectType == 0xb1) {
        unsigned int n = vec->size();
        int r = 0u < n;
        if (g_pVirtualMachine->StackPushInteger(r) == 0)
            return -638;
    }
    delete vec;
    return 0;
}

// From src/Scripting/0x00674260_ScriptCommand_GETITEMPROPERTIES.cpp
// FUNCTION: 0x00674260
int ScriptCommand::GETITEMPROPERTIES(int, int)
{
    int flag = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    ECBase::ECDynArray<int> v;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->CollectProperties((std::vector<unsigned int>*)&v, flag != 0);
    ScriptArray* p = new ScriptArray(&v);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    delete p;
    return 0;
}

// From src/Scripting/0x00674590_ScriptCommand_REMOVEEFFECT.cpp
// FUNCTION: 0x00674590
int ScriptCommand::REMOVEEFFECT(int, int)
{
    int objId;
    CGameEffect* obj = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&obj) == 0)
        return -639;
    CGameObject* go = g_clientExoApp->GetGameObjectById(objId);
    EffectsHolder* h = (EffectsHolder*)go->AsEffectsHolder();
    if (h != 0) {
        if (obj != 0) {
            if (obj->durationType != 6 && obj->durationType != 5) {
                h->RemoveMatchingEffects(&EffectMatcherVector((EffectMatcher::Fn)&EffectMatcher::IdIs, obj->id, false), false);
            }
        }
    }
    if (obj != 0) {
        delete obj;
    }
    return 0;
}

// From src/Scripting/0x006747F0_ScriptCommand_REMOVEITEMVFX.cpp
// FUNCTION: 0x006747F0
int ScriptCommand::REMOVEITEMVFX(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(obj);
    if (item != 0) {
        EffectMatchRule entry;
        EffectMatcherVector filter((EffectMatcher::Fn)EffectMatcher::TypeIs, 4, false);
        entry.fn = (void*)EffectMatcher::IdIs;
        entry.value = id;
        entry.flag = false;
        filter.PushBack(&entry);
        item->immediate = true;
        item->RemoveMatchingEffects(&filter, false);
        item->immediate = false;
    }
    return 0;
}

static __forceinline unsigned short GetOriginalType(const CAppearance* a)
{
    return a->originalAppearanceType;
}

static __forceinline CAppearance* GetCreatureAppearance(const CCCreature* c)
{
    return c->appearance;
}

// From src/Scripting/0x00674C80_ScriptCommand_SETAPPEARANCETYPE.cpp
// FUNCTION: 0x00674C80
int ScriptCommand::SETAPPEARANCETYPE(int, int argc)
{
    int none = -1;
    int zero = 0;
    int objectId = none;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    CAppearance* newApp = 0;
    int type = zero;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    int subType;
    subType = 0;
    if (argc >= 3 && g_pVirtualMachine->StackPopInteger(&subType) == 0)
        return -639;
    if (type != none && type <= zero)
        return 0;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    CAppearance* app = creature->appearance;
    if (app == 0)
        return 0;
    if (subType != zero && type > zero)
        app->SetOriginalType((unsigned short)type);
    if ((unsigned short)type != app->GetAppearanceType()) {
        newApp = new CAppearance();
        newApp->CopyFrom(app);
        if (type == none) {
            newApp->SizeFromAprBase(GetOriginalType(app));
        } else {
            newApp->SizeFromAprBase((unsigned short)type);
            Multithreading::SynchSafePointer<int> ref(0);
            newApp->morphRef = *(Multithreading::SynchSafePointer<void>*)&ref;
        }
        if (creature->GetAnimation()) {
            unsigned char flags = creature->GetAnimation()->flags;
            if (!(flags & (unsigned char)newApp->GetModelKind(0)))
                goto cleanup;
        }
        {
            if (creature->modelBuildAllowed) {
                creature->SetAppearance(newApp, false, false, false);
            } else {
                creature->appearance->SizeFromAprBase(newApp->GetAppearanceType());
                Multithreading::SynchSafePointer<int> ref2(0);
                GetCreatureAppearance(creature)->morphRef = *(Multithreading::SynchSafePointer<void>*)&ref2;
            }
        }
    cleanup:
        if (newApp != 0)
            delete newApp;
    }
    return 0;
}

// From src/Scripting/0x00674E90_ScriptCommand_READINIENTRY.cpp
// FUNCTION: 0x00674E90
int ScriptCommand::READINIENTRY(int, int)
{
    IniFile ini;
    ECBase::ECString value;
    ECBase::ECString section;
    ECBase::ECString key;
    if (g_pVirtualMachine->StackPopString(&section) == 0) {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&key) == 0) {
        return -639;
    }
    if (section != &ECBase::ECString("OnlineOptions")) {
        ECBase::ECString path = g_ClientOptions->str550 + L"DragonAge.ini";
        if (!ini.ReadIniString(&value, &path, &section, &key)) {
            value = "";
        }
        static ECBase::ECString g_debugOptionsKey(L"DebugOptions");
        static ECBase::ECString g_skipCharGenKey(L"SkipCharGen");
        if (EclipseGame::Get()->f251 != 0 &&
            section.EqualsNoCase(&g_debugOptionsKey) &&
            key.EqualsNoCase(&g_skipCharGenKey)) {
            value.Assign(L"1");
        }
    } else {
        ECBase::ECString denied("Access Denied");
        value = denied;
    }
    if (g_pVirtualMachine->StackPushString(&value) == 0) {
        return -638;
    }
    return 0;
}
