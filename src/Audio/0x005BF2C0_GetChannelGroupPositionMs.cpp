#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

// FUNCTION: 0x005BF2C0
bool GetChannelGroupPositionMs(FMOD::ChannelGroup* group, unsigned int* positionMs)
{
    if (group == 0)
        return false;
    int numChannels;
    int numGroups;
    FMOD::Channel* channel;
    FMOD::ChannelGroup* sub;
    if (group->getNumChannels(&numChannels) != FMOD_OK)
        return false;
    for (int i = 0; i < numChannels; ++i) {
        if (group->getChannel(i, &channel) == FMOD_OK && channel != 0) {
            if (channel->getPosition(positionMs, FMOD_TIMEUNIT_MS) == FMOD_OK)
                return true;
        }
    }
    if (group->getNumGroups(&numGroups) == FMOD_OK) {
        for (int j = 0; j < numGroups; ++j) {
            if (group->getGroup(j, &sub) == FMOD_OK && sub != 0) {
                if (GetChannelGroupPositionMs(sub, positionMs))
                    return true;
            }
        }
    }
    return false;
}
