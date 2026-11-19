namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class HttpManager {
public:
    void QueueRequest(void* request);
};

namespace Online {
class XMLAttributesPair {
public:
    char pad[0xc8];
    ~XMLAttributesPair();
};

class HttpRequest : public XMLAttributesPair {
public:
    HttpRequest(unsigned int type, bool withDefaults);
};
}

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class Stub {
public:
    static bool ReturnFalse();
};

class ContentSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Call54(int a);
};

class ContentManager {
public:
    char pad0[0x1ac];
    ContentSub contentData;
};

class OnlineFeatures {
public:
    char pad0[0xde];
    unsigned char field0xDE;
    char pad1[0x6d20 - 0xdf];
    ContentManager* contentManager;
    int pad2;
    HttpManager* httpManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class OfferManager {
public:
    static bool RequestEntitlements();
};

// FUNCTION: 0x004A1780
bool OfferManager::RequestEntitlements()
{
    if (EclipseGame::Get() != 0) {
        unsigned char on = EclipseGame::Get()->GetOnlineFeatures()->field0xDE;
        if (on != 0) {
            HttpManager* mgr = EclipseGame::Get()->GetOnlineFeatures()->httpManager;
            Online::HttpRequest req(0x18, true);
            if (!Stub::ReturnFalse()) {
                if (EngineServices::Get() != 0) {
                    ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x674, 0x2e, L"Entitlements requested.");
                }
            }
            if (mgr != 0) {
                mgr->QueueRequest(&req);
                ContentManager* cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
                if (cm != 0) {
                    cm->contentData.Call54(1);
                }
                return true;
            }
        }
    }
    return false;
}
