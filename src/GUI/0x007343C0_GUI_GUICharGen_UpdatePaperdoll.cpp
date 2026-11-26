#include "GUI/GUICharGen.h"
namespace GUI {

// keeps its own GUIPaperdoll: C2039 'Update' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void Update(float dt);
};



}

// FUNCTION: 0x007343C0
void GUI::GUICharGen::UpdatePaperdoll(float dt)
{
    if (paperdoll110 != 0) {
        paperdoll110->Update(dt);
    }
}
