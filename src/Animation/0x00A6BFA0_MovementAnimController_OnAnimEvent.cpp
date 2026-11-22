#include <intrin.h>

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t* buffer;
        wchar_t local[8];
    } storage;
    unsigned size, capacity;

    wstring(const wchar_t*);
    ~wstring();
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const wchar_t* text);
};
}

class String : public std::wstring {
public:
    __forceinline String(const wchar_t* text) : std::wstring(text) {}
    long WideToLongSigned();
};

class GdaTables {
public:
    static ECBase::ECString* GetAnimName(unsigned int id, unsigned char* found);
    static int GetAnimId(const std::wstring& name);
};

class Core {
public:
    int unk0[4];
    template<class T> bool VectorContains(T* value);
};

class AnimBase {
public:
    float GetWeight(void* name, void* treeName);
};

struct AnimEvent {
    int type;
    int unk04[5];
    const wchar_t* name;
    const wchar_t* value;
};

class MovementAnimController {
public:
    virtual ~MovementAnimController();
    char pad04[0x10 - 4];
    AnimBase* animBase;
    char pad14[0x54 - 0x14];
    int mode;
    int motionClass;
    int transitionClip;
    int nextStopClip;
    float leafStartOffset;
    char pad68[0x6e - 0x68];
    bool locked;

    static std::wstring s_paramRun, s_paramWalk, s_paramWalkBackward, s_paramWalkForward;
    void EndTransition();
    bool OnAnimEvent(AnimEvent* event);
};

// FUNCTION: 0x00A6BFA0
bool MovementAnimController::OnAnimEvent(AnimEvent* event)
{
    static Core s_runAnimIds;
    static Core s_walkAnimIds;

    union {
        unsigned int key;
        double weight;
        long frame;
    } scratch;
    union {
        AnimEvent* event;
        const wchar_t* text;
    } source;
    source.event = event;
    bool handled = true;
    switch (source.event->type) {
    case 11:
    case 13: {
        unsigned char found = 0;
        ECBase::ECString* name = GdaTables::GetAnimName(transitionClip, &found);
        if (found && *name == (source.text = source.event->name)) {
            locked = false;
            EndTransition();
        }
        break;
    }
    case 23: {
        unsigned char found = 0;
        ECBase::ECString* name = GdaTables::GetAnimName(transitionClip, &found);
        if (found && *name == (source.text = source.event->name))
            locked = true;
        break;
    }
    case 24: {
        unsigned char found = 0;
        ECBase::ECString* name = GdaTables::GetAnimName(transitionClip, &found);
        if (found && *name == (source.text = source.event->name))
            locked = false;
        break;
    }
    case 25: {
        unsigned int id;
        scratch.key = id = GdaTables::GetAnimId(String(source.event->name));
        if (s_runAnimIds.VectorContains(&scratch.key)) {
            if (mode != 2)
                break;
            scratch.weight = animBase->GetWeight(&s_paramRun, 0);
            if (scratch.weight < animBase->GetWeight(&s_paramWalk, 0)) {
                _ReadBarrier();
                break;
            }
        } else if (s_walkAnimIds.VectorContains(&scratch.key)) {
            if (mode != 2)
                break;
            scratch.weight = animBase->GetWeight(&s_paramWalk, 0);
            if (scratch.weight < animBase->GetWeight(&s_paramRun, 0))
                break;
            scratch.weight = animBase->GetWeight(&s_paramWalkForward, 0);
            if (scratch.weight < animBase->GetWeight(&s_paramWalkBackward, 0)) {
                _WriteBarrier();
                break;
            }
        } else if (id == 55) {
            if (mode != 2)
                break;
            scratch.weight = animBase->GetWeight(&s_paramWalk, 0);
            if (scratch.weight < animBase->GetWeight(&s_paramRun, 0))
                break;
            scratch.weight = animBase->GetWeight(&s_paramWalkBackward, 0);
            if (scratch.weight < animBase->GetWeight(&s_paramWalkForward, 0))
                break;
        }
        std::wstring nextName(source.text = source.event->value);
        nextStopClip = GdaTables::GetAnimId(nextName);
        break;
    }
    case 26: {
        String value(source.event->value);
        scratch.frame = value.WideToLongSigned();
        leafStartOffset = static_cast<float>(scratch.frame / 30.0);
        break;
    }
    default:
        handled = false;
        break;
    }
    return handled;
}

