// Candidate for 0x0049B5B0 OfferManager::HandleWalletResponse. Check: python tools/daocheck.py <this file>

namespace std {
class string {
public:
    int unk0;
    char* ptr;
    int pad[4];
    unsigned cap;
    const char* c_str() const { return cap >= 16 ? ptr : (const char*)&ptr; }
    ~string() {
        if (cap >= 16) {
            ::operator delete(ptr);
        }
    }
};

class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int size;
    int cap;
    wstring(const char* text);
    ~wstring();
    int ForScript_StringToInt();
    string FUN_004C3AE0();
};
}

class TiXmlElement;

class TiXmlNode {
public:
    virtual ~TiXmlNode();
    virtual void vf04();
    virtual const char* Parse(const char* text, void* prevData, int encoding);
    virtual void vf0C();
    virtual void vf10();
    virtual TiXmlElement* ToElement();
    TiXmlNode* FirstChild(const char* value);
    int pad[(0x34 - 4)/4];
};

class TiXmlElement : public TiXmlNode {
public:
    const char* GetText();
};

class TiXmlString {
public:
    static char nullrep_[12];
    char* rep_;
    __forceinline ~TiXmlString() throw() {
        if (rep_ != nullrep_) {
            ::operator delete(rep_);
        }
    }
};

class TiXmlDocument : public TiXmlNode {
public:
    TiXmlDocument(const char* documentName);
    __forceinline ~TiXmlDocument() throw() {}
    virtual const char* Parse(const char* text, void* prevData, int encoding);
    TiXmlString str;
    int pad[4];
};

class ContentManager {
public:
    void SetWalletBalance(int value);
};

class OnlineFeatures {
public:
    char pad[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class Stub {
public:
    static bool ReturnFalse();
};

class String {
public:
    long WideToLongSigned();
};

class CClientExoApp {
public:
    char pad0[0x158];
    int unk158;
};

extern CClientExoApp* g_clientExoApp;

class OfferManager {
public:
    void HandleWalletResponse(void* responseText);
};

// FUNCTION: 0x0049B5B0
void OfferManager::HandleWalletResponse(void* responseText)
{
    TiXmlDocument doc("WalletResponse");
    doc.Parse(((std::wstring*)responseText)->FUN_004C3AE0().c_str(), 0, 0);
    TiXmlNode* node = doc.FirstChild("balance");
    int value = -1;
    if (node != 0 && node->ToElement() != 0 && node->ToElement()->GetText() != 0) {
        {
            std::wstring w(node->ToElement()->GetText());
            value = ((String*)&w)->WideToLongSigned();
        }
        if (value >= 0) {
            if (!Stub::ReturnFalse()) {
                if (EngineServices::Get() != 0) {
                    ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x6ea, 0x2e, L"Wallet balance received (%d).", value);
                }
            }
            goto done;
        }
    }
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OfferManager.cpp", 0x728, 0x2e, L"Wallet balance error.");
        }
    }
done:
    if (g_clientExoApp != 0 && g_clientExoApp->unk158 != 0) {
        if (EclipseGame::Get() != 0) {
            OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
            if (f->contentManager != 0) {
                f->contentManager->SetWalletBalance(value);
            }
        }
    }
}
