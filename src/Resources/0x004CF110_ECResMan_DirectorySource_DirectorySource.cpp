namespace std {
template<class T> struct vector {
    int pad[3];
    void _Tidy();
    ~vector() { _Tidy(); }
};
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECResMan {
class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned int size) = 0;
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank() = 0;
    char pad0[0x8C];
};

class DirectorySource : public ResourceSource {
public:
    virtual bool Remove(void* name);
    virtual ~DirectorySource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, unsigned int without);
    virtual bool GetSortRank();
    void ReleaseChildren();
    ResourceSource* child90;
    std::vector<std::wstring> list94;
    int pad9C;
    std::wstring folder;
};
}

// FUNCTION: 0x004CF110
ECResMan::DirectorySource::~DirectorySource()
{
    ReleaseChildren();
    if (child90 != 0) {
        delete child90;
        child90 = 0;
    }
}
