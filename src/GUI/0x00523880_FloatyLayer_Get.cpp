// Candidate for 0x00523880 FloatyLayer::Get.

#include "GUI/GUIFloatyLayer.h"
#include "FloatyLayer.h"



// FUNCTION: 0x00523880
FloatyLayer* FloatyLayer::Get()
{
    static GUI::GUIFloatyLayer* s_instance;
    if (s_instance == 0) {
        GUI::GUIFloatyLayer* p = new GUI::GUIFloatyLayer();
        s_instance = p;
    }
    return (FloatyLayer*)s_instance;
}
