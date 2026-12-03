// The original translation unit of the object 0x007EED30..0x007F2FF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// CConversation.cpp (named by the exe's .\CConversation.cpp log string): the original translation unit of the object
// 0x007EED30..0x007F2FF0 (tools/tu_map.py), functions in exe order (tools/tu_restore.py).

#include "Gff4/Block.h"
#include "Gff4/ListPtr.h"
#include "VC8StringOperations.h"
#include "ECBase/ECDynArray.h"

template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

template __declspec(noinline) void std::vector<unsigned int>::_Tidy() throw();

template <> __forceinline std::vector<unsigned int>::~vector()
{
    this->_Tidy();
}

template <> __forceinline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}

#include "Conversation.h"
#include "ConversationFile.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/GenericRef.h"
#include "Gff4/Field.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Gff4/ValueRef.h"
#include "Resources.h"
#include "CClientExoApp.h"
#include "CCPlayer.h"
#include "CCParty.h"
#include "CCModule.h"
#include "CCArea.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CAppearance.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "AnimBase.h"
#include "LookAt.h"
#include "MovementController.h"
#include "ObjectTimer.h"
#include "SEffectsHolder.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "PlotManager.h"
#include "CVirtualMachine.h"
#include "GameModeController.h"
#include "GameModeDialog.h"
#include "CAmbientDialogManager.h"
#include "SoundManager.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Stub.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include <intrin.h>
#include <vector>
#include <string>
#include <cstring>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

extern const unsigned int DAT_00AF046C;

template __declspec(noinline) void std::vector<Conversation::Participant>::push_back(
    const Conversation::Participant &value);

struct PlotGuidLocals
{
    int local20[4];
    int local10[4];
};

struct PlotScratch
{
    int first[4];
    int second[4];
};

struct PlotTemps
{
    int local20[4];
    int local10[4];
};

struct ConvTemps
{
    int a[4];
    int b[4];
};

inline void PushBackUnique(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    if (v.IndexOf(value) == -1)
        v.push_back(value);
}

__forceinline unsigned char ReadLineAmbientHelper(Conversation *dlg, int line)
{
    unsigned char defaultValue = 0;
    int out1[4], out2[4];
    Gff4::StructReader *reader = reinterpret_cast<Gff4::StructReader *>(dlg->GetLine(out1, line));
    void *field = reinterpret_cast<Gff4::TemplateView *>(reader->GetTemplateView(out2))
                      ->FindFieldById(Gff4::FieldId::ConversationLineAmbient);
    return reader->ReadByte(field, &defaultValue);
}

__forceinline int GetLocalIntHelper(ScriptVariableTable *sb, unsigned int index)
{
    int key[2] = {0, (int)index};
    return sb->ForScript_GetLocalInt((const ScriptVariableKey *)key);
}

__forceinline SmartData::Attribute<unsigned int, ObjectIDMemberLookup> *GetPartyLeader(CCParty *party)
{
    return &party->leader;
}

__forceinline bool ContainsUInt(ECBase::ECDynArray<unsigned int> &v, unsigned int value)
{
    return v.VectorContains(value);
}

static __forceinline void ReadCutStruct(const Gff4::GenericRef *value, Gff4::StructReader &reader)
{
    Gff4::GenericRef ref = {value->block, value->imageSize, value->a, static_cast<unsigned short>(value->typeIndex)};
    ref.GetStructReader(reinterpret_cast<unsigned int *>(&reader));
}

// The executable's Conversation::GetLine symbol takes the conversation image
// view as its receiver.
static __forceinline Gff4::StructReader *ReadConversationLine(ConversationFile *file, void *out, unsigned int line)
{
    return static_cast<Gff4::StructReader *>(reinterpret_cast<Conversation *>(file)->GetLine(out, line));
}

#include "ConversationLine.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "CutscenePlayer.h"

static __forceinline void FormatLineId(unsigned int id, ECBase::ECString &name)
{
    ECBase::ECString::Format(&name, L"StringID_%d.___", id);
}

// From src/Conversation/0x007EED30_Conversation_BeginOnce.cpp
// FUNCTION: 0x007EED30
bool Conversation::BeginOnce()
{
    bool result = true;
    if (!dialogueModeEntered && g_clientExoApp->player)
    {
        dialogueModeEntered = result;
        GameModeDialog *mode =
            static_cast<GameModeDialog *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_DIALOG]);
        result = mode->BeginConversation();
    }
    return result;
}

// From src/Conversation/0x007EED70_Conversation_LeaveDialogueMode.cpp
// FUNCTION: 0x007EED70
bool Conversation::LeaveDialogueMode(bool endConversation)
{
    if (endConversation)
    {
        GameModeDialog *m = (GameModeDialog *)(g_clientExoApp->gameModeController->modes[ScriptConst::GM_DIALOG]);
        m->EndConversation(this);
        return true;
    }
    if (dialogueModeEntered)
    {
        GameModeDialog *m = (GameModeDialog *)(g_clientExoApp->gameModeController->modes[ScriptConst::GM_DIALOG]);
        m->AbortConversation();
        dialogueModeEntered = false;
    }
    return true;
}

// From src/Conversation/0x007EEDC0_Conversation_RunAction.cpp
// FUNCTION: 0x007EEDC0
bool Conversation::RunAction(const wchar_t *script, int scriptParameter, const wchar_t *plotGuid, int plotFlag,
                             unsigned char plotValue)
{
    g_clientExoApp->conversationParameter = scriptParameter;
    unsigned char amb = ambient;
    g_clientExoApp->conversationAmbient = amb;
    bool result = true;
    if (*script != L'\0')
    {
        result =
            (g_pVirtualMachine->RunScript(
                 const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(script)), ownerId, 1, -1) != 0) &
            1;
    }
    if (*plotGuid != L'\0')
    {
        CCPlayer *player = g_clientExoApp->player;
        if (player != 0)
        {
            CCParty *party = player->party;
            if (party != 0)
            {
                PlotManager *pm = party->plotManager;
                if (pm != 0)
                {
                    pm->SetPlotFlag(const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(plotGuid)),
                                    plotFlag, plotValue != 0, true, ownerId);
                    return result;
                }
            }
        }
        return false;
    }
    return result;
}

// From src/Conversation/0x007EEF90_ConversationFile_EndPlotGuid.cpp
// FUNCTION: 0x007EEF90
const wchar_t *ConversationFile::EndPlotGuid()
{
    Gff4::StructReader root;
    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    Gff4::TemplateView tv;
    Gff4::Field *fd = static_cast<Gff4::Field *>(
        reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(&tv))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0)
    {
        const wchar_t *def = L"";
        void *fd2 = reinterpret_cast<Gff4::TemplateView *>(sub.GetTemplateView(&tv))->FindFieldById(0x300c);
        return static_cast<const wchar_t *>(sub.ReadStringPtr(fd2, &def));
    }
    return L"";
}

// From src/Conversation/0x007EF010_ConversationFile_EndScript.cpp
// FUNCTION: 0x007EF010
const wchar_t *ConversationFile::EndScript()
{
    Gff4::TemplateView local10;
    Gff4::StructReader local20;
    unsigned int local34;

    ((Gff4::ImageView *)this)->GetRootStructReader(&local20);
    Gff4::Field *field =
        (Gff4::Field *)((Gff4::TemplateView *)local20.GetTemplateView(&local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0)
    {
        local34 = 0;
        void *field2 = ((Gff4::TemplateView *)local30.GetTemplateView(&local10))->FindFieldById(0x300f);
        return (const wchar_t *)local30.ReadStringPtr(field2, &local34);
    }
    return L"";
}

// From src/Conversation/0x007EF090_Conversation_PlotConditionHolds.cpp
// FUNCTION: 0x007EF090
bool Conversation::PlotConditionHolds(void *plotGuid, int flag, bool expected)
{
    if (((int *)plotGuid)[5] == 0)
    {
        return true;
    }
    bool bVar3 = false;
    CCPlayer *pCVar1 = g_clientExoApp->player;
    if (pCVar1 != 0 && pCVar1->party != 0 && pCVar1->party->plotManager != 0)
    {
        bool r = pCVar1->party->plotManager->GetPlotFlag(plotGuid, flag, 1, ownerId);
        bVar3 = ((r ? true : false) == expected);
    }
    return bVar3;
}

// From src/Conversation/0x007EF150_Conversation_HasConvHeader.cpp
// FUNCTION: 0x007EF150
int Conversation::HasConvHeader()
{
    Gff4::ImageView *image = reinterpret_cast<Gff4::ImageView *>(this);
    const unsigned int *words = static_cast<const unsigned int *>(image->data);
    if (words != 0 && image->size > 0x1c && words[0] == 0x20464647 && words[1] == 0x302e3456 &&
        words[3] == 0x564e4f43 && words[4] == 0x312e3056)
        return 1;
    return 0;
}

// From src/Conversation/0x007EF190_ConversationFile_EndPlotFlag.cpp
// FUNCTION: 0x007EF190
int ConversationFile::EndPlotFlag()
{
    Gff4::StructReader root;
    ((Gff4::ImageView *)this)->GetRootStructReader(&root);
    Gff4::TemplateView tv;
    Gff4::Field *fd = root.GetTemplateView(&tv)->FindFieldById(0x2ee3);
    Gff4::StructReader sub = root.GetStructField(fd);
    if (sub.dataPtr != 0)
    {
        unsigned int val = 0;
        unsigned int *fd2 = (unsigned int *)sub.GetTemplateView(&tv)->FindFieldById(0x300d);
        return sub.ReadDword(fd2, &val);
    }
    return 0;
}

// From src/Conversation/0x007EF210_ConversationFile_EndPlotTest.cpp
// FUNCTION: 0x007EF210
bool ConversationFile::EndPlotTest()
{
    Gff4::TemplateView local10;
    unsigned char local31;
    Gff4::StructReader local20;

    ((Gff4::ImageView *)this)->GetRootStructReader(&local20);
    Gff4::Field *field =
        (Gff4::Field *)((Gff4::TemplateView *)local20.GetTemplateView(&local10))->FindFieldById(0x2ee3);
    Gff4::StructReader local30 = local20.GetStructField(field);
    if (local30.dataPtr != 0)
    {
        local31 = 1;
        void *field2 = ((Gff4::TemplateView *)local30.GetTemplateView(&local10))->FindFieldById(0x300e);
        unsigned char value = local30.ReadByte(field2, &local31);
        return reinterpret_cast<const bool &>(value);
    }
    return true;
}

// From src/Conversation/0x007EF290_ConversationFile_EndScriptParameter.cpp
// FUNCTION: 0x007EF290
int ConversationFile::EndScriptParameter()
{
    Gff4::StructReader root;
    Gff4::TemplateView tvBuf;
    unsigned int value;

    ((Gff4::ImageView *)this)->GetRootStructReader(&root);
    Gff4::Field *field = static_cast<Gff4::Field *>(
        reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(&tvBuf))->FindFieldById(0x2ee3));
    Gff4::StructReader sub = root.GetStructField(field);
    if (sub.dataPtr != 0)
    {
        value = 0;
        unsigned int *field2 = reinterpret_cast<unsigned int *>(
            reinterpret_cast<Gff4::TemplateView *>(sub.GetTemplateView(&tvBuf))->FindFieldById(0x3010));
        return sub.ReadDword(field2, &value);
    }
    return 0;
}

