#include "JournalEntry.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "Stub.h"
#include "PlotTip.h"
#include "ChanterEntry.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "AcceptChantersQuestMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

// Keep the shared, out-of-line vector size instantiation.
namespace std {
template<> vector<unsigned int>::size_type vector<unsigned int>::size() const;
}
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < Count())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T& Elem(unsigned int i) {
        if (i < Count()) return (*this)[i];
        return s_default;
    }
    static T s_default;
};
}

class CodexEntry {
public:
    int pad0[0x58 / 4];
    Stub resRef;
};

class CodexGroup {
public:
    int pad0[0x9c / 4];
    Stub codexList;
    void* FindEntry(void* resRef);
};

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class Journal : public Messages::MessageReceiver, public Messages::Observer {
public:
    static Messages::ClassInfo* StaticClassInfo();
    bool HandleMessage_AcceptChantersQuestMessage(const AcceptChantersQuestMessage& message);
    void RegisterHandler_AcceptChantersQuestMessage();
    char pad0[0x1ec];
};
}

// Initialization guards for AcceptChantersQuestMessage and GameMessage, respectively.
extern unsigned int DAT_00C35B14;
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<Journal, AcceptChantersQuestMessage, &Journal::HandleMessage> QuestHandler;

template<> inline QuestHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::Journal::*Callback)(const AcceptChantersQuestMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::Journal::HandleMessage_AcceptChantersQuestMessage;
}

// From src/Game/0x006EC320_JournalEntry_JournalEntry.cpp
// FUNCTION: 0x006EC320 JournalEntry::~JournalEntry
void EmitJournalEntryDestructor(JournalEntry* object)
{
    object->JournalEntry::~JournalEntry();
}

// From src/Game/0x006EC7D0_CodexGroup_FindEntry.cpp
// FUNCTION: 0x006EC7D0
void* CodexGroup::FindEntry(void* resRef)
{
    void* result = 0;
    ECBase::ECDynArray<CodexEntry*>* list = (ECBase::ECDynArray<CodexEntry*>*)codexList.GetAddress_0xC();
    unsigned int i = 0;
    if (((std::vector<unsigned int>*)list)->size() > 0) {
        do {
            if (((ECBase::ECString*)list->Elem(i)->resRef.GetAddress_0xC())->operator==(*(const ECBase::ECString*)resRef)) {
                result = list->Elem(i);
                break;
            }
            ++i;
        } while (i < ((std::vector<unsigned int>*)list)->size());
    }
    return result;
}

// From src/Game/0x006ECBA0_PlotTip_PlotTip.cpp
// FUNCTION: 0x006ECBA0 PlotTip::~PlotTip
void EmitPlotTipDestructor(PlotTip* object)
{
    object->PlotTip::~PlotTip();
}

// From src/Game/0x006ECF20_ChanterEntry_ChanterEntry.cpp
// FUNCTION: 0x006ECF20 ChanterEntry::~ChanterEntry
void EmitChanterEntryDestructor(ChanterEntry* object)
{
    object->ChanterEntry::~ChanterEntry();
}

// From src/Game/0x006ED380_Journal_RegisterHandler_AcceptChantersQuestMessage.cpp
// FUNCTION: 0x006ED380
void Registration::Journal::RegisterHandler_AcceptChantersQuestMessage()
{
    QuestHandler* h = new QuestHandler();
    if ((DAT_00C35B14 & 1) == 0) {
        DAT_00C35B14 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcceptChantersQuestMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&AcceptChantersQuestMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
