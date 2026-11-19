// Candidate for 0x005D42C0 CClientExoApp::DestroyInstance.

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    static void DestroyInstance();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005D42C0
void CClientExoApp::DestroyInstance()
{
    if (g_clientExoApp != 0) {
        delete g_clientExoApp;
        g_clientExoApp = 0;
    }
}
