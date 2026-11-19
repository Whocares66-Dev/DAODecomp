namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class SaveLoadProxy : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x006D2210
void SaveLoadProxy::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
