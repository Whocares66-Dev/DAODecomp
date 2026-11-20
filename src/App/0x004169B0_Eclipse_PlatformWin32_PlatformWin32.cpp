#include <windows.h>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
class wstring {
public:
    int pad[7];
};

template<class K, class V> class map;

class _Tree {
public:
    struct _Node {
        _Node* left;
        _Node* parent;
        _Node* right;
        std::wstring key;
        void* second;
    };
    class const_iterator {
    public:
        const_iterator() : _Mycont(0), _Ptr(0) {}
        const_iterator(map<std::wstring, void*>* c, _Node* p) : _Mycont(c), _Ptr(p) {}
        __declspec(noalias) void operator++() throw();
        __forceinline _Node* operator->() const;
        __forceinline bool operator==(const const_iterator& r) const
        {
            if (_Mycont == 0 || _Mycont != r._Mycont) _invalid_parameter_noinfo();
            return _Ptr == r._Ptr;
        }
        map<std::wstring, void*>* _Mycont;
        _Node* _Ptr;
    };
};

template<class K, class V> class map {
public:
    ~map();
    static _Tree::_Node*& _Left(_Tree::_Node* p) { return p->left; }
    _Tree::_Node*& _Lmost() const { return _Left(_Myhead); }
    _Tree::const_iterator begin() { return _Tree::const_iterator(this, _Lmost()); }
    _Tree::const_iterator end() { return _Tree::const_iterator(this, _Myhead); }
    unsigned size() const { return _Mysize; }
    int pad0;
    _Tree::_Node* _Myhead;
    unsigned _Mysize;
};

__forceinline _Tree::_Node* _Tree::const_iterator::operator->() const
{
    if (_Mycont == 0) _invalid_parameter_noinfo();
    if (_Ptr == _Mycont->_Myhead) _invalid_parameter_noinfo();
    return _Ptr;
}
}

class NamedWStringMap {
public:
    struct Iterator {
        std::_Tree::const_iterator it;
        bool valid;
    };
    void Begin(Iterator& i)
    {
        if (map.size() != 0) {
            i.it = map.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
    }
    void* const& Value(const Iterator& i) const
    {
        return i.valid ? i.it->second : defaultValue;
    }
    void Next(Iterator& i)
    {
        if (i.valid) {
            ++i.it;
            if (i.it == map.end()) i.valid = false;
        }
    }
    std::map<std::wstring, void*> map;
    std::wstring defaultName;
    void* defaultValue;
};

namespace Eclipse {
class IPlatform {
public:
    virtual ~IPlatform();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
    virtual bool PumpMessages(int* exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName();
    virtual bool GetCursorEdge(int* out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void* GetClientRect(int* out);
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics();
    virtual void* GetExecutableVersion(void* out);
};
}

namespace Eclipse {
class PlatformWin32 : public IPlatform {
public:
    virtual ~PlatformWin32();
    virtual bool IsWindowActive();
    virtual void CreateMainWindow();
    virtual bool DestroyMainWindow();
    virtual void vf10();
    virtual void CreateSplashScreen();
    virtual bool PumpSplashScreenMessages();
    virtual void DestroySplashScreen();
    virtual int SetForegroundWindow();
    virtual int ShowMainWindow();
    virtual bool PumpMessages(int* exitCode);
    virtual void ClipCursorToWindow();
    virtual void UnclipCursor();
    virtual void HoldCursor();
    virtual void ReleaseCursor();
    virtual void SetCursorByName();
    virtual bool GetCursorEdge(int* out);
    virtual void SetCursorClientPosition(int x, int y);
    virtual void ApplyPendingDisplayMode();
    virtual void* GetClientRect(int* out);
    virtual void SetPendingDisplayMode(int a, int b, bool windowed);
    virtual bool IsSSESupported();
    virtual void InitializePhysics();
    virtual void* GetExecutableVersion(void* out);

    char pad0[0x40];
    void* unk44;
    int unk48;
    void* unk4C;
    int unk50;
    int unk54;
    int unk58;
    bool unk5C;
    bool cursorClipped;
    bool cursorHeld;
    bool fullscreen;
    bool unk60;
    bool windowActive;
    char pad1[2];
    NamedWStringMap cursors;
    void* currentCursor;
    int lastMouseX;
    int lastMouseY;
    bool cursorInside;
};
}

// FUNCTION: 0x004169B0
Eclipse::PlatformWin32::~PlatformWin32()
{
    NamedWStringMap::Iterator i;
    for (cursors.Begin(i); i.valid; cursors.Next(i)) {
        DestroyCursor((HCURSOR)cursors.Value(i));
    }
}
