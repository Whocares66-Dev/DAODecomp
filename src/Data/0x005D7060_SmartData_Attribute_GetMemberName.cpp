namespace SmartData {
class InternalStorage {};
class ObserverNotification {};

template <class T>
class ExplicitObjectIDMemberLookup {
public:
    void* GetMemberName(const T& key, T index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x005D7060
template <>
void* SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup<unsigned int>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return reinterpret_cast<SmartData::ExplicitObjectIDMemberLookup<unsigned int>*>(reinterpret_cast<char*>(this) + 12)->GetMemberName(key, key);
}
