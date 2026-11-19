namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class GameModeController : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00642B80
void GameModeController::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
