namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803690
void GUI::GUIPaperdoll::SetBrowHeight(float value)
{
    SliderWeightFromValue(0x11, &value, false, true);
    browHeight = value;
    QueueMorphUpdate();
}