// From src/Conversation/0x007EF310_Conversation_Open.cpp
// FUNCTION: 0x007EF310
unsigned char Conversation::Open(unsigned int ownerId, unsigned int otherId, void *dlgName)
{
    if (((ECBase::ECString *)dlgName)->empty())
        return false;
    this->ownerId = ownerId;
    passedLineCount = 0;
    this->otherId = otherId;
    name = *(ECBase::ECString *)dlgName;
    if (reinterpret_cast<ECBase::ECString *>(this)->Find(L".dlg", 0) < 0)
        name.append(L".dlg");
    resourceHandle = Resources::Find(name, DAT_00AF046C);
    if (resourceHandle.resource != 0)
    {
        unsigned int uVar2 = resourceHandle.Size();
        void **d = &dlgImage.data;
        d[0] = resourceHandle.Data();
        d[1] = (void *)uVar2;
        return reinterpret_cast<Conversation *>(d)->HasConvHeader();
    }
    return false;
}

// From src/Conversation/0x007EF400_Conversation_FindParticipant.cpp
// FUNCTION: 0x007EF400
void *Conversation::FindParticipant(int participantId)
{
    for (unsigned int i = 0; i < participants.size(); ++i)
    {
        if (participants[i].objectId == (unsigned int)participantId)
            return &participants[i];
    }
    return 0;
}

// From src/Conversation/0x007EF4C0_Conversation_GetStartingListCount.cpp
// FUNCTION: 0x007EF4C0
unsigned int Conversation::GetStartingListCount()
{
    int list[2];
    Gff4::StructReader root;
    Gff4::TemplateView tmp;
    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    void *field =
        ((Gff4::TemplateView *)root.GetTemplateView(&tmp))->FindFieldById(Gff4::FieldId::ConversationStartingList);
    root.MakeListReader(list, field);
    if (list[0] != 0 && list[1] != -1)
    {
        return *(unsigned int *)(list[1] + list[0]);
    }
    return 0;
}

// From src/Conversation/0x007EF520_Conversation_GetLineText.cpp
// FUNCTION: 0x007EF520
LocString Conversation::GetLineText(unsigned int line)
{
    int buf[4];
    return reinterpret_cast<Gff4::StructReader *>(GetLine(buf, line))
        ->GetLocalisedString(Gff4::FieldId::ConversationLineText, LocString());
}

// FUNCTION: 0x007EF5B0
unsigned int ConversationFile::LineChildCount(unsigned int line)
{
    struct
    {
        const char *data;
        unsigned int offset;
    } list;
    Gff4::TemplateView local10;
    int local20[4];

    Gff4::StructReader *reader = ReadConversationLine(this, local20, line);
    void *fd = ((Gff4::TemplateView *)reader->GetTemplateView(&local10))->FindFieldById(0x3070);
    reader->MakeListReader(&list, fd);
    unsigned int offset = list.offset;
    unsigned int data = reinterpret_cast<unsigned int>(list.data);
    if (data != 0 && offset != 0xffffffff)
        return *reinterpret_cast<const unsigned int *>(data + offset);
    return 0;
}

// FUNCTION: 0x007EF610
const unsigned int *ConversationFile::LineChildren(unsigned int line)
{
    int lineOut[4];
    Gff4::StructReader *reader = ReadConversationLine(this, lineOut, line);
    Gff4::TemplateView tvOut;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&tvOut))->FindFieldById(0x3070);
    // MakeListReader writes the data address and byte offset into two words.
    unsigned int list[2];
    reader->MakeListReader(list, field);
    return reinterpret_cast<const unsigned int *>(list[1] + 4 + list[0]);
}

// From src/Conversation/0x007EF660_Conversation_IsLineAmbient.cpp
// FUNCTION: 0x007EF660
bool Conversation::IsLineAmbient(unsigned int line)
{
    unsigned char flag = 0;
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(local20, line));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local10))
                      ->FindFieldById(Gff4::FieldId::ConversationLineAmbient);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}

// FUNCTION: 0x007EF6B0
const wchar_t *ConversationFile::LineCondPlotGuid(unsigned int line)
{
    struct Bufs
    {
        unsigned int lineOut[4];
        unsigned int tv[4];
    };
    Bufs b;
    Gff4::StructReader *sr = ReadConversationLine(this, b.lineOut, line);
    void *fd = ((Gff4::TemplateView *)sr->GetTemplateView(b.tv))->FindFieldById(0x2fb0);
    Gff4::StructReader sub = sr->GetStructField((Gff4::Field *)fd);
    if (sub.dataPtr != 0)
    {
        wchar_t *def = (wchar_t *)L"";
        void *fd2 = ((Gff4::TemplateView *)sub.GetTemplateView(b.tv))->FindFieldById(0x300c);
        return (const wchar_t *)sub.ReadStringPtr(fd2, &def);
    }
    return L"";
}

// FUNCTION: 0x007EF740
int ConversationFile::LineCondPlotFlag(unsigned int line)
{
    Gff4::StructReader lineRd;
    Gff4::StructReader *r = ReadConversationLine(this, &lineRd, line);
    void *fd;
    {
        Gff4::TemplateView tv1;
        fd = ((Gff4::TemplateView *)r->GetTemplateView(&tv1))->FindFieldById(0x2fb0);
    }
    Gff4::StructReader cond = r->GetStructField((Gff4::Field *)fd);
    if (cond.dataPtr != 0)
    {
        line = 0;
        Gff4::TemplateView tv2;
        void *fd2 = ((Gff4::TemplateView *)cond.GetTemplateView(&tv2))->FindFieldById(0x300d);
        return cond.ReadDword((unsigned int *)fd2, &line);
    }
    return 0;
}

// FUNCTION: 0x007EF7D0
unsigned char ConversationFile::LineCondPlotTest(unsigned int line)
{
    struct
    {
        Gff4::StructReader local20;
        int local10[4];
    } f;
    Gff4::StructReader *sr = ReadConversationLine(this, &f.local20, line);
    Gff4::Field *fd = (Gff4::Field *)((Gff4::TemplateView *)sr->GetTemplateView(f.local10))->FindFieldById(0x2fb0);
    Gff4::StructReader local30 = sr->GetStructField(fd);
    if (local30.dataPtr != 0)
    {
        *(unsigned char *)&line = 1;
        void *fd2 = ((Gff4::TemplateView *)local30.GetTemplateView(f.local10))->FindFieldById(0x300e);
        return local30.ReadByte(fd2, (unsigned char *)&line);
    }
    return true;
}

// From src/Conversation/0x007EF850_Conversation_GetLineConditionScript.cpp
// FUNCTION: 0x007EF850
void *Conversation::GetLineConditionScript(unsigned int line)
{
    struct
    {
        Gff4::StructReader lineOut;
        int view[4];
    } tmp;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(&tmp.lineOut, line));
    Gff4::Field *field = reader->GetTemplateView(tmp.view)->FindFieldById(Gff4::FieldId::ConversationLineCond);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0)
    {
        line = (unsigned int)L"";
        void *field2 = local30.GetTemplateView(tmp.view)->FindFieldById(Gff4::FieldId::ConversationScript);
        return local30.ReadStringPtr(field2, &line);
    }
    return L"";
}

// From
// src/Conversation/0x007EF8E0_Conversation_GetLineConditionScriptParameter.cpp
// FUNCTION: 0x007EF8E0
int Conversation::GetLineConditionScriptParameter(unsigned int line)
{
    Gff4::StructReader local20;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(&local20, line));
    Gff4::Field *field;
    {
        Gff4::StructReader local10;
        field = reader->GetTemplateView(&local10)->FindFieldById(Gff4::FieldId::ConversationLineCond);
    }
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0)
    {
        line = 0;
        Gff4::StructReader local10b;
        Gff4::Field *field2 =
            local30.GetTemplateView(&local10b)->FindFieldById(Gff4::FieldId::ConversationScriptParameter);
        return local30.ReadDword((unsigned int *)field2, &line);
    }
    return 0;
}

// From src/Conversation/0x007EF970_Conversation_GetLineActionPlotGuid.cpp
// FUNCTION: 0x007EF970
void *Conversation::GetLineActionPlotGuid(unsigned int line)
{
    PlotGuidLocals l;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(l.local20, line));
    Gff4::Field *field = (Gff4::Field *)((Gff4::TemplateView *)reader->GetTemplateView(l.local10))
                             ->FindFieldById(Gff4::FieldId::ConversationLineAction);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0)
    {
        void *defaultValue = L"";
        field = (Gff4::Field *)((Gff4::TemplateView *)local30.GetTemplateView(l.local10))
                    ->FindFieldById(Gff4::FieldId::ConversationPlotGuid);
        return local30.ReadStringPtr(field, &defaultValue);
    }
    return L"";
}

