class SoundEventInstance {
public:
    bool IsPlaying(int);
    unsigned char SetPlaybackPositionMs(unsigned long long);
    bool GetParameterInfoByIndex(int, void*);
    unsigned char SetParameterByIndex(int, const void*);
    bool Start(int, bool);
};
struct SoundParamInfo { int unk0; float unk4, lo, hi; int unk10, unk14; };
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace EC { namespace Cutscene {
class Curve { public: int pad0; struct Data { int* p; __forceinline bool valid() { return p && *p > 0; } } data; };
class CutscenePlayer { public: char pad0[0xc]; float clock; char pad1[0x84]; int state; char pad2[0x80]; unsigned char unk118; };
class Actor { public: class Action; class ActionSound; int pad0[0x150/4]; CutscenePlayer* player; };

class Actor::Action {
public:
    virtual ~Action();
    virtual void Update(float,float);
    float start, stop;
    int unkC;
    Actor* actor;
    int unk14;
    ECBase::ECDynArray<Curve*> curves;
    float EvalCurve(int, float);
};
class Actor::ActionSound : public Action {
public:
    virtual ~ActionSound();
    virtual void Update(float dt, float tLocal);
    SoundEventInstance* unk28;
    char pad2C[0x1c];
    unsigned char unk48;
};
}}
// FUNCTION: 0x007D3100
void EC::Cutscene::Actor::ActionSound::Update(float dt, float tLocal)
{
    unsigned idx = 0;
    while (true) {
        if (idx >= curves.size()) break;
        if (curves[idx]->data.valid() && unk28) {
            SoundParamInfo info;
            float v = EvalCurve(idx, (volatile float&)tLocal);
            if (unk28->GetParameterInfoByIndex(idx, &info)) {
                float val = (float)((v + 100.0) / 100.0);
                if (val > info.hi) val = info.hi;
                if (val < info.lo) val = info.lo;
                info.unk4 = val;
                unk28->SetParameterByIndex(idx, &info);
            }
        }
        ++idx;
    }
    if (tLocal < 0.001 && tLocal - dt <= 0.0) {
        if (unk28 && !unk28->IsPlaying(1)) unk48 = 0;
    }
    if (unk28 && !unk28->IsPlaying(1) && !unk48) {
        CutscenePlayer* player = actor->player;
        if (player->state == 5) {
            if (player->clock < stop && !player->unk118) {
                float d = player->clock - start;
                unk48 = unk28->Start(0, true);
                float zero = 0.0f;
                if (d > zero) unk28->SetPlaybackPositionMs((unsigned long long)(__int64)(d * 1000.0));
            }
        } else {
            unk48 = unk28->Start(0, true);
        }
    }
}
