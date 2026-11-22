// The standalone headers describe alternate versions of MessageObserver's bases.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"

#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages

namespace GUI {
class TournamentScoreboardEntry;
}

namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class A, class B, class C, class D>
class Attribute {
public:
    Attribute(const Attribute& other);
};
}

namespace SmartData {
class AttrA {
public:
    virtual ~AttrA();
};

class AttrB {
public:
    virtual ~AttrB();
    int unk4;
};

class AttrBase : public AttrA, public AttrB {
public:
    virtual ~AttrBase();
};

class SmartObject : public Messages::MessageObserver, public AttrBase {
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
    int pad0[(0xC0 - 0x28) / 4];
    GUIScene(const GUIScene& other);
};

class GUITournamentScoreboard : public GUIScene {
public:
    GUITournamentScoreboard(const GUITournamentScoreboard& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUITournamentScoreboard();
    SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUITournamentScoreboard_data;
    int pad1[(0xDC - 0xC4) / 4];
};
}

// FUNCTION: 0x0072C180
void* GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}
