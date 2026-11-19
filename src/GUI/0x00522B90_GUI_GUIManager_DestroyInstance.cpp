namespace GUI {
class GUIManager {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void Notify();
    virtual void Release(int flags);
    static GUIManager* s_instance;
    static bool DestroyInstance();
};
}

GUI::GUIManager* GUI::GUIManager::s_instance;

// FUNCTION: 0x00522B90
bool GUI::GUIManager::DestroyInstance()
{
    if (s_instance != 0) {
        s_instance->Release(1);
    }
    s_instance = 0;
    return true;
}
