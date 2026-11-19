// Candidate for 0x00701620 WorldMap::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class WorldMap : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterMessageHandlers();
    void RegisterClass();
};

// FUNCTION: 0x00701620
void WorldMap::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
