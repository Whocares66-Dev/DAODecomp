namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    void* GetClassInfo();
};

class GUIPopupLayer : public GUIScene {
public:
    GUIPopupLayer(const GUIPopupLayer& other);
    static ClassNode s_classInfo;
    void* GetClassInfo();
    void* Clone();
    char pad0[0x380];
};

}

// FUNCTION: 0x00709A80
void* GUI::GUIPopupLayer::Clone()
{
    return new GUI::GUIPopupLayer(*this);
}
