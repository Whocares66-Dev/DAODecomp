#include <string.h>

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace FMOD {
struct EVENT_INFO {
    int pad0[4];
    int instancesActive;
    int pad1[4];
    float audibility;
    int numInstances;
    int pad2[2];
};

class Event {
public:
    int __stdcall getInfo(int* index, char** name, EVENT_INFO* info);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool HasEvent(bool anyState);
    virtual bool GetInfo(float* audibility, int* numInstances, int* instancesActive);
    int pad0[0x29];
    FMOD::Event* unkA8;
};
}

// FUNCTION: 0x005C0710
bool EclipsePrivate::CContent_FMOD::GetInfo(float* audibility, int* numInstances, int* instancesActive)
{
    if (HasEvent(false))
    {
        FMOD::EVENT_INFO info;
        memset(&info, 0, 0x34);
        if (unkA8->getInfo(0, 0, &info) == 0)
        {
            *audibility = info.audibility;
            if (numInstances != 0)
                *numInstances = info.numInstances;
            if (instancesActive != 0)
                *instancesActive = info.instancesActive;
            return true;
        }
    }
    return false;
}