// From src/Conversation/0x007EFA00_Conversation_GetLineActionPlotFlag.cpp
// FUNCTION: 0x007EFA00
int Conversation::GetLineActionPlotFlag(unsigned int line)
{
    PlotScratch s;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(s.first, line));
    void *field = reinterpret_cast<Gff4::TemplateView *>(reader->GetTemplateView(s.second))
                      ->FindFieldById(Gff4::FieldId::ConversationLineAction);
    Gff4::StructReader local30 = reader->GetStructField(static_cast<Gff4::Field *>(field));
    if (local30.dataPtr != 0)
    {
        line = 0;
        field = reinterpret_cast<Gff4::TemplateView *>(local30.GetTemplateView(s.second))
                    ->FindFieldById(Gff4::FieldId::ConversationPlotFlag);
        return local30.ReadDword(static_cast<unsigned int *>(field), &line);
    }
    return 0;
}

// From src/Conversation/0x007EFA90_Conversation_GetLineActionPlotTest.cpp
// FUNCTION: 0x007EFA90
unsigned char Conversation::GetLineActionPlotTest(unsigned int line)
{
    PlotTemps t;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(t.local20, line));
    Gff4::Field *field = (Gff4::Field *)((Gff4::TemplateView *)reader->GetTemplateView(t.local10))
                             ->FindFieldById(Gff4::FieldId::ConversationLineAction);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0)
    {
        unsigned char flag = 1;
        field = (Gff4::Field *)((Gff4::TemplateView *)local30.GetTemplateView(t.local10))
                    ->FindFieldById(Gff4::FieldId::ConversationPlotTest);
        return local30.ReadByte(field, &flag);
    }
    return 1;
}

// From src/Conversation/0x007EFB10_Conversation_GetLineActionScript.cpp
// FUNCTION: 0x007EFB10
void *Conversation::GetLineActionScript(unsigned int line)
{
    ConvTemps t;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(t.a, line));
    Gff4::Field *field = (Gff4::Field *)((Gff4::TemplateView *)reader->GetTemplateView(t.b))
                             ->FindFieldById(Gff4::FieldId::ConversationLineAction);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0)
    {
        void *defaultValue = L"";
        void *field2 =
            ((Gff4::TemplateView *)local30.GetTemplateView(t.b))->FindFieldById(Gff4::FieldId::ConversationScript);
        return local30.ReadStringPtr(field2, &defaultValue);
    }
    return L"";
}

// From
// src/Conversation/0x007EFBA0_Conversation_GetLineActionScriptParameter.cpp
// FUNCTION: 0x007EFBA0
int Conversation::GetLineActionScriptParameter(unsigned int line)
{
    int locals[8];
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(&locals[0], line));
    Gff4::Field *field = reader->GetTemplateView(&locals[4])->FindFieldById(Gff4::FieldId::ConversationLineAction);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0)
    {
        line = 0;
        Gff4::Field *field2 =
            local30.GetTemplateView(&locals[4])->FindFieldById(Gff4::FieldId::ConversationScriptParameter);
        return local30.ReadDword((unsigned int *)field2, &line);
    }
    return 0;
}

// From src/Conversation/0x007EFC30_Conversation_LineHasCut.cpp
// FUNCTION: 0x007EFC30
bool Conversation::LineHasCut(int line)
{
    int local20[4];
    int local10[4];
    void *v = reinterpret_cast<Gff4::StructReader *>(GetLine(local10, line))
                  ->GetValueRefById(local20, Gff4::FieldId::ConversationLineCut);
    return ((Gff4::ValueRef *)v)->offset != -1;
}

// From src/Conversation/0x007EFC70_Conversation_IsLineSkip.cpp
// FUNCTION: 0x007EFC70
bool Conversation::IsLineSkip(int line)
{
    unsigned char local21 = 0;
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *sr = (Gff4::StructReader *)(GetLine(local20, line));
    void *field =
        ((Gff4::TemplateView *)sr->GetTemplateView(&local10))->FindFieldById(Gff4::FieldId::ConversationLineSkip);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}

// FUNCTION: 0x007EFCC0
void Conversation::GetLineCut(void *out, unsigned int line)
{
    struct Bufs
    {
        int valueOut[4];
        int lineOut[4];
    } b;
    Gff4::StructReader sr;
    int *lineOut = b.lineOut;
    int *valueOut = b.valueOut;
    const Gff4::GenericRef *value =
        static_cast<Gff4::GenericRef *>(static_cast<Gff4::StructReader *>(GetLine(lineOut, line))
                                            ->GetValueRefById(valueOut, Gff4::FieldId::ConversationLineCut));
    ReadCutStruct(value, sr);
    if (sr.dataPtr != 0)
    {
        Gff4::TemplateView *tv = (Gff4::TemplateView *)sr.GetTemplateView(lineOut);
        if (tv->GetLabel() == 0x20545543)
        {
            *(void **)out = sr.image;
            *((unsigned int *)out + 1) = sr.imageSize;
            *((unsigned int *)out + 2) = sr.typeIndex;
            *((void **)((char *)out + 0xc)) = sr.dataPtr;
            return;
        }
    }
    *((unsigned int *)out + 2) = 0;
    *(unsigned int *)out = 0;
    *((unsigned int *)out + 1) = 0;
    *((unsigned int *)out + 3) = 0;
}

// FUNCTION: 0x007EFD80
void *Conversation::GetLineCutResRef(unsigned int line)
{
    Gff4::StructReader sr;
    struct
    {
        int local20[4];
        Gff4::StructReader lineReader;
    } bufs;
    Gff4::StructReader &lineReader = bufs.lineReader;
    const Gff4::GenericRef *value =
        static_cast<Gff4::GenericRef *>(static_cast<Gff4::StructReader *>(GetLine(&lineReader, line))
                                            ->GetValueRefById(&bufs.local20, Gff4::FieldId::ConversationLineCut));
    ReadCutStruct(value, sr);
    if (sr.dataPtr != 0)
    {
        Gff4::TemplateView *tv = (Gff4::TemplateView *)sr.GetTemplateView(&lineReader);
        if (tv->GetLabel() == 0x52545543)
        {
            line = (unsigned int)L"";
            void *field = ((Gff4::TemplateView *)sr.GetTemplateView(&lineReader))
                              ->FindFieldById(Gff4::FieldId::ConversationLineCutResRef);
            return sr.ReadStringPtr(field, &line);
        }
    }
    return L"";
}

// From
// src/Conversation/0x007EFE40_Conversation_GetLineStageAtCurrentLocation.cpp
// FUNCTION: 0x007EFE40
bool Conversation::GetLineStageAtCurrentLocation(unsigned int line)
{
    unsigned char local21 = 0;
    int local20[4];
    Gff4::StructReader *sr = (Gff4::StructReader *)(GetLine(local20, line));
    Gff4::TemplateView local10;
    void *field = ((Gff4::TemplateView *)sr->GetTemplateView(&local10))
                      ->FindFieldById(Gff4::FieldId::ConversationStageAtCurrentLocation);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}

// From src/Conversation/0x007EFE90_Conversation_GetLineActiveCount.cpp
// FUNCTION: 0x007EFE90
unsigned int Conversation::GetLineActiveCount(unsigned int line)
{
    int local20[4];
    Gff4::TemplateView local10;
    void *list[4];
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(local20, line));
    void *field =
        ((Gff4::TemplateView *)reader->GetTemplateView(&local10))->FindFieldById(Gff4::FieldId::ConversationLineActive);
    reader->ReadList(list, field);
    if (list[0] != 0)
    {
        return *(unsigned int *)list[0];
    }
    return 0;
}

// From src/Conversation/0x007EFEF0_Conversation_GetLineActiveKeyTag.cpp
// FUNCTION: 0x007EFEF0
void *Conversation::GetLineActiveKeyTag(unsigned int line, unsigned int index)
{
    void *defaultValue = L"";
    int local40[4];
    Gff4::TemplateView local30;
    int local50[4];
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(local40, line));
    void *field =
        ((Gff4::TemplateView *)reader->GetTemplateView(&local30))->FindFieldById(Gff4::FieldId::ConversationLineActive);
    reader->ReadList(local50, field);
    typedef Gff4::StructReader *(Gff4::ListReader::*GetStructElementOut)(void *, unsigned int);
    Gff4::StructReader *elem =
        (reinterpret_cast<Gff4::ListReader *>(local50)->*reinterpret_cast<GetStructElementOut>(
                                                             &Gff4::ListReader::GetStructElement))(local20, index);
    void *field2 =
        ((Gff4::TemplateView *)elem->GetTemplateView(&local10))->FindFieldById(Gff4::FieldId::ConversationKeyTag);
    return elem->ReadStringPtr(field2, &defaultValue);
}

// From src/Conversation/0x007EFF80_Conversation_GetLineActiveValueTag.cpp
// FUNCTION: 0x007EFF80
int Conversation::GetLineActiveValueTag(unsigned int line, unsigned int index)
{
    unsigned int value = 0;
    int list[4];
    int local40[4];
    Gff4::TemplateView local30;
    Gff4::TemplateView local10;
    Gff4::StructReader *reader = (Gff4::StructReader *)(GetLine(local40, line));
    void *field =
        ((Gff4::TemplateView *)reader->GetTemplateView(&local30))->FindFieldById(Gff4::FieldId::ConversationLineActive);
    reader->ReadList(list, field);
    Gff4::StructReader *elem =
        (Gff4::StructReader *)&(const Gff4::StructReader &)((Gff4::ListReader *)list)->GetStructElement(index);
    void *field2 =
        ((Gff4::TemplateView *)elem->GetTemplateView(&local10))->FindFieldById(Gff4::FieldId::ConversationValueTag);
    return elem->ReadDword((unsigned int *)field2, &value);
}

// From src/Conversation/0x007F0010_Conversation_GetLineCount.cpp
// FUNCTION: 0x007F0010
int Conversation::GetLineCount()
{
    Gff4::StructReader root;
    int tmp[3];
    reinterpret_cast<Gff4::ImageView *>(reinterpret_cast<char *>(this) + 0x20)->GetRootStructReader(&root);
    int *p = (int *)root.GetListPtrById(tmp, Gff4::FieldId::ConversationLineList);
    if (*p != 0)
    {
        return *(int *)*p;
    }
    return 0;
}

// FUNCTION: 0x007F0050
int ConversationLine::GetAnimation(unsigned int index)
{
    Conversation *dlgData = (Conversation *)((char *)this + 0x20);
    unsigned int value = 0;
    int line[4];
    Gff4::TemplateView view;
    Gff4::StructReader *reader = (Gff4::StructReader *)dlgData->GetLine(line, index);
    Gff4::Field *field = reader->GetTemplateView(&view)->FindFieldById(0x2fb5);
    return reader->ReadDword((unsigned int *)field, &value);
}

