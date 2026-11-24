#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

// FUNCTION: 0x005BF380
bool GetChannelGroupSoundLengthMs(FMOD::ChannelGroup* channelGroup, unsigned int* outLengthMs)
{
    if (channelGroup == 0)
        return false;
    FMOD::ChannelGroup* group;
    int numGroups;
    FMOD::Sound* sound;
    int numChannels;
    if (channelGroup->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i) {
        FMOD::Channel* channel;
        if (channelGroup->getChannel(i, &channel) == FMOD_OK && channel != 0 &&
            channel->getPosition(outLengthMs, FMOD_TIMEUNIT_MS) == FMOD_OK) {

            if (channel->getCurrentSound(&sound) == FMOD_OK &&
                sound->getLength(outLengthMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (channelGroup->getNumGroups(&numGroups) == FMOD_OK) {
        for (int j = 0; j < numGroups; ++j) {

            if (channelGroup->getGroup(j, &group) == FMOD_OK && group != 0 &&
                GetChannelGroupSoundLengthMs(group, outLengthMs))
                return true;
        }
    }
    return false;
}
