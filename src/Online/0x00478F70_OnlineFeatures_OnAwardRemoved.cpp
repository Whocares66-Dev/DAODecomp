// Candidate for 0x00478F70 OnlineFeatures::OnAwardRemoved. Check: python tools/daocheck.py <this file>

namespace std {
template<class K, class V> struct map { V& operator[](const K&); };
struct wstring {
    int pad[7];
    ~wstring();
};
}

namespace Fesl {
class ConnectionListener {
public:
    virtual void vf00() = 0;
    virtual void OnLoginSuccess(void* name) = 0;
    virtual void vf08() = 0;
    virtual void OnAuthNotReady() = 0;
    virtual void OnConnectionClosed() = 0;
    virtual void OnDisconnected(int errorCode) = 0;
    virtual void vf18() = 0;
    virtual void OnConnectionLost(int code) = 0;
    virtual void OnTermsOfServiceError(int code) = 0;
    virtual void OnLoginFailed(int code, int arg1, int arg2) = 0;
    virtual void OnPersonaListFailed(int errorCode) = 0;
    virtual void OnAuthFailed(int a, int b, int c) = 0;
    virtual void OnLoginError(int code) = 0;
    virtual void vf34() = 0;
    virtual void OnConnected() = 0;
    virtual void OnStoreAvailable() = 0;
    virtual void OnCountryListReceived(void* countryList) = 0;
    virtual void OnTermsOfServiceReceived(void* text) = 0;
    virtual void OnAccountCreated(int a) = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void vf54() = 0;
    virtual void OnPersonaListReceived(void* personaList) = 0;
    virtual void OnPersonaNameSuggested(void* a, void* b) = 0;
    virtual void vf60() = 0;
    virtual void vf64() = 0;
    virtual void vf68();
};
}

namespace Fesl {
class AchievementManagerListener {
public:
    virtual void vf00();
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void OnAwardGranted(void* award, int errorCode) = 0;
    virtual void OnAwardRemoved(void* award, int errorCode) = 0;
    virtual void vf1C() = 0;
    virtual void OnAwardsRetrieved(int errorCode) = 0;
    virtual void vf24() = 0;
    virtual void OnAchievementListReceived(void* list, int result, int unused) = 0;
    virtual void OnClientError(int code, int a, int b) = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
};
}

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class AwardObject {
public:
    virtual void vf00();
    virtual void* GetName();
};

class OnlineFeatures : public Fesl::ConnectionListener, public Fesl::AchievementManagerListener, public SmartData::SmartObject {
public:
    void* GetFeslErrorText(void* out, int code, int count, void* entries);
    virtual void OnAwardRemoved(void* award, int errorCode);
private:
    char pad0[0x64];
};

int _sprintf(char* buf, const char* fmt, ...);

// FUNCTION: 0x00478F70
void OnlineFeatures::OnAwardRemoved(void* award, int errorCode)
{
    char buf[256];
    if (errorCode == 0) {
        void* name = ((AwardObject*)award)->GetName();
        _sprintf(buf, "Award %s Removed.", name);
    } else {
        void* name = ((AwardObject*)award)->GetName();
        _sprintf(buf, "Error %d trying to remove award %s", errorCode, name);
        int text[7];
        ((OnlineFeatures*)((char*)this))->GetFeslErrorText(text, errorCode, 0, 0);
        ((std::wstring*)text)->~wstring();
    }
}
