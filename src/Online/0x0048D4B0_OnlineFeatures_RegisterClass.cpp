// Candidate for 0x0048D4B0 OnlineFeatures::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class OnlineFeatures : public SmartData::SmartObject {
public:
    void RegisterClass();
    static int* StaticClassInfo();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x0048D4B0
void OnlineFeatures::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
