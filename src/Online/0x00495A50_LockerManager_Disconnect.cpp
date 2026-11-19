namespace ECFileAccess {
class FileAccess {
public:
    virtual ~FileAccess();
    int unk4;
    void* handle;
};
}

class OnlineDownload {
public:
    void FUN_0041FE20();
};

void FUN_00A1D850(int p);
void operator_delete(void* p);

class LockerManager {
public:
    int unk0;
    char pad4[0x20 - 4];
    int unk20;
    char pad24[0x28f8 - 0x24];
    ECFileAccess::FileAccess* fileAccess28f8;
    int unk28fc;
    char pad2900[0x2924 - 0x2900];
    OnlineDownload* download2924;
    OnlineDownload* download2928;

    void ClearQueues();
    void Disconnect();
};

// FUNCTION: 0x00495A50
void LockerManager::Disconnect()
{
    ClearQueues();
    if (unk20 != 0) {
        FUN_00A1D850(unk20);
        unk20 = 0;
    }
    if (download2924 != 0) {
        download2924->FUN_0041FE20();
    }
    if (download2928 != 0) {
        download2928->FUN_0041FE20();
    }
    ECFileAccess::FileAccess* fa = fileAccess28f8;
    unk0 = 0;
    if (fa != 0) {
        delete fa;
        fileAccess28f8 = 0;
    }
    if (unk28fc != 0) {
        operator_delete((void*)unk28fc);
        unk28fc = 0;
    }
}
