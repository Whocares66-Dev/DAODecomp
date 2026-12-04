#include "Gff4/Block.h"
#include "Gff4/ListPtr.h"
#include "VC8StringOperations.h"
#include "ECBase/ECDynArray.h"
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
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include <intrin.h>
#include <vector>
#include <string>
#include <cstring>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"
#include "ResourceHandle.h"
#include "EclipseGame.h"
#include "Quaternion.h"
#include "CutscenePlayer.h"

extern const unsigned int DAT_00AF046C;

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

// From src/Conversation/0x0068CFD0_Conversation_GetVOBank.cpp
// FUNCTION: 0x0068CFD0
void *Conversation::GetVOBank()
{
    void *defaultValue = L"";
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
    ref.typeIndex = *(unsigned short *)(item + 4);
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
    Gff4::TemplateView local10;
    Gff4::StructReader *reader =
        (Gff4::StructReader *)(reinterpret_cast<Conversation *>(&dlgImage.data)->GetLine(local20, lineIndex));
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local10))
                      ->FindFieldById(Gff4::FieldId::ConversationLineNoVOIngame);
    unsigned char v = reader->ReadByte(field, &flag);
    return v != 0;
}

// From src/Conversation/0x007E2A70_CutscenePlayer_CutscenePlayer.cpp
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

// The line getters use the embedded GFF image as their receiver.

enum DialogueLineResult
{
    DialogueFailed = -1,
    DialoguePassed,
    DialogueShown
};
