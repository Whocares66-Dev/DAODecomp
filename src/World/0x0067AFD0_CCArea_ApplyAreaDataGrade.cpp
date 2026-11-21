class CCArea;
namespace std {
class wstring {
public:
    int unk0;
    wchar_t buf[8];
    int size;
    int unk1;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Renderer {
class FrameBufferEffect {
public:
    // The caller passes its area context in ecx, followed by three stack arguments.
    static void __thiscall SetFloatParameter(CCArea* context, FrameBufferEffect* effect, const wchar_t* name, float value);
};
class FrameBufferEffects {
public:
    static void LoadFile(void* resource, FrameBufferEffects* manager);
    FrameBufferEffect* Find(std::wstring* name);
};
}

#include "CRules.h"

extern CRules* g_rules;
// Integer storage keeps the short-lived lookup string out of the GS buffer group.
// The constructor and destructor preserve its normal lifetime and exception cleanup.
struct LocalStringStorage {
    int storage[7];
    __forceinline LocalStringStorage(const wchar_t* s) { (reinterpret_cast<std::wstring*>(storage))->std::wstring::wstring(s); }
    __forceinline ~LocalStringStorage() { (reinterpret_cast<std::wstring*>(storage))->std::wstring::~wstring(); }
    __forceinline std::wstring* get() { return reinterpret_cast<std::wstring*>(storage); }
};

class CCArea {
public:
    int pad0[0x5f4 / 4];
    Renderer::FrameBufferEffects* frameEffects;
    int pad1[(0x6b4 - 0x5f8) / 4];
    int areaId;
    std::wstring colorCurveName;

    void ApplyAreaDataGrade(void* param_1);
};

// FUNCTION: 0x0067AFD0
void CCArea::ApplyAreaDataGrade(void* param_1)
{
    unsigned int id;
    Renderer::FrameBufferEffects::LoadFile(param_1, frameEffects);
    Renderer::FrameBufferEffect* effect = 0;
    if (frameEffects != 0) {
        LocalStringStorage name(L"da_hsvmatrix");
        effect = frameEffects->Find(name.get());
    }
    id = areaId;
    std::wstring text;
    if (g_rules->GetString(0xe1, id, 0xb3cba486, &text) && text.size != 0) {
        colorCurveName = text;
    }
    if (effect != 0) {
        float v;
        if (g_rules->GetFloat(0xe1, id, 0xc202deda, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Brightness", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0x1fc17917, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Contrast", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0x8206386e, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Hue", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0xb3856d57, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Saturation", v);
        }
    }
}

