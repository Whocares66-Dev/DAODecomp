#pragma once
// GUI::GUIManager: the GUI's manager singleton. Members are declared as matched functions need them.
#include "ECBase/ECString.h"
namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, const ECBase::ECString& column);
};
}
