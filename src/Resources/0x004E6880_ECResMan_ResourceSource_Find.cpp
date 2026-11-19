namespace ECResMan {
class ResourceMap {
public:
    void** Find(void* key);
    int pad0[3];
};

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
    virtual bool GetSortRef() = 0;
    int pad0[(0x20 - 0x04) / 4];
    ResourceMap map;
    int unk2C;
    char pad1[0x68 - 0x30];
    bool closed;
    bool open;
    char pad2[2];
};
}

// FUNCTION: 0x004E6880
void* ECResMan::ResourceSource::Find(void* name) {
    void* result = 0;
    if (!closed && open && unk2C != 0) {
        void* key = name;
        void** p = map.Find(&key);
        result = *p;
        if (result != 0 && *(int*)((char*)result + 0x30) == 0) {
            result = 0;
        }
    }
    return result;
}
