extern "C" __declspec(noinline) void _invalid_parameter_noinfo();
// Candidate for 0x005C3E60 EclipsePrivate::CMusicThemeContent_FMOD::UpdateVolumeAndPitch.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class K, class V> struct map {
    void* find(void* outResult, void* key);
};
}

extern std::map<std::wstring, int> g_audioCategoryTable;



struct CategoryData {
    char pad0[0x20];
    float volume;
    char pad1[4];
    float pitch;
};
struct CategoryNode {
    char pad0[0x28];
    CategoryData* data;
};
struct CategoryHead {
    int pad0;
    CategoryNode* end;
};
struct CategoryIterator {
 CategoryHead* head;
 CategoryNode* iter;
 __forceinline CategoryNode* operator->() const {
 if (!head) _invalid_parameter_noinfo();
 if (iter == head->end) _invalid_parameter_noinfo();
 return iter;
 }
};
struct FindResult { CategoryIterator it; unsigned char found; };

namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual ~CMusicThemeContent();
};
class CMusicThemeContent_FMOD : public CMusicThemeContent {
public:
    virtual void SetTheme();
    virtual void SetTrack();
    virtual void Update();
    virtual void Restart();
    virtual void SetPaused(int paused);
    virtual void SetVolume(float v);
    virtual void SetMusicState();
    virtual void GetReturnToMainOnEnd();
    virtual void Stop(int unused);
    virtual void IsPlaying();
    virtual void HasTrackEnded();
    virtual void GetDebugText();
    virtual bool GetCurrentTrackName(std::wstring* out);
    std::wstring unk04;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    std::wstring unk4C;
    std::wstring unk68;
    std::wstring unk84;
    std::wstring unkA0;
    std::wstring unkBC;
    std::wstring unkD8;
    std::wstring unkF4;
    float unk110;
    float unk114;
    float unk118;
    float unk11C;
    int unk120;
    float unk124;
    int unk128;
    char pad12C[0x138 - 0x12C];
    float unk138;
    int unk13C;
    int unk140;
    int unk144;
    int unk148;
    void SetPitch(float pitch);
    void UpdateVolumeAndPitch(float param_1);
};
}

// FUNCTION: 0x005C3E60
void EclipsePrivate::CMusicThemeContent_FMOD::UpdateVolumeAndPitch(float param_1)
{
    unk110 = 1.0f;
    FindResult res;
    {
        std::wstring key(L"music");
        g_audioCategoryTable.find(&res, &key);
    }
    if (res.found) {
CategoryHead* head = (CategoryHead* volatile&)res.it.head;
        if (!head) _invalid_parameter_noinfo();
        CategoryNode* iter = (CategoryNode* volatile&)res.it.iter;
        if (iter == head->end) _invalid_parameter_noinfo();
        CategoryData* data = iter->data;
        unk110 = data->volume;
        unk118 = data->pitch;
    }
    SetVolume(unk114);
    SetPitch(unk11C);
    if (unk138 < 1.0f && unk138 > 0.0f) {
        int iVar = unk13C;
        if (iVar < 1) {
            unk138 = 1.0f;
            return;
        }
        float t = (float)((double)iVar * 0.0010000000474974513);
        float r = param_1 / t + unk138;
        unk138 = r;
        if (r > 1.0f) {
            unk138 = 1.0f;
            return;
        }
        return;
    }
}



