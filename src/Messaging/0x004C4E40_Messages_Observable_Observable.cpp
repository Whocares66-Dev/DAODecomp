void operator delete(void* p);

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(((int)last - (int)first) >> 2); }
    __forceinline T& operator[](unsigned int i) {
        if (first == 0 || i >= size()) return s_default;
        T* volatile* p = (T* volatile*)&first;
        return (*p)[i];
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    static T s_default;
};
}

namespace Messages {
class Observer {
public:
    void ObservableDestroyed(void* observable);
};

class IObservable {
public:
    virtual ~IObservable() {}
    virtual void AddObserver(void* observer) = 0;
    virtual void RemoveObserver(void* observer) = 0;
    virtual void NotifyObservers(void* arg) = 0;
};

class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
    std::vector<void*>* observers;
};
}

// FUNCTION: 0x004C4E40
Messages::Observable::~Observable()
{
    if (observers != 0) {
        unsigned int i = 0;
        std::vector<void*>* v;
        for (;;) {
            v = observers;
            if (i == observers->size()) break;
            ((Messages::Observer*)(*observers)[i])->ObservableDestroyed(this);
            i = i + 1;
        }
        delete v;
        observers = 0;
    }
}
