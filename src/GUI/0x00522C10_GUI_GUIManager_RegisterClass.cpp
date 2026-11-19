// Candidate for 0x00522C10 GUI::GUIManager::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace GUI {
class GUIManager : public SmartData::SmartObject {
public:
    void RegisterClass();
    static void* __cdecl StaticClassInfo();
};
}

// FUNCTION: 0x00522C10
void GUI::GUIManager::RegisterClass()
{
    int* info = (int*)StaticClassInfo();
    if (*info == -1) {
        SmartData::SmartObject::RegisterClass();
    }
}
