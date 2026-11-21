#include <windows.h>

namespace FMOD {
class Channel {
public:
    static int __stdcall getPosition(void* self, unsigned int* position, int postype);
    static int __stdcall getCurrentSound(void* self, void** sound);
};
class Sound {
public:
    static int __stdcall getLength(void* self, unsigned int* length, int lengthtype);
};
class ChannelGroup {
public:
    static int __stdcall getNumChannels(void* self, int* numchannels);
    static int __stdcall getChannel(void* self, int index, void** channel);
    static int __stdcall getNumGroups(void* self, int* numgroups);
    static int __stdcall getGroup(void* self, int index, void** group);
};
}

// FUNCTION: 0x005BF380
bool GetChannelGroupSoundLengthMs(void* channelGroup, unsigned int* outLengthMs)
{
    if (channelGroup == 0)
        return false;
    void* group;
    int numGroups;
    void* sound;
    int numChannels;
    if (FMOD::ChannelGroup::getNumChannels(channelGroup, &numChannels) != 0)
        return false;
    for (int i = 0; i < numChannels; ++i) {
        void* channel;
        if (FMOD::ChannelGroup::getChannel(channelGroup, i, &channel) == 0 && channel != 0 &&
            FMOD::Channel::getPosition(channel, outLengthMs, 1) == 0) {

            if (FMOD::Channel::getCurrentSound(channel, &sound) == 0 &&
                FMOD::Sound::getLength(sound, outLengthMs, 1) == 0)
                return true;
        }
    }
    if (FMOD::ChannelGroup::getNumGroups(channelGroup, &numGroups) == 0) {
        for (int j = 0; j < numGroups; ++j) {

            if (FMOD::ChannelGroup::getGroup(channelGroup, j, &group) == 0 && group != 0 &&
                GetChannelGroupSoundLengthMs(group, outLengthMs))
                return true;
        }
    }
    return false;
}



