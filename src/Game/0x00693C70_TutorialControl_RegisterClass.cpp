namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class TutorialControl : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x00693C70
void TutorialControl::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
