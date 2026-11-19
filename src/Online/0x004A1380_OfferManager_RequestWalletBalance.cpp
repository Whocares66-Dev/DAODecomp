namespace Online {
class XMLAttributesPair {
public:
    char pad0[0xc8];
    ~XMLAttributesPair();
};
class HttpRequest : public XMLAttributesPair {
public:
    HttpRequest(unsigned int type, bool withDefaults);
};
}

class HttpManager {
public:
    void QueueRequest(void* request);
};

class ContentManager {
public:
    void SetWalletBalance(int value);
};

class OnlineFeatures {
public:
    char pad0[0xde];
    unsigned char flagDE;
    char pad1[0x6d20 - 0xdf];
    ContentManager* contentManager;
    char pad2[0x6d28 - 0x6d24];
    HttpManager* httpManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class EngineServices {
public:
    static EngineServices* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(void* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

namespace Stub {
bool ReturnFalse();
}

class OfferManager {
public:
    bool RequestWalletBalance();
};

// FUNCTION: 0x004A1380
bool OfferManager::RequestWalletBalance()
{
    if (EclipseGame::Get() != 0) {
        unsigned char flag = EclipseGame::Get()->GetOnlineFeatures()->flagDE;
        if (flag != 0) {
            HttpManager* http = EclipseGame::Get()->GetOnlineFeatures()->httpManager;
            if (http != 0) {
                Online::HttpRequest req(0x15, true);
                http->QueueRequest(&req);
                if (!Stub::ReturnFalse()) {
                    if (EngineServices::Get() != 0) {
                        ECLog::Log(EngineServices::GetLog(), L".\\OfferManager.cpp", 0x5d4, 0x2e, L"Wallet balance requested.");
                    }
                }
                OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
                if (f->contentManager != 0) {
                    f->contentManager->SetWalletBalance(-3);
                }
                return true;
            }
        }
    }
    return false;
}
