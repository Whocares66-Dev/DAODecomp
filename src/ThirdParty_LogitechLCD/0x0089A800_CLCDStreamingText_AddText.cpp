#include <windows.h>
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Point
{
    int x, y;
};
class CLCDBase
{
  public:
    virtual void v00();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void SetOrigin(int, int);
    virtual void v10();
    virtual Point *GetOrigin();
    virtual void SetSize(int, int);
    virtual void v1c();
    virtual void v20();
    virtual int GetWidth();
    virtual int GetHeight();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void ResetUpdate();
    virtual void SetLogicalOrigin(int, int);
    virtual void v40();
    virtual Point *GetLogicalOrigin();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void SetDword(int);
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void OnDraw();
    virtual void OnUpdate();
};
class CLCDText : public CLCDBase
{
  public:
    virtual void SetFont(LOGFONTW *);
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void SetText(const wchar_t *);
    CLCDText();
    static void *operator new(unsigned, void *p)
    {
        return p;
    }
    static void operator delete(void *p)
    {
        ::operator delete(p);
    }
    char pad[0x8c - 4];
};
namespace std
{
template <class T> class list
{
  public:
    struct node
    {
        node *next;
        node *prev;
        T value;
    };
    int unk0;
    node *head;
    int count;
    node *FUN_008998E0(node *, node *, T *);
    void FUN_00899D30(int);
    union insertion {
        T value;
        node *n;
        insertion(T v) : value(v)
        {
        }
    };
    void push_back(insertion u)
    {
        _ReadWriteBarrier();
        node *p = head;
        u.n = FUN_008998E0(p, p->prev, &u.value);
        FUN_00899D30(1);
        node *n = u.n;
        p->prev = n;
        n->prev->next = n;
    }
};
} // namespace std
class CLCDStreamingText : public CLCDBase
{
  public:
    char pad[0x34 - 4];
    std::list<CLCDText *> text;
    char pad40[0x18];
    int needsTextBoxRecalc;
    CLCDText *firstTextBox;
    char pad60[0x38];
    HFONT unk98;
    int AddText(const wchar_t *);
};
struct Allocation
{
    void *ptr;
    Allocation(unsigned n) : ptr(::operator new(n))
    {
    }
    ~Allocation()
    {
        if (ptr)
            ::operator delete(ptr);
    }
};
__forceinline CLCDText *NewLCDText()
{
    CLCDText *p;
    {
        Allocation a(sizeof(CLCDText));
        _ReadWriteBarrier();
        p = new (a.ptr) CLCDText;
        a.ptr = 0;
    }
    return p;
}
// FUNCTION: 0x0089A800
int CLCDStreamingText::AddText(const wchar_t *s)
{
    CLCDText *p = NewLCDText();
    _ReadWriteBarrier();
    p->Initialize();
    p->SetText(s);
    p->SetOrigin(GetOrigin()->x, GetOrigin()->y);
    p->SetLogicalOrigin(GetLogicalOrigin()->x, GetLogicalOrigin()->y);
    p->SetSize(GetWidth(), GetHeight());
    p->SetDword(2);
    LOGFONTW font;
    GetObjectW(unk98, sizeof(font), &font);
    p->SetFont(&font);
    needsTextBoxRecalc = 1;
    text.push_back(p);
    if (!firstTextBox)
        firstTextBox = p;
    return text.count - 1;
}
