namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803950
void GUI::GUIPaperdoll::SetEarSize(float value)
{
    SliderWeightFromValue(0x20, &value, false, false);
    unk278 = value;
    QueueMorphUpdate();
}
