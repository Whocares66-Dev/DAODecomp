namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

int FUN_00A1DF70(int v);

class LockerManager {
public:
    int unk0;
    char pad4[0x20 - 4];
    int unk20;
    char pad24[0x2908 - 0x24];
    int first2908;
    int last290c;
    char pad2910[0x2918 - 0x2910];
    int first2918;
    int last291c;
    char pad2920[0x2964 - 0x2920];
    int mutex2964[8];
    int mutex2984[8];
    char pad29a4[4];
    int first29a8;
    int last29ac;

    void StartUpload();
    void StartDownload();
    bool StartNextDelete();
    void Update();
};

// FUNCTION: 0x00495AD0
void LockerManager::Update()
{
    if (unk0 == 0 && unk20 != 0) {
        if (FUN_00A1DF70(unk20) != 0) {
            unsigned int n;
            {
                Multithreading::ScopedLock lock((void*)mutex2964, true);
                n = first2908 == 0 ? 0 : (unsigned int)((last290c - first2908) / 0x68);
            }
            if (n > 0) {
                StartUpload();
                return;
            }
            if (first2918 != 0 && (last291c - first2918) / 0x48 != 0) {
                StartDownload();
                return;
            }
            {
                Multithreading::ScopedLock lock((void*)mutex2984, true);
                n = first29a8 == 0 ? 0 : (unsigned int)((last29ac - first29a8) >> 2);
            }
            if (n > 0) {
                StartNextDelete();
                return;
            }
        }
    }
}
