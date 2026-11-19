namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
};
}

namespace ECResMan {

class ResourceSource {
public:
    virtual ~ResourceSource();
    char pad0[0x69 - 4];
    bool open;
    char pad1[0x8c - 0x6a];
};

class ErfSource : public ResourceSource {
public:
    virtual ~ErfSource();
    bool ReadHeader(unsigned int* outCount, unsigned int* outUnused, unsigned short* outFlags);
    bool ReadDirectory(unsigned int count, std::wstring* entries);
    unsigned int LoadDirectory();

    char pad2[0xb8 - 0x8c];
    ECFileAccess::FileAccess* file;
    char pad3[0xf0 - 0xbc];
    std::wstring* entries;
    char pad4[0x108 - 0xf4];
    unsigned int unk108;
    unsigned short unk10c;
};

}

// FUNCTION: 0x004CC0A0
unsigned int ECResMan::ErfSource::LoadDirectory()
{
    unsigned int count = 0;
    std::wstring* ptr = 0;
    bool ok = ReadHeader(&count, &unk108, &unk10c);
    if (ok == 1) {
        ptr = new std::wstring[count];
        entries = ptr;
        if (ptr != 0) {
            bool r = ReadDirectory(count, ptr);
            if (r == 1)
                open = r;
        }
    }
    if (open == false && file != 0) {
        delete file;
        file = 0;
    }
    return count;
}
