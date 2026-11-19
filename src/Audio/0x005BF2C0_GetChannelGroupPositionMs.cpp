// Candidate for 0x005BF2C0 GetChannelGroupPositionMs.

namespace FMOD {
class Channel;
class ChannelGroup;
class ChannelGroup {
public:
    static int __stdcall getNumChannels(ChannelGroup* self, int* numchannels);
    static int __stdcall getChannel(ChannelGroup* self, int index, Channel** channel);
    static int __stdcall getNumGroups(ChannelGroup* self, int* numgroups);
    static int __stdcall getGroup(ChannelGroup* self, int index, ChannelGroup** group);
};
class Channel {
public:
    static int __stdcall getPosition(Channel* self, unsigned int position, int postype);
};
}

// FUNCTION: 0x005BF2C0
bool GetChannelGroupPositionMs(FMOD::ChannelGroup* group, unsigned int ms)
{
    if (group == 0)
        return false;
    int numChannels;
    int numGroups;
    FMOD::Channel* channel;
    FMOD::ChannelGroup* sub;
    if (FMOD::ChannelGroup::getNumChannels(group, &numChannels) != 0)
        return false;
    for (int i = 0; i < numChannels; ++i) {
        if (FMOD::ChannelGroup::getChannel(group, i, &channel) == 0 && channel != 0) {
            if (FMOD::Channel::getPosition(channel, ms, 1) == 0)
                return true;
        }
    }
    if (FMOD::ChannelGroup::getNumGroups(group, &numGroups) == 0) {
        for (int j = 0; j < numGroups; ++j) {
            if (FMOD::ChannelGroup::getGroup(group, j, &sub) == 0 && sub != 0) {
                if (GetChannelGroupPositionMs(sub, ms))
                    return true;
            }
        }
    }
    return false;
}
