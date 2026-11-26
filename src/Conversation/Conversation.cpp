#include "Conversation.h"
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h" // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include "GameModeController.h"
#include "GameModeData.h" // verified class header (tools/adopt.py)
#include "CCPlayer.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include <vector>
#include "LocString.h"
#include <string>
#include "CAmbientDialogManager.h"
#include "GameModeDialog.h"
#include "PlotManager.h"

namespace Gff4
{
class GenericRef
{
public:
    void GetStructReader(void* out);
};
}

extern unsigned short DAT_00adef14;

struct ClientExoApp {
    char pad0[0x114];
    GameModeController* gameModeController;
};

struct PlotGuidLocals {
    int local20[4];
    int local10[4];
};

struct PlotScratch {
    int first[4];
    int second[4];
};

struct PlotTemps {
    int local20[4];
    int local10[4];
};

struct ConvTemps {
    int a[4];
    int b[4];
};

namespace std
{
template <> wstring::~basic_string();
}

namespace std
{
template <> void vector<unsigned int>::push_back(const unsigned int& value);
}

inline void PushBackUnique(ECBase::ECDynArray<unsigned int>& v, unsigned int value)
{
    if (v.IndexOf(value) == -1)
        v.push_back(value);
}

extern CClientExoApp* g_clientExoApp;

// From src/Conversation/0x0068CFD0_Conversation_GetVOBank.cpp

// FUNCTION: 0x0068CFD0
void* Conversation::GetVOBank()
{
    void* defaultValue = &DAT_00adef14;
    Gff4::StructReader root;
    Gff4::TemplateView tmp;
    reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
    void* field = reinterpret_cast<Gff4::TemplateView*>(root.GetTemplateView(&tmp))->FindFieldById(0x2ee4);
    return root.ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x0068D8A0_Conversation_IsLineNoVOIngame.cpp
// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader
        = (Gff4::StructReader*)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, lineIndex));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fb8);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}

// From src/Conversation/0x007EED70_Conversation_LeaveDialogueMode.cpp
// FUNCTION: 0x007EED70
bool Conversation::LeaveDialogueMode(bool endConversation)
{
    if (endConversation) {
        GameModeDialog* m = (GameModeDialog*)(g_clientExoApp->gameModeController->modes[4]);
        m->EndConversation(this);
        return true;
    }
    if (dialogueModeEntered) {
        GameModeDialog* m = (GameModeDialog*)(g_clientExoApp->gameModeController->modes[4]);
        m->AbortConversation();
        dialogueModeEntered = false;
    }
    return true;
}

// From src/Conversation/0x007EF090_Conversation_PlotConditionHolds.cpp
// FUNCTION: 0x007EF090
bool Conversation::PlotConditionHolds(void* plotGuid, int flag, bool expected)
{
    if (((int*)plotGuid)[5] == 0) {
        return true;
    }
    bool bVar3 = false;
    CCPlayer* pCVar1 = g_clientExoApp->player;
    if (pCVar1 != 0 && pCVar1->party != 0 && pCVar1->party->plotManager != 0) {
        bool r = pCVar1->party->plotManager->GetPlotFlag(plotGuid, flag, 1, ownerId);
        bVar3 = ((r ? true : false) == expected);
    }
    return bVar3;
}

// From src/Conversation/0x007EF4C0_Conversation_GetStartingListCount.cpp
// FUNCTION: 0x007EF4C0
unsigned int Conversation::GetStartingListCount()
{
    int list[2];
    Gff4::StructReader root;
    int tmp[4];
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    void* field = ((Gff4::TemplateView*)root.GetTemplateView(tmp))->FindFieldById(0x2ee0);
    root.MakeListReader(list, field);
    if (list[0] != 0 && list[1] != -1) {
        return *(unsigned int*)(list[1] + list[0]);
    }
    return 0;
}

// From src/Conversation/0x007EF660_Conversation_IsLineAmbient.cpp
// FUNCTION: 0x007EF660
bool Conversation::IsLineAmbient(unsigned int line)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2faf);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}

// From src/Conversation/0x007EF850_Conversation_GetLineConditionScript.cpp
// FUNCTION: 0x007EF850
void* Conversation::GetLineConditionScript(unsigned int line)
{
    struct {
        Gff4::StructReader lineOut;
        int view[4];
    } tmp;
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(&tmp.lineOut, line));
    Gff4::Field* field = reader->GetTemplateView(tmp.view)->FindFieldById(0x2fb0);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        line = (unsigned int)&DAT_00adef14;
        void* field2 = local30.GetTemplateView(tmp.view)->FindFieldById(0x300f);
        return local30.ReadStringPtr(field2, &line);
    }
    return &DAT_00adef14;
}

