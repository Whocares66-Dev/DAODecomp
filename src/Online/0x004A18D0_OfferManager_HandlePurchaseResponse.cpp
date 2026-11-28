extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x004A18D0 OfferManager::HandlePurchaseResponse.

namespace std
{
class string
{
  public:
    int unk0;
    union {
        char buf[16];
        char *ptr;
    } storage;
    unsigned int size;
    unsigned int capacity;

    ~string()
    {
        if (capacity >= 0x10)
        {
            operator delete(storage.ptr);
        }
        size = 0;
        capacity = 0xf;
        storage.buf[0] = 0;
    }
    const char *c_str() const
    {
        return capacity >= 0x10 ? storage.ptr : storage.buf;
    }
};

class wstring
{
  public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t *ptr;
    } storage;
    unsigned int size;
    unsigned int capacity;
    wstring();
    wstring(const char *text);
    ~wstring();
    wstring &operator=(const wstring &other);
    std::string FUN_004C3AE0();
    const wchar_t *c_str() const
    {
        return capacity >= 8 ? storage.ptr : storage.buf;
    }
};
} // namespace std

namespace ECBase
{
class ECString : public std::wstring
{
  public:
    using std::wstring::operator=;
    ECString()
    {
    }
    ECString(const char *text) : std::wstring(text)
    {
    }
    std::wstring Trim(const wchar_t *chars);
    bool EqualsNoCase(const wchar_t *other);
};
} // namespace ECBase

class TiXmlElement;

class TiXmlNode
{
  public:
    virtual ~TiXmlNode() throw();
    virtual void v1();
    virtual const char *Parse(const char *text, void *prevData, int encoding);
    virtual void v3();
    virtual void v4();
    virtual TiXmlElement *ToElement();
    TiXmlNode *FirstChild(const char *value);
    TiXmlElement *FirstChildElement(const char *value);
    int pad[0xa];
};

class TiXmlElement : public TiXmlNode
{
  public:
    const char *GetText();
    const char *Attribute(const char *name);
};

#include "TiXmlString.h"

__forceinline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        ::operator delete(rep_);
    }
}

class TiXmlDocument : public TiXmlNode
{
  public:
    TiXmlDocument(const char *documentName);
    __forceinline ~TiXmlDocument() throw()
    {
    }
    const char *Parse(const char *text, void *prevData, int encoding);
    bool error;
    int errorId;
    TiXmlString errorDesc;
    int unk38;
    int errorRow;
    int errorColumn;
    bool unk44;
};

class DADM
{
  public:
    void RequestEntitlementRefresh();
};

class ContentManager
{
  public:
    void AddDownloadingContentForSelectedOffer();
};

namespace GUI
{
void __stdcall ShowDialogBoxOk(unsigned int dialog);
}

class PRCGUIShared;

class OnlineFeatures
{
  public:
    char pad1[0x6d20];
    ContentManager *contentManager;
    PRCGUIShared *prcGUIShared;
    char pad2[4];
    DADM dadm;
};

class EclipseGame
{
  public:
    static EclipseGame *Get();
    OnlineFeatures *GetOnlineFeatures();
};

class EngineServices
{
  public:
    static EngineServices *Get();
    static void *GetLog();
};

namespace ECLog
{
void Log(void *log, const wchar_t *file, int line, unsigned short level, const wchar_t *fmt, ...);
}

namespace Stub
{
bool ReturnFalse();
}

class IGUISystem
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int v14(int id);
};

class CClientExoApp
{
  public:
    int pad0[0x158 / 4];
    IGUISystem *guiSystem;
};

extern CClientExoApp *g_clientExoApp;

class OfferManager
{
  public:
    bool RequestWalletBalance();
    void HandlePurchaseResponse(std::wstring *response);
};

// FUNCTION: 0x004A18D0
void OfferManager::HandlePurchaseResponse(std::wstring *response)
{
    // Keep both incoming pointers live across document construction.
    struct PurchaseContext
    {
        __forceinline PurchaseContext(std::wstring *response, OfferManager *owner) : response(response), owner(owner)
        {
        }
        std::wstring *response;
        OfferManager *owner;
    } context(response, this);
    _ReadWriteBarrier();
    bool success = false;
    unsigned int dialog = 0x615c8;
    {
        TiXmlDocument doc("PurchaseResponse");
        doc.Parse(context.response->FUN_004C3AE0().c_str(), 0, 0);
        TiXmlNode *err = doc.FirstChild("error");
        if (err && err->ToElement())
        {
            const char *text = err->ToElement()->GetText();
            if (text)
            {
                ECBase::ECString s(text);
                s = s.Trim(L"\n\t ");
                if (s.EqualsNoCase(L"0"))
                {
                    success = true;
                    dialog = 0x615c7;
                    if (!Stub::ReturnFalse())
                    {
                        if (EngineServices::Get() != 0)
                        {
                            ECLog::Log(EngineServices::GetLog(), L".\\OfferManager.cpp", 0x769, 0x2e,
                                       L"Purchase successful.");
                        }
                    }
                }
                else
                {
                    if (!Stub::ReturnFalse())
                    {
                        if (EngineServices::Get() != 0)
                        {
                            ECLog::Log(EngineServices::GetLog(), L".\\OfferManager.cpp", 0x76d, 0x2e,
                                       L"Purchase failed: %s.", s.c_str());
                        }
                    }
                }
            }
            if (!success)
            {
                TiXmlElement *failure = err->FirstChildElement("failure");
                if (failure)
                {
                    ECBase::ECString cause;
                    cause = ECBase::ECString(failure->Attribute("cause"));
                    if (cause.EqualsNoCase(L"INSUFFICIENT_BALANCE"))
                    {
                        dialog = 0x60ac8;
                    }
                }
            }
        }
        else
        {
            if (!Stub::ReturnFalse())
            {
                if (EngineServices::Get() != 0)
                {
                    ECLog::Log(EngineServices::GetLog(), L".\\OfferManager.cpp", 0x782, 0x2e,
                               L"Bad purchase response.");
                }
            }
        }
        if (g_clientExoApp && g_clientExoApp->guiSystem)
        {
            if (EclipseGame::Get() != 0)
            {
                ContentManager *cm = EclipseGame::Get()->GetOnlineFeatures()->contentManager;
                PRCGUIShared *prcGUIShared = EclipseGame::Get()->GetOnlineFeatures()->prcGUIShared;
                if (cm && prcGUIShared)
                {
                    if (success)
                    {
                        cm->AddDownloadingContentForSelectedOffer();
                        OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
                        if (&f->dadm != 0)
                        {
                            f->dadm.RequestEntitlementRefresh();
                        }
                    }
                    if (g_clientExoApp)
                    {
                        IGUISystem *g = g_clientExoApp->guiSystem;
                        if (g)
                        {
                            g->v14(0x3d);
                        }
                    }
                    typedef void(__thiscall * ShowDialog)(PRCGUIShared *, unsigned int);
                    reinterpret_cast<ShowDialog>(&GUI::ShowDialogBoxOk)(prcGUIShared, dialog);
                }
            }
        }
        context.owner->RequestWalletBalance();
    }
}
