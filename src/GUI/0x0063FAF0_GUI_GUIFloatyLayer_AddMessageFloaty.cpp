namespace Core {
template<class K, class V> class Map;
}

class Floaty {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14(void* text, int style, unsigned int colour, float duration);
};

namespace GUI {
class GUIFloatyLayer {
public:
    int pad0[6];
    int unk18;
    int unk1C;
    bool HasDescriptionFloaty(unsigned int objectId);
    unsigned int CountFloatiesOfKind(unsigned int objectId, int type);
    unsigned int AddFloaty(unsigned int objectId, int type);
    void** MapFindValue(unsigned int* key);
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);
};
}

// FUNCTION: 0x0063FAF0
int GUI::GUIFloatyLayer::AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration)
{
    if (style == 4 && HasDescriptionFloaty((unsigned int)object)) {
        return -1;
    }
    if (CountFloatiesOfKind((unsigned int)object, 2) >= 6) {
        return -1;
    }
    unsigned int id = AddFloaty((unsigned int)object, 2);
    unsigned int key = id;
    Floaty** slot = (Floaty**)MapFindValue(&key);
    Floaty* f = *slot;
    if (f != 0) {
        f->vf14(text, style, colour, duration);
    } else {
        id = 0xffffffff;
    }
    return (int)id;
}