// From src/Conversation/0x007EF8E0_Conversation_GetLineConditionScriptParameter.cpp
// FUNCTION: 0x007EF8E0
int Conversation::GetLineConditionScriptParameter(unsigned int line)
{
    Gff4::StructReader local20;
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(&local20, line));
    Gff4::Field* field;
    {
        Gff4::StructReader local10;
        field = reader->GetTemplateView(&local10)->FindFieldById(0x2fb0);
    }
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        line = 0;
        Gff4::StructReader local10b;
        Gff4::Field* field2 = local30.GetTemplateView(&local10b)->FindFieldById(0x3010);
        return local30.ReadDword((unsigned int*)field2, &line);
    }
    return 0;
}

// From src/Conversation/0x007EF970_Conversation_GetLineActionPlotGuid.cpp
// FUNCTION: 0x007EF970
void* Conversation::GetLineActionPlotGuid(unsigned int line)
{
    PlotGuidLocals l;
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(l.local20, line));
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)reader->GetTemplateView(l.local10))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        void* defaultValue = &DAT_00adef14;
        field = (Gff4::Field*)((Gff4::TemplateView*)local30.GetTemplateView(l.local10))->FindFieldById(0x300c);
        return local30.ReadStringPtr(field, &defaultValue);
    }
    return &DAT_00adef14;
}

// From src/Conversation/0x007EFA00_Conversation_GetLineActionPlotFlag.cpp
// FUNCTION: 0x007EFA00
int Conversation::GetLineActionPlotFlag(unsigned int line)
{
    PlotScratch s;
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(s.first, line));
    void* field = reinterpret_cast<Gff4::TemplateView*>(reader->GetTemplateView(s.second))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(static_cast<Gff4::Field*>(field));
    if (local30.dataPtr != 0) {
        line = 0;
        field = reinterpret_cast<Gff4::TemplateView*>(local30.GetTemplateView(s.second))->FindFieldById(0x300d);
        return local30.ReadDword(static_cast<unsigned int*>(field), &line);
    }
    return 0;
}

// From src/Conversation/0x007EFA90_Conversation_GetLineActionPlotTest.cpp
// FUNCTION: 0x007EFA90
unsigned char Conversation::GetLineActionPlotTest(unsigned int line)
{
    PlotTemps t;
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(t.local20, line));
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)reader->GetTemplateView(t.local10))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        unsigned char flag = 1;
        field = (Gff4::Field*)((Gff4::TemplateView*)local30.GetTemplateView(t.local10))->FindFieldById(0x300e);
        return local30.ReadByte(field, &flag);
    }
    return 1;
}

// From src/Conversation/0x007EFB10_Conversation_GetLineActionScript.cpp
// FUNCTION: 0x007EFB10
void* Conversation::GetLineActionScript(unsigned int line)
{
    ConvTemps t;
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(t.a, line));
    Gff4::Field* field = (Gff4::Field*)((Gff4::TemplateView*)reader->GetTemplateView(t.b))->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        void* defaultValue = &DAT_00adef14;
        void* field2 = ((Gff4::TemplateView*)local30.GetTemplateView(t.b))->FindFieldById(0x300f);
        return local30.ReadStringPtr(field2, &defaultValue);
    }
    return &DAT_00adef14;
}

// From src/Conversation/0x007EFBA0_Conversation_GetLineActionScriptParameter.cpp
// FUNCTION: 0x007EFBA0
int Conversation::GetLineActionScriptParameter(unsigned int line)
{
    int locals[8];
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(&locals[0], line));
    Gff4::Field* field = reader->GetTemplateView(&locals[4])->FindFieldById(0x2fb1);
    Gff4::StructReader local30 = reader->GetStructField(field);
    if (local30.dataPtr != 0) {
        line = 0;
        Gff4::Field* field2 = local30.GetTemplateView(&locals[4])->FindFieldById(0x3010);
        return local30.ReadDword((unsigned int*)field2, &line);
    }
    return 0;
}

// From src/Conversation/0x007EFC70_Conversation_IsLineSkip.cpp
// FUNCTION: 0x007EFC70
bool Conversation::IsLineSkip(int line)
{
    unsigned char local21 = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* sr = (Gff4::StructReader*)(GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(local10))->FindFieldById(0x2fb6);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}

