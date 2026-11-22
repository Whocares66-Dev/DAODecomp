// Copies the six live option groups to the saved options and optionally rebuilds video choices.

#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/MemberIterator.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class H> class ECHashMap;
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public IAttribute {};
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class Lookup, class Storage, class Notify>
class Attribute : public IAttribute { public: IAttribute* GetMember(unsigned); };
typedef Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,
    NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

extern SmartData::SmartObject* DAT_00c32a30;
namespace std { void __cdecl _Xout_of_range(const char*); }
namespace Core {
template<class T> class Vector : public std::vector<T> {
public:
    __forceinline unsigned size() const { return _Myfirst ? (unsigned)(_Mylast-_Myfirst) : 0; }
    __forceinline T& Checked(unsigned i) {
        if(i>=size()) std::_Xout_of_range("invalid vector<T> subscript");
        return *(_Myfirst+i);
    }
    __forceinline T* At(unsigned i) {
        if(_Myfirst && size()>i) return &Checked(i);
        return &DAT_00c32a30;
    }
};
}
class CClientOptions {
public:
    char pad0[0x56c];
    Core::Vector<SmartData::SmartObject*> tabs;
    void BuildResolutionChoices();
    void CopyTabFrom(CClientOptions* source, unsigned group);
    void ApplyAudioOptions();
};

class Input { public: static void LoadKeyBindings(); };
// FUNCTION: 0x005E49C0
void CClientOptions::CopyTabFrom(CClientOptions* source, unsigned group)
{
    if (group <= 5) {
        {
            SmartData::SmartObject* e = *tabs.At(group);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
            if(it.IsValid()) {
                do {
                    SmartData::IAttribute* val = static_cast<SmartData::IAttribute*>(it.GetValue());
                    SmartData::SmartObject** slot = source->tabs.At(group);
                    void* name = it.GetName();
                    SmartData::ObjectAttribute* sub = reinterpret_cast<SmartData::ObjectAttribute*>(reinterpret_cast<char*>(*slot)+0x1c);
                    unsigned id = sub->GetMemberId(name);
                    SmartData::IAttribute* attr = sub->GetMember(id);
                    val->SetFromAttribute(attr);
                    it.MoveNext();
                } while(it.IsValid());
            }
        }
        if(group==3) ApplyAudioOptions();
        else if(group==4) BuildResolutionChoices();
        else if(group==2) Input::LoadKeyBindings();
    }
}
