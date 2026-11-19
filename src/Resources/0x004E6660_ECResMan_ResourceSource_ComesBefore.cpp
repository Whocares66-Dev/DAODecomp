namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    bool operator<(void* other);
    int pad[7];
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
    virtual int GetSortRank() = 0;

    int ComesBefore(void* other);

    std::wstring name;
    int pad0[(0x60 - 0x20) / 4];
    unsigned int priority;
    int pad3;
    bool closed;
    bool open;
    unsigned char flag6a;
    unsigned char pad6b;
    int pad1[(0xb8 - 0x6c) / 4];
};
}

// FUNCTION: 0x004E6660
int ECResMan::ResourceSource::ComesBefore(void* other) {
    ResourceSource* o = (ResourceSource*)other;
    unsigned int otherPriority = o->priority;
    return (priority > otherPriority)
        || (priority == o->priority && GetSortRank() > o->GetSortRank())
        || (priority == o->priority && GetSortRank() == o->GetSortRank() && name.operator<(&o->name));
}
