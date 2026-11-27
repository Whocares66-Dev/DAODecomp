#include "CCArea.h"
#include "EventListener.h"

class EventListenerEntry : public EventListener {};

template<> inline __declspec(noinline)
void std::vector<EventListenerEntry*>::push_back(EventListenerEntry* const& _Val)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, _Val);
    else
        insert(end(), _Val);
}

template<> inline __declspec(noinline)
void ECBase::ECDynArray<EventListenerEntry*>::InsertAt(EventListenerEntry* const& value, unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
}

// FUNCTION: 0x00682930
void CCArea::RegisterEventListener(unsigned int listener, int eventType)
{
    EventListenerEntry* entry = FindEventListenerEntry(eventType);
    if (entry == 0) {
        entry = reinterpret_cast<EventListenerEntry*>(new EventListener());
        entry->eventType = eventType;
        for (unsigned int i = 0; i < eventListeners.size(); ++i) {
            EventListenerEntry* cur = (*reinterpret_cast<ECBase::ECDynArray<EventListenerEntry*>*>(&eventListeners))[i];
            if (cur != 0 && eventType < cur->eventType) {
                reinterpret_cast<ECBase::ECDynArray<EventListenerEntry*>*>(&eventListeners)->InsertAt(entry, i);
                goto done;
            }
        }
        eventListeners.push_back(entry);
    }
done:
    entry->objects.push_back(listener);
}