// FUNCTION: 0x007F00A0
bool ConversationLine::GetRevertAnim(unsigned int param_2)
{
    Conversation *dlgData = (Conversation *)((char *)this + 0x20);
    unsigned char local_21 = 0;
    int local_20[4];
    Gff4::TemplateView local_10;
    Gff4::StructReader *reader = (Gff4::StructReader *)dlgData->GetLine(local_20, param_2);
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local_10))->FindFieldById(0x2fb9);
    unsigned char v = reader->ReadByte(field, &local_21);
    return v != 0;
}

// From src/Conversation/0x007F00F0_Conversation_GetLineLocString.cpp
// FUNCTION: 0x007F00F0
LocString Conversation::GetLineLocString(unsigned int line)
{
    return reinterpret_cast<Conversation *>(reinterpret_cast<char *>(this) + 0x20)->GetLineText(line);
}

// From src/Conversation/0x007F0120_Conversation_GetLineIcon.cpp
// FUNCTION: 0x007F0120
int Conversation::GetLineIcon(int lineIndex)
{
    unsigned int value = 0;
    int lineBuf[4];
    Gff4::TemplateView viewBuf;
    Gff4::StructReader *line =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(lineBuf, lineIndex));
    void *field = reinterpret_cast<Gff4::TemplateView *>(line->GetTemplateView(&viewBuf))
                      ->FindFieldById(Gff4::FieldId::ConversationLineIcon);
    return line->ReadDword(static_cast<unsigned int *>(field), &value);
}

// From src/Conversation/0x007F0170_Conversation_GetLineStageName.cpp
// FUNCTION: 0x007F0170
void *Conversation::GetLineStageName(int lineIndex)
{
    void *defaultValue = L"";
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *line =
        (Gff4::StructReader *)(((Conversation *)((char *)this + 0x20))->GetLine(local20, lineIndex));
    void *field =
        ((Gff4::TemplateView *)line->GetTemplateView(&local10))->FindFieldById(Gff4::FieldId::ConversationStageName);
    return line->ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x007F01C0_Conversation_GetLineSlideShowTexture.cpp
// FUNCTION: 0x007F01C0
void *Conversation::GetLineSlideShowTexture(int lineIndex)
{
    void *defaultValue = L"";
    Gff4::TemplateView local20;
    int local10[4];
    Gff4::StructReader *r =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local10, lineIndex));
    unsigned int fieldId = Gff4::FieldId::ConversationLineSlideShowTexture;
    void *field = ((Gff4::TemplateView *)r->GetTemplateView(&local20))->FindFieldById(fieldId);
    return r->ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x007F0210_Conversation_LineSpeaker.cpp
// FUNCTION: 0x007F0210
unsigned int Conversation::LineSpeaker(unsigned int lineIndex)
{
    int local48[4];
    Gff4::TemplateView local38;
    void *defaultValue = L"";
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local48, lineIndex));
    void *field = reinterpret_cast<Gff4::TemplateView *>(reader->GetTemplateView(&local38))
                      ->FindFieldById(Gff4::FieldId::ConversationLineSpeaker);
    const wchar_t *s = (const wchar_t *)reader->ReadStringPtr(field, &defaultValue);
    typedef int(__cdecl * ResolveObjectTagRefFn)(const ECBase::ECString &, int, int, int, unsigned char *);
    unsigned int result;
    {
        result = (unsigned int)reinterpret_cast<ResolveObjectTagRefFn>(&Conversation::ResolveObjectTag)(
            static_cast<const ECBase::ECString &>(s), ownerId, 0, 0, 0);
    }
    if (result == 0xffffffff)
        return ownerId;
    return result;
}

// From src/Conversation/0x007F02F0_Conversation_LineListener.cpp
// FUNCTION: 0x007F02F0
unsigned int Conversation::LineListener(unsigned int index)
{
    void *defaultValue = L"";
    int local48[4];
    Gff4::TemplateView local38;
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local48, index));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local38))
                      ->FindFieldById(Gff4::FieldId::ConversationLineListener);
    const wchar_t *s = (const wchar_t *)reader->ReadStringPtr(field, &defaultValue);
    typedef int(__cdecl * ResolveObjectTagRefFn)(const ECBase::ECString &, int, int, int, unsigned char *);
    unsigned int r;
    {
        r = (unsigned int)reinterpret_cast<ResolveObjectTagRefFn>(&Conversation::ResolveObjectTag)(
            static_cast<const ECBase::ECString &>(s), ownerId, 0, 0, 0);
    }
    if (r == 0xffffffff)
    {
        return otherId;
    }
    return r;
}

// From src/Conversation/0x007F03D0_Conversation_GetLineSpeakerTag.cpp
// FUNCTION: 0x007F03D0
void *Conversation::GetLineSpeakerTag(int lineIndex)
{
    void *defaultValue = L"";
    int tmp1[4];
    Gff4::TemplateView tmp2;
    Gff4::StructReader *line =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(tmp1, lineIndex));
    void *field =
        ((Gff4::TemplateView *)line->GetTemplateView(&tmp2))->FindFieldById(Gff4::FieldId::ConversationLineSpeaker);
    return line->ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x007F0420_Conversation_RunLineConditionScript.cpp
// FUNCTION: 0x007F0420
bool Conversation::RunLineConditionScript(int line)
{
    Conversation *dlg = reinterpret_cast<Conversation *>(&dlgImage.data);
    int retValue;
    int retType;
    ECBase::ECString script((const wchar_t *)dlg->GetLineConditionScript(line));
    bool result = false;
    g_clientExoApp->conversationParameter = dlg->GetLineConditionScriptParameter(line);
    bool ambient = ReadLineAmbientHelper(dlg, line) != 0;
    g_clientExoApp->conversationAmbient = ambient;
    if (script.size() == 0)
    {
        return true;
    }
    ECBase::ECString *sp = &script;
    int ret = g_pVirtualMachine->RunScript(sp, ownerId, 1, -1);
    if (ret == 1)
    {
        if (g_pVirtualMachine->GetReturnInteger(&retType, &retValue) != 0 && retType == Scripting::ScriptType::Int)
        {
            result = retValue != 0;
        }
    }
    return result;
}

// From src/Conversation/0x007F0560_Conversation_RunLineAction.cpp
// FUNCTION: 0x007F0560
bool Conversation::RunLineAction(int line)
{
    Conversation *d = reinterpret_cast<Conversation *>(reinterpret_cast<char *>(this) + 0x20);
    return RunAction((const wchar_t *)d->GetLineActionScript(line), d->GetLineActionScriptParameter(line),
                     (const wchar_t *)d->GetLineActionPlotGuid(line), d->GetLineActionPlotFlag(line),
                     d->GetLineActionPlotTest(line));
}

// From src/Conversation/0x007F05B0_Conversation_WasLineUsedThisConversation.cpp
// FUNCTION: 0x007F05B0
bool Conversation::WasLineUsedThisConversation(int line)
{
    unsigned int value = 0;
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local20, line));
    void *field = reinterpret_cast<Gff4::TemplateView *>(reader->GetTemplateView(&local10))
                      ->FindFieldById(Gff4::FieldId::ConversationLineVisibility);
    if (reader->ReadDword(static_cast<unsigned int *>(field), &value) == 1)
    {
        return usedLines.VectorContains((unsigned int &)line);
    }
    return false;
}

// From src/Conversation/0x007F0620_Conversation_ApplyLineActiveSwitches.cpp
// FUNCTION: 0x007F0620
void Conversation::ApplyLineActiveSwitches(int line, int phase)
{
    enum
    {
        ActivateOnStart = 1,
        ActivateOnEnd,
        DeactivateOnStart,
        DeactivateOnEnd
    };
    Conversation *dlg = reinterpret_cast<Conversation *>(&dlgImage.data);
    unsigned int count = dlg->GetLineActiveCount(line);
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            unsigned int id;
            const ECBase::ECString &key = ECBase::ECString((const wchar_t *)dlg->GetLineActiveKeyTag(line, index));
            typedef int(__cdecl * ResolveObjectTagRefFn)(const ECBase::ECString &, int, int, int, unsigned char *);
            id = (unsigned int)reinterpret_cast<ResolveObjectTagRefFn>(&Conversation::ResolveObjectTag)(
                static_cast<const ECBase::ECString &>(key.c_str()), this->ownerId, 1, 0, 0);
            if (id != 0xffffffff)
            {
                CCCreature *creature = g_clientExoApp->GetCreatureById(id);
                if (creature != 0)
                {
                    int value = dlg->GetLineActiveValueTag(line, index);
                    bool enable = false;
                    if (phase == 0 ? ((value == ActivateOnStart && (enable = true)) ||
                                      (value == DeactivateOnStart && (_ReadWriteBarrier(), true)))
                                   : (phase == 1 && ((value == ActivateOnEnd && (enable = true)) ||
                                                     (value == DeactivateOnEnd && (_ReadWriteBarrier(), true)))))
                    {
                        if (enable)
                            creature->SetActive(1);
                        else
                            creature->SetActive(0);
                    }
                }
            }
        } while (++index < count);
    }
}

// From src/Conversation/0x007F0770_Conversation_MarkParticipantForRemoval.cpp
// FUNCTION: 0x007F0770
void Conversation::MarkParticipantForRemoval(unsigned int objectId)
{
    void *p = FindParticipant(objectId);
    if (p != 0)
    {
        *((char *)p + 5) = 1;
    }
}

