#include <xmmintrin.h>
namespace std
{
struct wstring
{
    int pad[7];
    wstring();
    ~wstring();
};

template <class T> struct vector
{
    int pad[4];
    ~vector();
};

template <> struct vector<void *>
{
    int pad[4];
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

struct SoundOccHit
{
    int pad[4];
};

struct PairVec
{
    int pad[4];
    PairVec(unsigned int n = 0);
    void FUN_005B81A0();
    ~PairVec()
    {
        FUN_005B81A0();
    }
};

template <class T> class WStringMap
{
  public:
    int pad[0xB];
    WStringMap(void *defaultValue = 0);
    ~WStringMap();
};

class SoundOcclusionCache
{
  public:
    char pad[0x1A0];
    SoundOcclusionCache();
};

namespace EclipsePrivate
{
class CContentRenderer;
}
class SoundProjectMap;
class MusicController;

struct __declspec(align(16)) Vec4Raw
{
    float x, y, z, w;
};

struct Vec4
{
    float x, y, z, w;
    Vec4() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};

class SoundManager
{
  public:
    Vec4 listenerPosition;
    struct Settings
    {
        volatile int unk10, unk14, unk18, unk1C, unk20, unk24;
        volatile float stealthVolumeDb;
        __forceinline Settings(const float &db)
        {
            double value = db;
            unk10 = 0;
            unk14 = 0;
            unk18 = 1;
            unk1C = 0;
            unk20 = 0;
            unk24 = 1;
            stealthVolumeDb = (float)value;
        }
    } settings;
    float conversationDistanceScale;
    bool unk30;
    bool usePcm16SoftwareOutput;
    struct BalanceSettings
    {
        volatile int maxAmbientVoices;
        volatile float listenerBalance;
        __forceinline BalanceSettings(const float &f)
        {
            double v = f;
            maxAmbientVoices = 6;
            listenerBalance = (float)v;
        }
    } balanceSettings;
    struct Fields
    {
        bool limitSurroundTo51;
        bool forceStereo;
        int softwareChannels;
        int maxEventChannels;
        int streamBufferBytes;
        int maxAdpcmCodecs;
        int maxMpegCodecs;
        __forceinline Fields()
            : limitSurroundTo51(true), forceStereo(false), softwareChannels(0x40), maxEventChannels(0x180),
              streamBufferBytes(-1), maxAdpcmCodecs(0x3c), maxMpegCodecs(0xc)
        {
        }
    } fields;
    bool initialised;
    bool occlusionEnabled;
    bool allowMusicProjectLoad;
    bool pad57;
    int ambientVoicesPlaying;
    int gameMode;
    int previousGameMode;
    bool soundOff;
    bool voiceOff;
    bool musicOff;
    bool pad67;
    float soundSlider;
    float voiceSlider;
    float musicSlider;
    std::wstring listenerReverbPreset;
    EclipsePrivate::CContentRenderer *renderer;
    SoundProjectMap *projects;
    PairVec tableProjects;
    std::vector<void *> liveInstances;
    WStringMap<void *> maxPlaybackGroups;
    std::vector<void *> emitters;
    WStringMap<void *> categoryDuckingEvents;
    MusicController *music;
    char pad1[0x130 - 0x124];
    SoundOcclusionCache occlusionCache;

    SoundManager();
    ~SoundManager();
    static float s_stealthDuckingDecibels;
    static float s_listenerBalance;
};

// FUNCTION: 0x005B8DF0
SoundManager::SoundManager()
    : listenerPosition(), settings(s_stealthDuckingDecibels), conversationDistanceScale(1.8f), unk30(false),
      usePcm16SoftwareOutput(false), balanceSettings(s_listenerBalance), soundOff(false), voiceOff(false),
      musicOff(false), soundSlider(10.0f), voiceSlider(10.0f), musicSlider(10.0f)
{
    Vec4Raw tmp;
    tmp.x = 0.0f;
    renderer = 0;
    tmp.y = 0.0f;
    projects = 0;
    tmp.z = 0.0f;
    music = 0;
    gameMode = -1;
    initialised = false;
    occlusionEnabled = true;
    allowMusicProjectLoad = false;
    ambientVoicesPlaying = 0;
    *(__m128 *)&listenerPosition = *(__m128 *)&tmp;
}
