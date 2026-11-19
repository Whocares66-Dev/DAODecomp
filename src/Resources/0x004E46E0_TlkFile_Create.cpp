// Candidate for 0x004E46E0 TlkFile::Create.

namespace std {
struct wstring {
    wstring(const char* s);
    wstring(const wstring& other);
    ~wstring();
    wstring operator+(const wstring& b) const;
    int pad[7];
};
}

void* operator_new(unsigned int size);

class Resource {
public:
    char pad0[0x30];
    int length;
    int UpdateLoadState();
    void* GetBuffer();
};

namespace ECResMan {
class ResMan {
public:
    Resource* FindResource(std::wstring* name, int type, int arg3, bool wait);
};
ResMan* __cdecl Manager();
}

extern int DAT_00AF0464;

class TlkFile {
public:
    int unk0;
    int unk4;
    std::wstring fileName;
    TlkFile(std::wstring name);
    static TlkFile* __stdcall Create(std::wstring path);
};

// FUNCTION: 0x004E46E0
TlkFile* __stdcall TlkFile::Create(std::wstring path)
{
    int zero = 0;
    TlkFile* result = 0;
    Resource* res;
    {
        std::wstring ext(".tlk");
        res = ECResMan::Manager()->FindResource(&(path + ext), DAT_00AF0464, zero, (bool)zero);
    }
    if (res != 0 && res->UpdateLoadState() == 2) {
        result = new TlkFile(path);
        int len = res->length;
        void* buf = res->GetBuffer();
        result->unk0 = (int)buf;
        result->unk4 = len;
    }
    return result;
}