// From src/Conversation/0x007F0790_Conversation_ReleaseParticipant.cpp
// FUNCTION: 0x007F0790
bool Conversation::ReleaseParticipant(unsigned int objectId)
{
    Participant *p = (Participant *)FindParticipant(objectId);
    if (p != 0 && p->bound == 1)
    {
        CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
        if (obj != 0)
        {
            CCCreature *host = obj->GetCreature();
            if (host != 0 && p->ambientAnimPattern > 0)
            {
                ScriptVariableTable *sb = &host->scriptVariables;
                if (sb != 0)
                {
                    ScriptVariableKey key;
                    key.table = 0;
                    key.mode = 1;
                    int v = sb->ForScript_GetLocalInt(&key);
                    key.table = 0;
                    key.mode = 1;
                    sb->ForScript_SetLocalInt(&key, v | 1, 1, true);
                    key.table = 0;
                    key.mode = 3;
                    sb->ForScript_SetLocalInt(&key, p->ambientAnimPattern, 1, true);
                }
            }
        }
        ReleaseObjectFromSceneByObjectId(objectId);
        p->poseTime = 0.0f;
        p->poseId = -1;
        p->ambientAnimPattern = -1;
        p->bound = 0;
        p->marked = 1;
        return true;
    }
    return false;
}

// From src/Conversation/0x007F0870_Conversation_ReleaseAllParticipants.cpp
// FUNCTION: 0x007F0870
bool Conversation::ReleaseAllParticipants(bool onlyMarked)
{
    bool result = true;
    for (unsigned i = 0; i < participants.size(); ++i)
    {
        if (!onlyMarked || participants[i].marked)
        {
            unsigned int id = participants[i].objectId;
            result &= ReleaseParticipant(id);
        }
    }
    return result;
}

// From src/Conversation/0x007F0930_Conversation_HasParticipant.cpp
// FUNCTION: 0x007F0930
bool Conversation::HasParticipant(unsigned int objectId)
{
    if (ending != 0)
        return false;
    return FindParticipant(objectId) != 0;
}

// FUNCTION: 0x007F0960
CutscenePlayer *Conversation::MakeLineCutscene(int lineId)
{
    Conversation *dialogue = reinterpret_cast<Conversation *>(&dlgImage);
    CutscenePlayer *player = 0;
    ECBase::ECString resref(static_cast<const wchar_t *>(dialogue->GetLineCutResRef(lineId)));
    if (resref.size() != 0)
    {
        player = new CutscenePlayer(resref + L".cut");
    }
    else
    {
        Gff4::StructReader cut;
        dialogue->GetLineCut(&cut, lineId);
        if (cut.dataPtr != 0)
        {
            ECBase::ECString name;
            FormatLineId(dialogue->GetLineText(lineId).stringId, name);
            player = new CutscenePlayer(&cut, name);
        }
    }

    if (player != 0)
    {
        const unsigned int owner = ownerId;
        player->ownerId = owner;
        player->conversation = this;
        player->lineId = lineId;
        _mm_store_ps(&player->conversationTurnOffset.x, _mm_load_ps(&cameraTurnOffset.x));
        player->holdAtEnd = true;
        player->yieldWhileBinding = false;
        player->SetBlockingLoad(1);

        bool stage = dialogue->GetLineStageAtCurrentLocation(lineId);
        player->SetStageAtCurrentLocation(stage);
        if (stage)
        {
            unsigned int speaker = LineSpeaker(lineId);
            player->SetStageSpeaker(speaker);
            for (unsigned int i = 0; i < participants.InlineSize(); ++i)
            {
                if (participants[i].objectId != speaker && participants[i].objectId != playerId)
                {
                    ReleaseParticipant(static_cast<Participant *>(participants.At(i))->objectId);
                }
            }
        }
    }

    return player;
}

// From src/Conversation/0x007F0C80_Conversation_WasLineSeenInGame.cpp
// FUNCTION: 0x007F0C80
bool Conversation::WasLineSeenInGame(int line)
{
    unsigned int seen = 0;
    int buf1[4];
    Gff4::TemplateView buf2;
    Conversation *dlg = reinterpret_cast<Conversation *>(&dlgImage.data);
    int line_00 = line;
    Gff4::StructReader *reader = (Gff4::StructReader *)(dlg->GetLine(buf1, line_00));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf2))
                      ->FindFieldById(Gff4::FieldId::ConversationLineVisibility);
    unsigned int r = reader->ReadDword(static_cast<unsigned int *>(field), &seen);
    if (r == 2)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            return ContainsUInt(party->seenLines,
                                reinterpret_cast<Conversation *>(&dlgImage.data)->GetLineText(line_00).stringId);
        }
    }
    return false;
}

// From src/Conversation/0x007F0D30_Conversation_IsLineAvailable.cpp
// FUNCTION: 0x007F0D30
bool Conversation::IsLineAvailable(unsigned int line)
{
    bool underLimit = passedLineCount < 1000u;
    bool scriptOk = RunLineConditionScript(line);
    ConversationFile *file = reinterpret_cast<ConversationFile *>(&dlgImage.data);
    bool holds = PlotConditionHolds(
        const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(file->LineCondPlotGuid(line))),
        file->LineCondPlotFlag(line), file->LineCondPlotTest(line) != 0);
    bool notSeen = !WasLineSeenInGame(line);
    bool notUsed = !WasLineUsedThisConversation(line);
    unsigned char combined = notUsed & notSeen & holds & scriptOk & underLimit;
    underLimit = (combined & 1) != 0;
    if (!underLimit)
    {
        ECBase::ECString copy(*reinterpret_cast<Conversation *>(file)->GetLineText(line).GetText());
    }
    return underLimit;
}

template <class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index)
{
    typedef typename std::vector<T>::iterator It;
    // HACK(0x007F0E80): vector::erase(first, last) written out (the compiler keeps it out of line here)
    struct Local
    {
        static __forceinline void Erase(ECBase::ECDynArray<T> *self, It first, It last)
        {
            if (first != last)
            {
                T *ptr = stdext::unchecked_copy(last._Myptr, self->_Mylast, first._Myptr);
                self->_Mylast = ptr;
            }
        }
    };
    if (this->RawFirst() && index < this->size())
    {
        Local::Erase(this, this->begin() + index, this->begin() + index + 1);
    }
}

// FUNCTION: 0x007F0E80 ECBase::ECDynArray<Conversation::Participant>::RemoveAt
template void ECBase::ECDynArray<Conversation::Participant>::RemoveAt(unsigned int);

// From src/Conversation/0x007F0F50_Conversation_Conversation.cpp
// FUNCTION: 0x007F0F50
Conversation::~Conversation()
{
    void **this_00 = &dlgImage.data;
    ending = true;
    int *piVar1 = (int *)*this_00;
    if (piVar1 && ((unsigned int *)this_00)[1] > 0x1c && *piVar1 == 0x20464647 && piVar1[1] == 0x302e3456 &&
        piVar1[3] == 0x564e4f43 && piVar1[4] == 0x312e3056)
    {
        ConversationFile *f = reinterpret_cast<ConversationFile *>(this_00);
        RunAction(f->EndScript(), f->EndScriptParameter(), f->EndPlotGuid(), f->EndPlotFlag(), f->EndPlotTest());
    }
    ReleaseAllParticipants(false);
    for (unsigned int i = 0; i < participants.size(); ++i)
    {
        Participant *item = participants.GetOrDefault(i);
        CCCreature *creature = g_clientExoApp->GetCreatureById(item->objectId);
        if (creature)
        {
            LookAt *look = creature->GetLookAt();
            look->ClearEyeOffsetRotation();
            look = creature->GetLookAt();
            look->keepEyeOffsetRotation = 0;
            creature->SetLookAtTarget(-1, 1);
            creature->ResumeLookAt();
        }
    }
    LeaveDialogueMode(false);
}

// From src/Conversation/0x007F1100_Conversation_FirstAvailable.cpp
// FUNCTION: 0x007F1100
int Conversation::FirstAvailable(unsigned int count, unsigned int *lines)
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            unsigned int line = lines[i];
            Gff4::StructReader root;
            Gff4::TemplateView tmp;
            reinterpret_cast<Gff4::ImageView *>(reinterpret_cast<char *>(this) + 0x20)->GetRootStructReader(&root);
            Gff4::Field *field =
                ((Gff4::TemplateView *)root.GetTemplateView(&tmp))->FindFieldById(Gff4::FieldId::ConversationLineList);
            int entry;
            int off = 0;
            void *refImage;
            unsigned int refSize;
            if (field == 0 || (off = *reinterpret_cast<const int *>(root.dataPtr + field->offset)) == -1)
            {
                entry = 0;
                refImage = 0;
                refSize = 0;
            }
            else
            {
                entry = (int)root.image + root.image->dataBase + off;
                refImage = root.image;
                refSize = root.imageSize;
            }
            Gff4::GenericRef ref;
            Gff4::StructReader local30;
            Gff4::TemplateView tmp2;
            unsigned int a = *(unsigned int *)(entry + 8 + line * 8);
            ref.block = static_cast<Gff4::Block *>(refImage);
            unsigned short b = *(unsigned short *)(entry + 4 + line * 8);
            ref.typeIndex = b;
            ref.imageSize = refSize;
            ref.a = a;
            ref.GetStructReader(reinterpret_cast<unsigned int *>(&local30));
            Gff4::TemplateView *view = local30.GetTemplateView(&tmp2);
            if (view->GetLabel() == 0x5952544e && IsLineAvailable(line))
            {
                return (int)line;
            }
            i++;
        } while (i < count);
    }
    return -1;
}

// From src/Conversation/0x007F11F0_Conversation_FirstAvailableReply.cpp
// FUNCTION: 0x007F11F0
int Conversation::FirstAvailableReply(unsigned int count, unsigned int *lines)
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            unsigned int line = lines[i];
            Gff4::StructReader root;
            Gff4::TemplateView tmp;
            reinterpret_cast<Gff4::ImageView *>(reinterpret_cast<char *>(this) + 0x20)->GetRootStructReader(&root);
            Gff4::Field *field = reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(&tmp))
                                     ->FindFieldById(Gff4::FieldId::ConversationLineList);
            int entry;
            int off = 0;
            void *refImage;
            unsigned int refSize;
            if (field == 0 || (off = *reinterpret_cast<const int *>(root.dataPtr + field->offset)) == -1)
            {
                entry = 0;
                refImage = 0;
                refSize = 0;
            }
            else
            {
                entry = (int)root.image + root.image->dataBase + off;
                refImage = root.image;
                refSize = root.imageSize;
            }
            Gff4::GenericRef ref;
            Gff4::StructReader local30;
            Gff4::TemplateView tmp2;
            unsigned int a = *(unsigned int *)(entry + 8 + line * 8);
            ref.block = static_cast<Gff4::Block *>(refImage);
            unsigned short b = *(unsigned short *)(entry + 4 + line * 8);
            ref.typeIndex = b;
            ref.imageSize = refSize;
            ref.a = a;
            ref.GetStructReader(reinterpret_cast<unsigned int *>(&local30));
            Gff4::TemplateView *view = local30.GetTemplateView(&tmp2);
            if (view->GetLabel() == 0x594c5052 && IsLineAvailable(line))
            {
                return (int)line;
            }
            i++;
        } while (i < count);
    }
    return -1;
}

