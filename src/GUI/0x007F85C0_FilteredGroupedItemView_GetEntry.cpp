// Candidate for 0x007F85C0 FilteredGroupedItemView::GetEntry.

#include "Messages/MessageObserver.h"

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"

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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

template<class T>
class EntryArray : public std::vector<T> {
public:
    __forceinline T& At(unsigned index);
};

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    class Entry : public SmartData::SmartObject {
    public:
        int pad[(0x88 - 0x58) / 4];
    };

    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~FilteredGroupedItemView();

    SmartData::SmartObjectAttribute* GetEntry(unsigned int index);

    unsigned int unk58;
    unsigned int unk5C;
    EntryArray<Entry> entries;
    unsigned int unk70;
};

// The entry returned for an index past the end of the vector.
extern FilteredGroupedItemView::Entry DAT_00C39198;
template<>
__forceinline FilteredGroupedItemView::Entry& EntryArray<FilteredGroupedItemView::Entry>::At(unsigned index)
{
    if (index < size()) return (*this)[index];
    return DAT_00C39198;
}

// FUNCTION: 0x007F85C0
SmartData::SmartObjectAttribute* FilteredGroupedItemView::GetEntry(unsigned int index)
{
    return &entries.At(index);
}
