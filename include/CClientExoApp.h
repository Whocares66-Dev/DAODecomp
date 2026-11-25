#pragma once
// CClientExoApp: the client application object (g_clientExoApp, 0x00C327EC). The one definition of the class.
// From the exe: one base, SmartData::SmartObject at +0 (its tables are overridden in slots 0-4: GetClassInfo 0x005D94E0,
// Clone 0x005DC190, RegisterClass 0x005DC3A0, RegisterMessageHandlers 0x005DC380, destructor 0x005DB4A0);
// sizeof 0x2F0 (data/structs.csv). Members: padding until a function here proves them (tools/classview.py CClientExoApp).
#include "SmartData/SmartObject.h"

class CCObject;
class CCParty;
class CCCreature;
class CItem;
class CCItem;
class ItemPossessor;
class CCArea;
class CCModule;
class CProjectile;
class CProjectileManager;
class CCPlayer;
class GameModeController;
class IGUISystem;
class AIMaster;
class RIMTreeManager;
class CGameObjectArray;
class SaveLoadProxy;
class CGameObject;
class CCTrigger;
class CCPlaceable;
namespace Pathfinding { class World; }

class CCSoundObject;
class CClientExoApp : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    CCModule* GetModule();                     // 0x005D4FC0: looks up +0x2B8 (moduleId)
    void* GetCamera();                         // 0x005D5000: [[+0x114]+0x74]+0x58
    CCParty* GetParty();                       // 0x005D57C0: the player's (+0xD0) +0x58
    CCItem* GetItemById(unsigned int id);      // 0x005D5870 (the item object by id)
    CCCreature* GetCreatureById(unsigned int id);  // 0x005D58C0
    ItemPossessor* GetItemPossessorById(unsigned int id);  // 0x005D5C20
    CCArea* GetAreaById(unsigned int id);      // 0x005D5960
    CProjectile* GetProjectileById(unsigned int id);  // 0x005D5AF0
    CCObject* GetObjectById(unsigned int id);  // 0x005D5BE0
    CCSoundObject* GetSoundObjectById(unsigned int id);  // 0x005D59B0
    CGameObject* GetGameObjectById(unsigned int id);  // 0x005D5840
    CCTrigger* GetTriggerById(unsigned int id);       // 0x005D5AA0
    CCPlaceable* GetPlaceableById(unsigned int id);   // 0x005D5B40
    CCObject* GetAreaOfEffectObjectById(unsigned int id);  // 0x005D5B90
    int GetControlledCreatureId();             // 0x005D5CA0: the player's (+0xD0) +0x5C, or -1
    CCCreature* GetControlledCreature();       // 0x005D5CC0: the controlled creature (+0xD0 player, +0x5C id), or 0
    CCArea* GetControlledCreatureArea();       // 0x005D6B30
    int GetGameMode();                         // 0x005D5E70: the game mode controller's (+0x114) mode, or -1

    // fields: data/structs.csv (CClientExoApp), each with the instruction that reaches it
    char pad58[0xC0 - 0x58];
    RIMTreeManager* moduleResourceManager;     // +0xC0: 0x0070717C mov edi,[eax+0xc0] in SharedCharacterStage's constructor
    char padC4[0xCC - 0xC4];
    CGameObjectArray* objectArray;             // +0xCC: 0x007E57E6 mov ecx,[ecx+0xcc] in CCAreaOfEffectObject's constructor
    CCPlayer* player;                          // +0xD0: 0x005DB989 mov [esi+0xd0],eax in Initialize
    char padD4[0x104 - 0xD4];
    CProjectileManager* projectileManager;     // +0x104: 0x005D5125 mov [esi+0x104],eax in LoadModuleResources
    char pad108[0x114 - 0x108];
    GameModeController* gameModeController;    // +0x114: 0x005D5E70 mov ecx,[ecx+0x114] in GetGameMode
    Pathfinding::World* pathfindingWorld;      // +0x118: 0x006B6079 mov ecx,[edx+0x118] in CCCreature::OnPositionChanged
    char pad11C[0x150 - 0x11C];
    SaveLoadProxy* saveLoadProxy;              // +0x150: 0x006BE295 mov ecx,[eax+0x150] in CCCreature::BuildModel
    char pad154[0x158 - 0x154];
    IGUISystem* guiSystem;                     // +0x158: 0x005D4F25 mov [ecx+0x158],esi in SetGUISystem
    __forceinline IGUISystem* GetGUISystem() { return guiSystem; }  // inline in the exe's callers
    char pad15C[0x1AC - 0x15C];
    AIMaster* aiMaster;                        // +0x1AC: 0x0079AE27 mov ecx,[eax+0x1ac] in CCTrigger::~CCTrigger
    char pad1B0[0x2F0 - 0x1B0];
};

extern CClientExoApp* g_clientExoApp;
