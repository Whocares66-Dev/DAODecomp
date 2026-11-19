// Candidate for 0x0061C9B0 GUI::GUIScene::RegisterClass.

namespace SmartData {
struct SmartObject {
    void RegisterClass();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    int *GetClassInfo();
    void RegisterClass();
};
}

// FUNCTION: 0x0061C9B0
void GUI::GUIScene::RegisterClass()
{
    int *info = GetClassInfo();
    if (*info == -1) {
        SmartData::SmartObject::RegisterClass();
    }
}
