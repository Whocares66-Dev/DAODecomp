// Candidate for 0x00402C10 IGUISystem::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class IGUISystem : public SmartData::SmartObject {
public:
    void RegisterClass();
    static int* StaticClassIdPtr();
};

// FUNCTION: 0x00402C10
void IGUISystem::RegisterClass()
{
    int* p = StaticClassIdPtr();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        return;
    }
}
