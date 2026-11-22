#include "SmartData/MemberIterator.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
extern void* DAT_00c313c4;
namespace std {
class wstring {
public:
    wstring(const char* text);
    ~wstring();
    int unk0;
    wchar_t buf[8];
    unsigned size;
    unsigned capacity;
    const wchar_t* c_str() const { if (capacity >= 8) return *(wchar_t* const*)buf; return buf; }
};
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    void _Tidy() throw();
    bool empty();
    void push_back(void* value);
    void resize(unsigned int newSize);
    int pad0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last-first; }
    T& atIndex(unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
    T& front() { T* f = first; if (!(f <= last)) _invalid_parameter_noinfo(); if (!(f < last)) _invalid_parameter_noinfo(); return *f; }
    T* data() { return size() != 0 ? &front() : 0; }
};
template<> inline vector<void*>::~vector() throw() { _Tidy(); }
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned n) : std::vector<T>(n) {}
    T& operator[](unsigned i) { return i < this->size() ? this->atIndex(i) : *(T*)&DAT_00c313c4; }
};
}
class MovieView {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30();
    virtual void SetVariable(int type, const char* path, int index, void* data, int count, int flag);
    int unk4;
    void (__thiscall **cb)(void* self);
};
struct Ptr {
    MovieView* p;
    MovieView* operator->() const { return p; }
    ~Ptr() { if (p) ((void (__fastcall *)(void*, int))p->cb[1])(p, 0); }
};
namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void ListRootMemberNames(ECBase::ECDynArray<std::wstring>& out);
    void* Find(void* key, void* scope);
};
}
class GuiMovie {
public:
    static const char s_fscRetvalPath[];
    Ptr GetMovieView();
};
class GuiFSCommand {
public:
    static void ListMemberNames(GuiMovie* movie, const char* name);
};
// FUNCTION: 0x00520340
void GuiFSCommand::ListMemberNames(GuiMovie* movie, const char* name)
{
    ECBase::ECDynArray<std::wstring> names(0);
    std::vector<void*> ptrs(0);
    std::wstring key(name);
    if (key.size == 0) {
        SmartData::TokenManager::Get()->ListRootMemberNames(names);
    } else {
        void* p = SmartData::TokenManager::Get()->Find(&key, 0);
        if (p != 0) {
            SmartData::MemberIterator it(p);
            if (it.IsValid()) {
                do {
                    names.push_back(it.GetName());
                    it.MoveNext();
                } while (it.IsValid());
            }
        }
    }
    if (!names.empty()) {
        ptrs.resize(names.size());
        for (unsigned i = 0; i < names.size(); ++i) {
            void* s = (void*)names[i].c_str();
            *(i < ptrs.size() ? &ptrs.atIndex(i) : &DAT_00c313c4) = s;
        }
        movie->GetMovieView()->SetVariable(4, GuiMovie::s_fscRetvalPath, 0, ptrs.data(), ptrs.size(), 1);
    }
}

