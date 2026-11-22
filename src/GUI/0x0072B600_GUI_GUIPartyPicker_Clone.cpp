// Candidate for 0x0072B600 GUI::GUIPartyPicker::Clone.

// MessageObserver.h supplies the receiver and observer used by GUIScene.
// The standalone headers describe those bases with incompatible declarations.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}

// These two slots have base implementations in src/Data/IAttribute.cpp.
#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#undef INHERITED_SLOT
#include "Messages/MessageObserver.h"

// Observable.h carries private declarations of its vector and observer types.
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }

namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;

class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    GUIScene(const GUIScene& other);
    int pad0[(0xC0 - 0x28) / 4];
};

class GUIPartyPicker : public GUI::GUIScene {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIPartyPicker();
    virtual void OnShow();
    virtual void Close();
    __forceinline GUIPartyPicker(const GUIPartyPicker& other) : GUIScene(other) { unkC0 = other.unkC0; }
    unsigned char unkC0;
};
}

// FUNCTION: 0x0072B600
void* GUI::GUIPartyPicker::Clone()
{
    return new GUIPartyPicker(*this);
}

