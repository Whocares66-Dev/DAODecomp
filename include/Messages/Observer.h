#pragma once
namespace Messages { class Observable; class Observer; }
namespace Core {
template<class T> struct VectorOps {
    void VectorRemoveValue(T& value);
    int VectorIndexOf(T* value);
    void push_back(T* value);
};
}
namespace std {
template<class T> struct vector : public Core::VectorOps<void*> {
    explicit vector(unsigned int count);
    void _Tidy() throw();
    static T s_default;
    __forceinline ~vector() throw() { ((vector<void*>*)this)->_Tidy(); }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count) : std::vector<T>(count) {}
    int unk0;
    T* begin;
    T* end;
    int cap;
    void Clear(bool keep);
    __forceinline unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(((int)end - (int)begin) >> 2); }
    __forceinline T& operator[](unsigned int i) {
        if (begin == 0 || i >= size()) return std::vector<T>::s_default;
        T* volatile* p = (T* volatile*)&begin;
        return (*p)[i];
    }
};
}
namespace Messages {
class Observable {
public:
    virtual void Slot0();
    virtual void Slot1(Observer* observer);
    virtual void RemoveObserver(Observer* observer);
};
class Observer {
public:
    Observer();
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    void StopObserving(void* observable);
    void ObservableDestroyed(void* observable);
    void Observe(void* observable);
    void StopObservingAll();
private:
    ECBase::ECDynArray<Observable*> observed;
};
}

