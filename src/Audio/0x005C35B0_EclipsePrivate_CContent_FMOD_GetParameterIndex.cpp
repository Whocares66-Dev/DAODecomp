namespace FMOD {
class EventParameter {
public:
    static int __stdcall getInfo(EventParameter* p, void** name, int flags);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xA8];
    int unkA8;
    FMOD::EventParameter* GetParameter(void* name);
    int GetParameterIndex(void* name);
};
}

// FUNCTION: 0x005C35B0
int EclipsePrivate::CContent_FMOD::GetParameterIndex(void* name)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* p = GetParameter(name);
        if (p != 0) {
            if (FMOD::EventParameter::getInfo(p, &name, 0) == 0)
                return (int)name;
        }
    }
    return -1;
}
