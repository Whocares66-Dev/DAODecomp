// Candidate for 0x0068FA70 GameModeDialog::InitDepthOfField. Check: python tools/daocheck.py <this file>

#include <windows.h>
#undef FindResource
#include "Renderer/FBFloat32Resource.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    vector(int n);
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    void _Tidy() throw();
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& checked(unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    T& operator[](unsigned int i) { if (i < size()) return checked(i); return s_default; }
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    unsigned int Crc32();
};

template<class T> class ECDynArray {
public:
    void RemoveAt(unsigned int index);
    void DeleteAll(bool deleteElements);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetRowCount();
    virtual int FindColumn(unsigned int crc);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual bool GetStringByIndices(int row, int col, void* out);
    virtual bool GetFloatByIndices(int row, int col, float* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

namespace Renderer {
class FrameBufferEffect {
public:
    void SetEnabled(bool enabled);
    FrameBufferResource* FindResource(void* name);
};
int __cdecl LoadFrameBufferEffects(void* fileName, void* effectsOut);
}

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

extern "C" void __cdecl _invalid_parameter_noinfo();

class GameModeDialog {
public:
    int pad0[0x2cc / 4];
    Renderer::FrameBufferEffect* depthOfFieldEffect;
    void InitDepthOfField();
};

// FUNCTION: 0x0068FA70
void GameModeDialog::InitDepthOfField()
{
    static ECBase::ECString s_effectName;
    struct DepthOfFieldSetup {
        std::vector<Renderer::FrameBufferEffect*> effects;
        float value;
        GameModeDialog* owner;
        __forceinline DepthOfFieldSetup(GameModeDialog* p) : effects((owner = p, 0)) {}
    } setup(this);
    if (Renderer::LoadFrameBufferEffects(&s_effectName, &setup.effects) != 0) {
        depthOfFieldEffect = setup.effects[0];
        ((ECBase::ECDynArray<unsigned int>*)&setup.effects)->RemoveAt(0);
        ((ECBase::ECDynArray<void*>*)&setup.effects)->DeleteAll(false);
        if (depthOfFieldEffect != 0) {
            depthOfFieldEffect->SetEnabled(true);
            int local84 = -1;
            C2DASource* t1 = g_rules->gdaStore->FindTable(0xcb);
            int columnIndex;
            columnIndex = t1->FindColumn(((ECBase::ECString*)&((String*)&std::wstring(L"FocusDistance"))->ToLowerAscii())->Crc32());
            for (int rowIndex = 0; rowIndex < t1->GetRowCount(); ++rowIndex) {
                float fStack_88;
                if (t1->GetFloatByIndices(rowIndex, columnIndex, &fStack_88) && fStack_88 < 0.0f) {
                    local84 = rowIndex;
                    break;
                }
            }
            C2DASource* t2 = g_rules->gdaStore->FindTable(0xcc);
            int iStack_68;
            iStack_68 = t2->FindColumn(((ECBase::ECString*)&((String*)&std::wstring(L"Parameter"))->ToLowerAscii())->Crc32());
            std::wstring SStack_2c;

            int row = 0;
            if (t2->GetRowCount() > 0) {
                do {
                    if (t2->GetStringByIndices(row, iStack_68, &SStack_2c)) {
                        bool bVar4 = t1->GetFloatByIndices(local84, t1->FindColumn(((ECBase::ECString*)&((String*)&SStack_2c)->ToLowerAscii())->Crc32()), &setup.value);
                        if (bVar4) {
                            void* inptr = setup.owner->depthOfFieldEffect->FindResource(&SStack_2c);
                            if (inptr != 0) {
                                dynamic_cast<Renderer::FBFloat32Resource*>((Renderer::FrameBufferResource*)inptr)->SetValue(setup.value);
                            }
                        }
                    }
                    row = row + 1;
                } while (row < t2->GetRowCount());
            }
        }
    }

}
