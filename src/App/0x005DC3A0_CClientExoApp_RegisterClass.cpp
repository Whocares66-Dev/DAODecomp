// Candidate for 0x005DC3A0 CClientExoApp::RegisterClass. Check: python tools/daocheck.py <this file>

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class CClientExoApp : public SmartData::SmartObject {
public:
    static int* StaticClassInfo();
    void RegisterClass();
    void RegisterMessageHandlers();
};

// FUNCTION: 0x005DC3A0
void CClientExoApp::RegisterClass()
{
    int* p = StaticClassInfo();
    if (*p == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
        return;
    }
}
