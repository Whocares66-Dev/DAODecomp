#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)

namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable { public:
 virtual void* FindMember(unsigned int token);
 virtual int IAttribute::HasMember(unsigned int id);
 virtual void AddMember(unsigned int key, void* value);
 virtual void RemoveMember(unsigned int key);
 virtual unsigned char SetMemberName(void* name, unsigned int key);
 virtual unsigned int IAttribute::GetMemberId(void* name);
 virtual void* GetMemberName(unsigned int key);
 virtual void vf20();
 virtual void IAttribute::NotifyObservers();
 virtual void SetFromText(void* text);
 virtual void* GetTextInto(void* outText);
 virtual void* GetText(void* out);
 virtual double GetNumber();
 virtual int* IAttribute::GetTypeTag();
 virtual bool IAttribute::SetFromAttribute(void* other);
 virtual void* CreateMemberIterator(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: SmartObject(); };
}
namespace GUI { class GUIManager : public SmartData::SmartObject { public: GUIManager(void* other); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual int RegisterClass(); virtual ~GUIManager(); }; }
// FUNCTION: 0x005229F0
GUI::GUIManager::GUIManager(void* other) {}

