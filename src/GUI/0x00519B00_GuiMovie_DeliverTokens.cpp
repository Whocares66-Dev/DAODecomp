#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    union { wchar_t buf[8]; wchar_t* ptr; };
    unsigned int size;
    unsigned int res;
    const wchar_t* c_str() const { if (res >= 8) return ptr; return buf; }
};

template <class T>
class vector {
public:
    vector(unsigned int count);
    int pad0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
    T& front() { T* p = first; if (p > last) _invalid_parameter_noinfo(); if (p >= last) _invalid_parameter_noinfo(); return *p; }
    __forceinline T* data() { return size() ? &front() : 0; }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace PtrVector_AtOrDefault { extern void* s_default; }

namespace ECBase {
struct ECString {
    int pad0;
    union { wchar_t buf[8]; wchar_t* ptr; };
    unsigned size, res;
    const wchar_t* c_str() const { if (res >= 8) return ptr; return buf; }
};

template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned n) : std::vector<T>(n) {}
    void Clear(bool release);
    static T s_default;
    T& operator[](unsigned index) {
        if (first != 0) {
            if (index < size()) return std::vector<T>::operator[](index);
        }
        return s_default;
    }
};
}

class MovieView {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void Batch(int kind, const char* name, int zero, void* data, unsigned int count, int flag);
    __forceinline void SendIds(ECBase::ECDynArray<unsigned>& ids, unsigned start, unsigned count) {
        Batch(0, "TokenManager.BatchTokenReplacementCallbackIDs", 0, &ids[start], count, 1);
    }
    __forceinline void SendValues(std::vector<const wchar_t*>& values) {
        unsigned count = values.size();
        Batch(4, "TokenManager.BatchTokenReplacementValues", 0, values.data(), count, 1);
    }
    int pad0;
    void (__fastcall **cb)(void* self, int);
    void Release() { (cb[1])(this, 0); }
};

struct Ptr {
    MovieView* p;
    Ptr() : p(0) {}
    Ptr(const Ptr& o) : p(o.p) {}
    ~Ptr() { if (p) p->Release(); }
    MovieView* operator->() const { return p; }
};

class GuiMovie {
public:
    char pad0[0x24];
    unsigned int flags;
    char pad1[0xa4 - 0x28];
    ECBase::ECDynArray<unsigned int> pendingTokenIds;
    ECBase::ECDynArray<ECBase::ECString> pendingTokenValues;
    Ptr GetMovieView();
    void Invoke(const char* method, void* a, void* b, int c);
    void DeliverTokens(bool force);
};

// FUNCTION: 0x00519B00
void GuiMovie::DeliverTokens(bool force)
{
    if (!force || (flags & 0x10)) {
        int batches = 0;
        unsigned start = 0;
        unsigned total;
        total = pendingTokenIds.size();
        _ReadWriteBarrier();
        while (total - start > 0) {
                unsigned count = total - start;
                ECBase::ECDynArray<const wchar_t*> names(count);
                for (unsigned i = start; i < total; ++i) {
                    names[i-start] = pendingTokenValues[i].c_str();
                }
                GetMovieView()->SendIds(pendingTokenIds, start, count);
                GetMovieView()->SendValues(names);
                Invoke("TokenManager.PerformBatchTokenReplacements", 0, 0, 0);
                ++batches;
                start = total;
                total = pendingTokenIds.size();
            if (batches > 10) break;
        }
        pendingTokenIds.Clear(false);
        ((ECBase::ECDynArray<std::wstring>*)&pendingTokenValues)->Clear(false);
    }
}
