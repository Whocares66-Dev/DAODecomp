#pragma once
namespace Messages { class IObservable { public: virtual ~IObservable() {} virtual void AddObserver(void* observer) = 0; virtual void RemoveObserver(void* observer) = 0; virtual void NotifyObservers(void* arg) = 0; }; }

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Messages { class Observer { public: virtual void OnNotify(void* message); void ObservableDestroyed(void* observable); }; }
namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned int i) { if (i < size()) return checked(i); return s_default; }
    int pad0; T* first; T* last; T* end; static T s_default;
};
template<> struct vector<void*> {
    int unk0; void** first; void** last; void** end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(((int)last - (int)first) >> 2); }
    __forceinline void*& operator[](unsigned int i) { if (first == 0 || i >= size()) return s_default; void** volatile* p = (void** volatile*)&first; return (*p)[i]; }
    void _Tidy() throw(); ~vector() { _Tidy(); } static void* s_default;
};
}
namespace Core {
struct Vector : std::vector<void*> {
    Vector(unsigned int count);
    template<class T> void VectorRemoveValue(T* value);
    template<class T> int VectorIndexOf(T* value);
    template<class T> void push_back(T* value);
    operator std::vector<Messages::Observer*>&() { return *reinterpret_cast<std::vector<Messages::Observer*>*>(this); }
};
}
namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    Core::Vector* observers;
};
}

