// Candidate for 0x00523880 FloatyLayer::Get.

#include "FloatyLayer.h"



// FUNCTION: 0x00523880
FloatyLayer* FloatyLayer::Get()
{
    static FloatyLayer* s_instance;
    if (s_instance == 0) {
        FloatyLayer* p = new FloatyLayer();
        s_instance = p;
    }
    return s_instance;
}
