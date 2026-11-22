// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include <intrin.h>

void __cdecl _invalid_parameter_noinfo();
void __cdecl operator delete(void*);

class CLCDBase {
public:
    virtual ~CLCDBase();
    virtual long Initialize();
    virtual void Shutdown();
};

class CLCDCollection : public CLCDBase {
public:
    virtual ~CLCDCollection();
};

class CLCDManager : public CLCDCollection {
public:
    virtual ~CLCDManager();
    virtual long Initialize();
    virtual void Shutdown();
};

class CEzLcdPage : public CLCDManager {
public:
    ~CEzLcdPage();
};

class CLCDOutput : public CLCDManager {
public:
    virtual ~CLCDOutput();
    virtual long Initialize();
    virtual void Shutdown();
    char pad4[0xCC];
};

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* endstorage;

    class iterator {
    public:
        vector* owner;
        T* ptr;

        __forceinline iterator(vector* container, T* position)
            : owner(container), ptr(position) {
            if (ptr > owner->last)
                _invalid_parameter_noinfo();
        }

        __forceinline iterator(vector* container, T* position, int)
            : owner(container), ptr(position) {}

        __forceinline bool operator!=(const iterator& other) const {
            if (owner != other.owner)
                _invalid_parameter_noinfo();
            return ptr != other.ptr;
        }

        __forceinline T& operator*() const {
            if (ptr >= owner->last)
                _invalid_parameter_noinfo();
            return *ptr;
        }

        __forceinline iterator& operator++() {
            if (ptr >= owner->last)
                _invalid_parameter_noinfo();
            ++ptr;
            return *this;
        }
    };

    __forceinline iterator begin() { return iterator(this, first); }
    __forceinline iterator end() {
        T* limit = last;
        if (first > limit)
            _invalid_parameter_noinfo();
        return iterator(this, limit, 0);
    }

    __forceinline void _Tidy() {
        _ReadWriteBarrier();
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        endstorage = 0;
    }

    ~vector() {
        _Tidy();
        _ReadWriteBarrier();
    }
};
}

class CEzLcd {
public:
    virtual void OnLCDButtonDown(int button);
    virtual void OnLCDButtonUp(int button);
    int width;
    int height;
    wchar_t friendlyName[260];
    CLCDOutput lcdOutput;
    CEzLcdPage* page;
    std::vector<CEzLcdPage*> pages;
    ~CEzLcd();
};

// FUNCTION: 0x00897770
CEzLcd::~CEzLcd() {
    _ReadWriteBarrier();
    std::vector<CEzLcdPage*>::iterator it = pages.begin();
    while (it != pages.end()) {
        CEzLcdPage* current = *it;
        delete current;
        ++it;
    }
    lcdOutput.Shutdown();
}

