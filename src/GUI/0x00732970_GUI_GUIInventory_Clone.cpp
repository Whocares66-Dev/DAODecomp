namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
};

class GUIInventory : public GUI::GUIScene {
public:
    GUIInventory(const GUIInventory& other);
    void* Clone();
    int pad0[0x97];
};
}

// FUNCTION: 0x00732970
void* GUI::GUIInventory::Clone()
{
    return new GUIInventory(*this);
}
