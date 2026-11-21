namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};

template<class T>
class vector {
public:
    void _Tidy(char built);
    __forceinline unsigned Size() const { T* p = first; return p == 0 ? 0 : ((char*)last - (char*)p) / (int)sizeof(T); }
    __forceinline T& At(unsigned i) { if (i < Size()) return first[i]; return T::s_empty; }
    int unk0;
    T* volatile first;
    T* last;
    T* end;
};
}

class LookAt {
public:
    void StartPartClips();
    void ResetToNeutralNoRestart();
};

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class U> class vector<U*> {
public:
    int unk0; U** first; U** last; U** end;
    __forceinline unsigned Count() const { unsigned n = 0; if (first) n = last - first; return n; }
    __forceinline U*& operator[](unsigned i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace EC { namespace Cutscene {
class Actor {
public:
    void Reset();
    LookAt* GetLookAt();
    void* FindConversationParticipant();
    void RemoveAnimation(std::wstring* treeName, std::wstring* clipName);
    void ResetModelAnimation();

    class Action {
    public:
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual void WantsSubsteps();
        virtual void OnBind();

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        Actor* actor;
        bool firstFrame;
        void* curves[4];
    };

    class ClipRecord {
    public:
        std::wstring name;
        std::wstring desc;
        float f38, f3C;
        int unk40;
        static ClipRecord s_empty;
    };

    class BlendGadRecord;
    char pad0[0x164];
    float unk164;
    char pad1[0x450 - 0x168];
    bool usesPose;
    char pad2[0x45C - 0x451];
    std::wstring treeName;
    std::wstring poseClip;
    std::wstring previousPoseClip;
    std::wstring transitionClip;
    char pad3[0x4DC - 0x4CC];
    bool posePlaying;
    bool transitionPlaying;
    bool previousPosePlaying;
    char pad4[0x518 - 0x4DF];
    ECBase::ECDynArray<Action*> actions;
    std::vector<ClipRecord> clipRecords;
    std::vector<BlendGadRecord> blendList;
    std::vector<BlendGadRecord> extendedList;
};
}
}

// FUNCTION: 0x007D8920
void EC::Cutscene::Actor::Reset()
{
    unk164 = 0.0f;
    unsigned i = 0;
    std::vector<ClipRecord>& records = clipRecords;
    for (; i < records.Size(); ++i) {
        RemoveAnimation(&records.At(i).name, &records.At(i).desc);
    }
    records._Tidy('\0');
    if (usesPose) {
        RemoveAnimation(&treeName, &poseClip);
        RemoveAnimation(&treeName, &transitionClip);
        RemoveAnimation(&treeName, &previousPoseClip);
        previousPosePlaying = false;
        transitionPlaying = false;
        posePlaying = false;
    }
    blendList._Tidy('\0');
    extendedList._Tidy('\0');
    for (unsigned k = 0; k < actions.Count(); ++k) {
        actions[k]->Reset();
        actions[k]->firstFrame = true;
    }
    LookAt* lk = GetLookAt();
    void* p = FindConversationParticipant();
    if (p == 0 && lk != 0) {
        lk->ResetToNeutralNoRestart();
        lk->StartPartClips();
    }
    ResetModelAnimation();
}


