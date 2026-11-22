// Candidate for 0x007F85C0 FilteredGroupedItemView::GetEntry.

#include "Messages/MessageObserver.h"

// The standalone headers describe the bases independently of MessageObserver.h.
namespace Standalone {
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
}

namespace ECBase {
template <class K> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
}

namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual ~Attribute();
    int pad[14];
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification> SmartObjectAttribute;

class SmartObject : public Messages::MessageObserver, public SmartObjectAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

template<class T>
class EntryArray : public std::vector<T> {
public:
    __forceinline T& At(unsigned index) {
        if (index < this->size())
            return (*this)[index];
        return Standalone::std::vector<T>::s_default;
    }
};

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    class Entry : public SmartData::SmartObject {
    public:
        int pad[(0x88 - 0x58) / 4];
    };

    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~FilteredGroupedItemView();

    SmartData::SmartObjectAttribute* GetEntry(unsigned int index);

    unsigned int unk58;
    unsigned int unk5C;
    EntryArray<Entry> entries;
    unsigned int unk70;
};

// FUNCTION: 0x007F85C0
SmartData::SmartObjectAttribute* FilteredGroupedItemView::GetEntry(unsigned int index)
{
    return &entries.At(index);
}
