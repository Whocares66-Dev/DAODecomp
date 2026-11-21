#include "Multithreading/ScopedLock.h"
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    bool operator==(const ECString& other) const;
};
}

struct ECMemory {
    static void operator_delete(void* p) throw();
};

class LockerUploadRequest {
public:
    int unk0;
    int unk4;
    ECBase::ECString name8;
    char pad24[0x68 - 0x24];
    ~LockerUploadRequest();
};

extern LockerUploadRequest g_defaultLockerUploadRequest;

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    const T& operator[](unsigned i) const {
        if (i < size()) {
            _ReadWriteBarrier();
            return first[i];
        }
        return g_defaultLockerUploadRequest;
    }
    void push_back(const T& value);
};
}

class EclipseGame {
public:
    static EclipseGame* Get();
};

class Stub {
public:
    bool GetByte_0x270();
};

class LockerManager {
public:
    char pad0[0x2900];
    int unk2900;
    std::vector<LockerUploadRequest> list2904;
    char pad2914[0x2964 - 0x2914];
    Multithreading::Mutex mutex2964;

    bool QueueUpload(LockerUploadRequest req);
};

// FUNCTION: 0x00494400
bool LockerManager::QueueUpload(LockerUploadRequest req)
{
    unsigned count = 0;
    if (EclipseGame::Get() != 0 && ((Stub*)EclipseGame::Get())->GetByte_0x270())
        return true;

    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        for (unsigned i = 0; i < list2904.size(); ++i) {
            if (list2904[i].name8 == req.name8)
                return false;
        }
    }

    {
        Multithreading::ScopedLock lock2(&mutex2964, true);
        count = list2904.size();
    }

    if (count >= (unsigned)unk2900) {
        if (req.unk0 != 0) {
            ::operator delete((void*)req.unk0);
            req.unk0 = 0;
        }
        req.unk4 = 0;
    }

    {
        Multithreading::ScopedLock lock3(&mutex2964, true);
        list2904.push_back(req);
    }

    return true;
}