// From src/Conversation/0x007EFE40_Conversation_GetLineStageAtCurrentLocation.cpp
// FUNCTION: 0x007EFE40
bool Conversation::GetLineStageAtCurrentLocation(unsigned int line)
{
    unsigned char local21 = 0;
    int local20[4];
    Gff4::StructReader* sr = (Gff4::StructReader*)(GetLine(local20, line));
    int local10[4];
    void* field = ((Gff4::TemplateView*)sr->GetTemplateView(local10))->FindFieldById(0x2f48);
    unsigned char v = sr->ReadByte(field, &local21);
    return v != 0;
}

// From src/Conversation/0x007EFE90_Conversation_GetLineActiveCount.cpp
// FUNCTION: 0x007EFE90
unsigned int Conversation::GetLineActiveCount(unsigned int line)
{
    int local20[4];
    int local10[4];
    void* list[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x30d4);
    reader->ReadList(list, field);
    if (list[0] != 0) {
        return *(unsigned int*)list[0];
    }
    return 0;
}

// From src/Conversation/0x007EFEF0_Conversation_GetLineActiveKeyTag.cpp
// FUNCTION: 0x007EFEF0
void* Conversation::GetLineActiveKeyTag(unsigned int line, unsigned int index)
{
    void* defaultValue = &DAT_00adef14;
    int local40[4];
    int local30[4];
    int local50[4];
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(local40, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local30))->FindFieldById(0x30d4);
    reader->ReadList(local50, field);
    // Expose the header method's hidden result buffer to retain its returned pointer.
    typedef Gff4::StructReader* (Gff4::ListReader::*GetStructElementOut)(void*, unsigned int);
    Gff4::StructReader* elem
        = (reinterpret_cast<Gff4::ListReader*>(local50)
                ->*reinterpret_cast<GetStructElementOut>(&Gff4::ListReader::GetStructElement))(local20, index);
    void* field2 = ((Gff4::TemplateView*)elem->GetTemplateView(local10))->FindFieldById(0x2f46);
    return elem->ReadStringPtr(field2, &defaultValue);
}

// From src/Conversation/0x007EFF80_Conversation_GetLineActiveValueTag.cpp
// FUNCTION: 0x007EFF80
int Conversation::GetLineActiveValueTag(unsigned int line, unsigned int index)
{
    unsigned int value = 0;
    int list[4];
    int local40[4];
    int local30[4];
    int local10[4];
    Gff4::StructReader* reader = (Gff4::StructReader*)(GetLine(local40, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local30))->FindFieldById(0x30d4);
    reader->ReadList(list, field);
    Gff4::StructReader* elem
        = (Gff4::StructReader*)&(const Gff4::StructReader&)((Gff4::ListReader*)list)->GetStructElement(index);
    void* field2 = ((Gff4::TemplateView*)elem->GetTemplateView(local10))->FindFieldById(0x2f47);
    return elem->ReadDword((unsigned int*)field2, &value);
}

// From src/Conversation/0x007F0010_Conversation_GetLineCount.cpp
// FUNCTION: 0x007F0010
int Conversation::GetLineCount()
{
    Gff4::StructReader root;
    int tmp[3];
    reinterpret_cast<Gff4::ImageView*>(reinterpret_cast<char*>(this) + 0x20)->GetRootStructReader(&root);
    int* p = (int*)root.GetListPtrById(tmp, 0x2ee2);
    if (*p != 0) {
        return *(int*)*p;
    }
    return 0;
}

// From src/Conversation/0x007F0120_Conversation_GetLineIcon.cpp
// FUNCTION: 0x007F0120
int Conversation::GetLineIcon(int lineIndex)
{
    unsigned int value = 0;
    int lineBuf[4];
    int viewBuf[4];
    Gff4::StructReader* line
        = (Gff4::StructReader*)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(lineBuf, lineIndex));
    void* field = reinterpret_cast<Gff4::TemplateView*>(line->GetTemplateView(viewBuf))->FindFieldById(0x2fad);
    return line->ReadDword(static_cast<unsigned int*>(field), &value);
}

// From src/Conversation/0x007F0170_Conversation_GetLineStageName.cpp
// FUNCTION: 0x007F0170
void* Conversation::GetLineStageName(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int local20[4];
    int local10[4];
    Gff4::StructReader* line
        = (Gff4::StructReader*)(((Conversation*)((char*)this + 0x20))->GetLine(local20, lineIndex));
    void* field = ((Gff4::TemplateView*)line->GetTemplateView(local10))->FindFieldById(0x2f44);
    return line->ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x007F01C0_Conversation_GetLineSlideShowTexture.cpp
// FUNCTION: 0x007F01C0
void* Conversation::GetLineSlideShowTexture(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int local20[4];
    int local10[4];
    Gff4::StructReader* r
        = (Gff4::StructReader*)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local10, lineIndex));
    unsigned int fieldId = 0x2fba;
    void* field = ((Gff4::TemplateView*)r->GetTemplateView(local20))->FindFieldById(fieldId);
    return r->ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x007F03D0_Conversation_GetLineSpeakerTag.cpp
