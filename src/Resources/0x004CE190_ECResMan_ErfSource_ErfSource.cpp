namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
}

namespace ECResMan {

class ResourceSource {
public:
    ResourceSource(const std::wstring& name, int priority, bool flag);
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned int size) = 0;
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank() = 0;
    char pad0[0x8c - 4];
};

class ErfSource : public ResourceSource {
public:
    ErfSource();
    virtual ~ErfSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();

    int unk8C;
    int unk90;
    int unk94;
    char pad1[0x10];
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    void* file;
    std::vector<int> resources;
};

}

// FUNCTION: 0x004CE190
ECResMan::ErfSource::ErfSource()
    : ResourceSource(L"", 0, false),
      unk8C(0), unk90(0), unk94(0), unkA8(0), unkB0(0), unkB4(0), resources(0)
{
}
