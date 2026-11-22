#include "ECBase/ECString.h"

class CGameEffect;
struct EffectMatcher;
namespace std {
template<> vector<CGameEffect*>::vector(size_type count);
template<> void vector<CGameEffect*>::_Tidy() throw();
template<> void vector<EffectMatcher>::_Tidy() throw();
}

// VC8 passes this nonowning argument in one stack word. The converting
// constructor lets VC8 read the typed pointer directly from that slot.
template<class T> struct PointerParameter {
    __forceinline PointerParameter(T* p) : value(p) {}
    T* volatile value;
};

// Expose the inline string buffer to VC8's stack protection.
class LocalString {
public:
    __forceinline LocalString() {
        reinterpret_cast<ECBase::ECString*>(storage)->ECBase::ECString::ECString();
    }
    __forceinline ~LocalString() { get().~ECString(); }
    __forceinline ECBase::ECString& get() {
        return *reinterpret_cast<ECBase::ECString*>(storage);
    }
private:
    __declspec(align(4)) unsigned char storage[sizeof(ECBase::ECString)];
};

class CScriptEvent {
public:
    CScriptEvent();
    int pad0[8];
    int type;
    int pad1[11];
    void SetEffect(unsigned index, CGameEffect* effect);
};

class CCParty {
public:
    unsigned int GetHero();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;

struct EffectMatcher {
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    static bool __stdcall AbilityIsInjury(CGameEffect*, int);
    static bool __stdcall InvalidWordIs(CGameEffect*, int);
    Fn fn;
    int arg;
    bool inverted;
};

class EffectMatcherVector {
public:
    EffectMatcherVector(EffectMatcher::Fn fn, int a, bool b);
    ~EffectMatcherVector() {}
    void PushBack(const EffectMatcher& item);
    std::vector<EffectMatcher> v;
};

class OnlineFeatures {
public:
    void SendOnlineTelemetry(unsigned int group, unsigned int event, std::wstring* value, int flags);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class EffectList {
public:
    void CollectEffectsMatchingPattern(std::vector<CGameEffect*>& out, const EffectMatcherVector& pattern);
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual EffectList* vf04();
    virtual EffectList* GetEffects();
    virtual unsigned int GetDefaultEffectFlags();
    unsigned char notify;
    unsigned char immediate;
};

class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char);
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned int Get() = 0;
    virtual unsigned char GetObjectType() = 0;
    virtual void RunEventScript(CScriptEvent*) = 0;
};

class CGameEffect {
public:
    int pad[0x11];
    int abilityId;
};

class EffectsManager {
public:
    void** applyHandlers;
    void** removeHandlers;
    void RaiseApplyEffect(PointerParameter<SEffectsHolder> holderArg, PointerParameter<CGameEffect> effectArg);
    void StartEffectVisual(SEffectsHolder* holder, CGameEffect* effect, int flag);
};

// FUNCTION: 0x0079FE90
void EffectsManager::RaiseApplyEffect(PointerParameter<SEffectsHolder> holderArg, PointerParameter<CGameEffect> effectArg)
{
    // Preserve the receiver before loading the two stack arguments.
    EffectsManager* volatile manager = this;
    CGameEffect* effect = effectArg.value;
    SEffectsHolder* holder = holderArg.value;
    if (effect != 0) {
        if (holder->notify) {
            if (effect->abilityId > 500000 && effect->abilityId < 500100) {
                unsigned int hero = g_clientExoApp->GetParty()->GetHero();
                if (holder->Get() == hero) {
                    EffectList* list = holder->GetEffects();
                    if (list != 0) {
                        EffectMatcher entry;
                        EffectMatcherVector filter(EffectMatcher::AbilityIsInjury, 0, false);
                        entry.fn = EffectMatcher::InvalidWordIs;
                        entry.arg = 0;
                        entry.inverted = false;
                        filter.PushBack(entry);
                        std::vector<CGameEffect*> out(0);
                        list->CollectEffectsMatchingPattern(out, filter);
                        if (out.size() > 5) {
                            LocalString message;
                            ECBase::ECString& s = message.get();
                            int count = static_cast<int>(out.size());
                            ECBase::ECString::Format(&s, (unsigned short*)L"%d", count);
                            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43494e4a, &s, 0);
                        }
                    }
                }
            }
            CScriptEvent* ev = new CScriptEvent();
            ev->type = 0x21;
            ev->SetEffect(0, effect);
            holder->RunEventScript(ev);
        }
        manager->StartEffectVisual(holder, effect, 0);
    }
}
