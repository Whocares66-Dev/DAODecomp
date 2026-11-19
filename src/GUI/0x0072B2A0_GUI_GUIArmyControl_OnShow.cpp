namespace GUI {
class GUIScene {
public:
    int OnShow();
};
}

namespace GUI {
class GUIArmyControl {
public:
    int OnShow();
};
}
// FUNCTION: 0x0072B2A0
int GUI::GUIArmyControl::OnShow()
{
    return ((GUI::GUIScene*)this)->OnShow();
}
