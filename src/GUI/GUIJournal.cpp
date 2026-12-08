#include "GUI/GUIJournal.h"
#include "CClientExoApp.h"
#include "Journal.h"
#include "SmartData/TokenManager.h"
#include <string.h>

Messages::ClassInfo GUI::GUIJournal::s_classInfo = {-1, 0};

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00707CB0
void GUI::GUIJournal::Close()
{
    GUIScene::Close();
    a120.Set(L"");
    a0c0.Set(L"");
    a258.Set(L"");
}

// FUNCTION: 0x00707DB0
void GUI::GUIJournal::GoToQuest(const ECBase::ECString &quest, unsigned char completed)
{
    a0c0.Set(quest);
    // The message supplies the serialized boolean as a byte.
    bool isCompleted;
    memcpy(&isCompleted, &completed, sizeof(isCompleted));
    b110.Set(isCompleted);
    a120.Set(g_emptyString);
    b248.Set(false);
    a258.Set(g_emptyString);
}

// FUNCTION: 0x00707E30
void GUI::GUIJournal::GoToCodex(const ECBase::ECString &codex)
{
    a0c0.Set(g_emptyString);
    b110.Set(false);
    a120.Set(codex);
    b248.Set(false);
    a258.Set(g_emptyString);
}

// FUNCTION: 0x00707EA0
void GUI::GUIJournal::GoToJournalPRCTab(const ECBase::ECString &contentId)
{
    a0c0.Set(g_emptyString);
    a120.Set(g_emptyString);
    b110.Set(false);
    b248.Set(true);
    a258.Set(contentId);
}

// FUNCTION: 0x00707F10
GUI::GUIJournal::~GUIJournal()
{
}

// FUNCTION: 0x00708080 GUI::GUIJournal::GetClassInfo

// The inherited return type is int. This override leaves EAX unspecified when
// already registered.
// FUNCTION: 0x007080B0 GUI::GUIJournal::RegisterClass

// FUNCTION: 0x007080F0
GUI::GUIJournal::GUIJournal(const GUIJournal &other)
    : GUIScene(other), a0c0(other.a0c0), a0e8(other.a0e8), b110(other.b110), a120(other.a120), a148(other.a148),
      a170(other.a170), a198(other.a198), a1c0(other.a1c0), a1e8(other.a1e8), a210(other.a210), a238(other.a238),
      b248(other.b248), a258(other.a258)
{
}

// FUNCTION: 0x00708280
void GUI::GUIJournal::OnShow()
{
    Journal *journal = g_clientExoApp->GetJournal();
    if (journal != 0)
    {
        const ECBase::ECString *group = journal->GetPlotGroup(a0c0.GetValueAddress());
        *a0e8.GetValueAddress() = *group;
        int codexGroup = journal->GetCodexGroup(a120.GetValueAddress());
        a148.GetValueAddress()->IntToWide(codexGroup);
        group = journal->GetPlotGroup(a170.GetValueAddress());
        *a198.GetValueAddress() = *group;
        group = journal->GetPlotGroup(a1c0.GetValueAddress());
        *a1e8.GetValueAddress() = *group;
        codexGroup = journal->GetCodexGroup(a210.GetValueAddress());
        *a238.GetValueAddress() = codexGroup;
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00708360
SmartData::SmartObject *GUI::GUIJournal::Clone()
{
    return new GUIJournal(*this);
}

// FUNCTION: 0x007083F0
GUI::GUIJournal::GUIJournal()
    : GUIScene(L"Journal", L"journal", 3, 10, 0), a0c0(ECBase::ECString()), a0e8(ECBase::ECString()), b110(false),
      a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()), a198(ECBase::ECString()),
      a1c0(ECBase::ECString()), a1e8(ECBase::ECString()), a210(ECBase::ECString()), a238(0), b248(false),
      a258(ECBase::ECString())
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUIJournal", this);
    RegisterNamedMember(this, L"NotificationQuest", &a0c0);
    RegisterNamedMember(this, L"NotificationQuestGroup", &a0e8);
    RegisterNamedMember(this, L"NotificationQuestIsCompleted", &b110);
    RegisterNamedMember(this, L"NotificationCodex", &a120);
    RegisterNamedMember(this, L"NotificationCodexGroup", &a148);
    RegisterNamedMember(this, L"LastSelectedQuest", &a170);
    RegisterNamedMember(this, L"LastSelectedQuestGroup", &a198);
    RegisterNamedMember(this, L"LastSelectedCompletedQuest", &a1c0);
    RegisterNamedMember(this, L"LastSelectedCompletedQuestGroup", &a1e8);
    RegisterNamedMember(this, L"LastSelectedCodex", &a210);
    RegisterNamedMember(this, L"LastSelectedCodexGroup", &a238);
    RegisterNamedMember(this, L"NotificationOpenPRCTab", &b248);
    RegisterNamedMember(this, L"NotificationContentID", &a258);
}
