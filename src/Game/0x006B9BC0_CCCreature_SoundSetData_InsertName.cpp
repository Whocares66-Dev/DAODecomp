// Candidate for 0x006B9BC0 CCCreature::SoundSetData::InsertName.

namespace std {
struct wstring {
    ~wstring();
};
}

class Resources {
public:
    void Release();
};

class StringHandlePair {
public:
    StringHandlePair(const std::wstring& name, const void* handle);
    std::wstring text;
    int pad0[6];
    Resources res;
    ~StringHandlePair();
};

namespace CCCreature {
struct SoundSetData {
    char pad0[0x10];
    int* FUN_006B36D0(void* out, const StringHandlePair& pair);
    bool InsertName(const std::wstring& name, const void* handle);
};
}

struct Triple { int x, y, z; };

// FUNCTION: 0x006B9BC0
bool CCCreature::SoundSetData::InsertName(const std::wstring& name, const void* handle)
{
    Triple t;
    bool r = *(bool*)((char*)FUN_006B36D0(&t, StringHandlePair(name, handle)) + 8);
    return r;
}
