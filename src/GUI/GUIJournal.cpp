#include "GUI/GUIJournal.h"
#include "CClientExoApp.h"
#include "Journal.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIJournal::s_classInfo = {-1, 0};

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00707CB0
void GUI::GUIJournal::Close()
{
    GUIScene::Close();
    notificationCodex.Set(L"");
    notificationQuest.Set(L"");
    notificationContentID.Set(L"");
}

// FUNCTION: 0x00707DB0
void GUI::GUIJournal::GoToQuest(const ECBase::ECString &quest, bool completed)
{
    notificationQuest.Set(quest);
    notificationQuestIsCompleted.Set(completed);
    notificationCodex.Set(g_emptyString);
    notificationOpenPRCTab.Set(false);
    notificationContentID.Set(g_emptyString);
}

// FUNCTION: 0x00707E30
void GUI::GUIJournal::GoToCodex(const ECBase::ECString &codex)
{
    notificationQuest.Set(g_emptyString);
    notificationQuestIsCompleted.Set(false);
    notificationCodex.Set(codex);
    notificationOpenPRCTab.Set(false);
    notificationContentID.Set(g_emptyString);
}

// FUNCTION: 0x00707EA0
void GUI::GUIJournal::GoToJournalPRCTab(const ECBase::ECString &contentId)
{
    notificationQuest.Set(g_emptyString);
    notificationCodex.Set(g_emptyString);
    notificationQuestIsCompleted.Set(false);
    notificationOpenPRCTab.Set(true);
    notificationContentID.Set(contentId);
}

// FUNCTION: 0x00707F10
GUI::GUIJournal::~GUIJournal()
{
}

// FUNCTION: 0x00708050 [thunk]:GUI::GUIJournal::`vector deleting destructor'
// FUNCTION: 0x00708060 [thunk]:GUI::GUIJournal::`vector deleting destructor'
// FUNCTION: 0x00708070 [thunk]:GUI::GUIJournal::`vector deleting destructor'

// FUNCTION: 0x00708080 GUI::GUIJournal::GetClassInfo

// FUNCTION: 0x007080B0 GUI::GUIJournal::RegisterClass

// FUNCTION: 0x007080F0
GUI::GUIJournal::GUIJournal(const GUIJournal &other)
    : GUIScene(other), notificationQuest(other.notificationQuest), notificationQuestGroup(other.notificationQuestGroup),
      notificationQuestIsCompleted(other.notificationQuestIsCompleted), notificationCodex(other.notificationCodex),
      notificationCodexGroup(other.notificationCodexGroup), lastSelectedQuest(other.lastSelectedQuest),
      lastSelectedQuestGroup(other.lastSelectedQuestGroup),
      lastSelectedCompletedQuest(other.lastSelectedCompletedQuest),
      lastSelectedCompletedQuestGroup(other.lastSelectedCompletedQuestGroup),
      lastSelectedCodex(other.lastSelectedCodex), lastSelectedCodexGroup(other.lastSelectedCodexGroup),
      notificationOpenPRCTab(other.notificationOpenPRCTab), notificationContentID(other.notificationContentID)
{
}

// FUNCTION: 0x00708280
void GUI::GUIJournal::OnShow()
{
    Journal *journal = g_clientExoApp->GetJournal();
    if (journal != 0)
    {
        const ECBase::ECString *group = journal->GetPlotGroup(notificationQuest.GetValueAddress());
        *notificationQuestGroup.GetValueAddress() = *group;
        int codexGroup = journal->GetCodexGroup(notificationCodex.GetValueAddress());
        notificationCodexGroup.GetValueAddress()->IntToWide(codexGroup);
        group = journal->GetPlotGroup(lastSelectedQuest.GetValueAddress());
        *lastSelectedQuestGroup.GetValueAddress() = *group;
        group = journal->GetPlotGroup(lastSelectedCompletedQuest.GetValueAddress());
        *lastSelectedCompletedQuestGroup.GetValueAddress() = *group;
        codexGroup = journal->GetCodexGroup(lastSelectedCodex.GetValueAddress());
        *lastSelectedCodexGroup.GetValueAddress() = codexGroup;
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00708360
SmartData::SmartObject *GUI::GUIJournal::Clone()
{
    return new GUIJournal(*this);
}

// FUNCTION: 0x007083D0 GUI::GUIJournal::`scalar deleting destructor'

// FUNCTION: 0x007083F0
GUI::GUIJournal::GUIJournal()
    : GUIScene(L"Journal", L"journal", 3, 10, 0), notificationQuest(ECBase::ECString()),
      notificationQuestGroup(ECBase::ECString()), notificationQuestIsCompleted(false),
      notificationCodex(ECBase::ECString()), notificationCodexGroup(ECBase::ECString()),
      lastSelectedQuest(ECBase::ECString()), lastSelectedQuestGroup(ECBase::ECString()),
      lastSelectedCompletedQuest(ECBase::ECString()), lastSelectedCompletedQuestGroup(ECBase::ECString()),
      lastSelectedCodex(ECBase::ECString()), lastSelectedCodexGroup(0), notificationOpenPRCTab(false),
      notificationContentID(ECBase::ECString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIJournal", this);
    RegisterNamedMember(this, L"NotificationQuest", &notificationQuest);
    RegisterNamedMember(this, L"NotificationQuestGroup", &notificationQuestGroup);
    RegisterNamedMember(this, L"NotificationQuestIsCompleted", &notificationQuestIsCompleted);
    RegisterNamedMember(this, L"NotificationCodex", &notificationCodex);
    RegisterNamedMember(this, L"NotificationCodexGroup", &notificationCodexGroup);
    RegisterNamedMember(this, L"LastSelectedQuest", &lastSelectedQuest);
    RegisterNamedMember(this, L"LastSelectedQuestGroup", &lastSelectedQuestGroup);
    RegisterNamedMember(this, L"LastSelectedCompletedQuest", &lastSelectedCompletedQuest);
    RegisterNamedMember(this, L"LastSelectedCompletedQuestGroup", &lastSelectedCompletedQuestGroup);
    RegisterNamedMember(this, L"LastSelectedCodex", &lastSelectedCodex);
    RegisterNamedMember(this, L"LastSelectedCodexGroup", &lastSelectedCodexGroup);
    RegisterNamedMember(this, L"NotificationOpenPRCTab", &notificationOpenPRCTab);
    RegisterNamedMember(this, L"NotificationContentID", &notificationContentID);
}