// From src/Conversation/0x007F12E0_Conversation_RemoveMarkedParticipants.cpp
// FUNCTION: 0x007F12E0
void Conversation::RemoveMarkedParticipants()
{
    ReleaseAllParticipants(true);
    unsigned i = 0;
    while (i < participants.size())
    {
        if (participants[i].marked)
        {
            participants.RemoveAt(i);
            --i;
        }
        ++i;
    }
}

// From src/Conversation/0x007F1370_Conversation_RemoveParticipant.cpp
// FUNCTION: 0x007F1370
void Conversation::RemoveParticipant(unsigned int creatureId)
{
    ReleaseParticipant(creatureId);
    for (unsigned int i = 0; i < participants.size(); ++i)
    {
        if (participants[i].objectId == creatureId)
            participants.RemoveAt(i);
    }
}

// From src/Conversation/0x007F14D0_Conversation_FirstAvailableStart.cpp
// FUNCTION: 0x007F14D0
int Conversation::FirstAvailableStart()
{
    Conversation *file = reinterpret_cast<Conversation *>(&dlgImage.data);
    unsigned int count = file->GetStartingListCount();
    ECBase::ECDynArray<int> lines(0);
    for (unsigned int i = 0; i < count; ++i)
    {
        Gff4::StructReader reader;
        union {
            unsigned int words[2];
            double alignment;
        } list;
        Gff4::TemplateView view;
        reinterpret_cast<Gff4::ImageView *>(file)->GetRootStructReader(&reader);
        Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::ConversationStartingList);
        reader.MakeListReader(&list, field);
        lines.push_back(Gff4::ReadDwordAt(reinterpret_cast<void *>(list.words[0]), list.words[1] + 4 + i * 4));
    }
    return FirstAvailable(count, reinterpret_cast<unsigned int *>(lines.Begin()));
}

// From
// src/Conversation/0x007F1640_Conversation_MarkLineUsedThisConversation.cpp
// FUNCTION: 0x007F1640
void Conversation::MarkLineUsedThisConversation(int line)
{
    unsigned int local24 = 0;
    int local20[4];
    Gff4::TemplateView local10;
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local20, line));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local10))
                      ->FindFieldById(Gff4::FieldId::ConversationLineVisibility);
    unsigned int r = reader->ReadDword(static_cast<unsigned int *>(field), &local24);
    if (r == 1)
    {
        usedLines.push_back(reinterpret_cast<const unsigned int &>(line));
    }
}

// From src/Conversation/0x007F1700_Conversation_MarkLineSeenInGame.cpp
// FUNCTION: 0x007F1700
void Conversation::MarkLineSeenInGame(int line)
{
    unsigned int dw = 0;
    int buf1[4];
    Gff4::TemplateView buf2;
    Conversation *dlg = reinterpret_cast<Conversation *>(&dlgImage.data);
    Gff4::StructReader *reader = (Gff4::StructReader *)(dlg->GetLine(buf1, line));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf2))
                      ->FindFieldById(Gff4::FieldId::ConversationLineVisibility);
    if (reader->ReadDword(static_cast<unsigned int *>(field), &dw) == 2)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            PushBackUnique(party->seenLines, dlg->GetLineText(line).stringId);
        }
    }
}

// From src/Conversation/0x007F1850_Conversation_Conversation.cpp
// FUNCTION: 0x007F1850
Conversation::Conversation()
    : dlgImage(0, 0), ownerId(0xffffffff), otherId(0xffffffff), playerId(0xffffffff), dialogueModeEntered(0),
      ambient(0), currentLine(-1), startLine(-1), startStrref(-1), usedLines(0), participants(0),
      cameraTurnOffset(0.0f, 0.0f, 0.0f), ending(false)
{
}

// From src/Conversation/0x007F1910_Conversation_Advance.cpp
// FUNCTION: 0x007F1910
bool Conversation::Advance(int reply)
{
    for (;;)
    {
        if (currentLine == -1)
        {
            if (startLine == -1)
            {
                return false;
            }
            currentLine = startLine;
        }
        ApplyLineActiveSwitches(currentLine, 1);
        if (reply == -1)
        {
            if (ambient == 0)
            {
                reply = currentLine;
                goto tail;
            }
            unsigned int count = reinterpret_cast<ConversationFile *>(&dlgImage.data)->LineChildCount(currentLine);
            unsigned int *lines = const_cast<unsigned int *>(
                reinterpret_cast<ConversationFile *>(&dlgImage.data)->LineChildren(currentLine));
            int r = FirstAvailableReply(count, lines);
            if (r == -1)
            {
                return false;
            }
            reply = r;
            continue;
        }
        MarkLineSeenInGame(reply);
        MarkLineUsedThisConversation(reply);
        if (!RunLineAction(reply))
        {
            return false;
        }
        break;
    }
tail: {
    unsigned int count = reinterpret_cast<ConversationFile *>(&dlgImage.data)->LineChildCount(reply);
    unsigned int *lines =
        const_cast<unsigned int *>(reinterpret_cast<ConversationFile *>(&dlgImage.data)->LineChildren(reply));
    int avail = FirstAvailable(count, lines);
    if (avail == -1)
    {
        return false;
    }
    return PlayLine(avail);
}
}

// From src/Conversation/0x007F19E0_Conversation_AddParticipant.cpp
// FUNCTION: 0x007F19E0
void Conversation::AddParticipant(unsigned int objectId)
{
    void *found = FindParticipant(objectId);
    if (found == 0)
    {
        Participant v;
        v.poseId = -1;
        v.poseTime = 0.0f;
        v.ambientAnimPattern = -1;
        v.bound = 0;
        v.marked = 0;
        v.objectId = objectId;
        participants.push_back(v);
    }
    else
    {
        ((unsigned char *)found)[5] = 0;
    }
}

// From src/Conversation/0x007E2A70_CutscenePlayer_CutscenePlayer.cpp
#include "ResourceHandle.h" // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include "Quaternion.h" // verified class header (tools/adopt.py)

class CCArea;

class Conversation;

class Resource;

namespace Gff4
{
class StructReader;

}

namespace Graphics
{
class ISceneInstance;

}

namespace EC
{
namespace Cutscene
{
class Actor;

class Curve;

} // namespace Cutscene

} // namespace EC

extern float g_shadowRangeOverrideSq;

__forceinline void InitializePosition(Math::Vector4f &v)
{
    v.x = 0;
    v.y = 0;
    v.z = 0;
}

static __forceinline void ClearActions(Gff4::ListPtr &actions)
{
    actions.list = 0;
    actions.block = 0;
    actions.imageSize = 0;
}

static __forceinline void AppendReply(ECBase::ECDynArray<unsigned int> &replies, const unsigned int &id)
{
    reinterpret_cast<std::vector<unsigned int *> *>(&replies)->push_back(reinterpret_cast<unsigned int *const &>(id));
}

static __forceinline Gff4::StructReader *LineReader(Gff4::ImageView &image, Gff4::StructReader &out, unsigned int line)
{
    return static_cast<Gff4::StructReader *>(reinterpret_cast<Conversation *>(&image)->GetLine(&out, line));
}

static __forceinline const unsigned int *Children(Gff4::ImageView &image, unsigned int line)
{
    Gff4::StructReader parent;
    Gff4::StructReader *reader = LineReader(image, parent, line);
    Gff4::TemplateView view;
    Gff4::StructReader::ListPointer list;
    reader->MakeListReader(&list,
                           reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::ConversationLineChildrenList));
    return reinterpret_cast<const unsigned int *>(list.data + list.offset) + 1;
}

static __forceinline Gff4::GenericRef MakeLineRef(Gff4::Block *block, unsigned size, unsigned offset, unsigned type)
{
    Gff4::GenericRef ref;
    ref.imageSize = size;
    ref.block = block;
    ref.a = offset;
    ref.typeIndex = static_cast<unsigned short>(type);
    return ref;
}

static __forceinline Gff4::ListPtr LineList(Gff4::ImageView &image)
{
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    Gff4::TemplateView view;
    Gff4::Field *field = root.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::ConversationLineList);
    Gff4::ListPtr list;
    int offset;
    if (field)
    {
        int fieldOffset = field->offset;
        offset = *reinterpret_cast<const int *>(fieldOffset + root.dataPtr);
    }
    if (!field || offset == -1)
    {
        list.list = 0;
        list.block = 0;
        list.imageSize = 0;
    }
    else
    {
        int dataBase = root.image->dataBase;
        list.list = reinterpret_cast<const unsigned int *>(reinterpret_cast<char *>(root.image) + dataBase + offset);
        list.block = reinterpret_cast<Gff4::Block *>(root.image);
        list.imageSize = root.imageSize;
    }
    return list;
}

static __forceinline void ReadLineStruct(Gff4::ImageView &image, unsigned int index, Gff4::StructReader &out)
{
    Gff4::ListPtr list = LineList(image);
    Gff4::GenericRef ref = MakeLineRef(list.block, list.imageSize, list.list[index * 2 + 2], list.list[index * 2 + 1]);
    ref.GetStructReader(reinterpret_cast<unsigned int *>(&out));
}

static __forceinline unsigned int LineValue(Gff4::ImageView &image, unsigned int line, unsigned int id)
{
    Gff4::StructReader reader;
    Gff4::GenericRef value;
    return static_cast<Gff4::GenericRef *>(
               static_cast<Gff4::StructReader *>(reinterpret_cast<Conversation *>(&image)->GetLine(&reader, line))
                   ->GetValueRefById(&value, id))
        ->a;
}

static __forceinline GameModeDialog *DialogMode()
{
    return static_cast<GameModeDialog *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_DIALOG]);
}

