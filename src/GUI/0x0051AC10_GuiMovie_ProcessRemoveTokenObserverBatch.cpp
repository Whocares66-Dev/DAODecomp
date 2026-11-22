extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GFxMovieRoot {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual bool SetVariableArraySize(const char* path, unsigned int size, int setType);
    virtual unsigned int GetVariableArraySize(const char* path);
    virtual bool GetVariableArray(int type, const char* path, unsigned int index, void* data, unsigned int count);
    int pad;
    void (__fastcall **cb)(GFxMovieRoot*, int);
};
struct Ptr {
    GFxMovieRoot* p;
    GFxMovieRoot* operator->() {
        return p;
    }
    ~Ptr() {
        if (p) p->cb[1](p, 0);
    }
};
void __cdecl _invalid_parameter_noinfo();
namespace std {
    template<class T> struct vector;
    template<class T> struct _Vector_iterator {
        vector<T>* container;
        T* ptr;
        __forceinline _Vector_iterator(T* p, vector<T>* c) : container(c), ptr(p) {
            if (p > c->last) _invalid_parameter_noinfo();
        }
        __forceinline T& operator*() {
            if (ptr >= container->last) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    template<class T> struct vector {
        void* unk0;
        T* first;
        T* last;
        T* cap;
        void resize(unsigned int);
        __forceinline unsigned int size() {
            return first ? last - first : 0;
        }
        __forceinline T* data() {
            if (first && size() > 0) {
                _Vector_iterator<T> it(first, this);
                return &*it;
            }
            return 0;
        }
    };
}
namespace ECBase {
    template<class T> class ECDynArray : public std::vector<T> {
    public:
        __forceinline T& At(unsigned i) {
            const std::vector<T>& range = *this;
            unsigned length;
            if (range.first && i < (length = range.last - range.first)) {
                T* const& head = this->first;
                T* element = &head[i];
                _ReadWriteBarrier();
                return *element;
            }
            return s_default;
        }
        static T s_default;
    };
}
class GuiMovie {
public:
    char pad0[0xd4];
    ECBase::ECDynArray<int> vec_D4;
    Ptr GetMovieView();
    void RemoveTokenObserverByID(unsigned int);
    void ProcessRemoveTokenObserverBatch();
};

// FUNCTION: 0x0051AC10
void GuiMovie::ProcessRemoveTokenObserverBatch() {
    struct {
        unsigned int count;
        unsigned int i;
    } batch;
    batch.count = GetMovieView()->GetVariableArraySize("TokenManager.RemoveTokenObserverBatchData");
    if (batch.count > 0) {
        vec_D4.resize(batch.count);
        GetMovieView()->GetVariableArray(0, "TokenManager.RemoveTokenObserverBatchData", 0, vec_D4.data(), vec_D4.size());
        for (batch.i = 0; batch.i < batch.count; ++batch.i) {
            RemoveTokenObserverByID(vec_D4.At(batch.i));
        }
        GetMovieView()->SetVariableArraySize("TokenManager.RemoveTokenObserverBatchData", 0, 1);
    }
}