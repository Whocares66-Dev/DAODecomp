namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class GameMode : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterMessageHandlers();
    void RegisterClass();
};

// FUNCTION: 0x0064D410
void GameMode::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
