#include "EclipsePrivate/CContent_FMOD.h"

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
