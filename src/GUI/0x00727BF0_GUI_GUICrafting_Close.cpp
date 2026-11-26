// Candidate for 0x00727BF0 GUI::GUICrafting::Close. Check: python tools/daocheck.py <this file>

#include "Stub.h"
#include "ECBase/ECDynArray.h"

class unk_ptr;

namespace GUI {
class GUIScene {
public:
    virtual void OnShow();
    virtual void Close();
    int pad0[(0xD0 - 0x4) / 4];
};

class GUICrafting : public GUIScene {
public:
    virtual void Close();
    Stub stub0D0;
};
}

// FUNCTION: 0x00727BF0
void GUI::GUICrafting::Close()
{
    GUI::GUIScene::Close();
    ((ECBase::ECDynArray<unk_ptr>*)stub0D0.GetAddress_0xC())->DestroyAll(0);
}
