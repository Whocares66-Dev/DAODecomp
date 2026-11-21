void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wchar_t* ptr;
    unsigned int size;
    unsigned int capacity;
    wchar_t buf[8];
    wstring();
    wstring(const wstring& s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* capacity;
    static T s_default;
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& CheckedAt(unsigned index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline T& operator[](unsigned index) {
        if (index < size())
            return CheckedAt(index);
        return s_default;
    }
};
}

class CCTriggerAudioReverb;
class CCTrigger;
class CClientExoApp {
public:
    CCTrigger* GetTriggerById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCTrigger {
public:
    virtual ~CCTrigger();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual int ContainsPoint(float* point);
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0();
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void vf1CC();
    virtual void vf1D0();
    virtual CCTriggerAudioReverb* vf1D4();
    void GetBoundingBox(float* minX, float* minY, float* maxX, float* maxY);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    char pad04[0x510 - 4];
    std::wstring reverbString;
};

class CCArea {
public:
    char pad0[0x348];
    ECBase::ECDynArray<unsigned int> reverbTriggerIds;
    char pad1[0x424 - 0x358];
    std::wstring reverbPreset;

    void GetReverbPresetAtPoint(float* point, std::wstring* outName);
};

// FUNCTION: 0x0067DCB0
void CCArea::GetReverbPresetAtPoint(float* point, std::wstring* outName)
{
    float* localPoint = point;
    std::wstring* localOut = outName;
    unsigned int i = 0;
    unsigned int n = reverbTriggerIds.size();
    static float s_initialSmallestArea = 9999999.0f;
    float smallest = s_initialSmallestArea;
    std::wstring best(reverbPreset);
    for (; i < n; ++i) {
        unsigned int id = reverbTriggerIds[i];
        CCTrigger* obj = g_clientExoApp->GetTriggerById(id);
        if (obj != 0) {
            CCTriggerAudioReverb* trig = obj->vf1D4();
            if (trig != 0) {
                if (trig->ContainsPoint(localPoint)) {
                    float minX, minY, maxX, maxY;
                    trig->GetBoundingBox(&minX, &minY, &maxX, &maxY);
                    float area = (maxY - minY) * (maxX - minX);
                    if (area < smallest) {
                        smallest = area;
                        best = trig->reverbString;
                    }
                }
            }
        }
    }
    *localOut = best;
}
