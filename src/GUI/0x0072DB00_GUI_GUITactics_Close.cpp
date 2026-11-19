namespace GUI {
class GUIScene {
public:
    int Close();
};
}

namespace GUI {
class GUITactics {
public:
    int Close();
};
}
// FUNCTION: 0x0072DB00
int GUI::GUITactics::Close()
{
    return ((GUI::GUIScene*)this)->Close();
}
