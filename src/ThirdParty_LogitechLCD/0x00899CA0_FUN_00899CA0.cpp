// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <windows.h>
#include <list>

class CLCDGfx;

enum LGObjectType {
    LG_SCROLLING_TEXT, LG_STATIC_TEXT, LG_ICON, LG_PROGRESS_BAR, LG_UNKNOWN
};

class CLCDBase {
public:
    CLCDBase();
    virtual ~CLCDBase();
    virtual HRESULT Initialize();
    virtual void Shutdown();
    virtual void SetOrigin(POINT);
    virtual void SetOrigin(int, int);
    virtual POINT& GetOrigin();
    virtual void SetSize(SIZE&);
    virtual void SetSize(int, int);
    virtual SIZE& GetSize();
    virtual int GetWidth();
    virtual int GetHeight();
    virtual void Show(BOOL);
    virtual BOOL IsVisible();
    virtual void Invert(BOOL);
    virtual void ResetUpdate();
    virtual void SetLogicalOrigin(POINT&);
    virtual void SetLogicalOrigin(int, int);
    virtual POINT& GetLogicalOrigin();
    virtual void SetLogicalSize(SIZE&);
    virtual void SetLogicalSize(int, int);
    virtual SIZE& GetLogicalSize();
    virtual void SetBackgroundMode(int);
    virtual int GetBackgroundMode();
    virtual const LGObjectType GetObjectType();
    virtual void SetObjectType(LGObjectType);
    virtual void OnDraw(CLCDGfx&) = 0;
    virtual void OnUpdate(DWORD);

protected:
    SIZE m_Size;
    POINT m_Origin;
    BOOL m_bVisible;
    BOOL m_bInverted;
    POINT m_ptLogical;
    SIZE m_sizeLogical;
    int m_nBkMode;
    LGObjectType m_objectType;
};

class CLCDCollection : public CLCDBase {
public:
    CLCDCollection();
    virtual ~CLCDCollection();
    virtual void ResetUpdate();
    virtual void Show(BOOL);
    virtual void OnDraw(CLCDGfx&);
    virtual void OnUpdate(DWORD);

protected:
    std::list<CLCDBase*> m_Objects;
};

// Constructs the LCD base and an empty list of child objects.
// FUNCTION: 0x00899CA0 CLCDCollection::CLCDCollection
CLCDCollection::CLCDCollection()
{
}

