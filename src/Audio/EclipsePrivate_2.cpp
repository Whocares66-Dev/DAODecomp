#include "EclipsePrivate/CContent_FMOD.h"

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    CContentRenderer_FMOD();
    int pad0[40];
};

void* CreateContentRenderer_FMOD(void);
}

bool __cdecl FindReverbChannelGroupIndex(const ECBase::ECString& name, unsigned int* index);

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

// From src/Audio/0x005BDD40_EclipsePrivate_CreateContentRenderer_FMOD.cpp
// FUNCTION: 0x005BDD40
void* EclipsePrivate::CreateContentRenderer_FMOD(void)
{
    return new CContentRenderer_FMOD();
}

// From src/Audio/0x005C1B40_EclipsePrivate_CContent_FMOD_ApplyReverbInstance.cpp
// FUNCTION: 0x005C1B40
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
