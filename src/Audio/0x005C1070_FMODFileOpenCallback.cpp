// Candidate for 0x005C1070 FMODFileOpenCallback.

extern int DAT_00af0444;
extern int DAT_00af0458;

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring(const char* text);
    ~wstring();
};
}

namespace ECResMan {
class ResMan {
public:
    bool ResolveFilePath(std::wstring& inOutName);
};
ResMan* Manager();
}

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(const std::wstring& path, unsigned int access, unsigned int disposition, int hint);
    virtual ~FileAccess();
    unsigned int Size();
    int unk4;
    int pad8[0x10];
};
class Aliases {
public:
    static unsigned int Get();
    std::wstring Path(const std::wstring& name);
};
}

class FMODFileHandle {
public:
    FMODFileHandle();
    ~FMODFileHandle();
    ECFileAccess::FileAccess* stream0;
    int unk4;
    int unk8;
    unsigned int size0C;
    int unk10;
};

// FUNCTION: 0x005C1070
int __stdcall FMODFileOpenCallback(const char* name, unsigned int unused, unsigned int* outSize, FMODFileHandle** outHandle, unsigned int* outMarker)
{
    if (name != 0) {
        FMODFileHandle* h = new FMODFileHandle();
        h->stream0 = 0;
        h->unk8 = 0;
        std::wstring wname(name);
        ECResMan::Manager()->ResolveFilePath(wname);
        std::wstring path = ((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Path(wname);
        ECFileAccess::FileAccess* fa = new ECFileAccess::FileAccess(path, DAT_00af0444, DAT_00af0458, 2);
        h->stream0 = fa;
        if (h->stream0->unk4 == -1) {
            delete h->stream0;
            h->stream0 = 0;
            delete h;
        } else {
            *outHandle = h;
            unsigned int size = h->stream0->Size();
            *outSize = size;
            h->size0C = size;
            *outMarker = 0xdeafbeef;
            return 0;
        }
    }
    return 0x17;
}

