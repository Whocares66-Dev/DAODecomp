namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

class CCArea : public SmartData::SmartObject {
public:
    void* GetClassInfo();
    void RegisterMessageHandlers();
    void RegisterClass();
};

// FUNCTION: 0x00689BF0
void CCArea::RegisterClass()
{
    int* p = (int*)GetClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
