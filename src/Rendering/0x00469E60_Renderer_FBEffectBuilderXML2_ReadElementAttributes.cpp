// The packet headers conflict in their std::wstring and std::vector declarations.
// The compatible declarations below retain their verified class sizes and offsets.
namespace std {
class wstring {
    wchar_t buf[8];
    int pad[3];
public:
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
};
template<class T> struct list {
    int pad[4];
    list(int n = 0);
    ~list();
    void push_back(const T& value);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString* Assign(const wchar_t* s);
};
}

extern ECBase::ECString g_emptyString;

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl _wtoi(const wchar_t* s);

namespace Graphics { class MaterialObjectInstance; }

namespace Renderer {
extern char g_readCinematicsElements;
int __cdecl ParseFBEffectEvent(const wchar_t* eventName);

class FrameBufferEffect {
public:
    static FrameBufferEffect* __cdecl Create(const wchar_t* name);
    char pad0[0x80];
    int layer;
    int minlod;
    bool availability;
};

class FrameBufferFilter;
class FrameBufferStage {
public:
    virtual ~FrameBufferStage();
    FrameBufferStage(const std::wstring& n, int e);
    std::wstring name;
    int event;
    bool filtersDirty;
    std::vector<unsigned int> filterIds;
};

class FrameBufferInstruction;
class FrameBufferFilter {
public:
    virtual ~FrameBufferFilter();
    FrameBufferFilter(std::wstring* name, ECBase::ECString* material);
    bool enabled, enabled5;
    char pad6[2];
    std::wstring name8;
    std::vector<FrameBufferInstruction*> instructions;
    Graphics::MaterialObjectInstance* material;
};

class FrameBufferResource;
class FBEffectBuilderXML2 {
public:
    virtual ~FBEffectBuilderXML2();
    void PushState(int state);
    void* expat;
    int field8;
    int stateValue;
    std::list<int> items;
    void* outVec;
    int counter;
    FrameBufferEffect* effect;
    FrameBufferResource* resource;
    FrameBufferStage* stage;
    FrameBufferFilter* filter;
    __forceinline void PushErrorState(int state) {
        stateValue = state;
        items.push_back(state);
        ++counter;
        field8 = 4;
    }
    void ReadElementAttributes(wchar_t** attrs);
};
}

// FUNCTION: 0x00469E60
void Renderer::FBEffectBuilderXML2::ReadElementAttributes(wchar_t** attrs) {
    if (stateValue == 10) {
        return;
    }
    switch (stateValue) {
    case 1:
        if (_wcsicmp(attrs[0], L"id") == 0) {
            effect = FrameBufferEffect::Create(attrs[1]);
        } else {
            PushErrorState(10);
        }
        if (effect != 0 && attrs[2] != 0) {
            int i = 2;
            do {
                if (_wcsicmp(attrs[i], L"layer") == 0) {
                    effect->layer = _wtoi(attrs[i + 1]);
                }
                if (_wcsicmp(attrs[i], L"domain") == 0 &&
                    _wcsicmp(attrs[i + 1], L"cinematics") == 0 &&
                    g_readCinematicsElements == 0) {
                    PushState(0xb);
                }
                if (_wcsicmp(attrs[i], L"minlod") == 0) {
                    effect->minlod = _wtoi(attrs[i + 1]);
                }
                if (_wcsicmp(attrs[i], L"availability") == 0) {
                    int availability = _wtoi(attrs[i + 1]);
                    bool available = availability > 0;
                    effect->availability = available;
                }
                i = i + 2;
            } while (attrs[i] != 0);
        }
        return;
    case 6:
        if (_wcsicmp(attrs[0], L"id") == 0 && attrs[2] != 0 &&
            _wcsicmp(attrs[2], L"event") == 0) {
            goto buildStage;
        }
        PushErrorState(10);
        return;
    case 7:
        if (attrs[0] != 0 && _wcsicmp(attrs[0], L"id") == 0) {
            goto buildFilter;
        }
        PushErrorState(10);
        return;
    default:
        return;
    }
buildStage: {
        std::wstring stageName(attrs[1]);
        stage = new FrameBufferStage(stageName, ParseFBEffectEvent(attrs[3]));
        return;
    }

buildFilter:
    std::wstring name(attrs[1]);
    ECBase::ECString material(g_emptyString);
    if (attrs[2] != 0) {
        for (int i = 2; i < 5; i += 2) {
            if (_wcsicmp(attrs[i], L"material") == 0) {
                material.Assign(attrs[i + 1]);
                break;
            }
        }
    }
    filter = new FrameBufferFilter(&name, &material);
}
