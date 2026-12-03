#include "Messages/Observable.h"
#include "Messages/Observer.h"

extern "C" void __cdecl _invalid_parameter_noinfo();
// The game's std::vector<Messages::Observer*>::s_default.
Messages::Observer *DAT_00C2BE20;

template __declspec(noinline) void std::vector<Messages::Observer *>::_Tidy() throw();

namespace Core
{
struct ObserverVector : std::vector<Messages::Observer *>
{
    ObserverVector(unsigned int count);
    ObserverVector(const ObserverVector &source);
    template <class T> void VectorRemoveValue(T *value);
    template <class T> int VectorIndexOf(T *value);
    template <class T> void push_back(T *value);

    __forceinline unsigned size() const
    {
        return _Myfirst == 0 ? 0 : (unsigned)(((int)_Mylast - (int)_Myfirst) >> 2);
    }
    __forceinline Messages::Observer *&operator[](unsigned index)
    {
        if (_Myfirst == 0 || index >= size())
            return DAT_00C2BE20;
        Messages::Observer **volatile *first = &_Myfirst;
        return (*first)[index];
    }
    __forceinline unsigned int count() const
    {
        return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
    }
    __forceinline Messages::Observer *&checked(unsigned index)
    {
        if (index >= count())
            _invalid_parameter_noinfo();
        return _Myfirst[index];
    }
    __forceinline Messages::Observer *&atOrDefault(unsigned index)
    {
        if (index < count())
            return checked(index);
        return DAT_00C2BE20;
    }
};
} // namespace Core

// Zero the vector's three words, then its assignment (0x0072BB00).
// FUNCTION: 0x00610000
Core::ObserverVector::ObserverVector(const ObserverVector &source)
{
    std::vector<Messages::Observer *>::operator=(source);
}

// From src/Messaging/0x004C4E40_Messages_Observable_Observable.cpp
// FUNCTION: 0x004C4E40
Messages::Observable::~Observable()
{
    Core::ObserverVector *&observers = (Core::ObserverVector *&)this->observers;
    if (observers != 0)
    {
        unsigned int i = 0;
        Core::ObserverVector *v;
        for (;;)
        {
            v = observers;
            if (i == observers->size())
                break;
            (*observers)[i]->ObservableDestroyed(this);
            i = i + 1;
        }
        delete v;
        observers = 0;
    }
}

// From src/Messaging/0x004C4F10_Messages_Observable_RemoveObserver.cpp
// FUNCTION: 0x004C4F10
void Messages::Observable::RemoveObserver(void *observer)
{
    Core::ObserverVector *v = (Core::ObserverVector *)this->observers;
    if (v != 0)
    {
        v->VectorRemoveValue<void *>(&observer);
    }
}

// From src/Messaging/0x004C4F30_Messages_Observable_NotifyObservers.cpp
// FUNCTION: 0x004C4F30
void Messages::Observable::NotifyObservers(void *arg)
{
    Core::ObserverVector *observers = (Core::ObserverVector *)this->observers;
    if (observers != 0)
    {
        Core::ObserverVector list(*observers);
        for (unsigned int i = 0; i != list.count(); ++i)
        {
            list.atOrDefault(i)->OnNotify(arg);
        }
    }
}

// From src/Messaging/0x004C4FE0_Messages_Observable_AddObserver.cpp
// FUNCTION: 0x004C4FE0
void Messages::Observable::AddObserver(void *observer)
{
    if (observer != 0)
    {
        Core::ObserverVector *&observers = (Core::ObserverVector *&)this->observers;
        if (observers == 0)
        {
            observers = new Core::ObserverVector(0);
        }
        Core::ObserverVector *v = (Core::ObserverVector *)this->observers;
        if (v->VectorIndexOf<void *>(&observer) == -1)
        {
            v->push_back<void *>(&observer);
        }
    }
}
