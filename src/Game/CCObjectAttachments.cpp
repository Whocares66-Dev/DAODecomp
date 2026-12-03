// CCObject's attachment list and animation-event dispatch. Kept apart from
// CCObject.cpp: these see the bodies of SmartData::Attribute<unsigned int>::Get
// and ECDynArray::IndexOf (the exe keeps values in registers across those
// calls), and std::vector<unsigned int>::push_back stays visible here.
#include "CCObject.h"
#include "Animation/AnimationManager.h"
#include <algorithm>

// SmartData::Attribute<unsigned int>::Get's body is visible to these callers
// (DispatchAnimationEvents keeps the manager's vftable in a register across it).
template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

namespace ECBase
{
template <class T> __declspec(noinline) int ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return (int)(it - this->begin());
}
} // namespace ECBase

// FUNCTION: 0x00698C70
void CCObject::AddAttachedObject(unsigned int objectId)
{
    if (objectId != 0xffffffff)
    {
        if (attachedIds.IndexOf(objectId) == -1)
        {
            attachedIds.push_back(objectId);
        }
        CCObject *o = static_cast<CCObject *>(GetObjectById(objectId));
        if (o != 0)
        {
            o->attachedToId = CGameObject_data.Get();
        }
    }
}

// FUNCTION: 0x0069A600
void CCObject::DispatchAnimationEvents(bool soundOnly)
{
    static ECBase::ECDynArray<AnimationEvent *> s_events(0);
    Animation::AnimationManager::Get()->TakeEventsFor(CGameObject_data.Get(), s_events, (void *)1);
    for (unsigned int i = 0; i < s_events.InlineSize(); ++i)
    {
        OnAnimationEvent(s_events[i], soundOnly);
    }
    s_events.DeleteAll(0);
}
