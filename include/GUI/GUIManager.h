#pragma once
// GUI::GUIManager: the GUI's manager singleton. sizeof 0x58 (push 0x58 before ctor 0x005229C0 in Initialize): exactly the SmartData::SmartObject
// base (RTTI bases: SmartObject, with MessageObserver/Observable/ObserverNotification inside it); the constructors 0x005229C0 / 0x005229F0 store only the
// base vftables (+0, +8, +0x1C, +0x20) after the SmartObject constructor 0x005C5CA0, so the class adds no data members.
#include "ECBase/ECString.h"
#include "SmartData/SmartObject.h"
namespace GUI {
// the screen rectangle GetScreenRect returns (by hidden pointer; GUISystem keeps a copy at +0xF0)
struct ScreenRect { int left, top, right, bottom; ScreenRect() : left(0), top(0), right(0), bottom(0) {} };
class GUIManager : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();  // slot 0, 0x00522AD0
    virtual void* Clone();  // slot 1, 0x00522AE0
    virtual int RegisterClass();  // slot 2, 0x00522C10
    virtual ~GUIManager();  // slot 4, 0x00522B50 (scalar deleting; slot 3 is the inherited no-op)
    static GUIManager* Get();
    ScreenRect GetScreenRect();  // 0x00522BB0
    bool Initialize();  // 0x00522B70
    bool DestroyInstance();  // 0x00522B90
    void PlaySound(void* eventName);  // 0x00522BF0
    void PlayGUISound(int row, const ECBase::ECString& column);
};
}
typedef char GUIManager_size[sizeof(GUI::GUIManager) == 0x58 ? 1 : -1];
