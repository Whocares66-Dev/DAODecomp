// Candidate for 0x004D19D0 ECResMan::ErfSource::ErfSource.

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

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
    class OnlineFeatures* GetOnlineFeatures();
};

class OnlineFeatures {
public:
    bool UnlockErfSource(void* erfSource);
};

namespace ECResMan {

class ResourceSource {
public:
    ResourceSource(void* name, int priority, unsigned int flag);
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned int size) = 0;
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank() = 0;
    char pad0[0x69 - 4];
    bool open;
    char pad1[0x8c - 0x6a];
};

class ErfSource : public ResourceSource {
public:
    ErfSource(void* name, unsigned int arg2, unsigned int arg3);
    virtual ~ErfSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate);
    virtual bool Empty(bool a, bool b);
    virtual bool Add(void* name, unsigned int size);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank();
    bool OpenFile();
    bool ReadHeader(unsigned int* outCount, unsigned int* outUnused, unsigned short* outFlags);
    bool ReadDirectory(unsigned int count, std::wstring* entries);

    int unk8C;
    int unk90;
    int unk94;
    char pad1[0x10];
    int unkA8;
    int unkAC;
    int unkB0;
    int unkB4;
    ECFileAccess::FileAccess* file;
    std::vector<int> resources;
};

}

// FUNCTION: 0x004D19D0
ECResMan::ErfSource::ErfSource(void* name, unsigned int arg2, unsigned int arg3)
    : ResourceSource(name, arg2, arg3),
      unk8C(0), unk90(0), unk94(0), unkA8(0), unkB0(0), unkB4(0), resources(0)
{
    if (OpenFile() == 1) {
        arg3 = 0;
        arg2 = 0;
        name = 0;
        if (ReadHeader(&arg3, &arg2, (unsigned short*)&name) == 1 && arg2 == 0) {
            if (unk90 != 0) {
                if (EclipseGame::Get() != 0) {
                    if (EclipseGame::Get()->GetOnlineFeatures()->UnlockErfSource(this)) {
                        if (ReadDirectory(arg3, 0) == 1)
                            open = true;
                    } else {
                        open = true;
                    }
                }
            } else {
                if (ReadDirectory(arg3, 0) == 1)
                    open = true;
            }
        }
        if (open)
            return;
    }
    if (file != 0) {
        delete file;
        file = 0;
    }
}
