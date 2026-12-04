#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "ECBase/ECDynArrayOps.h"

template __declspec(noinline) void std::vector<Messages::Observer *>::_Tidy() throw();

// FUNCTION: 0x00610000 ECBase::ECDynArray<Messages::Observer *>::ECDynArray
template __declspec(noinline) ECBase::ECDynArray<Messages::Observer *>::ECDynArray(
    const ECBase::ECDynArray<Messages::Observer *> &);

// FUNCTION: 0x004C4E40
Messages::Observable::~Observable()
{
    if (observers != 0)
    {
        unsigned int i = 0;
        ECBase::ECDynArray<Observer *> *list;
        for (;;)
        {
            list = observers;
            if (i == observers->InlineSize())
                break;
            (*observers)[i]->ObservableDestroyed(this);
            i = i + 1;
        }
        delete list;
        observers = 0;
    }
}

// FUNCTION: 0x004C4F10
void Messages::Observable::RemoveObserver(Observer *observer)
{
    if (observers != 0)
    {
        observers->RemoveValue(observer);
    }
}

// FUNCTION: 0x004C4F30
void Messages::Observable::NotifyObservers(void *arg)
{
    if (observers != 0)
    {
        ECBase::ECDynArray<Observer *> list(*observers);
        for (unsigned int i = 0; i != list.InlineSize(); ++i)
        {
            list[i]->OnNotify(arg);
        }
    }
}

// FUNCTION: 0x004C4FE0
void Messages::Observable::AddObserver(Observer *observer)
{
    if (observer != 0)
    {
        if (observers == 0)
        {
            observers = new ECBase::ECDynArray<Observer *>(0);
        }
        ECBase::ECDynArray<Observer *> *list = observers;
        if (list->IndexOf(observer) == -1)
        {
            list->push_back(observer);
        }
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
