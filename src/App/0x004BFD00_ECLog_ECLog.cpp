#include <windows.h>
#include <shlobj.h>
#include <string.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    bool Lock(int timeout);
    bool Unlock();
    char pad[0x20];
};
}

unsigned int FUN_0041E870();

class Stub {
public:
    static bool ReturnFalse();
    void* AssignWString_0x1C(const void* s);
};

int swprintf(wchar_t* buffer, const wchar_t* format, ...);

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
};
}

class ECLog {
public:
    ECLog();
    ~ECLog();
    void LoadIni();
    std::wstring logName;
    std::wstring logFolder;
    ECFileAccess::FileAccess* file;
    unsigned int entryCount;
    unsigned int entryLimit;
    unsigned char unk44;
    unsigned char mode;
    unsigned char unk46;
    unsigned char unk47;
    wchar_t lineBuffer[0x400];
    unsigned char channelEnabled[0x30];
    bool enabled;
    unsigned char unk879;
    unsigned char unk87A;
    unsigned char unk87B;
    bool writeWide;
    unsigned char pad87D[3];
    Multithreading::Mutex* lock;
    unsigned char unk884;
    unsigned int tick;
    unsigned int unk88C;
};

// FUNCTION: 0x004BFD00
ECLog::ECLog()
{
    tick = FUN_0041E870();
    entryLimit = 0xfde8;
    entryCount = 0;
    unk44 = 0;
    unk46 = 0;
    file = 0;
    unk884 = 1;
    mode = 4;
    unk88C = 0;
    enabled = true;
    unk87A = 0;
    unk879 = 0;
    unk87B = 0;
    writeWide = false;
    memset(channelEnabled, 1, 0x30);
    if (!Stub::ReturnFalse()) {
        channelEnabled[0x20] = 0;
        channelEnabled[0x1d] = 0;
        channelEnabled[0x1e] = 0;
        channelEnabled[0x19] = 0;
        channelEnabled[0x21] = 0;
        channelEnabled[0x14] = 0;
        channelEnabled[0x17] = 0;
        channelEnabled[0x11] = 0;
        channelEnabled[0xd] = 0;
        channelEnabled[0x27] = 0;
        channelEnabled[0x2a] = 0;
        channelEnabled[0x2c] = 0;
        channelEnabled[0x2f] = 0;
    }
    channelEnabled[0x2b] = 1;
    wchar_t path[260];
    wchar_t buf[260];
    HRESULT hr = SHGetFolderPathW(0, 5, 0, 0, path);
    if (hr == 0) {
        swprintf(buf, L"%ls\\BioWare\\Dragon Age\\Logs\\", path);
    } else {
        swprintf(buf, L"..\\Logs\\");
    }
    {
        std::wstring tmp(buf);
        reinterpret_cast<Stub*>(this)->AssignWString_0x1C(&tmp);
    }
    reinterpret_cast<ECBase::ECString*>(this)->Assign(L"DragonAge");
    LoadIni();
    lock = new Multithreading::Mutex(true, 0);
}
