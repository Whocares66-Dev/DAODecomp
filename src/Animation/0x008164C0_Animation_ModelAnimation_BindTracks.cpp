// Candidate for 0x008164C0 Animation::ModelAnimation::BindTracks.
#include <wchar.h>

extern wchar_t DAT_00adef14;
void __cdecl _invalid_parameter_noinfo();

class Stub
{
  public:
    unsigned GetDword_0x20_0();
    unsigned GetDword_0x20_1();
    unsigned GetDword_0x20_2();
    unsigned GetDword_0x20_3();
    void *GetAddress_0x10();
};

struct Elem
{
    int pad0[10];
    int type;
    int pad1;
};

struct Track
{
    int pad0;
    const wchar_t *name;
    int pad1[6];
    void *GetAddress_0x10();
};

struct OutTrack
{
    void *ptr;
    unsigned short flag;
};

namespace std
{
template <class T> struct vector
{
    int pad0;
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    unsigned size() const
    {
        if (_Myfirst == 0)
            return 0;
        return _Mylast - _Myfirst;
    }
    bool empty() const
    {
        return size() == 0;
    }
    const T &operator[](unsigned pos) const
    {
        T *first = _Myfirst;
        if (first > _Mylast)
            _invalid_parameter_noinfo();
        if (first + pos >= _Mylast)
            _invalid_parameter_noinfo();
        return first[pos];
    }
};
} // namespace std

struct ModelAnimationArray
{
    Track *data;
    unsigned count;
};

namespace Animation
{
class ModelAnimation
{
  public:
    void Load();
    void BindTracks(const std::vector<Elem> &bones, OutTrack *outTracks);
    int pad0[0x12];
    ModelAnimationArray unk48;
};
} // namespace Animation

// FUNCTION: 0x008164C0
void Animation::ModelAnimation::BindTracks(const std::vector<Elem> &bones, OutTrack *outTracks)
{
    Load();
    unsigned count = bones.size();
    const Elem *start = !bones.empty() ? &bones[0] : 0;
    unsigned outIdx = 0;
    int trackIdx = 0;
    if (unk48.count > 0)
    {
        unsigned trackOffset = 0;
        const Elem *cur = start;
        do
        {
            if (outIdx >= count)
                return;
            const wchar_t *key;
            switch (cur->type)
            {
            case 0:
                key = (const wchar_t *)((Stub *)cur)->GetDword_0x20_0();
                break;
            case 1:
                key = (const wchar_t *)((Stub *)cur)->GetDword_0x20_1();
                break;
            case 2:
                key = (const wchar_t *)((Stub *)cur)->GetDword_0x20_2();
                break;
            case 3:
                key = (const wchar_t *)((Stub *)cur)->GetDword_0x20_3();
                break;
            default:
                key = &DAT_00adef14;
                break;
            }
            Track *base = (Track *volatile &)unk48.data;
            Track *track = (Track *)((char *)base + trackOffset);
            int r = wcscmp(track->name, key);
            if (r == 0)
            {
                outTracks[outIdx].ptr = track->GetAddress_0x10();
                trackIdx++;
                outTracks[outIdx].flag = 0;
                outIdx++;
                cur++;
                trackOffset += 0x20;
            }
            else if (r < 0)
            {
                trackIdx++;
                trackOffset += 0x20;
            }
            else
            {
                outTracks[outIdx].ptr = 0;
                outTracks[outIdx].flag = 0;
                outIdx++;
                cur++;
            }
        } while ((unsigned)trackIdx < unk48.count);
    }
    for (; outIdx < count; outIdx++)
    {
        outTracks[outIdx].ptr = 0;
        outTracks[outIdx].flag = 0;
    }
}
