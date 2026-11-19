// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 is only the name check). Init-list form: abilityId(id), tag(tag), duration(duration), timeLeft(0.0f), fractionLeft(0.0f), with Attribute stand-in ctor Attribute(const float&) and int pad[4] (16-byte size); std::wstring stand-in has ctor wstring(void*) and pad[7]. NAME: 0x004C2510 library name std::wstring::wstring_copy cannot be right as-is because the tool resolves it as our wstring(void*) ctor (the call from the ctor's init list of tag from a void* is a converting ctor, i.e. the library's name describes a ctor-from-pointer, not a copy). Checker wants the name wstring_copy; a member function named wstring_copy cannot replicate the init-list order, so the ctor name in the library should be std::wstring::wstring (ctor from const wchar_t*/void*).
namespace std {
struct wstring {
    int pad[7];
    wstring(void* source);
};
}

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class A, class B, class C>
struct Attribute {
    int pad[4];
    Attribute(const float& value);
};
}

class CooldownEntry {
public:
    int abilityId;
    std::wstring tag;
    float duration;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> timeLeft;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fractionLeft;
    CooldownEntry(int id, void* tag, float duration);
};

// FUNCTION: 0x0071A8F0
CooldownEntry::CooldownEntry(int id, void* tag, float duration)
    : abilityId(id), tag(tag), duration(duration), timeLeft(0.0f), fractionLeft(0.0f)
{
}
