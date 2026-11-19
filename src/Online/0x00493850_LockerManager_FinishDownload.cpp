// Candidate for 0x00493850 LockerManager::FinishDownload.

struct OnlineRec48 { int data[12]; };

namespace ECBase {
template<class T> class ECDynArray {
public:
    void RemoveAt(unsigned int index);
};
}

class OnlineDownload {
public:
    virtual void ScalarDeletingDtor(unsigned int flags);
};

class LockerManager {
public:
    int unk0;
    int pad4[(0x28f8 - 4) / 4];
    OnlineDownload* download28f8;
    int pad28fc[(0x2914 - 0x28fc) / 4];
    ECBase::ECDynArray<OnlineRec48> list2914;

    void FinishDownload(void* locker, int result);
};

// FUNCTION: 0x00493850
void LockerManager::FinishDownload(void* locker, int result)
{
    if (download28f8 != 0) {
        download28f8->ScalarDeletingDtor(1);
        download28f8 = 0;
    }
    list2914.RemoveAt(0);
    *(int*)((char*)locker + 0x28cc) = 0;
    *(int*)((char*)locker + 0x28d0) = 0;
    *(int*)((char*)locker + 0x28d4) = 0;
    unk0 = 0;
}
