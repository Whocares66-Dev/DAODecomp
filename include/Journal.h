#pragma once
#include "NoWinClassMacros.h"
#include <stddef.h>
#include <vector>
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "Messages/ClassInfo.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "PlotDestinationMap.h"
#include "CCObject.h"
#include "ChanterBoard.h"
#include "CodexGroup.h"
#include "ConversationRecord.h"
#include "JournalEntry.h"
#include "PlotGroup.h"
#include "PlotTip.h"

class JournalEntry;
class PlotGroup;
class CodexGroup;
class ChanterBoard;
class CCObject;
class PlotTip;
class ConversationRecord;
class TlkString;
class AcceptChantersQuestMessage;
class ClearChanterBoardMessage;
class MarkAllCodexAsReadMessage;
class MarkCodexAsReadMessage;
class SetActiveQuestMessage;
namespace Gff4
{
class BlockRef;
class RootedFile;
} // namespace Gff4

class Journal : public SmartData::SmartObject
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x006EAEE0

    Journal();                      // 0x006F6350
    Journal(const Journal &source); // 0x006F8320

    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x006F6B30
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x006F8530
    virtual void RegisterClass();                // override slot 2, 0x006F6110
    virtual void RegisterMessageHandlers();      // override slot 3, 0x006F6050
    virtual ~Journal();                          // override slot 4, 0x006F7070

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
    bool HandleMessage(const AcceptChantersQuestMessage &message);
    bool HandleMessage(const ClearChanterBoardMessage &message);
    bool HandleMessage(const MarkAllCodexAsReadMessage &message);
    bool HandleMessage(const MarkCodexAsReadMessage &message);
    bool HandleMessage(const SetActiveQuestMessage &message);

    void SetStoryPlot(ECBase::ECString w0);                                                   // 0x0064DBA0
    void SetStoryText(LocString *tlkString);                                                  // 0x006EAF40
    ECBase::ECString GetActivePlotName();                                                     // 0x006EB4C0
    unsigned int GetPlotGiverId(unsigned int index);                                          // 0x006EB520
    unsigned int GetPlotDestinationObjectId(unsigned int index);                              // 0x006EB570
    bool HandleMessage_AcceptChantersQuestMessage(const AcceptChantersQuestMessage &message); // 0x006EB850
    int FindEntryIndexByName(LocString &key,
                             SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                  SmartData::IndexedPointerMemberLookup> &list); // 0x006EB9B0
    int FindEntryIndexByResRef(const ECBase::ECString &key,
                               ECBase::ECDynArray<JournalEntry *> *__restrict list);        // 0x006EBA40
    bool IsInPlotGroups(ECBase::ECString *resref);                                          // 0x006EBAC0
    int GetPlotGiverCount();                                                                // 0x006EBB30
    int GetPlotDestinationCount();                                                          // 0x006EBB50
    bool IsInPlotList(const ECBase::ECString &resref);                                      // 0x006EBB70
    bool IsInCompletedPlots(const ECBase::ECString &resref);                                // 0x006EBBF0
    ECBase::ECString *GetPlotGroup(const ECBase::ECString *quest);                          // 0x006EBC70
    void RegisterHandler_AcceptChantersQuestMessage();                                      // 0x006ED380
    bool HandleMessage_MarkAllCodexAsReadMessage(const MarkAllCodexAsReadMessage &message); // 0x006ED620
    void RefreshCodexUpdated();                                                             // 0x006ED6C0
    int GetCodexGroup(ECBase::ECString *entry);                                             // 0x006EE300
    void RegisterHandler_MarkAllCodexAsReadMessage();                                       // 0x006EE550
    bool HandleMessage_MarkCodexAsReadMessage(const MarkCodexAsReadMessage &message);       // 0x006EEA50
    void RegisterHandler_MarkCodexAsReadMessage();                                          // 0x006EF340
    unsigned char RemovePlot(const ECBase::ECString &plotResRef);                           // 0x006EF5E0
    template <class K, class V> struct MapFindResult
    {
        typename std::map<K, V>::iterator it;
        bool found;
    };
    // 0x006F0680 (<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >)
    template <class K, class V> MapFindResult<K, V> MapTryFind(const K &key);
    PlotGroup *FindGroup(const ECBase::ECString &name); // 0x006F13B0
    void AddEntry(const ECBase::ECString &resRef, const LocString &name, const LocString &description,
                  const ECBase::ECString &parentPlot, const ECBase::ECString &areaTag,
                  const ECBase::ECString &offerId); // 0x006F1CF0
    PlotGroup *AddPlotGroup(const ECBase::ECString &groupName,
                            const LocString &groupData);                    // 0x006F1DF0
    void GetUnreadCodexEntryNames(std::vector<ECBase::ECString> &outNames); // 0x006F1EE0
    void RebuildPlotGivers();                                               // 0x006F1FE0
    void RebuildPlotDestinations();                                         // 0x006F20E0
    void ClearChanterBoard();                                               // 0x006F2580
    void AddConversationLine(unsigned int speaker_name_strref,
                             unsigned int line_strref);                                   // 0x006F25E0
    void AddPlayerConversationLine(unsigned int line_strref);                             // 0x006F26B0
    bool HandleMessage_ClearChanterBoardMessage(const ClearChanterBoardMessage &message); // 0x006F3BC0
    // 0x006F3BD0 (Ghidra signature row omits the cdecl parameter; 0x00602EF0
    // passes RootedFile*)
    static unsigned int DefineSaveStruct(Gff4::RootedFile *file);
    void SetActivePlot(ECBase::ECString *plotResRef); // 0x006F4080
    void AddCodexEntry(int groupId, const ECBase::ECString &entryName,
                       const TlkString &text); // 0x006F4150
    void UpdateCodexEntry(ECBase::ECString *resref, unsigned int flag, const TlkString *text, bool updated, bool notify,
                          bool uber);                                               // 0x006F42D0
    void AddPlotGiver(unsigned int objectId);                                       // 0x006F4640
    void RemovePlotGiver(unsigned int objectId);                                    // 0x006F4680
    void BuildChanterBoard(int requestedBoardId);                                   // 0x006F46A0
    void BeginConversationRecord();                                                 // 0x006F4A40
    void RegisterHandler_ClearChanterBoardMessage();                                // 0x006F4F30
    bool HandleMessage_SetActiveQuestMessage(const SetActiveQuestMessage &message); // 0x006F4FB0
    void UpdateEntry(const ECBase::ECString &resRef, const LocString &name, const LocString &description,
                     const ECBase::ECString &parentPlot, const ECBase::ECString &areaTag,
                     const ECBase::ECString &offerId, const ECBase::ECString &areaName, const bool &flag8b,
                     const bool &flag9c); // 0x006F5040
    void CompletePlot(const ECBase::ECString &resref,
                      bool fireEvent); // 0x006F5380
    void SortCodexEntries();           // 0x006F5750
    void RemovePlotDestination(ECBase::ECString *tag,
                               ECBase::ECString *plotGuid); // 0x006F58E0
    void RegisterHandler_SetActiveQuestMessage();           // 0x006F5D20
    void CompletePlotGroup(const ECBase::ECString &groupName,
                           bool postEvent); // 0x006F5DA0
    void AddPlotDestination(ECBase::ECString *tag, ECBase::ECString *plotGuid,
                            bool refresh);        // 0x006F6130
    void WriteToSave(Gff4::BlockRef *saveStruct); // 0x006ED770
    void ReadFromSave(Gff4::BlockRef *save);      // 0x006F7290
    ECBase::ECString GetStoryPlotResRef();        // 0x0075BC10

    SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                         SmartData::IndexedPointerMemberLookup> plotList; // +0x58
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                         SmartData::IndexedPointerMemberLookup>
        completedPlots;                         // +0x74
    ECBase::ECDynArray<JournalEntry *> orphans; // +0x90
    SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                         SmartData::IndexedPointerMemberLookup> plotGroups; // +0xA0
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                         SmartData::IndexedPointerMemberLookup> codexGroups;           // +0xBC
    SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> activePlot;   // +0xD8
    SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> chanterBoard; // +0xE8
    SmartData::Attribute<bool, SmartData::NoMemberLookup> codexUpdated;                // +0xF8
    ECBase::ECDynArray<unsigned int> plotGiverIds;                                     // +0x108
    PlotDestinationMap plotDestinationMap;                                             // +0x118
    SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                         SmartData::IndexedPointerMemberLookup> plotGivers; // +0x150
    SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                         SmartData::IndexedPointerMemberLookup>
        plotDestinations; // +0x16C
    SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                         SmartData::IndexedPointerMemberLookup>
        conversations;          // +0x188
    LocString storyText;        // +0x1A4
    ECBase::ECString storyPlot; // +0x1CC
    int maxConversationRecords; // +0x1E8
};

typedef char Journal_off_plotGroups[offsetof(Journal, plotGroups) == 0xA0 ? 1 : -1];
typedef char Journal_off_plotDestinationMap[offsetof(Journal, plotDestinationMap) == 0x118 ? 1 : -1];
typedef char Journal_off_plotGivers[offsetof(Journal, plotGivers) == 0x150 ? 1 : -1];
typedef char Journal_off_storyText[offsetof(Journal, storyText) == 0x1A4 ? 1 : -1];
typedef char Journal_off_storyPlot[offsetof(Journal, storyPlot) == 0x1CC ? 1 : -1];
typedef char Journal_off_maxConversationRecords[offsetof(Journal, maxConversationRecords) == 0x1E8 ? 1 : -1];
typedef char Journal_size[sizeof(Journal) == 0x1EC ? 1 : -1];
