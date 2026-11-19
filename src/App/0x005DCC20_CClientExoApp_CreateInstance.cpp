class CClientExoApp {
public:
    CClientExoApp();
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0x2f0 - 0x04];

    static void* CreateInstance();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005DCC20
void* CClientExoApp::CreateInstance()
{
    if (g_clientExoApp == 0) {
        g_clientExoApp = new CClientExoApp();
    }
    return g_clientExoApp;
}
