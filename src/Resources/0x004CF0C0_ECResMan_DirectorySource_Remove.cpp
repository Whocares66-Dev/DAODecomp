namespace ECResMan {
class ResourceMap {
public:
    void Remove(void** key);
};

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
    ResourceMap map20;
};
}

// FUNCTION: 0x004CF0C0
bool ECResMan::DirectorySource::Remove(void* name)
{
    bool result = false;
    unsigned char* entry = (unsigned char*)Find(name);
    if (entry != 0) {
        *(entry + 0x3a) = 1;
        if (*(short*)(entry + 0x38) == 0) {
            void* key = name;
            map20.Remove((void**)&key);
        }
        result = true;
    }
    return result;
}
