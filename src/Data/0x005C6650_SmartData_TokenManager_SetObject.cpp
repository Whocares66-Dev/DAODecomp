#include "SmartData/TokenManager.h"

// FUNCTION: 0x005C6650
void SmartData::TokenManager::SetObject(unsigned int hash, SmartObject* object)
{
    typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > Roots;
    Roots* roots = tokens.GetValueAddress();
    bool present = false;
    if (!roots->empty()) {
        Roots::iterator last = roots->end();
        Roots::iterator found = roots->lower_bound(hash);
        if (found != last)
            present = true;
    }
    if (present) {
        Attribute<SmartObject*, PointerMemberLookup>* root =
            (Attribute<SmartObject*, PointerMemberLookup>*)*tokens.GetValueAddress()->Find(hash);
        root->Set(object);
        return;
    }
    SetRoot(hash, new Attribute<SmartObject*, PointerMemberLookup>(object));
}
