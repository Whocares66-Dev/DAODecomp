#include <windows.h>
#include <string>

class OnlineFeatures;

namespace Fesl {
class ConnectionListener { public: virtual void vf00(); };
class AchievementManagerListener { public: virtual void vf00b(); };
}

class Request;

class Service {
public:
    virtual Request* vf00();
    virtual Service* vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c(int a, const char* b);
};

class Holder {
public:
    std::string FUN_004C3AE0();
};

Service* FUN_0041E250();

class OnlineFeatures : public Fesl::ConnectionListener, public Fesl::AchievementManagerListener {
public:
    void RequestTermsOfService();
    void OnTermsOfServiceDownloaded(void* response, int a);
private:
    char pad0[0x6C20 - 8];
    Holder holder6C20;
    char pad1[0x6D14 - 0x6C24];
    int unk6D14;
};

class Request {
public:
    void FUN_00433700(int a, OnlineFeatures* self, void (OnlineFeatures::*cb)(void*, int), int b, int timeout);
};

// FUNCTION: 0x0047D3B0
void OnlineFeatures::RequestTermsOfService()
{
    if (FUN_0041E250() != 0) {
        if (FUN_0041E250()->vf04() != 0) {
            if (FUN_0041E250()->vf04()->vf00() != 0) {
                FUN_0041E250()->vf04()->vf1c(unk6D14, holder6C20.FUN_004C3AE0().c_str());
                FUN_0041E250()->vf04()->vf00()->FUN_00433700(unk6D14, this, &OnlineFeatures::OnTermsOfServiceDownloaded, 0, 10000);
            }
        }
    }
}
