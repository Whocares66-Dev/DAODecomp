namespace GUI {
class GUISystem {
public:
    int Shutdown(int);
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    int Shutdown(int a0);
};
}
// FUNCTION: 0x006065B0
int GUI::DragonAgeGUISystem::Shutdown(int a0)
{
    return ((GUI::GUISystem*)this)->Shutdown(a0);
}
