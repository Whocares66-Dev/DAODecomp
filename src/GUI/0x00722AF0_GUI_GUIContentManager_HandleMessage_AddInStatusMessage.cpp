namespace GUI {
class GUIContentManager {
public:
    bool HandleMessage_AddInStatusMessage(int param_1);
};
}

class AddInsManager {
public:
    bool IsEnabled(void* uid);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    AddInsManager* GetAddInManager();
};

// FUNCTION: 0x00722AF0
bool GUI::GUIContentManager::HandleMessage_AddInStatusMessage(int param_1)
{
    void* uid = (void*)(param_1 + 4);
    EclipseGame::Get()->GetAddInManager()->IsEnabled(uid);
    return true;
}
