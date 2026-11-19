// Candidate for 0x004AF550 ContentManager::RegisterClass. Check: python tools/daocheck.py <this file>

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class ContentManager : public SmartData::SmartObject {
public:
    static void* StaticClassInfo();
    void RegisterClass();
};

// FUNCTION: 0x004AF550
void ContentManager::RegisterClass()
{
    int* info = (int*)StaticClassInfo();
    if (*info == -1) {
        SmartObject::RegisterClass();
    }
}
