#include "AnimBase.h"
#include "SoundManager.h"

// FUNCTION: 0x00A603C0
void AnimBase::ReleaseClipAttachments(const ECBase::ECString& clip)
{
    typedef std::multimap<ECBase::ECString, void*> M;
    std::pair<M::iterator, M::iterator> r;
    r = clipSoundHandles.equal_range(clip);
    if (r.first != clipSoundHandles.end()) {
        if (GetNodeLengthByName((void*)&clip) > 0) {
            for (; r.first != r.second; ++r.first) {
                void* ev = (*r.first).second;
                SoundManager::Get()->StopEvent(ev);
            }
        }
        clipSoundHandles.erase(clip);
    }
}
