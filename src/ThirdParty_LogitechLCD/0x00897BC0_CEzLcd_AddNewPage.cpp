#include <new>
#include <intrin.h>
struct Allocation {
    void* ptr;
    __forceinline Allocation(unsigned int n) : ptr(::operator new(n)) {}
    __forceinline ~Allocation() { if (ptr) ::operator delete(ptr); }
};
class CEzLcd;
class CLCDManager {
public:
    virtual void vf00();
    virtual void Initialize();
    void SetExpiration(int);
};
class CEzLcdPage : public CLCDManager {
public:
    char pad[0x98];
    CEzLcdPage(CEzLcd*, int, int);
};
__forceinline void* operator new(unsigned int, CEzLcdPage* ptr) { return ptr; }
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    void push_back(const T&);
    int size() const { if (first == 0) return 0; return last - first; }
};
}
class CEzLcd {
public:
    virtual void vf00();
    virtual void vf04();
    int unk4;
    int unk8;
    char pad[0x2e8-0xc];
    std::vector<CLCDManager*> pages;
    int unk2F8;
    __forceinline void AddPage(CLCDManager* const& entry, CEzLcdPage* p) { p->Initialize(); p->SetExpiration(-1); pages.push_back(entry); }
    int AddNewPage();
};
// FUNCTION: 0x00897BC0
int CEzLcd::AddNewPage() {
    CEzLcdPage* p;
    {
        Allocation storage(sizeof(CEzLcdPage));
        _ReadWriteBarrier();
        p = new ((CEzLcdPage*)storage.ptr) CEzLcdPage(this, unk4, unk8);
        storage.ptr = 0;
    }
    _ReadWriteBarrier();
    AddPage(p, p);
    int n = pages.size();
    unk2F8 = n;
    return n;
}






