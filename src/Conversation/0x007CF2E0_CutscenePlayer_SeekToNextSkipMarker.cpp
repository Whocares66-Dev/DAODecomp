extern "C" void __cdecl _invalid_parameter_noinfo();
class MusicController {
public:
    void ReturnToMainIfFlagged();
};

class SoundManager {
public:
    char pad0[0x120];
    MusicController* music;
    static void* Get();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { if(first) return (unsigned)(last-first); return 0; }
    __forceinline T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if(i < size()) return vec_at(i); return s_default; }
};
}

class CutscenePlayer {
public:
    char pad0[0x10];
    float accumulator;
    char pad1[0x190 - 0x14];
    ECBase::ECDynArray<float> skipMarkers;
    char pad2[0x1b0 - 0x1a0];
    float jumpTarget;

    bool SeekToNextSkipMarker();
};

// FUNCTION: 0x007CF2E0
bool CutscenePlayer::SeekToNextSkipMarker()
{
    for (unsigned i = 0; i < skipMarkers.size(); ++i) {
        if (skipMarkers[i] > accumulator) {
            jumpTarget = skipMarkers[i];
            return true;
        }
    }
    if (((SoundManager*)SoundManager::Get())->music)
        ((SoundManager*)SoundManager::Get())->music->ReturnToMainIfFlagged();
    return false;
}
