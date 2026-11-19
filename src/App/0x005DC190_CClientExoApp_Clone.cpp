// Candidate for 0x005DC190 CClientExoApp::Clone.

class CClientExoApp {
public:
    CClientExoApp(const CClientExoApp& other);
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0x2f0 - 0x04];
};

// FUNCTION: 0x005DC190
void* CClientExoApp::Clone()
{
    return new CClientExoApp(*this);
}
