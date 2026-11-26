#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#define wstring NativeWString
#include <string>
// Recovered headers contain independent declarations of common dependencies.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"
// These slots have concrete base implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#undef wstring
#include "StdWString.h"

namespace SmartData {
 

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public: virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~SmartObject();
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int b, unsigned int flags);
 virtual void OnShow(); virtual void Close(); virtual void Hide();
 virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*);
 int pad[(0xc0 - 0x24) / 4];
};
class GUICutscene : public GUIScene {
public:
 GUICutscene();
 virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~GUICutscene();
};
}

// FUNCTION: 0x007334C0
GUI::GUICutscene::GUICutscene()
    : GUIScene(L"Cutscene", L"Cutscene", 5, 0, 0)
{
}
