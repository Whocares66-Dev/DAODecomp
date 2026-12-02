#include "Gff4/Block.h"
#include "Gff4/ListPtr.h"
#include "VC8StringOperations.h"
#include "ECBase/ECDynArray.h"
template <> bool std::vector<unsigned int>::empty() const;
template <> void std::vector<unsigned int>::_Tidy() throw();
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

extern unsigned short DAT_00adef14;
extern int DAT_00af046c;

template <> void std::vector<Conversation::Participant>::push_back(const Conversation::Participant &value);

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
    Gff4::GenericRef ref = {value->block, value->imageSize, value->a, static_cast<unsigned short>(value->unkC)};
    ref.GetStructReader(reinterpret_cast<unsigned int *>(&reader));
}

// From src/Conversation/0x0068CFD0_Conversation_GetVOBank.cpp
// FUNCTION: 0x0068CFD0
void *Conversation::GetVOBank()
{
    void *defaultValue = &DAT_00adef14;
    Gff4::StructReader root;
    Gff4::TemplateView tmp;
    reinterpret_cast<Gff4::ImageView *>(reinterpret_cast<char *>(this) + 0x20)->GetRootStructReader(&root);
    void *field = reinterpret_cast<Gff4::TemplateView *>(root.GetTemplateView(&tmp))
                      ->FindFieldById(Gff4::FieldId::ConversationVOBank);
    return root.ReadStringPtr(field, &defaultValue);
}

// From src/Conversation/0x0068D840_Conversation_GetLine.cpp
// FUNCTION: 0x0068D840
void *Conversation::GetLine(void *out, unsigned int index)
{
    Gff4::StructReader root;
    int buf[3];
    reinterpret_cast<Gff4::ImageView *>(this)->GetRootStructReader(&root);
    int *list = (int *)root.GetListPtrById(buf, Gff4::FieldId::ConversationLineList);
    Gff4::GenericRef ref;
    int ref2[4] = {list[1], list[2], 0, 0};
    char *item = (char *)list[0] + index * 8;
    int v = *(int *)(item + 8);
    ref.block = (Gff4::Block *)ref2[0];
    ref.unkC = *(unsigned short *)(item + 4);
    ref.a = v;
    ref.imageSize = ref2[1];
    ref.GetStructReader((unsigned int *)out);
    return out;
}

// From src/Conversation/0x0068D8A0_Conversation_IsLineNoVOIngame.cpp
// FUNCTION: 0x0068D8A0
bool Conversation::IsLineNoVOIngame(unsigned int lineIndex)
{
    unsigned char flag = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local20, lineIndex));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(local10))
                      ->FindFieldById(Gff4::FieldId::ConversationLineNoVOIngame);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}

// From src/Conversation/0x007E2A70_CutscenePlayer_CutscenePlayer.cpp
#include "ResourceHandle.h" // verified class header (tools/adopt.py)
#include "Resources.h"      // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include "Quaternion.h"     // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h" // verified class header (tools/adopt.py)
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

#include "ECBase/ECDynArray.h"
#include "CutscenePlayer.h"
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

// FUNCTION: 0x007E2A70
CutscenePlayer::CutscenePlayer(Gff4::StructReader *gff4Struct, const ECBase::ECString &name)
    : area(0), fps(30.0f), runTime(0.0f), clock(0.0f), accumulator(0.0f), lastFrame(0), ended(false), scene(0),
      savedScene(0), savedShadowRangeSq(g_shadowRangeOverrideSq), lightOcclusion(false), name(), stageResRef(),
      viewOrientation((InitializePosition(viewPosition), 0), 0, 0, 1), viewFov(45.0f), state(2), ownsScene(0), flags(0),
      stageOrientation((InitializePosition(stagePosition), 0), 0, 0, 1), stageResource(), stageData(0), stageSize(0),
      endScript(), speakingLines(0), bindRecords(), usedObjectIds(), cutsceneResource(), holdAtEnd(false),
      yieldWhileBinding(true), seekMode(false), playedThrough(false), showLoadingScene(true), animSoundEvents(true),
      periodicRealignment(false), animatic(), blendtree(), blendtreeName(), unk178(0), henchmanCounter(0),
      skipMarkers((InitializePosition(conversationTurnOffset), 0)), soundProjects(), jumpTarget(0.0f), skipped(false),
      preloads(), actors(), cameraActor(0), lodCurves(), lodOriginOri((InitializePosition(lodOriginPos), 0), 0, 0, 1),
      henchmanTag(), henchmanActor(0)
{
    ClearActions(henchmanActions);
    conversation = 0;
    lineId = -1;
    ownerId = 0xffffffff;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->captureFrameRate != 0.0f)
        {
            fps = EclipseGame::Get()->captureFrameRate;
        }
    }
    this->name = name;
    Load(gff4Struct, true);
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
    ref.unkC = static_cast<unsigned short>(type);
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
        int fieldOffset = field->unk08;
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
