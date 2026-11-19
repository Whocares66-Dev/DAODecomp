namespace GUI {
class DragData {};
}

namespace ECBase {
namespace ECString {
void __cdecl AssignInt(int value, void* dest);
}
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int Get();
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x006BFAE0
template <>
void* SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString::AssignInt(Get(), out);
    return out;
}
