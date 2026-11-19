namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int GetMemberCount();
    char pad0[0x10];
    int* memberBegin;
    int* memberEnd;
};
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

// FUNCTION: 0x0076A250
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    if (memberBegin == 0)
        return 0;
    return ((int)memberEnd - (int)memberBegin) >> 4;
}
