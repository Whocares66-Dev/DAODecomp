namespace ECBase {
class ECString {
public:
    int Find(const wchar_t* s, int start);
};
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& other);
    void* append(const wchar_t* ptr);
    ~wstring() {}
};
}

class Resources {
public:
    void* handle;
    void* Data();
    int Size();
    void Release();
    ~Resources();
    Resources& operator=(const Resources& other);
    static Resources Find(void* owner, int type);
};

extern int DAT_00af046c;

struct DlgData {
    void* data;
    unsigned int size;
};

class Conversation {
public:
    std::wstring name;
    Resources resourceHandle;
    DlgData dlg;
    unsigned int ownerId;
    unsigned int otherId;
    char pad0[0x90 - 0x30];
    int passedLineCount;
    bool HasConvHeader();
    bool Open(unsigned int ownerId, unsigned int otherId, void* dlgName);
};

// FUNCTION: 0x007EF310
bool Conversation::Open(unsigned int ownerId, unsigned int otherId, void* dlgName)
{
    if (*(int*)((char*)dlgName + 0x14) == 0)
        return false;
    this->ownerId = ownerId;
    passedLineCount = 0;
    this->otherId = otherId;
    name = *(std::wstring*)dlgName;
    if (reinterpret_cast<ECBase::ECString*>(this)->Find(L".dlg", 0) < 0)
        name.append(L".dlg");
    resourceHandle = Resources::Find(this, DAT_00af046c);
    if (resourceHandle.handle != 0) {
        unsigned int uVar2 = resourceHandle.Size();
        DlgData* d = &dlg;
        d->data = resourceHandle.Data();
        d->size = uVar2;
        return reinterpret_cast<Conversation*>(d)->HasConvHeader();
    }
    return false;
}
