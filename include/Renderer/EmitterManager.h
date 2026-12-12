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
    virtual void BeginUpdate(Graphics::ISceneInstance *scene, ICameraInternal *camera); // override slot 3, 0x0046E040
    virtual void WaitForUpdate();            // override slot 4, 0x0046D450
    virtual void AddObject(Graphics::IBaseObject *object);               // override slot 5, 0x0046DE10
    virtual void RemoveObject(Graphics::IBaseObject *object);            // override slot 7, 0x0046DF50
    virtual void OnObjectEvent(Graphics::IBaseObject *object, int kind); // override slot 8, 0x00810D30
    EmitterManager(Graphics::ISceneInstance *scene);                     // 0x0046DD80

    static int s_updateEnabled;

    Multithreading::TaskGroup taskGroup;                                       // +0xC
    ECBase::ECDynArray<Physics::Contact> contacts;                             // +0x40 structs.csv
    ECBase::ECDynArray<GraphicsStructures::ObjectNodeEmitter *> splatEmitters; // +0x50
    bool lockSplatBuffers;                                                     // +0x60
    char pad_0061[0x3]; // +0x61 to the end, nothing proves a field
};
} // namespace Renderer
