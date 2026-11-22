namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t buffer[8]; wchar_t* dataPtr; } text;
    unsigned size;
    unsigned capacity;

    wstring();
    ~wstring();
    wstring& operator=(const wstring&);

    const wchar_t* c_str() const {
        return capacity >= 8 ? text.dataPtr : text.buffer;
    }
protected:
    struct Uninitialized {};
    explicit wstring(Uninitialized) throw() {}
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString() {}
    __forceinline ECString(unsigned long value, ECString*& formatted) : wstring(Uninitialized()) {
        formatted = &FromUnsignedLong(value, 0);
    }
    ECString& FromUnsignedLong(unsigned long value, const wchar_t* format) throw();
    std::wstring operator+(const wchar_t* rhs) const;
    void Format(const wchar_t* format, ...);
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class CCParty {
public:
    char pad0[0x1e8];
    SmartData::Attribute<unsigned> leader;
    __forceinline SmartData::Attribute<unsigned>* Leader() { return &leader; }
};

class CCCreature {
public:
    unsigned char GetGender();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

class SoundManager {
public:
    static SoundManager* Get();
    bool EventExists(const std::wstring& name);
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    static void BuildVoiceOverName(int lineStrref, const std::wstring& bankName,
                                  std::wstring* outEventPath, std::wstring* outLineName);
};

// FUNCTION: 0x007F2B70
void Conversation::BuildVoiceOverName(int lineStrref, const std::wstring& bankName,
                                      std::wstring* outEventPath, std::wstring* outLineName)
{
    ECBase::ECString base;
    base.Format(L"%ls/VO/%ld", bankName.c_str(), lineStrref);

    CCCreature* creature;
    bool female = g_clientExoApp &&
        (creature = g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->Leader()->Get())) &&
        creature->GetGender() == 2 && SoundManager::Get()->EventExists(base + L"_f");

    const wchar_t* suffix = female ? L"_f" : L"_m";
    if (outEventPath)
        *outEventPath = base + suffix;
    if (outLineName) {
        ECBase::ECString* formatted;
        *outLineName = (ECBase::ECString(lineStrref, formatted), *formatted + suffix);
    }
}
