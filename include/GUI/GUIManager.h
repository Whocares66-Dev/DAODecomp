#pragma once
// GUI::GUIManager: the GUI's manager singleton. Members are declared as matched functions need them.
#include "ECBase/ECString.h"
namespace GUI {
// the screen rectangle GetScreenRect returns (by hidden pointer; GUISystem keeps a copy at +0xF0)
struct ScreenRect { int left, top, right, bottom; ScreenRect() : left(0), top(0), right(0), bottom(0) {} };
class GUIManager {
public:
    static GUIManager* Get();
    ScreenRect GetScreenRect();  // 0x00522BB0
    bool Initialize();  // 0x00522B70
    bool DestroyInstance();  // 0x00522B90
    void PlaySound(void* eventName);  // 0x00522BF0
    void PlayGUISound(int row, const ECBase::ECString& column);
};
}
