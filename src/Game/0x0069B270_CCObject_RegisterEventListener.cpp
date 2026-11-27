#include "CCObject.h"
#include "EventListener.h"

class EventListenerEntry : public EventListener {};

template<> inline __declspec(noinline) void std::vector<EventListenerEntry*>::push_back(EventListenerEntry* const& val)
{
    this->insert(this->end(), val);
}
template<> inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator where, const int& val)
{
    this->_Insert_n(where, 1, val);
    return where;
}
template<class T> __declspec(noinline) void ECBase::ECDynArray<T>::InsertAt(const T& value, unsigned int index)
{
    if (index < this->size()) {
        this->insert(this->begin() + index, value);
    } else {
        this->push_back(value);
    }
}

// FUNCTION: 0x0069B270
void CCObject::RegisterEventListener(unsigned int listenerId, int eventType)
{
    EventListenerEntry* entry = FindEventEntry(eventType);
    if (!entry) {
        entry = (EventListenerEntry*)new EventListener();
        entry->eventType = eventType;
        bool inserted = false;
        for (unsigned int i = 0; i < eventListeners.size(); ++i) {
            EventListenerEntry* cur = *eventListeners.GetOrDefault(i);
            if (cur && eventType < cur->eventType) {
                eventListeners.InsertAt(entry, i);
                inserted = true;
                break;
            }
        }
        if (!inserted) {
            eventListeners.push_back(entry);
        }
    }
    entry->objects.push_back((int)listenerId);
}
