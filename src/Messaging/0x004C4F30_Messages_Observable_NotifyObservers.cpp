#include "Messages/IObservable.h"

namespace Messages {
class Observer {
public:
    virtual void OnNotify(void* message);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return checked(i);
        return s_default;
    }
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    std::vector<Observer*>* observers;
    void NotifyObservers(void* arg);
};
}

// FUNCTION: 0x004C4F30
void Messages::Observable::NotifyObservers(void* arg)
{
    if (this->observers != 0) {
        std::vector<Messages::Observer*> list(*this->observers);
        for (unsigned int i = 0; i != list.size(); ++i) {
            list[i]->OnNotify(arg);
        }
    }
}
