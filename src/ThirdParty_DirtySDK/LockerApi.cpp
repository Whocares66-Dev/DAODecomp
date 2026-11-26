#include <intrin.h>

// From src/ThirdParty_DirtySDK/0x00A1D9B0_DirtySDK_LockerApiGetDirectory.cpp
namespace DirtySDK
{
struct LockerApi {
    int pad0[0x1cc / 4];
    int directory[(0x230 - 0x1cc) / 4];
    int count;
};

// FUNCTION: 0x00A1D9B0
void* LockerApiGetDirectory(LockerApi* locker)
{
    if (locker->count > 0) {
        return &locker->directory;
    }
    return 0;
}
}

// From src/ThirdParty_DirtySDK/0x00A1D9D0_DirtySDK_LockerApiSortDirectory.cpp
namespace DirtySDK
{
struct LockerEntry {
    int pad[100];
    int unk190;
};
struct LockerApiRef {
    int pad0[0x22c / 4];
    int unk22C;
    int pad230[3];
    LockerEntry entries[1001];
    int pad62DF0[0xa0 / 4];
    int unk62E90;
    volatile int unk62E94;
};
int FUN_00A1C780(const void*, const void*, void*);
void MergeSort(void*, void*, int, int, int (*)(const void*, const void*, void*));
// FUNCTION: 0x00A1D9D0
void LockerApiSortDirectory(LockerApiRef* ref, int a, int b)
{
    if (ref->unk22C >= 2) {
        ref->unk62E90 = a;
        ref->unk62E94 = b;
        MergeSort(ref, ref->entries, (volatile int&)ref->unk22C, 0x194, FUN_00A1C780);
        for (int i = 0; i < ref->unk22C; ++i)
            ref->entries[i].unk190 = i;
    }
}
}

// From src/ThirdParty_DirtySDK/0x00A1DBD0_DirtySDK_LockerApiRead.cpp
namespace DirtySDK
{
int ProtoHttpRecv(int proto, void* buffer, int minlen, int maxlen);
}
struct LockerState {
    int unk0;
    int pad4[(0x62e7c - 4) / 4];
    int maxRead;
    int pad80[2];
    int readPos;
    int writePos;
    int pad90[(0x62ee0 - 0x62e90) / 4];
    int state;
};
// FUNCTION: 0x00A1DBD0
int LockerApiRead(LockerState* locker, void* buffer)
{
    if (locker->state != 4)
        return -1;
    int available = locker->writePos - locker->readPos;
    int limit = locker->maxRead;
    if (available < limit)
        limit = available;
    int result = DirtySDK::ProtoHttpRecv(locker->unk0, buffer, limit, limit);
    if (result > 0)
        locker->readPos += result;
    return result;
}
