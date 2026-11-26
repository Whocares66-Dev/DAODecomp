// Candidate for 0x0072D840 GUI::GUIGeneralScoreboard::Close.

#include "ECBase/ECDynArray.h"
namespace ECBase {
class unk_ptr;

}

namespace Stub {
class Holder {
public:
    ECBase::ECDynArray<ECBase::unk_ptr>* GetAddress_0xC();
};
}

namespace GUI {
class GUIScene {
public:
    virtual void Close();
    int pad0[47];
};

class GUIGeneralScoreboard : public GUIScene {
public:
    Stub::Holder GUIGeneralScoreboard_data;
    virtual void Close();
};
}

// FUNCTION: 0x0072D840
void GUI::GUIGeneralScoreboard::Close()
{
    GUI::GUIScene::Close();
    GUIGeneralScoreboard_data.GetAddress_0xC()->DestroyAll(0);
}