// FUNCTION: 0x007F03D0
void* Conversation::GetLineSpeakerTag(int lineIndex)
{
    void* defaultValue = &DAT_00adef14;
    int tmp1[4];
    int tmp2[4];
    Gff4::StructReader* line
        = (Gff4::StructReader*)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(tmp1, lineIndex));
    void* field = ((Gff4::TemplateView*)line->GetTemplateView(tmp2))->FindFieldById(0x2faa);
    return line->ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x007F05B0_Conversation_WasLineUsedThisConversation.cpp
// FUNCTION: 0x007F05B0
bool Conversation::WasLineUsedThisConversation(int line)
{
    unsigned int value = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader
        = (Gff4::StructReader*)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line));
    void* field = reinterpret_cast<Gff4::TemplateView*>(reader->GetTemplateView(local10))->FindFieldById(0x2fae);
    if (reader->ReadDword(static_cast<unsigned int*>(field), &value) == 1) {
        return usedLines.VectorContains((unsigned int&)line);
    }
    return false;
}

// From src/Conversation/0x007F0770_Conversation_MarkParticipantForRemoval.cpp
// FUNCTION: 0x007F0770
void Conversation::MarkParticipantForRemoval(unsigned int objectId)
{
    void* p = FindParticipant(objectId);
    if (p != 0) {
        *((char*)p + 5) = 1;
    }
}

// From src/Conversation/0x007F0930_Conversation_HasParticipant.cpp
// FUNCTION: 0x007F0930
bool Conversation::HasParticipant(unsigned int objectId)
{
    if (ending != 0)
        return false;
    return FindParticipant(objectId) != 0;
}

// From src/Conversation/0x007F1640_Conversation_MarkLineUsedThisConversation.cpp
// FUNCTION: 0x007F1640
void Conversation::MarkLineUsedThisConversation(int line)
{
    unsigned int local24 = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader
        = (Gff4::StructReader*)(reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fae);
    unsigned int r = reader->ReadDword(static_cast<unsigned int*>(field), &local24);
    if (r == 1) {
        usedLines.push_back(reinterpret_cast<const unsigned int&>(line));
    }
}

// From src/Conversation/0x007F1700_Conversation_MarkLineSeenInGame.cpp
// FUNCTION: 0x007F1700
void Conversation::MarkLineSeenInGame(int line)
{
    unsigned int dw = 0;
    int buf1[4];
    int buf2[4];
    Conversation* dlg = reinterpret_cast<Conversation*>(&dlgData);
    Gff4::StructReader* reader = (Gff4::StructReader*)(dlg->GetLine(buf1, line));
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf2))->FindFieldById(0x2fae);
    if (reader->ReadDword(static_cast<unsigned int*>(field), &dw) == 2) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            PushBackUnique(party->seenLines, dlg->GetLineText(line).unk04);
        }
    }
}

// From src/Conversation/0x007F1E90_Conversation_BindParticipant.cpp
// FUNCTION: 0x007F1E90
bool Conversation::BindParticipant(unsigned int objectId)
{
    AddParticipant(objectId);
    char* p = reinterpret_cast<char*>(FindParticipant(objectId));
    if (p[4] == 0) {
        CAmbientDialogManager::Get()->Clear(objectId, 0, 0);
        BindObjectForSceneByObjectId(objectId);
        *reinterpret_cast<float*>(p + 0xc) = 0.0f;
        *reinterpret_cast<int*>(p + 8) = -1;
        *reinterpret_cast<int*>(p + 0x10) = -1;
        p[5] = 0;
        p[4] = 1;
    }
    return true;
}

// From src/Conversation/0x0068D840_Conversation_GetLine.cpp
// FUNCTION: 0x0068D840
void* Conversation::GetLine(void* out, unsigned int index)
{
    Gff4::StructReader root;
    int buf[3];
    reinterpret_cast<Gff4::ImageView*>(this)->GetRootStructReader(&root);
    int* list = (int*)root.GetListPtrById(buf, 0x2ee2);
    int ref[4];
    int ref2[4] = { list[1], list[2], 0, 0 };
    char* item = (char*)list[0] + index * 8;
    int v = *(int*)(item + 8);
    ref[0] = ref2[0];
    ref[3] = *(unsigned short*)(item + 4);
    ref[2] = v;
    ref[1] = ref2[1];
    reinterpret_cast<Gff4::GenericRef*>(&ref[0])->GetStructReader(out);
    return out;
}
