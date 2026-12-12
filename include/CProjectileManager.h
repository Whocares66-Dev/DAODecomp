#pragma once
// The client's projectile manager, 0x3C bytes (0x005D50FC push 0x3C in
// CClientExoApp::LoadModuleResources). vftable 0x00B0D928: RemoveProjectile,
// RemoveAllProjectiles, the scalar deleting destructor 0x00679C60, Update.
#include "FixedArray.h"
#include "Core/ListQueue.h"
#include "ECBase/ECDynArray.h"

class CProjectile;
class CCArea;

class CProjectileManager
{
  public:
    CProjectileManager();                           // 0x00679C80
    virtual void RemoveProjectile(unsigned int id); // slot 0: 0x00679B90
    virtual void RemoveAllProjectiles();            // slot 1: 0x006799A0
    virtual ~CProjectileManager();                  // slot 2: 0x00679A90
    virtual void Update(float dt);                  // slot 3: 0x00679D20

    // ReleaseLookAtAndProjectiles calls this folded wrapper for virtual slot 0.
    __declspec(noinline) void ReleaseProjectile(unsigned int id) // 0x006796E0
    {
        RemoveProjectile(id);
    }

    // DestroyContents calls this folded wrapper for virtual slot 1.
    __declspec(noinline) void ClearProjectiles() // 0x00442940
    {
        RemoveAllProjectiles();
    }

    CProjectile *NewProjectile();                                // 0x00679670: new CProjectile (this unused)
    unsigned int PickTargetHook(int result);                     // 0x006797D0
    void InitTargetHookTables();                                 // 0x00679840
    void RemoveProjectilesStuckInTarget(unsigned int targetId);  // 0x00679A00
    void StartProjectile(CProjectile *projectile, CCArea *area); // 0x00679B10
    void AddProjectile(CProjectile *projectile, CCArea *area);   // 0x00679EA0

    // hook ids; out-of-range reads give FixedArray<int>::s_default 0x00C34BCC (the object-id arrays,
    // FixedArray<unsigned int>, use 0x00C34AA0)
    FixedArray<int> hitHooks;                 // +0x04 0x00679CAA
    FixedArray<int> missHooks;                // +0x0C 0x00679CBA
    FixedArray<int> result4Hooks;             // +0x14 0x00679CCC
    Core::ListQueue<unsigned int> active;     // +0x1C 0x00679CE3
    ECBase::ECDynArray<unsigned int> loading; // +0x2C 0x00679CF2
};
