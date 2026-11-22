#include <intrin.h>

#include "SmartData/IAttribute.h"
#include "ConsumeTutorialMessage.h"

class Tutorial {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual ~Tutorial();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    struct Bounds {
        T* first;
        T* last;
    };

    int unk0;
    Bounds storage;
    T* capacityEnd;
    static T s_default;
    void RemoveAt(unsigned int index);

    __forceinline unsigned GetCount(const Bounds& range) const {
        return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
    }

    __forceinline unsigned GetCount(T* begin) const {
        return begin == 0 ? 0 : static_cast<unsigned>(storage.last - begin);
    }

    __forceinline T& ElementAt(unsigned index, T* begin) {
        if (!(index < GetCount(begin)))
            _invalid_parameter_noinfo();
        return storage.first[index];
    }

    __forceinline T& At(unsigned index, T* begin) {
        if (begin && index < GetCount(begin))
            return ElementAt(index, begin);
        return s_default;
    }
};
}

class CClientExoApp {
public:
    int GetGameMode();
    void SetPaused(bool paused, bool flag);
};
extern CClientExoApp* g_clientExoApp;



namespace SmartData {
template<class T> class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, template<class> class L, class S, class N>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    int unk4;
    int unk8;
    T value;
};
}


class TutorialControl {
public:
    char pad0[0x58];
    SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    char pad1[0x84 - 0x58 - sizeof(SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
    unsigned char b84;
    bool HandleMessage_ConsumeTutorialMessage(const ConsumeTutorialMessage& message);
};

// Consume queued tutorials, notifying observers and clearing the tutorial pause when empty.
// FUNCTION: 0x00693630
bool TutorialControl::HandleMessage_ConsumeTutorialMessage(const ConsumeTutorialMessage& message)
{
    TutorialControl* self = this;
    SmartData::IAttribute* attr = (SmartData::IAttribute*)&attr58;
    ECBase::ECDynArray<Tutorial*>* v = (ECBase::ECDynArray<Tutorial*>*)((Stub*)&attr58)->GetAddress_0xC();
    Tutorial* tutorial;
    do {
        if (v->GetCount(v->storage) == 0) break;
        tutorial = v->At(0, v->storage.first);
        ((ECBase::ECDynArray<unsigned int>*)((Stub*)&attr58)->GetAddress_0xC())->RemoveAt(0);
        attr->NotifyObservers();
        if (tutorial != 0) {
            delete tutorial;
        }
        if (v->GetCount(v->storage) == 0 && self->b84 != 0) {
            self->b84 = 0;
            int mode = g_clientExoApp->GetGameMode();
            if (mode == 0 || mode == 1) {
                g_clientExoApp->SetPaused(false, false);
            }
        }
    } while (message.flag4 != 0);
    return true;
}

