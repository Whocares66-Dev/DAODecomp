namespace ECResMan {
class DirectorySource {
public:
    virtual ~DirectorySource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool ListNames(void* out, void* type, unsigned char loaded, void* without);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    virtual bool Remove(void* name);
    char pad0[0x1C];
    int map20;
    char pad1[0xA0];
    DirectorySource(void* name, unsigned char subfolders, int priority, void* skip, unsigned char watch, int baseArg);
    static void* __stdcall CreateTree(void* name, int priority, void* skip, unsigned char watch, int baseArg);
};
}

// FUNCTION: 0x004D0150
void* __stdcall ECResMan::DirectorySource::CreateTree(void* name, int priority, void* skip, unsigned char watch, int baseArg)
{
    return new ECResMan::DirectorySource(name, 1, priority, skip, watch, baseArg);
}
