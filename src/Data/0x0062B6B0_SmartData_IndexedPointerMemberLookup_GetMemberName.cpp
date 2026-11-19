namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_IntToString(unsigned int value);
};

class AbilityInstance;
namespace ECBase {
template<class T> class ECDynArray;
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0062B6B0
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance*> >::GetMemberName(void* array, unsigned int index)
{
    static std::wstring s_name;
    ((ScriptBackend*)&s_name)->ForScript_IntToString(index);
    return &s_name;
}
