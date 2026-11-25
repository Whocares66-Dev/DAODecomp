#include "GUI/GUIScene.h"
#include "GUI/GUIPopupLayer.h"
namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};



}

// FUNCTION: 0x00709A80
SmartData::SmartObject* GUI::GUIPopupLayer::Clone()
{
    return new GUI::GUIPopupLayer(*this);
}
