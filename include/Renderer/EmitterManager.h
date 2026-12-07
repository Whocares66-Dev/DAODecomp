#pragma once
// Drafted by tools/gen_headers.py for Renderer::EmitterManager: verify and fix;
// every line is from what matched files prove. sizeof 0x64 (structs.csv /
// matched files), 0 virtual slots own, 6 overrides.
#include "ECBase/ECDynArray.h"
#include "Graphics/ISceneSubManager.h"
#include "Multithreading/TaskGroup.h"
#include "Physics/Contact.h"
#include <vector>
#include <stddef.h>
namespace Graphics { class ISceneInstance; }
namespace GraphicsStructures
{
class ObjectNodeEmitter;
}

namespace Renderer
{
class EmitterManager : public Graphics::ISceneSubManager
{
  public:
    virtual ~EmitterManager(); // override slot 0, 0x0046D960
    virtual void BeginUpdate(Graphics::ISceneInstance *unused1,
                             void *unused2); // override slot 3, 0x0046E040
    virtual void WaitForUpdate();            // override slot 4, 0x0046D450
    virtual void AddObject(void *object);    // override slot 5, 0x0046DE10
    virtual void RemoveObject(void *object); // override slot 7, 0x0046DF50
    virtual void OnObjectEvent(void *object,
                               int kind); // override slot 8, 0x00810D30
    EmitterManager(void *owner);          // 0x0046DD80

    static int s_updateEnabled;

    Multithreading::TaskGroup taskGroup;                                       // +0xC
    ECBase::ECDynArray<Physics::Contact> contacts;                             // +0x40 structs.csv
    ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter *> splatEmitters; // +0x50
    bool lockSplatBuffers;                                                     // +0x60
    char pad_0061[0x3]; // +0x61 to the end, nothing proves a field
};
} // namespace Renderer
typedef char Renderer__EmitterManager_off_taskGroup[offsetof(Renderer::EmitterManager, taskGroup) == 0xC ? 1 : -1];
typedef char Renderer__EmitterManager_off_contacts[offsetof(Renderer::EmitterManager, contacts) == 0x40 ? 1 : -1];
typedef char
    Renderer__EmitterManager_off_splatEmitters[offsetof(Renderer::EmitterManager, splatEmitters) == 0x50 ? 1 : -1];
typedef char Renderer__EmitterManager_off_lockSplatBuffers[offsetof(Renderer::EmitterManager, lockSplatBuffers) == 0x60
                                                               ? 1
                                                               : -1];
typedef char Renderer__EmitterManager_size[sizeof(Renderer::EmitterManager) == 0x64 ? 1 : -1];
