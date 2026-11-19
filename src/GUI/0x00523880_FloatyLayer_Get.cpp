// Candidate for 0x00523880 FloatyLayer::Get.

namespace GUI {
class GUIFloatyLayer {
public:
    GUIFloatyLayer();
    char pad0[0x50];
};
}

class FloatyLayer {
public:
    static FloatyLayer* Get();
    int pad0[5];
    unsigned char pad14;
    unsigned char unk15;
};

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
