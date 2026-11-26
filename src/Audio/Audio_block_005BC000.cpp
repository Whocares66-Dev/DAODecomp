#include <string>
#include "EclipsePrivate/CContent_FMOD.h"

bool __cdecl FindReverbChannelGroupIndex(const ECBase::ECString& name, unsigned int* index);

template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();


class ReverbChannelGroup {
public:
    int unk0;
    int unk4;
    std::wstring name;
    std::wstring GetName();
};

namespace Multithreading {
class Semaphore {
public:
    Semaphore(int initial, int maximum);
    ~Semaphore();
};
}

class Stub {
public:
    Stub();
    ~Stub();
};

class FMODFileHandle {
public:
    FMODFileHandle();
    int unk0;
    Stub unk4;
    char pad5[0xb];
    Multithreading::Semaphore sem10;
};

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    char pad0[0x9c];
    bool unk9C;
    bool GetInitFlag();
};
}

// From src/Audio/0x005BE1C0_ReverbChannelGroup_GetName.cpp
// FUNCTION: 0x005BE1C0
std::wstring ReverbChannelGroup::GetName() {
    return name;
}

// From src/Audio/0x005BE210_FMODFileHandle_FMODFileHandle.cpp
// FUNCTION: 0x005BE210
FMODFileHandle::FMODFileHandle() : sem10(1, 1) {
}

// From src/Audio/0x005BE530_EclipsePrivate_CContentRenderer_FMOD_GetInitFlag.cpp
// FUNCTION: 0x005BE530
bool EclipsePrivate::CContentRenderer_FMOD::GetInitFlag()
{
    return unk9C;
}

// From src/Audio/0x005BE6A0_SetEventReverbInstance.cpp
// FUNCTION: 0x005BE6A0
static bool SetEventReverbInstance(FMOD::Event* event, int instance)
{
    if (!event)
        return false;

    FMOD_REVERB_CHANNELPROPERTIES props;
    memset(&props, 0, sizeof(props));
    props.Flags = FMOD_REVERB_CHANNELFLAGS_DIRECTHFAUTO | FMOD_REVERB_CHANNELFLAGS_ROOMAUTO | FMOD_REVERB_CHANNELFLAGS_ROOMHFAUTO |
                  FMOD_REVERB_CHANNELFLAGS_INSTANCE0 | FMOD_REVERB_CHANNELFLAGS_INSTANCE1 | FMOD_REVERB_CHANNELFLAGS_INSTANCE2 | FMOD_REVERB_CHANNELFLAGS_INSTANCE3;
    props.Room = -10000;
    FMOD_RESULT res = event->setReverbProperties(&props);

    props.Flags &= ~(FMOD_REVERB_CHANNELFLAGS_INSTANCE0 | FMOD_REVERB_CHANNELFLAGS_INSTANCE1 | FMOD_REVERB_CHANNELFLAGS_INSTANCE2 | FMOD_REVERB_CHANNELFLAGS_INSTANCE3);
    props.Room = 0;
    if (instance >= 0) {
        switch (instance) {
        case 0:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE0;
            break;
        case 1:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE1;
            break;
        case 2:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE2;
            break;
        case 3:
            props.Flags |= FMOD_REVERB_CHANNELFLAGS_INSTANCE3;
            break;
        }
        res = event->setReverbProperties(&props);
    }
    return res == FMOD_OK;
}

bool EclipsePrivate::CContent_FMOD::ApplyReverbInstance()
{
    if (!HasEvent(false))
        return false;

    unsigned int index;
    int instance = 1;
    if (reverbPresetName.size() != 0) {
        if (FindReverbChannelGroupIndex(reverbPresetName, &index))
            instance = (int)index;
    }
    instance = instance - 1;
    if (unkCC != 0)
        instance = -1;
    if (eventPath.Find(L"audio_cat", 0) >= 0)
        return true;
    return SetEventReverbInstance(event, instance);
}
