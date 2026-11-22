// Copies the six live option groups to the saved options and optionally rebuilds video choices.

#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/MemberIterator.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class AttributeMemberAccess : public IAttribute {
public:
    IAttribute* GetMember(unsigned int id);
};
class SmartObject : public Messages::MessageObserver, public IAttribute {};
}

extern SmartData::SmartObject* DAT_00c32a30;
namespace std { void __cdecl _Xout_of_range(const char*); }
namespace Core {
template<class T> class Vector : public std::vector<T> {
public:
    __forceinline unsigned size() const { return _Myfirst ? (unsigned)(_Mylast-_Myfirst) : 0; }
    __forceinline T& at(unsigned i) {
        if(i>=size()) std::_Xout_of_range("invalid vector<T> subscript");
        return *(_Myfirst+i);
    }
    __forceinline T* At(unsigned i) {
        if(_Myfirst && size()>i) return &at(i);
        return &DAT_00c32a30;
    }
};
}
class CClientOptions {
public:
    char pad0[0x56c];
    Core::Vector<SmartData::SmartObject*> tabs;
    void BuildResolutionChoices();
    void CopyToSaved(bool rebuildVideoModes);
};

extern CClientOptions* g_ClientOptionsSaved;
// FUNCTION: 0x005E4880
void CClientOptions::CopyToSaved(bool rebuildVideoModes)
{
    int i = 0;
    do {
        {
        SmartData::SmartObject* e=*tabs.At(i);
        SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
        if (it.IsValid()) {
            do {
                SmartData::SmartObject** s2=g_ClientOptionsSaved->tabs.At(i);
                void* name = it.GetName();
                SmartData::IAttribute* dst = reinterpret_cast<SmartData::IAttribute*>(reinterpret_cast<char*>(*s2)+0x1c);
                unsigned int r = dst->GetMemberId(name);
                SmartData::IAttribute* obj = static_cast<SmartData::AttributeMemberAccess*>(dst)->GetMember(r);
                obj->SetFromAttribute(it.GetValue());
                it.MoveNext();
            } while (it.IsValid());
        }
        }
        i = i + 1;
    } while (i < 6);
    if (rebuildVideoModes) {
        BuildResolutionChoices();
    }
}