static __forceinline bool SkipLine(Gff4::ImageView &image, unsigned line)
{
    unsigned char fallback = 0;
    Gff4::StructReader reader;
    ReadLineStruct(image, line, reader);
    Gff4::Field *field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::ConversationLineSkip);
    return reader.ReadByte(field, &fallback) != 0;
}

// FUNCTION: 0x007F1A40
bool Conversation::OfferReplies(int line)
{
    Conversation *file = reinterpret_cast<Conversation *>(&dlgImage);
    unsigned int count = reinterpret_cast<ConversationFile *>(&dlgImage)->LineChildCount(line);
    const unsigned int *children = Children(dlgImage, line);
    ECBase::ECDynArray<unsigned int> replies(0);
    unsigned int firstEmpty = ~0u;
    const unsigned int replyLabel = 0x594c5052; // RPLY
    Gff4::StructReader item;
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned int id = children[i];
        ReadLineStruct(dlgImage, id, item);
        if (item.GetTemplateView().GetLabel() == replyLabel && IsLineAvailable(id))
        {
            if (!ambient && file->GetLineText(id).GetText()->size() == 0)
            {
                if (firstEmpty == ~0u)
                    firstEmpty = id;
            }
            else
            {
                AppendReply(replies, id);
            }
        }
    }
    bool waits = false;
    if (replies.empty())
    {
        if (!SkipLine(dlgImage, line) && (file->GetLineText(line).GetText()->size() != 0 ||
                                          LineValue(dlgImage, line, Gff4::FieldId::ConversationLineCut) != ~0u))
        {
            AppendReply(replies, firstEmpty);
            unsigned char fallback = 0;
            Gff4::StructReader last;
            Gff4::StructReader *lastReader = LineReader(dlgImage, last, line);
            Gff4::Field *field = lastReader->GetTemplateView().FindFieldById(Gff4::FieldId::ConversationLineNoVOIngame);
            waits = lastReader->ReadByte(field, &fallback) != 0;
        }
        else
        {
            DialogMode()->lineTimer = 0.0f;
            ++passedLineCount;
            return Advance(firstEmpty);
        }
    }
    if (dialogueModeEntered)
        DialogMode()->ShowResponses(&replies, waits);
    passedLineCount = 0;
    return true;
}

// From src/Conversation/0x007F1E90_Conversation_BindParticipant.cpp
// FUNCTION: 0x007F1E90
bool Conversation::BindParticipant(unsigned int objectId)
{
    AddParticipant(objectId);
    Participant *p = static_cast<Participant *>(FindParticipant(objectId));
    if (p->bound == 0)
    {
        CAmbientDialogManager::Get()->Clear(objectId, 0, 0);
        BindObjectForSceneByObjectId(objectId);
        p->poseTime = 0.0f;
        p->poseId = -1;
        p->ambientAnimPattern = -1;
        p->marked = 0;
        p->bound = 1;
    }
    return true;
}

// The line getters use the embedded GFF image as their receiver.
static __forceinline Conversation &GetLineReader(Conversation &conversation)
{
    return *reinterpret_cast<Conversation *>(&conversation.dlgImage);
}

static __forceinline GameModeDialog *GetDialogMode(GameModeController *controller)
{
    return static_cast<GameModeDialog *>(controller->modes[ScriptConst::GM_DIALOG]);
}

enum DialogueLineResult
{
    DialogueFailed = -1,
    DialoguePassed,
    DialogueShown
};

static __forceinline DialogueLineResult PresentDialogueLine(Conversation &dialog, int line, unsigned speaker,
                                                            LocString &text)
{
    if (!dialog.ambient && g_clientExoApp->player)
    {
        CAmbientDialogManager::Get()->Clear(speaker, false, false);
        Conversation &data = GetLineReader(dialog);
        if (!data.IsLineSkip(line) && (text.GetText()->size() || data.LineHasCut(line)))
        {
            if (!dialog.BeginOnce())
                return DialogueFailed;
            GetDialogMode(g_clientExoApp->GetGameModeController())->ShowLine(speaker, line);
            return DialogueShown;
        }
        return DialoguePassed;
    }
    return DialogueFailed;
}

// FUNCTION: 0x007F1EF0
bool Conversation::PlayLine(int line)
{
    bool skipped = false;
    if (startLine == -1)
    {
        Conversation &data = GetLineReader(*this);
        LocString text = data.GetLineText(line);
        if (data.IsLineAmbient(line))
        {
            startLine = line;
            return true;
        }
        if (!data.IsLineSkip(line))
        {
            ECBase::ECString *lineText = text.GetText();
            if (ambient)
            {
                if (lineText->size() != 0)
                    goto foundStartLine;
            }
            else if (lineText->size() != 0)
            {
                goto foundStartLine;
            }
            if (data.LineHasCut(line))
            {
            foundStartLine:
                passedLineCount = 0;
                startLine = line;
                return true;
            }
        }
        ++passedLineCount;
        skipped = true;
    }
    else
    {
        ApplyLineActiveSwitches(line, 0);
        Conversation &data = GetLineReader(*this);
        LocString text = data.GetLineText(line);
        unsigned speaker = LineSpeaker(line);
        AddParticipant(speaker);
        DialogueLineResult result;
        if (data.IsLineAmbient(line))
            ReleaseAllParticipants(false);
        if (data.IsLineAmbient(line))
        {
            if (!ambient)
            {
                RemoveParticipant(playerId);
                playerId = -1;
                ambient = true;
                // The conversation stores this boolean as a single byte.
                bool entered;
                std::memcpy(&entered, &dialogueModeEntered, sizeof(entered));
                if (!LeaveDialogueMode(true))
                    return false;
                CAmbientDialogManager::Get()->StartAmbient(ownerId, this, entered);
            }
            if (text.GetText()->size())
            {
                if (!CAmbientDialogManager::Get()->RequestLine(ownerId, speaker, LineListener(line), line))
                    return false;
                result = DialogueShown;
            }
            else
            {
                result = DialoguePassed;
            }
        }
        else
        {
            result = PresentDialogueLine(*this, line, speaker, text);
            if (result == DialogueFailed)
                return false;
        }
        if (result == DialogueShown)
            passedLineCount = 0;
        else
        {
            ++passedLineCount;
            skipped = true;
        }
    }
    MarkLineSeenInGame(line);
    MarkLineUsedThisConversation(line);
    currentLine = line;
    if (!RunLineAction(line))
        return false;
    if (!ambient)
    {
        GetDialogMode(g_clientExoApp->GetGameModeController())->npcLine = line;
        if (skipped)
            return OfferReplies(line);
        ECBase::ECDynArray<unsigned> responses(0);
        GetDialogMode(g_clientExoApp->gameModeController)->ShowResponses(&responses, false);
    }
    return true;
}

// From src/Conversation/0x007F2210_Conversation_Start.cpp
// FUNCTION: 0x007F2210
bool Conversation::Start()
{
    Gff4::ImageView *image = reinterpret_cast<Gff4::ImageView *>(&dlgImage.data);
    void *dlg = *(void **)image;
    if (dlg != 0 && ((unsigned int *)image)[1] > 0x1c && *(int *)dlg == 0x20464647 && ((int *)dlg)[1] == 0x302e3456 &&
        ((int *)dlg)[3] == 0x564e4f43 && ((int *)dlg)[4] == 0x312e3056)
    {
        if (startStrref != -1)
        {
            struct
            {
                int tmp[4];
                int rootBuf[4];
            } b;
            image->GetRootStructReader(b.rootBuf);
            int *p = (int *)reinterpret_cast<Gff4::StructReader *>(b.rootBuf)->GetListPtrById(
                b.tmp, Gff4::FieldId::ConversationLineList);
            unsigned int *head = *(unsigned int **)p;
            unsigned int count = head ? *head : 0;
            unsigned int i = 0;
            if (i < count)
            {
                do
                {
                    bool eq = reinterpret_cast<Conversation *>(image)->GetLineText(i).stringId == startStrref;
                    if (eq)
                    {
                        startLine = i;
                        break;
                    }
                    ++i;
                } while (i < count);
            }
            if (startLine != -1)
            {
                unsigned char flag = 0;
                Gff4::StructReader *reader = reinterpret_cast<Gff4::StructReader *>(
                    reinterpret_cast<Conversation *>(image)->GetLine(b.rootBuf, startLine));
                void *field = ((Gff4::TemplateView *)reader->GetTemplateView(b.tmp))
                                  ->FindFieldById(Gff4::FieldId::ConversationLineAmbient);
                unsigned char v = reader->ReadByte(field, &flag);
                return v == 0;
            }
        }
        else
        {
            int first = FirstAvailableStart();
            if (first != -1 && PlayLine(first) && startLine != -1)
            {
                return !reinterpret_cast<Conversation *>(image)->IsLineAmbient(startLine);
            }
        }
    }
    return false;
}

bool IsLogSuppressed();

// From src/Conversation/0x007F2370_Conversation_PlayStartLine.cpp
// FUNCTION: 0x007F2370
bool Conversation::PlayStartLine()
{
    CCParty *party = g_clientExoApp->GetParty();
    playerId = party->leader.Get();
    AddParticipant(ownerId);
    AddParticipant(playerId);
    if (startLine != -1)
    {
        if (IsLogSuppressed())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\CConversation.cpp", 0x23c, 0x2b,
                       L"RESREF: %ls STARTING_DIALOG: Starting on line %i", GetResRef().c_str(), startLine);
        }
        return PlayLine(startLine);
    }
    return false;
}

