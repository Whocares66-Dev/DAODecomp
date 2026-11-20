namespace ECBase { template<class T> class ECDynArray { public: void DestroyAll(char); }; template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace GUI { class TournamentScoreboardEntry; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int pad[1]; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int pad[4]; };
class Observable { public: virtual ~Observable(); int pad[1]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); };
}
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup; class IndexedPointerMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void FindMember(); };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
template<> class Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: ~Attribute(); ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>* Get(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*); int pad0[(0xC0-0x28)/4]; };
class GUITournamentScoreboard : public GUIScene { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUITournamentScoreboard(); SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUITournamentScoreboard_data; };
}
// FUNCTION: 0x0072C0F0
GUI::GUITournamentScoreboard::~GUITournamentScoreboard() { GUITournamentScoreboard_data.Get()->DestroyAll(0); }
