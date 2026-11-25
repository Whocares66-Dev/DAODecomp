#include "AnimBase.h"

// FUNCTION: 0x00A60260
void AnimBase::KeepClipEventHandle(const ECBase::ECString& clipName, void* handle)
{
    if (handle) {
        typedef std::multimap<ECBase::ECString, void*> Handles;
        std::pair<Handles::iterator, Handles::iterator> range;
        range = clipSoundHandles.equal_range(clipName);
        if (range.first != clipSoundHandles.end()) {
            for (; range.first != range.second; ++range.first) {
                if (range.first->second == handle)
                    return;
            }
        }
        clipSoundHandles.insert(std::pair<ECBase::ECString, void*>(clipName, handle));
    }
}
