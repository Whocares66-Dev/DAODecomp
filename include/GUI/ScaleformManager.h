#pragma once
// GUI::ScaleformManager (allocated 0x204 bytes: GUISystem::Initialize 0x00523DD0 pushes 0x204 before the constructor
// 0x00517790): the Scaleform movie host, owned by the GUISystem. Base Messages::MessageReceiver (its StaticClassInfo links
// straight to MessageReceiver's, GetClassInfo 0x00517BF0).
// INTERFACE ONLY: the data members (loader, movie def/view caches, movie set, hovered/dragged vectors, commands, atlas, the
// SmartObject at +0x138 and attributes after it) are not declared yet: they need GFx loader and cache types, so the class
// must not be instantiated or sized from this header (the constructor, copy constructor, Clone and destructor stay in
// their private-view files until the layout is real).
#include "Messages/MessageReceiver.h"
#include "Messages/ClassInfo.h"
#include "ECBase/ECString.h"
namespace GUI {
class ScaleformManager : public Messages::MessageReceiver {
public:
    DAO_DECLARE_CLASS_INFO(&Messages::MessageReceiver::s_classInfo)
    virtual Messages::ClassInfo* GetClassInfo();  // slot 0, 0x00517BF0
    virtual void* Clone();  // slot 1, 0x005182D0
    virtual int RegisterClass();  // slot 2, 0x00517C20
    virtual void RegisterMessageHandlers();  // slot 3, 0x005166C0
    virtual ~ScaleformManager();  // slot 4, 0x00518340 (deleting)
    void DeliverAllTokens(bool paused);  // 0x00511CA0
    bool HasMovie(const ECBase::ECString& name);  // 0x005117C0
    void HideMovie(const ECBase::ECString& name);  // 0x00511990
    void RemoveMovie(const ECBase::ECString& name, bool alsoUnload);  // 0x005151C0
    void Update(float a, float b, bool paused);  // 0x00516760
    void UpdateAllLayouts();  // 0x00511D20
};
}
