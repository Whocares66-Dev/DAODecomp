namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute {
public:
    int pad[4];
    ~Attribute();
};
}

#include <list>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
void operator delete(void* p);

void _invalid_parameter_noinfo();

class CooldownEntry {
public:
    int ability;
    std::wstring name;
    int unk20;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk24;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk34;
    __forceinline ~CooldownEntry() {}
};

class CooldownManager {
public:
    void DestroyEntries();
    std::list<CooldownEntry*> known;
};

// FUNCTION: 0x0071C0C0
void CooldownManager::DestroyEntries()
{
    for (std::list<CooldownEntry*>::iterator p = known.begin(); p != known.end(); ++p) {
        delete *p;
    }
    known.clear();
}

