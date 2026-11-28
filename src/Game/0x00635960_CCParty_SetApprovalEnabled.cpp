#include "CCParty.h"
#include "PartyMemberApproval.h"

// Out of line in the exe (0x0053CC40, one folded body); its body is visible to
// this unit, as the original's header gave it.
template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
{
    return this->value;
}

// Out of line in the exe (0x004E9640, one folded body for pointer elements),
// its body visible to its callers.
template <class T> void ECBase::ECDynArray<T>::RemoveValue(const T &value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

// FUNCTION: 0x00635960
void CCParty::SetApprovalEnabled(unsigned int id, bool enabled)
{
    ECBase::ECDynArray<PartyMemberApproval *> *members = approval.GetValueAddress();
    const unsigned count = members->size();
    PartyMemberApproval *member;
    for (unsigned i = 0; i < count; ++i)
    {
        member = (*members)[i];
        if (member && member->objectId.Get() == id)
        {
            if (!enabled)
            {
                members->RemoveValue(member);
                delete member;
            }
            goto done;
        }
    }

    if (enabled)
    {
        member = new PartyMemberApproval();
        member->objectId.Set(id);
        members->push_back(member);
    }
done:
    approval.NotifyObservers();
}
