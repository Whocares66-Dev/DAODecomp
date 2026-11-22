namespace std {
class wstring { public: int pad[7]; wstring& operator=(const wstring&); };
}
namespace ECBase {
typedef std::wstring ECString;
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last; T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned idx) {
        if (first == 0 || idx >= size()) return s_default;
        T* volatile* p = (T* volatile*)&first;
        return (*p)[idx];
    }
};
}
namespace GUI {
class CharGenMorphConfig {
public:
    int pad0[0x210/4];
    ECBase::ECDynArray<ECBase::ECString> arr;
    static CharGenMorphConfig* __cdecl Get();
};
class PaperdollData {
public:
    int pad0[4];
    ECBase::ECDynArray<ECBase::ECString> arr;
};
class GUIPaperdoll {
public:
    int pad0[0x1e4/4];
    PaperdollData* field_0x1E4;
    int pad1[(0x284-0x1e8)/4];
    float unk284;
    void QueueMorphUpdate();
    void SetTattooColor(float value);
};
}
// FUNCTION: 0x00804F60
void GUI::GUIPaperdoll::SetTattooColor(float value) {
    unk284 = value;
    unsigned idx = (unsigned)(int)value;
    char* __restrict palette = reinterpret_cast<char*>(CharGenMorphConfig::Get());
    palette += 0x210;
    field_0x1E4->arr[6] = (*reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(palette))[idx];
    field_0x1E4->arr[7] = CharGenMorphConfig::Get()->arr[idx];
    field_0x1E4->arr[8] = CharGenMorphConfig::Get()->arr[idx];
    field_0x1E4->arr[9] = CharGenMorphConfig::Get()->arr[idx];
    QueueMorphUpdate();
}
