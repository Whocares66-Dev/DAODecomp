// Candidate for 0x004E5770 CTlkTable::HandleMessage_RimLoadedMessage.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    void push_back(const T& v);
};
}

class Stub {
public:
    Stub();
};

class Resource;

class Resources : public Stub {
public:
    Resource* resource;
    int unk4;
    Resources() : Stub() {}
    ~Resources();
};

class TlkFile {
public:
    TlkFile* Create(std::wstring name);
};

class CTlkTable {
public:
    struct TlkEntry {
        TlkFile* file;
        Resources resource;
        
    };
    char pad0[0x24];
    std::vector<TlkEntry> entries;
    bool HandleMessage_RimLoadedMessage(void* msg);
};

// FUNCTION: 0x004E5770
bool CTlkTable::HandleMessage_RimLoadedMessage(void* msg)
{
    TlkFile* f = ((TlkFile*)this)->Create(*(std::wstring*)((char*)msg + 4));
    if (f != 0) {

        TlkEntry e; e.file = f; entries.push_back(e);
    }
    return true;
}




