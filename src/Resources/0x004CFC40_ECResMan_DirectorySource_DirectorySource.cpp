namespace std {
struct wstring {
    int pad[5];
    int size;
    int pad2;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& r);
    void* append(const wchar_t* s);
};
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
class ECString {
public:
    bool EndsWith(void* suffix, unsigned int n);
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    std::wstring Path(void* name);
};
}

namespace ECResMan {
class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, void* without);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    ResourceSource(void* name, int priority, unsigned char flag);
    std::wstring name;
    char pad0[0x40];
    int priority;
    int refCount;
    bool closed;
    bool open;
    unsigned char flag6a;
    char mutex[0x20];
};

class DirectorySource : public ResourceSource {
public:
    virtual ~DirectorySource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, void* without);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual bool GetSortRank();
    virtual bool Remove(void* name);
    DirectorySource(void* name, unsigned char subfolders, int priority, void* skip, unsigned char watch, int baseArg);
    bool Scan(void* skip);
    int unk8C;
    ResourceSource* child90;
    std::vector<std::wstring> list94;
    std::wstring folder;
    unsigned char subfoldersFlag;
    unsigned char watchFlag;
};
}

// FUNCTION: 0x004CFC40
ECResMan::DirectorySource::DirectorySource(void* name, unsigned char subfolders, int priority, void* skip, unsigned char watch, int baseArg)
    : ResourceSource(name, priority, (unsigned char)baseArg), list94(0)
{
    unk8C = 0;
    child90 = 0;
    subfoldersFlag = subfolders;
    watchFlag = watch;
    this->open = false;
    this->priority = priority;
    this->closed = false;
    if (this->name.size != 0) {
        bool needSep;
        folder = ECFileAccess::Aliases::Get()->Path(name);
        {
            std::wstring sep(L"\\");
            needSep = (((ECBase::ECString*)&folder)->EndsWith(&sep, 1) != true);
        }
        if (needSep) {
            folder.append(L"\\");
        }
        this->open = Scan(skip);
    }
}
