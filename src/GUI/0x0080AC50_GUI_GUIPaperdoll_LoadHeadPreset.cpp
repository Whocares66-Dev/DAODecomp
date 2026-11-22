#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace SmartData {
class Attribute {
public:
    char pad0[0x10];
    void* Get();
};
}

class ModelObject;
class CCObject {
public:
    ModelObject* GetModelObject();
};

class ModelObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
};

#include <GUI/IPaperdollLister.h>

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {

template<class T> class ECDynArray {
public:
    int unk0;
    T* m_begin;
    T* m_end;
    T* m_cap;
    unsigned Size() const { return m_begin == 0 ? 0 : m_end - m_begin; }
    const T& At(unsigned i) const { if (!(i < Size())) _invalid_parameter_noinfo(); return m_begin[i]; }
    const T& operator[](unsigned i) const
    {
        if (i < Size())
            return At(i);
        return s_default;
    }
    static T s_default;
};
}

namespace GUI {
class CharGenMorphConfig {
public:
    static CharGenMorphConfig* __cdecl Get();
    ECBase::ECDynArray<ECBase::ECString> presets[1];
};

class GUIPaperdoll {
public:
    void ResetMorphEditor();
    int GetHeroRaceGenderIndex();
    void LoadHeadPresetByName(const ECBase::ECString& name);
    void ReadSlidersFromRecipe();
    void KeepNonSliderTargets();
    void QueueMorphUpdate();
    void BuildAndApplyHeadMorph(int unused);
    void LoadHeadPreset(float preset, bool refresh, bool queue);

    char pad0[0x5c];
    SmartData::Attribute attr5c;
    char pad6c[0x298 - 0x6c];
    float field298;
    char pad1[0x2d0 - 0x29c];
    IPaperdollLister* lister2d0;
};
}

// FUNCTION: 0x0080AC50
void GUI::GUIPaperdoll::LoadHeadPreset(float preset, bool refresh, bool queue)
{
    if (!queue && refresh) {
        if (attr5c.Get() != 0) {
            if (attr5c.Get() != 0) {
                CCObject* o = (CCObject*)attr5c.Get();
                ModelObject* m = (ModelObject*)o->GetModelObject();
                m->v51();
            }
        }
    }
    ResetMorphEditor();
    field298 = preset;
    int race = GetHeroRaceGenderIndex();
    CharGenMorphConfig* cfg = CharGenMorphConfig::Get();
    const ECBase::ECDynArray<ECBase::ECString>& list = cfg->presets[race + 1];
    LoadHeadPresetByName(list[(unsigned)field298]);
    ReadSlidersFromRecipe();
    KeepNonSliderTargets();
    if (refresh) {
        if (queue) {
            QueueMorphUpdate();
        } else {
            BuildAndApplyHeadMorph(1);
        }
    }
    if (lister2d0 != 0) {
        lister2d0->_purecall();
    }
}