// From src/Conversation/0x007F2460_Conversation_BindObjectForScene.cpp
// FUNCTION: 0x007F2460
void Conversation::BindObjectForScene(CCObject *object)
{
    if (object != 0)
    {
        object->SetActive(1);
        object->SetVisible(true);
        object->SaveLodState();
        CCCreature *creature = object->GetCreature();
        CCObject *other = object->AsPlaceable();
        if (creature != 0)
        {
            CClientExoApp *app = g_clientExoApp;
            if (app != 0)
            {
                CCModule *module = app->GetModule();
                if (module != 0)
                {
                    CScriptEvent *ev = new CScriptEvent();
                    ev->type = ScriptConst::EVENT_TYPE_CREATURE_ENTERS_DIALOGUE;
                    ev->creator = creature->CGameObject_data.Get();
                    ev->SetObject(0, creature->CGameObject_data.Get());
                    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> *ma = &module->CGameObject_data;
                    ev->target = ma->Get();
                    unsigned int b = ma->Get();
                    unsigned int c = creature->CGameObject_data.Get();
                    AIMaster *ai = app->aiMaster;
                    ai->DeliverNow(c, b, 10, ev);
                }
            }
            creature->movementController.HardStop();
            creature->movementController.enabled = false;
            creature->GetLookAt()->ResetToNeutral();
            creature->GetLookAt()->ClearEyeOffsetRotation();
            creature->GetLookAt()->enabled = 0;
            creature->DestroyPhysicsController();
            creature->ForScript_ClearAllCommands(true, false);
            AnimBase *anim = creature->GetAnimation();
            if (anim != 0)
            {
                anim->StopAll();
            }
            creature->StopAllSounds();
            __declspec(align(16)) CAppearance saved;
            {
                CAppearance *ap = creature->appearance;
                saved.CopyFrom(ap);
            }
            creature->HandleEquipAnimationEvent(5);
            creature->HandleEquipAnimationEvent(6);
            creature->SetCombatTrees(0);
            {
                CAppearance *ap = creature->appearance;
                if (saved.IsDifferentFrom(ap))
                {
                    CAppearance *ap2 = creature->appearance;
                    creature->SetAppearance(ap2, false, true, false);
                }
            }
            creature->SnapshotAppearance();
        }
        if (other != 0)
        {
            Graphics::IBaseObject *m = (Graphics::IBaseObject *)other->CCObject::GetCurrentModel();
            Graphics::IAnimatable *n = m->AsAnimatable();
            n->RemoveAllAnimationTrees();
            other->ForScript_ClearAllCommands(true, false);
        }
    }
}

// From src/Conversation/0x007F26F0_Conversation_SendAmbientContinue.cpp
// FUNCTION: 0x007F26F0
void __cdecl Conversation::SendAmbientContinue(CCCreature *creature)
{
    CScriptEvent *ev = 0;
    if (creature != 0)
    {
        CClientExoApp *app = g_clientExoApp;
        if (app != 0)
        {
            AIMaster *ai = app->aiMaster;
            if (ai != 0)
            {
                ev = new CScriptEvent();
                SmartData::Attribute<unsigned int> *attr = &creature->CGameObject_data;
                ev->type = 0x402;
                ev->creator = attr->Get();
                ev->SetObject(0, attr->Get());
                ev->target = attr->Get();
                ai->DeliverNow(attr->Get(), attr->Get(), 10, ev);
                creature->Update();
            }
        }
    }
}

// From
// src/Conversation/0x007F27D0_Conversation_BindObjectForSceneByObjectId.cpp
// FUNCTION: 0x007F27D0
void Conversation::BindObjectForSceneByObjectId(unsigned int objectId)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        CCObject *r = (CCObject *)obj->AsObject();
        if (r != 0)
        {
            BindObjectForScene(r);
        }
    }
}

// From src/Conversation/0x007F2800_Conversation_ReleaseObjectFromScene.cpp
// FUNCTION: 0x007F2800
void __cdecl Conversation::ReleaseObjectFromScene(CCObject *param_1)
{
    if (param_1 == 0)
        return;
    param_1->RestoreLodState();
    CCCreature *creature = param_1->GetCreature();
    CCPlaceable *placeable = param_1->AsPlaceable();
    if (creature == 0 && placeable == 0)
        return;
    AnimBase *anim = static_cast<SEffectsHolder *>(param_1)->GetAnimation();
    if (anim != 0)
    {
        if (creature != 0)
        {
            creature->RebuildAppearanceFromEquipment();
            if (g_clientExoApp->GetControlledCreatureArea() != 0)
            {
                int inPool = g_clientExoApp->GetParty()->IsInPartyPool(creature->CGameObject_data.Get());
                Math::Vector4f pos;
                if (inPool)
                {
                    pos.x = 0.0f;
                    pos.y = 0.0f;
                    pos.z = 0.0f;
                    CClientExoApp *app = g_clientExoApp;
                    int r = app->GetControlledCreatureArea()->GetSafeLocation(
                        &creature->position, 20.0f, creature->Movement(), 1, &pos, true, 0, 0.0f);
                    if (r == 1)
                        creature->SetPosition(&pos, false);
                }
                else
                {
                    pos.x = creature->position.x;
                    pos.y = creature->position.y;
                    pos.z = creature->position.z;
                    creature->SnapToGround(&pos.x);
                    creature->SetPosition(&pos, false);
                }
            }
            if (&param_1->scriptVariables != 0)
            {
                CCParty *party = g_clientExoApp->GetParty();
                int bits = GetLocalIntHelper(&param_1->scriptVariables, 1);
                bool sendIt = false;
                if (bits & 1)
                {
                    if (party == 0 || !party->IsInPartyPool(creature->CGameObject_data.Get()))
                        sendIt = true;
                }
                if (sendIt)
                {
                    SendAmbientContinue(creature);
                }
                else
                {
                    anim->SetCurrentAnimation(
                        1, 1.0f, 2.5f, 0.0f,
                        const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"")),
                        const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(L"")), true);
                }
                anim->ReapplyCurrentAnimation();
                AnimBase *ab = static_cast<SEffectsHolder *>(creature)->GetAnimation();
                ab->SetModelVisibleFlag();
                Graphics::IAnimatable *mp =
                    ((Graphics::IBaseObject *)creature->CCObject::GetCurrentModel())->AsAnimatable();
                mp->UpdateAnimationNow();
            }
        }
        anim->SetPosition(&param_1->position);
        anim->SetFacingFromDirection((Vector3 *)&param_1->orientation, true);
    }
    if (creature != 0)
    {
        creature->movementController.enabled = true;
        creature->movementController.HardStop();
        creature->GetLookAt()->ResetToNeutral();
        creature->GetLookAt()->ClearEyeOffsetRotation();
        LookAt *l = creature->GetLookAt();
        l->enabled = 1;
        creature->GetLookAt()->SetTurnSpeedMultiplier(1.0f);
        creature->ResumeLookAt();
        creature->CreatePhysicsController(-1.0f, -1.0f);
        creature->objectTimer->Update();
        bool playPause = creature->ApplySpawnDead();
        creature->ReplayEffectAnimation(playPause);
        creature->UpdateLightSubsetIndex();
    }
    if (placeable != 0)
    {
        AnimBase *ab = static_cast<SEffectsHolder *>(placeable)->GetAnimation();
        ab->StopAll();
        placeable->objectTimer->Update();
        placeable->SnapToCurrentState();
    }
}

// From src/Conversation/0x007F2B70_Conversation_BuildVoiceOverName.cpp
// FUNCTION: 0x007F2B70
void Conversation::BuildVoiceOverName(int lineStrref, const ECBase::ECString &bankName, ECBase::ECString *outEventPath,
                                      ECBase::ECString *outLineName)
{
    ECBase::ECString base;
    ECBase::ECString::Format(&base, L"%ls/VO/%ld", bankName.c_str(), lineStrref);

    CCCreature *creature;
    bool female = g_clientExoApp &&
                  (creature = g_clientExoApp->GetCreatureById(GetPartyLeader(g_clientExoApp->GetParty())->Get())) &&
                  creature->GetGender() == ScriptConst::GENDER_FEMALE &&
                  SoundManager::Get()->EventExists(
                      const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(base + L"_f")));

    const wchar_t *suffix = female ? L"_f" : L"_m";
    if (outEventPath)
        *outEventPath = base + suffix;
    if (outLineName)
        *outLineName = ECBase::ECString((unsigned long)lineStrref, (const wchar_t *)0) + suffix;
}

// From
// src/Conversation/0x007F2D50_Conversation_ReleaseObjectFromSceneByObjectId.cpp
// FUNCTION: 0x007F2D50
void Conversation::ReleaseObjectFromSceneByObjectId(int objectId)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        int r = obj->AsObject();
        if (r != 0)
        {
            ReleaseObjectFromScene((CCObject *)r);
            return;
        }
    }
}

// From src/Conversation/0x007F2D80_Conversation_ResolveObjectTag.cpp
// FUNCTION: 0x007F2D80
int __cdecl Conversation::ResolveObjectTag(ECBase::ECString *tag, int ownerId, int includeInactive, int index,
                                           unsigned char *foundFlag)
{
    if (tag->operator==(L"OWNER"))
        return ownerId;
    if (tag->operator==(L"PLAYER"))
    {
        CCParty *party = g_clientExoApp->GetParty();
        return party->leader.Get();
    }
    unsigned length = tag->length();
    _ReadBarrier();
    if (length > 9 && tag->StartsWith(L"HENCH", 5))
    {
        CCParty *party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int> list(party->activePartyIds);
        typedef unsigned short (ECBase::ECString::BaseString::*AtByVal)(unsigned int);
        typedef ECBase::ECString::BaseString::reference (ECBase::ECString::BaseString::*AtRef)(
            ECBase::ECString::BaseString::size_type);
        if ((tag->*reinterpret_cast<AtByVal>(static_cast<AtRef>(&ECBase::ECString::BaseString::operator[])))(5) == L':')
        {
            ECBase::ECString name = tag->CheckedSubstring(6, 0xffffffff);
            for (unsigned int i = 1; i < list.size(); ++i)
            {
                CCObject *obj = g_clientExoApp->GetObjectById(list[i]);
                if (obj != 0 && obj->tagText.operator==(name))
                {
                    int found = *(unsigned int *)list.At(i);
                    return found;
                }
            }
        }
        else
        {
            if (index == 0)
            {
                index = tag->CheckedSubstring(9, 0xffffffff).WideToLongSigned();
            }
            if (list.size() > (unsigned int)index)
            {
                int v = *(unsigned int *)list.At(index);
                return v == ownerId ? -1 : v;
            }
        }
    }
    else
    {
        CCCreature *obj = g_clientExoApp->GetCreatureById(ownerId);
        if (obj == 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            unsigned int leader = party->leader.Get();
            obj = g_clientExoApp->GetCreatureById(leader);
        }
        if (obj)
            return obj->FindNearestByTag(tag, includeInactive, 0.0f, foundFlag);
    }
    return -1;
}
