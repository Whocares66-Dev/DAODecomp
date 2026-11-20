namespace GUI { class DragData {}; }
class AbilityInstance;
namespace ECBase { namespace ECString { void __cdecl AssignInt(int value, void* dest); } }
void __cdecl IntegerToECString(int value, void* out);
namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    int Get();
    void* GetTextInto(void* out);
};
}
// FUNCTION: 0x005C7450
template<> void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    IntegerToECString(Get(), out);
    return out;
}
