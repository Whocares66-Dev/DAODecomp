// Candidate for 0x005C47D0 EclipsePrivate::CMusicThemeContent_FMOD::CollectSyncPoints.

#include <windows.h>

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace FMOD {
class Sound;
class SyncPoint;
class Channel {
public:
    static int __stdcall getCurrentSound(Channel* self, Sound** out);
};
class ChannelGroup {
public:
    static int __stdcall getNumChannels(ChannelGroup* self, int* out);
    static int __stdcall getChannel(ChannelGroup* self, int index, Channel** out);
    static int __stdcall getNumGroups(ChannelGroup* self, int* out);
    static int __stdcall getGroup(ChannelGroup* self, int index, ChannelGroup** out);
};
class Sound {
public:
    static int __stdcall getNumSyncPoints(Sound* self, int* out);
    static int __stdcall getSyncPoint(Sound* self, int index, SyncPoint** out);
    static int __stdcall getSyncPointInfo(Sound* self, SyncPoint* point, char* name, int namelen, unsigned int* offset, int offsetType);
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD {
public:
    char pad0[0x14c];
    std::vector<void*> unk14C;
    bool CollectSyncPoints(FMOD::ChannelGroup* group);
};
}

// FUNCTION: 0x005C47D0
bool EclipsePrivate::CMusicThemeContent_FMOD::CollectSyncPoints(FMOD::ChannelGroup* group)
{
    int numChannels;
    struct Locals { int numGroups; FMOD::Channel* channel; FMOD::SyncPoint* point; unsigned int value; FMOD::ChannelGroup* g; } local;
    int numSyncPoints;
    FMOD::Sound* sound;
    int i;

    if (group == 0)
        return false;
    if (FMOD::ChannelGroup::getNumChannels(group, &numChannels) != 0)
        return false;
    for (i = 0; i < numChannels; ++i) {
        if (FMOD::ChannelGroup::getChannel(group, i, &local.channel) == 0 && local.channel != 0) {
            int r = FMOD::Channel::getCurrentSound(local.channel, &sound);
            numSyncPoints = 0;
            if (r != 0)
                return false;
            if (FMOD::Sound::getNumSyncPoints(sound, &numSyncPoints) != 0)
                return false;
            for (i = 0; i < numSyncPoints; ++i) {
                FMOD::Sound::getSyncPoint(sound, i, &local.point);
                FMOD::Sound::getSyncPointInfo(sound, local.point, 0, 0, &local.value, 1);
                unk14C.push_back(*(void**)&local.value);
            }
            return true;
        }
    }
    if (FMOD::ChannelGroup::getNumGroups(group, &local.numGroups) != 0)
        return false;
    for (i = 0; i < local.numGroups; ++i) {
        if (FMOD::ChannelGroup::getGroup(group, i, &local.g) == 0 && local.g != 0)
            return CollectSyncPoints(local.g);
    }
    return false;
}
