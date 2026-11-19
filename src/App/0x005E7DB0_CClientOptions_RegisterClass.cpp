namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class CClientOptions : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x005E7DB0
void CClientOptions::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
