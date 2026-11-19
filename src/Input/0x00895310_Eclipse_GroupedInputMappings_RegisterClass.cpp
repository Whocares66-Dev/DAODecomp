namespace SmartData {
class SmartObject {
public:
    void* RegisterClass();
};
}

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputMappings : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};
}
}

// FUNCTION: 0x00895310
void Eclipse::GroupedInputMappings::GroupedInputMappings::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
