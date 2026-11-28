#include <stddef.h>
void *__cdecl operator new(size_t);
void __cdecl operator delete(void *) throw();
namespace std
{
class wstring
{
  public:
    int unk;
    wchar_t buf[8];
    unsigned length, capacity;
    wstring();
    wstring(const wchar_t *);
    wstring(const char *);
    ~wstring();
    wstring &operator=(const wstring &);
    int find(const wstring &, unsigned = 0) const;
};
template <class T> class vector
{
  public:
    int pad[4];
    void push_back(const T &);
};
} // namespace std
namespace ECBase
{
class ECString : public std::wstring
{
  public:
    ECString();
    ~ECString();
    ECString(const wchar_t *s) : std::wstring(s)
    {
    }
    ECString(const char *s) : std::wstring(s)
    {
    }
    ECString Left(unsigned);
    ECString Right(unsigned);
    int Find(const wchar_t *, unsigned = 0);
    void ReplaceAll(ECString *, ECString *);
    bool operator!=(ECString *);
};
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    void Clear(bool);
};
} // namespace ECBase
class String
{
  public:
    float WideToFloat();
    long WideToLongSigned();
};
class Core
{
  public:
    template <class T> int VectorIndexOf(const T &);
};
class Audio
{
  public:
    float DecibelsToGain(float);
};
class SoundManager
{
  public:
    static Audio *Get();
};
struct SoundDuck
{
    ECBase::ECString name;
    float gain, unk20, unk24, unk28, unk2c;
    bool unk30;
    float unk34, unk38, unk3c;
    int unk40;
    bool unk44;
    SoundDuck()
    {
        gain = 0.0;
        unk30 = false;
        unk24 = 0.0;
        unk40 = 0;
        unk28 = 0.0;
        unk44 = false;
        unk2c = 0.0;
        unk34 = 0.0;
        unk38 = 0.0;
        unk20 = 0.0;
        unk3c = 0.0;
    }
};
class SoundEventInstance
{
  public:
    char pad[0x78];
    ECBase::ECDynArray<SoundDuck *> ducks;
    std::vector<std::wstring> pauseCategories;
    ECBase::ECString musicTrack;
    unsigned char musicReturnToMain;
    float musicDelay;
    bool GetParameterInfoByIndex(int, void *);
    bool GetEventPath(std::wstring *);
    bool ParseEventParameters();
    __forceinline void ParseDuckParameters(SoundDuck *, ECBase::ECString &, const ECBase::ECString &);
};
__forceinline void SoundEventInstance::ParseDuckParameters(SoundDuck *ptr, ECBase::ECString &name,
                                                           const ECBase::ECString &duckPrefix)
{
    SoundDuck &duck = *ptr;
    ECBase::ECString rest = name.Right(name.length - duckPrefix.length);
    unsigned comma = rest.Find(L",", 0);
    duck.name = rest.Left(comma);
    duck.name.ReplaceAll(&ECBase::ECString(L" "), &ECBase::ECString(L""));
    ECBase::ECString values = rest.Right(rest.length - comma - 1);
    duck.unk24 = ((String *)&values)->WideToFloat() * 0.0010000000474974513;
    int next = values.Find(L",", 0);
    values = values.Right(values.length - next - 1);
    duck.unk28 = ((String *)&values)->WideToFloat() * 0.0010000000474974513;
    next = values.Find(L",", 0);
    values = values.Right(values.length - next - 1);
    duck.unk2c = ((String *)&values)->WideToFloat() * 0.0010000000474974513;
    next = values.Find(L",", 0);
    values = values.Right(values.length - next - 1);
    duck.gain = SoundManager::Get()->DecibelsToGain(((String *)&values)->WideToFloat());
    next = values.Find(L",", 0);
    if (next >= 0)
    {
        values = values.Right(values.length - next - 1);
        duck.unk20 = ((String *)&values)->WideToFloat();
    }
    if (duck.unk2c < 0.0 || duck.unk28 < 0.0 || duck.unk24 < 0.0 || duck.gain > 1 || duck.gain < 0)
    {
        std::wstring path;
        GetEventPath(&path);
        delete &duck;
    }
    else
        ducks.push_back(ptr);
}
// FUNCTION: 0x005B9750
bool SoundEventInstance::ParseEventParameters()
{
    char *info[6];
    int index = 0;
    ducks.Clear(false);
    if (GetParameterInfoByIndex(index, info))
        do
        {
            ++index;
            ECBase::ECString name(info[0]);
            ECBase::ECString duckPrefix(L"#duck:");
            if (name.find(duckPrefix, 0) >= 0)
            {
                ParseDuckParameters(new SoundDuck, name, duckPrefix);
            }
            ECBase::ECString pausePrefix(L"#pause:");
            if (name.find(pausePrefix, 0) >= 0)
            {
                ECBase::ECString pause = name.Right(name.length - pausePrefix.length);
                pause.ReplaceAll(&ECBase::ECString(L" "), &ECBase::ECString(L""));
                int comma = pause.Find(L",", 0);
                if (comma > 0)
                    pause = pause.Left(comma);
                if (((Core *)&pauseCategories)->VectorIndexOf<std::wstring>(pause) == -1)
                    pauseCategories.push_back(pause);
            }
            ECBase::ECString musicPrefix(L"#music:");
            if (name.find(musicPrefix, 0) >= 0)
            {
                ECBase::ECString music = name.Right(name.length - musicPrefix.length);
                int comma = music.Find(L",", 0);
                music.ReplaceAll(&ECBase::ECString(L" "), &ECBase::ECString(L""));
                musicTrack = music.Left(comma);
                musicReturnToMain = 0;
                comma = music.Find(L",", 0);
                if (comma >= 0)
                {
                    music = music.Right(music.length - comma - 1);
                    if (((String *)&music)->WideToLongSigned() > 0 &&
                        musicTrack.operator!=(&ECBase::ECString("combat")) &&
                        musicTrack.operator!=(&ECBase::ECString("main")))
                        musicReturnToMain = 1;
                }
                comma = music.Find(L",", 0);
                if (comma >= 0)
                {
                    music = music.Right(music.length - comma - 1);
                    musicDelay = ((String *)&music)->WideToFloat() * 0.0010000000474974513;
                }
            }
        } while (GetParameterInfoByIndex(index, info));
    return true;
}
