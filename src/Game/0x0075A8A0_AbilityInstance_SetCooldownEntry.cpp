
// best attempt, score 8 (0 = match), Claude Haiku 5.5: score 8 (419 bytes, same size). Layout right: wstring is 0x1c (int head; int storage[4]; size@0x14; capacity@0x18), vptr-table calls via `AttributeVtbl* vt = obj->vftable` (SmartData::Attribute stand-in at +0x1C), EH/cookie/state all match. Remaining 8 bytes: at +0x109 and +0x171 the original does `mov edx,[esi]; mov edx,[edx+0x14]; lea eax,[name]; push eax` (SetMemberName: vtable in edx, name address in eax), but we get `mov eax,[esi]; mov edx,[eax+0x14]; lea ecx,[name]`. Tried: vt reuse vs fresh local, obj->vftable->call, name pointer temp, &vftableAttributes inline; none changed the register choice (some made it worse, 16). Suspect a register-allocation difference from the source's declaration order of the SetMemberName call's temporaries; not solved.
#include <windows.h>

namespace std {
class wstring {
public:
    int head;
    int storage[4];
    unsigned int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    ~wstring();
    const void* Data() const { const void* p = *(const void* const*)storage; if (capacity < 8) p = (const void*)storage; return p; }
};
}

unsigned int __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class IAttribute;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void AddMember(unsigned key, void* value);
    virtual void RemoveMember(unsigned key);
    virtual void SetMemberName(const std::wstring& name, unsigned key);
    virtual unsigned GetMemberId(const std::wstring& name);
};
typedef Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >, NamedMemberLookup, InternalStorage, ObserverNotification> NamedAttribute;
}

class AbilityInstance {
public:
    void SetCooldownEntry(void* cooldown_entry);
private:
    char pad0[0x1c];
    SmartData::NamedAttribute vftableAttributes;   // +0x1C
    char pad1[0x178 - 0x20];
    void* cooldownEntry;                      // +0x178
};

// FUNCTION: 0x0075A8A0
void AbilityInstance::SetCooldownEntry(void* cooldown_entry)
{
    if (cooldownEntry != 0) {
        {
            std::wstring name(L"CooldownTime");
            vftableAttributes.RemoveMember(vftableAttributes.GetMemberId(name));
        }
        {
            std::wstring name(L"CooldownPercentage");
            vftableAttributes.RemoveMember(vftableAttributes.GetMemberId(name));
        }
    }
    cooldownEntry = cooldown_entry;
    if (cooldown_entry != 0) {
        {
            std::wstring name(L"CooldownTime");
            char* value = (char*)cooldownEntry + 0x24;
            SmartData::NamedAttribute* obj = &vftableAttributes;
            unsigned int key = Crc32Wide((void*)name.Data(), name.size);
            obj->AddMember(key, value);
            obj->SetMemberName(name, key);
        }
        {
            std::wstring name2(L"CooldownPercentage");
            char* value = (char*)cooldownEntry + 0x34;
            SmartData::NamedAttribute* obj = &vftableAttributes;
            unsigned int key2 = Crc32Wide((void*)name2.Data(), name2.size);
            obj->AddMember(key2, value);
            obj->SetMemberName(name2, key2);
        }
    }
}

