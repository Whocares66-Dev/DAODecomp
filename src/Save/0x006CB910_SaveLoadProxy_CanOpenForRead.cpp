// Candidate for 0x006CB910 SaveLoadProxy::CanOpenForRead. Check: python tools/daocheck.py <this file>

extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

namespace ECFileAccess {
class FileAccess {
public:
    FileAccess(void* path, unsigned int access, unsigned int disposition, int accessHint);
    ~FileAccess();
    int unk0;
    void* handle;
    int pad[0x10];
};
}

class SaveLoadProxy {
public:
    bool CanOpenForRead(void* path);
};

// FUNCTION: 0x006CB910
bool SaveLoadProxy::CanOpenForRead(void* path)
{
    ECFileAccess::FileAccess local(path, DAT_00AF0444, DAT_00AF0458, 2);
    return local.handle != (void*)0xffffffff;
}
