// Candidate for 0x00510CA0 GUI::GUIManager::Get.

namespace Stub {
void NoOp(int x) throw();
}

namespace GUI {
class GUIManager {
public:
    GUIManager();
    static GUIManager* Get();
    static GUIManager* s_instance;
    int pad[0x58 / 4];
};
}

// FUNCTION: 0x00510CA0
GUI::GUIManager* GUI::GUIManager::Get()
{
    if (s_instance == 0) {
        Stub::NoOp(2);
        GUIManager* p = new GUIManager();
        s_instance = p;
        Stub::NoOp(2);
    }
    return s_instance;
}
