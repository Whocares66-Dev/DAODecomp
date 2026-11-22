#include "../../include/Messages/Observable.h"

void operator delete(void* p);

// From src/Messaging/0x004C4E40_Messages_Observable_Observable.cpp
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

// From src/Messaging/0x004C4F10_Messages_Observable_RemoveObserver.cpp
// FUNCTION: 0x004C4F10
void Messages::Observable::RemoveObserver(void* observer)
{
    Core::Vector* v = this->observers;
    if (v != 0) {
        v->VectorRemoveValue<void*>(&observer);
    }
}

// From src/Messaging/0x004C4F30_Messages_Observable_NotifyObservers.cpp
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

// From src/Messaging/0x004C4FE0_Messages_Observable_AddObserver.cpp
// FUNCTION: 0x004C4FE0
void Messages::Observable::AddObserver(void* observer)
{
    if (observer != 0) {
        if (this->observers == 0) {
            this->observers = new Core::Vector(0);
        }
        Core::Vector* v = this->observers;
        if (v->VectorIndexOf<void*>(&observer) == -1) {
            v->push_back<void*>(&observer);
        }
    }
}

