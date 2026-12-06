// The original translation unit of the object 0x00474050..0x0048F720 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define DAO_DEFINE_ACHIEVEMENT_DEFAULT
#include <limits>
#include "ECBase/ECDynArray.h"

namespace ECResMan
{
class ErfSource;

} // namespace ECResMan
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "ContentManager.h"
#include "LockerManager.h"
#include "LockerUploadRequest.h"
#include "HttpManager.h"
#include "Online/HttpRequest.h"
#include "GUI/GUICommunityFeatures.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUILogin.h"
#include "GUI/GUIScene.h"
#include "GameModeController.h"
#include "EclipseGame.h"
#include "AddInsManager.h"
#include "ModuleResourceManager.h"
#include "C2DASource.h"
#include "CRules.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "SoundManager.h"
#include "Fesl/FeslUnknown_0043AED0.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslDate.h"
#include "Fesl/AccountInfo.h"
#include "Fesl/NameRequest.h"
#include "Fesl/IntrusiveList.h"
#include "Fesl/AchievementDefinition.h"
#include "Fesl/GameRecord.h"
#include "Fesl/StatsReader.h"
#include "Fesl/TelemetryManagerImpl.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "BuildVersion.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/Aliases.h"
#include "ECResMan/ErfSource.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "LocString.h"
#include "PopupData.h"

bool IsLogSuppressed();

void OnlineDebugOutput(int, const char *);

#include "ReConnectMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include <algorithm>
#include "dao_vc8_intrin.h"
#include <new>
#include <psapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wininet.h>
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "IniFile.h"
#pragma hdrstop

// The section owns a list whose fallback is passed to its constructor by value.
template <> inline ListDefault::pair() : first(), second(ECBase::ECString())
{
}

template <> __declspec(noinline) inline bool SmartData::Attribute<bool, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

template <> inline short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

template <> ECBase::ECString SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText();

class AbilityInstance;

template <> ECBase::ECString SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();

extern CClientExoApp *g_clientExoApp;

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

extern AddInsManager g_addInsManager;

extern ECBase::ECString g_emptyString;

const char *g_localeCodes[24] = {"en_US", "en_UK", "zh_CN", "zh_TW", "cs", "da", "nl", "fi",
                                 "fr_FR", "de",    "el",    "hu",    "it", "ja", "ko", "no",
                                 "pl",    "pt_PT", "pt_BR", "ru",    "es", "sv", "th", "fpla"};

extern const unsigned int DAT_00AF0440;

extern const int DAT_00AF0454;

ServiceHubImpl *FUN_0041E250();

#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/TextList.h"
#include "Fesl/FeslStatService.h"
#include "ATL/CAtlException.h"
#include "ATL/CW2AEX.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/SessionSettings.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "Fesl/AchievementManager.h"
#include "Fesl/TxnService.h"
#include "Fesl/LegacyCommand.h"
#include "PRCGUIShared.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "ECBase/ECDynArrayOps.h"

void FUN_00427E20();

void FUN_0042EBD0();

namespace DirtySDK
{
struct LockerApiRef;

void LockerApiAbort(LockerApiRef *p);

} // namespace DirtySDK

namespace DateTimeLocalization
{
void __cdecl FormatDate(unsigned __int64 time, void *outString);

} // namespace DateTimeLocalization
template <> inline ECBase::ECDynArray<Online::DatedRecord>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<OnlineFeatures::Achievement>::~ECDynArray()
{
}

OnlineFeatures::Achievement ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;

#include "DADM.h"
#include "DADM/PacketBuffer.h"
#include "StartDADMServiceTask.h"
#include "Multithreading/ThreadManager.h"
#include "VC8VectorAccess.h"
#include "Offer.h"
#include "PRCDownloadingContent.h"
#include "ECResMan/ResMan.h"
#include <windows.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include "ECBase/ECString.h"
#include <tinyxml.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);

} // namespace ECResMan
#define LOG(line, ...)                                                                                                 \
    if (!IsLogSuppressed() && EngineServices::Get())                                                                   \
    ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\DADM.cpp", line, 14, __VA_ARGS__)

inline StartDADMServiceTask::StartDADMServiceTask(DADM *service) : Multithreading::Task(4)
{
    dadm = service;
    started = 0;
}

__forceinline DWORD ClampPort(DWORD x, DWORD lo, DWORD hi)
{
    return (((x) > (lo) ? (x) : (lo)) < (hi) ? ((x) > (lo) ? (x) : (lo)) : (hi));
}

#include "MessageRegistryRows.h"
#include "Messages/MessageReceiver.h"
#include "Messages/PostedMessage.h"
#include "PartyBackpackChangedMessage.h"

extern MessageRegistry *g_messageRegistry;

#include "Online/EntitlementInfo.h"
#include "StringTable.h"

Messages::ClassInfo ReConnectMessage::s_classInfo = {-1, 0};

unsigned int ReConnectMessage::GetType::s_guard;

int __cdecl atexit(void(__cdecl *func)(void));

#include "PRCInstalledContent.h"

// 0x00474710 OnlineFeatures::MapTelemetryCategory moved to src/Online/OnlineFeatures.cpp (SAMEUNIT with
// SendOnlineTelemetry 0x0047D4D0).

// From src/Online/0x00474560_ATL_AtlThrowImpl.cpp
// best attempt, score 4 (0 = match), Claude Haiku: Score 4: 0 of the first 23
// bytes differ; the only difference is an extra int3 at +0x17 (our function is
// 24 bytes, original 23). Body is 'throw hr;' with int param (int gives _TI1H,
// long gives _TI1J, so int is right). Tried: explicit
// _CxxThrowException(&hr,&DAT_00B96CD4) (register eax/ecx differs),
// __declspec(noreturn) on the function and on the callee, long param, inline
// __stdcall (dropped: no call site), a following dummy function (int3 stays).
// Suspect the int3 is MSVC's unreachable filler after the throw that the
// original build omitted; the source shape that avoids it is unknown. Candidate
// for 0x00474560 ATL::AtlThrowImpl. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the
// function.

void __stdcall _CxxThrowException(void *pExceptionObject, void *pThrowInfo);

extern char DAT_00B96CD4;

#include "Gff4/Block.h"
#include "CBWCBlowFish/Block.h"
#include "Data/StructAccessor.h"
#include "Gff4/File.h"
#include "Quaternion.h"
#include "Map.h"
#include "ECMemory/Pools.h"
#include <wchar.h>

// GFF4 primitive field type codes (low 16 bits of a type word).

namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};

} // namespace

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);

} // namespace Data

namespace Gff4
{
ECBase::ECString __cdecl ReadChildString(void *block, unsigned int offset);

void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

void *__cdecl CopyVector3(void *out, void *block, unsigned int offset);

unsigned int __cdecl ReadUint32(void *block, unsigned int offset);

} // namespace Gff4
template __declspec(noinline) Map<unsigned int, Gff4::Block *>::Map(Gff4::Block *); // 0x004DC000

#include "Math/PointUA4f.h"
#include "SmartData/Attribute.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "ScriptVariableTable.h"
#include "CGameObject.h"
#include "MapObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include "Gff4/TemplateView.h"

namespace Gff4
{
struct SaveprofileTemplateArg
{
    Template *builder;
};

struct SaveprofileFileArg
{
    RootedFile *file;
};

int __fastcall DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file);

void *ReadStringPtrAt(void *base, int offset);

int __fastcall DefineSaveprofileAchievementStruct(void *context, SaveprofileFileArg arg);

unsigned int __cdecl DefineMapTravelPointStruct(void *builder);

unsigned int __cdecl DefinePlayerStruct(void *builder);

unsigned int __cdecl DefineWorldMapStruct(RootedFile *file);

unsigned int __cdecl DefineMapLocationStruct(RootedFile *file);

unsigned int __cdecl DefineModuleStruct(RootedFile *file);

int __fastcall DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file);

int __fastcall DefineSaveprofileAddinTokenStruct(void *context, SaveprofileFileArg arg);

int __fastcall DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file);

void __cdecl SwapMatrix4x4fArray(void *data, int count);

} // namespace Gff4
static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

#include "TintBlock.h"
#include <xmmintrin.h>

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)
{
    return field->offset;
}

static __forceinline Gff4::Field *Find(Gff4::BlockRef *ref, Gff4::TemplateView *out, unsigned int id)
{
    Gff4::File *file = ref->block->file;
    return file->GetTemplateViewRef(out, ref->offset)->FindFieldById(id);
}

static __forceinline unsigned int AddOffset(unsigned int a, unsigned int b)
{
    return a + b;
}

static __forceinline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                                   unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static __forceinline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset,
                                           unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
}

#include "Core/ListQueue.h"
#include "NameSlot.h"
#include "Multithreading/Mutex.h"
#include "RandomGenerator.h"
#include <utility>
#include "Console/Console.h"
#include "GraphicsStructures/Font.h"
#include "CGameObjectArray.h"
#include "World.h"
#include "GraphicsDriver.h"
#include "SoundProjectMap.h"
#include "CAppearance.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CGameEffect.h"
#include "CScriptEvent.h"
#include "CItem.h"
#include "CCItem.h"
#include "CommandParameterBlock.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "Equipment.h"
#include "GUI/GUILoading.h"
#include "QuickslotEntry.h"
#include "SetFullScreenGUIMessage.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include <intrin.h>
#include "CCParty.h"
#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"

extern const int DAT_00B5940C;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);

template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

#include "AddInItem.h"
#include "DateTimeLocalization.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// Defined out of line in src/Core/ECDynArrayInstantiations.cpp (0x00478140).
template <> void *ECBase::ECDynArray<AddInItem>::At(unsigned int);

#include <stddef.h>
#include "AddInRecord.h"
#include "XMLParser2/XMLAttributes.h"

namespace Online
{
void __cdecl ParseReleaseDate(ECBase::ECString &);

} // namespace Online

namespace
{
typedef AddInItem StdLayoutClass0;

typedef char StdOffset0_w00[offsetof(StdLayoutClass0, w00) == 0x0 ? 1 : -1];

typedef char StdOffset0_w1c[offsetof(StdLayoutClass0, w1c) == 0x1C ? 1 : -1];

typedef char StdOffset0_w118[offsetof(StdLayoutClass0, w118) == 0x118 ? 1 : -1];

typedef char StdOffset0_presentationFlags[offsetof(StdLayoutClass0, presentationFlags) == 0x134 ? 1 : -1];

typedef char StdOffset0_value148[offsetof(StdLayoutClass0, value148) == 0x148 ? 1 : -1];

typedef char StdOffset0_w14c[offsetof(StdLayoutClass0, w14c) == 0x14C ? 1 : -1];

typedef char StdOffset0_itemFlags[offsetof(StdLayoutClass0, itemFlags) == 0x1A0 ? 1 : -1];

typedef char StdOffset0_textureQuality[offsetof(StdLayoutClass0, textureQuality) == 0x1AC ? 1 : -1];

typedef char StdOffset0_v1b0[offsetof(StdLayoutClass0, v1b0) == 0x1B0 ? 1 : -1];

typedef char StdOffset0_v1c0[offsetof(StdLayoutClass0, v1c0) == 0x1C0 ? 1 : -1];

typedef char StdSize0[sizeof(StdLayoutClass0) == 0x1D0 ? 1 : -1];

typedef char StdSizePrereq[sizeof(PrereqItem) == 0x40 ? 1 : -1];

typedef char StdSizePRC[sizeof(PRCItem) == 0x20 ? 1 : -1];

} // namespace

namespace DateTimeLocalization
{
void __cdecl FormatDate(unsigned long long time, ECBase::ECString &outString);

} // namespace DateTimeLocalization
#include "ECFileAccess/ImageTextInfo.h"

namespace Online
{
class XMLAttributesPair
{
  public:
    int pad0[2];
    XMLParser2::XMLAttributes first;
    XMLParser2::XMLAttributes second;
    ~XMLAttributesPair();
};

} // namespace Online
#include "Online/DatedRecord.h"
#include "AddInItemPriorityLess.h"

template <class T> struct VectorLayout
{
    void *unk0;
    T *first;
    T *last;
    T *end;
};

#include "Online/TextTable.h"
#include <map>
#include "Online/NameValueMap.h"
#include <sstream>
#include "SetCameraPresetMessage.h"
#include "OnMinimapScaleChangedMessage.h"
#include "Messages/ClassInfo.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GUICursorLeftButtonDblClickMessage.h"
#include "RefreshBalanceAndEntitlementsMessage.h"
#include "BuyDownloadMessage.h"
#include "InstallContentMessage.h"
#include "DisplayInformationDialogMessage.h"
#include "RetryDownloadOrInstallMessage.h"
#include "OpenTechnicalHelpMessage.h"
#include "SetOfferSeenMessage.h"
#include "SetAddInSeenMessage.h"
#include "UpdateGameMessage.h"
#include "GUI/PrintToConsoleMessage.h"
#include "GUI/PrintToLogMessage.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "GUI/RunConsoleCommandMessage.h"
#include "GUI/RunClientScriptMessage.h"
#include "GUI/RunScriptMessage.h"
#include "GUI/SetCursorMessage.h"
#include "GUIDialogResultMessage.h"
#include "LoadModuleSkipUnauthorizedMessage.h"
#include "DoLoginMessage.h"
#include "DoLogoutMessage.h"
#include "DoCancelLoginMessage.h"
#include "ErrorResultMessage.h"
#include "UpdateCountrySelectionMessage.h"
#include "CancelAccountCreationMessage.h"
#include "ViewTOSMessage.h"
#include "CancelTOSMessage.h"
#include "AcceptTOSMessage.h"
#include "HandleOptionChangesMessage.h"
#include "SetForwardingIdMessage.h"
#include "RetrieveAchievementListMessage.h"
#include "RetrieveAchievementInfoMessage.h"
#include "ClearAchievementStatusMessage.h"
#include "RetrieveScreenshotListMessage.h"
#include "SelectScreenshotMessage.h"
#include "UploadSelectedScreenshotsMessage.h"
#include "DeleteSelectedScreenshotsMessage.h"
#include "UnselectAllScreenshotsMessage.h"
#include "ScreenshotInfoChangedMessage.h"
#include "GUICanDeleteSSMessage.h"
#include "FilterScreenshotListMessage.h"
#include "LoadScreenshotInfoMessage.h"
#include "HideAlertMessage.h"
#include "HideUberAlertMessage.h"
#include "SetActiveQuestMessage.h"
#include "WorldMapClosedMessage.h"
#include "WorldMapPreTransitionMessage.h"
#include "WorldMapSwapMapsMessage.h"
#include "ScriptDialogResultMessage.h"
#include "SetQuickslotMessage.h"
#include "ShowBookContentsMessage.h"
#include "ShowBookFrontMessage.h"
#include "HideBookFrontMessage.h"
#include "HideBookBackMessage.h"
#include "FindAbilityChainsMessage.h"
#include "AreaTransitionMessage.h"
#include "ShowItemExamineMessage.h"
#include "DeleteScreenshotsMessage.h"
#include "UploadScreenshotsMessage.h"
#include "SelectNoneAllScreenshotsMessage.h"
#include "AddInEnableMessage.h"
#include "AddInDisableMessage.h"
#include "AddInDetailsMessage.h"
#include "AddInStatusMessage.h"
#include "GoToRedeemCodeMessage.h"
#include "GUIPRCDialogResultMessage.h"
#include "ConfirmPurchaseMessage.h"
#include "CancelPurchaseMessage.h"
#include "CountIngredientsMessage.h"
#include "CraftItemMessage.h"
#include "FadeCompleteMessage.h"
#include "TestMessage.h"
#include "PartyPlotItemsChangedMessage.h"
#include "ContainerChangedMessage.h"
#include "SelectedGUICharacterChangedMessage.h"
#include "SetItemListFilterMessage.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "SetBackpackSortMessage.h"
#include "CharGenSelectLevelupClassMessage.h"
#include "CharGenResetCreatureMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectSpecializationMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenStartAppearanceSceneMessage.h"
#include "CharGenSelectAppearanceAndSoundSetMessage.h"
#include "CharGenSelectNameMessage.h"
#include "CharGenUpdateBeardMessage.h"
#include "CharGenUploadInfoMessage.h"
#include "CharGenSaveInfoMessage.h"
#include "PerformAbilityMessage.h"
#include "GiftItemMessage.h"
#include "RequestTargetMessage.h"
#include "SkipDialogMessage.h"
#include "SelectResponseMessage.h"
#include "SelectCharacterMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "SelectPartyMemberIndexMessage.h"
#include "ToggleFullPartySelectMessage.h"
#include "ToggleHoldPartyMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "SelectHostileUnderCursorMessage.h"
#include "ShowPartyPickerMessage.h"
#include "CenterOnMainPartyMemberMessage.h"
#include "CenterOnObjectUnderCursorMessage.h"
#include "CenterOnObjectMessage.h"
#include "SetGameModeMessage.h"
#include "AcceptChantersQuestMessage.h"
#include "ClearChanterBoardMessage.h"
#include "ApplyPartyPickerChangesMessage.h"
#include "MakeDonationMessage.h"
#include "MarkCodexAsReadMessage.h"
#include "MarkAllCodexAsReadMessage.h"
#include "PerformDefaultActionOnTargetMessage.h"
#include "PerformSecondaryActionOnTargetMessage.h"
#include "PreMoveCharacterToLocationMessage.h"
#include "MoveCharacterToLocationMessage.h"
#include "ToggleRunWalkMessage.h"
#include "ToggleTacticalCameraMessage.h"
#include "FocusCameraOnObject.h"
#include "CursorMovedMessage.h"
#include "GUICursorLeftButtonDownMessage.h"
#include "GUICursorLeftButtonUpMessage.h"
#include "GUICursorMiddleButtonDownMessage.h"
#include "GUICursorMiddleButtonUpMessage.h"
#include "GUICursorMiddleButtonDblClickMessage.h"
#include "GUICursorRightButtonDownMessage.h"
#include "GUICursorRightButtonUpMessage.h"
#include "GUICursorRightButtonDblClickMessage.h"
#include "GUICursorMovedMessage.h"
#include "GUICursorScrollUpMessage.h"
#include "GUICursorScrollDownMessage.h"
#include "ActivateLinearTargetModeMessage.h"
#include "ActivateAnalogTargetModeMessage.h"
#include "SelectNextHostileTargetMessage.h"
#include "SelectPreviousHostileTargetMessage.h"
#include "SelectNextUsableObjectMessage.h"
#include "SelectPreviousUsableObjectMessage.h"
#include "SelectNextCreatureTargetMessage.h"
#include "SelectPreviousCreatureTargetMessage.h"
#include "IsValidTargetMessage.h"
#include "ToggleFullScreenGUIMessage.h"
#include "DisplayLastFullScreenGUIMessage.h"
#include "HideFullScreenGUIMessage.h"
#include "ToggleMainInterfaceMessage.h"
#include "HideGUIScreenMessage.h"
#include "PushGUIScreenMessage.h"
#include "PopGUIScreenMessage.h"
#include "ConsumeTutorialMessage.h"
#include "CycleFullScreenGUILeftMessage.h"
#include "CycleFullScreenGUIRightMessage.h"
#include "SetSaveLoadModeMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "ResumeGameMessage.h"
#include "LoadExternalSaveMessage.h"
#include "DeleteSaveGameMessage.h"
#include "SaveKeyFrameMessage.h"
#include "RefreshHeroesMessage.h"
#include "RefreshHeroesForImportMessage.h"
#include "SelectHeroMessage.h"
#include "DeleteHeroMessage.h"
#include "UpdateHeroAppearanceMessage.h"
#include "ImportHeroMessage.h"
#include "UsePlotActionMessage.h"
#include "CameraZoomInMessage.h"
#include "CameraZoomOutMessage.h"
#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "CancelAbilityTargetingMessage.h"
#include "PerformAbilityOnSelectedTargetMessage.h"
#include "PerformAbilityOnPlayerMessage.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"
#include "DisplayContextMenuMessage.h"
#include "HideContextMenuMessage.h"
#include "PerformUseObjectMessage.h"
#include "InventoryClosedMessage.h"
#include "PauseMessage.h"
#include "UnpauseMessage.h"
#include "UserTogglePauseMessage.h"
#include "RefreshCreditEntriesMessage.h"
#include "ShowCreditsMessage.h"
#include "AcquireItemMessage.h"
#include "AcquireAllItemsMessage.h"
#include "DropItemMessage.h"
#include "EquipItemMessage.h"
#include "UnequipItemMessage.h"
#include "SwitchWeaponSetMessage.h"
#include "SwitchWeaponSetNowMessage.h"
#include "DisplayFloatyMessage.h"
#include "ShowFloatyMessage.h"
#include "HideFloatyMessage.h"
#include "ShowAllFloatiesMessage.h"
#include "HideAllFloatiesMessage.h"
#include "SkipCutsceneMessage.h"
#include "SkipMovieMessage.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"
#include "ShutDownToStartMenuMessage.h"
#include "LeftThumbstickMessage.h"
#include "RightThumbstickMessage.h"
#include "TeleportPlayerMessage.h"
#include "DeathResurrectPartyMessage.h"
#include "ExitToStartMenuMessage.h"
#include "CharGenGoBackMessage.h"
#include "SetClientOptionMessage.h"
#include "CommitOptionsMessage.h"
#include "RestoreDefaultsMessage.h"
#include "NextPageMessage.h"
#include "PrevPageMessage.h"
#include "TakeScreenshotMessage.h"
#include "EnableObjectGlowMessage.h"
#include "DisableObjectGlowMessage.h"
#include "ShowAllGuiLabelsMessage.h"
#include "RawInputMessage.h"
#include "EnableKeyRemappingMessage.h"
#include "DisableKeyRemappingMessage.h"
#include "SubmitPartyChangesMessage.h"
#include "ExitPartyPickerMessage.h"
#include "UnselectPartyMemberMessage.h"
#include "ClearPartyPickerMessage.h"
#include "HideAbilityHeaderMessage.h"
#include "ShowAbilityHeaderMessage.h"
#include "OpenConsoleMessage.h"
#include "DirtyPresetMessage.h"
#include "LoadPresetMessage.h"
#include "SavePresetMessage.h"
#include "SetBehaviourMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"
#include "BuyItemMessage.h"
#include "SellItemMessage.h"
#include "CloseStoreMessage.h"
#include "CharGenStartMessage.h"
#include "ResetMessage.h"
#include "CharGenEndMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenAssignAbilityMessage.h"
#include "AutoLevelUpMessage.h"
#include "LoadSeededCharactersMessage.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "BeginAccountCreationFlowMessage.h"
#include "UpdateLanguageSelectionMessage.h"
#include "DoCreateAccountMessage.h"
#include <hash_map>

extern const unsigned int DAT_00AF0458;

static __forceinline Fesl::AchievementManager *GetProfileAchievementManager()
{
    return static_cast<Fesl::AchievementManager *>(FUN_0041E250()->GetManager0());
}

#include "ListWithDefault.h"

// Inline destructors emitted out of line for the constructors' unwinding.
// FUNCTION: 0x00474050 Fesl::ConnectionListener::~ConnectionListener
// FUNCTION: 0x00474080 Fesl::AchievementManagerListener::~AchievementManagerListener

template __declspec(noinline) std::vector<Online::DatedRecord>::~vector();

// From src/Messaging/0x004740B0_MessageRegistry_Get.cpp
// FUNCTION: 0x004740B0
MessageRegistry *MessageRegistry::Get()
{
    if (g_messageRegistry == 0)
    {
        g_messageRegistry = new MessageRegistry();
    }
    return g_messageRegistry;
}

// FUNCTION: 0x00474130
Online::HttpRecord::HttpRecord() : isPost(false), type(0)
{
}

// From src/Online/0x00474190_Online_EntitlementInfo_EntitlementInfo.cpp
// FUNCTION: 0x00474190
Online::EntitlementInfo::EntitlementInfo()
{
}

// From src/Online/0x004741E0_Online_EntitlementInfo_EntitlementInfo.cpp
// FUNCTION: 0x004741E0 Online::EntitlementInfo::~EntitlementInfo

#pragma inline_depth(0)
void dao_emit_EntitlementInfo_dtor(Online::EntitlementInfo *p)
{
    p->~EntitlementInfo();
}

#pragma inline_depth()
// From src/Resources/0x00474240_StringTable_GetStringAtOffset.cpp
// FUNCTION: 0x00474240
ECBase::ECString __cdecl StringTable::GetStringAtOffset(void *blob, int offset)
{
    const wchar_t *s;
    if (offset != -1)
        s = (const wchar_t *)((int)((StringTable *)blob)->data + 4 + offset);
    else
        s = L"";
    return ECBase::ECString(s);
}

template __declspec(noinline) std::vector<OnlineFeatures::Achievement>::~vector();

namespace
{
enum OnlineSceneId
{
    OnlineSceneTermsOfService = 0x35,
    OnlineSceneAchievementUnlocked = 0x37,
    OnlineSceneCommunityFeatures = 0x38,
};

enum LoginState
{
    LoginStateSuccess = 1,
    LoginStateConnectionUnavailable = 7,
};

enum OnlineHttpRequestType
{
    HttpRequestNewsletter = 0x19,
    HttpRequestServerStatus = 0x1a,
};

enum WalletBalanceStatus
{
    WalletBalanceUnavailable = -2,
};

enum TelemetryCategory
{
    TelemetryCategoryGame = 'GAME',
    TelemetryCategoryCharacter = 'CHAR',
    TelemetryCategoryEuts = 'EUTS',
    TelemetryCategoryHardware = 'HDWR',
    TelemetryCategoryOngm = 'ONGM',
    TelemetryCategoryGameContinuation = 'GMOR',
    TelemetryCategoryCharacterContinuation = 'CMOR',
    TelemetryCategoryEutsContinuation = 'EMOR',
    TelemetryCategoryHardwareContinuation = 'HMOR',
    TelemetryCategoryOngmContinuation = 'OMOR',
    TelemetryCategoryUnknownContinuation = 'UMOR',
};

enum TelemetryEvent
{
    TelemetryEventGameVersion = 'GVER',
    TelemetryEventCpuSpeed = 'HCPU',
    TelemetryEventDirectXVersion = 'HDXV',
    TelemetryEventGpu = 'HGPU',
    TelemetryEventResolution = 'HRES',
    TelemetryEventProcessMemory = 'HCPR',
    TelemetryEventSpeakerMode = 'HAUD',
    TelemetryEventLogout = 'LOGO',
    TelemetryEventLogin = 'LOGI',
};

// Fesl service interfaces used through virtual slots in OnlineFeatures.
class FeslConnectTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void *arg);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void BeginAccountCreation();
    virtual void vf3C();
    virtual void vf40();
    virtual void AcceptTermsOfService(bool accepted);
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void *out);
    virtual void vf58();
    virtual void vf5C();
    virtual void Log(int level, const char *msg);
    virtual void vf64();
    virtual const char *GetToken();
};

class FeslRecordTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual __int64 vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void *bytes, unsigned int count);
    virtual unsigned int vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual FeslRecordTarget *vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslRecordTarget *vf3C();
    virtual FeslRecordTarget *vf40();
    virtual void vf44();
    virtual FeslRecordTarget *vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void *flags, void *data, int count);
};

struct FeslRecordLocal
{
    inline __declspec(noinline) FeslRecordLocal() : value(0), flag(0)
    {
    }
    __int64 value;
    int flag;
};

class FeslAwardObject
{
  public:
    virtual void vf00();
    virtual const char *GetName();
};

class FeslOptionTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(unsigned char v);
};

static __forceinline void ReportLoginError(int error, OnlineFeatures *self)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->ShowErrorResult(error, 0, 0);
            }
        }
    }
    ECBase::ECString text = self->GetFeslErrorText(error, 0, 0);
}

static __forceinline OnlineFeatures::Achievement *AchievementAtInline(
    ECBase::ECDynArray<OnlineFeatures::Achievement> &arr, unsigned int i)
{
    if (!arr.RawFirst() || !(i < arr.InlineSize()))
        return &ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
    OnlineFeatures::Achievement *volatile *p = &arr.RawFirstRef();
    return &(*p)[i];
}

static __forceinline OnlineFeatures::Achievement &AchievementAtBarrier(
    ECBase::ECDynArray<OnlineFeatures::Achievement> &arr, const unsigned int &i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<OnlineFeatures::Achievement>::s_default;
    _ReadWriteBarrier();
    return arr.RawFirst()[i];
}

static __forceinline AddInRecord &UncheckedRecord(ECBase::ECDynArray<AddInRecord> &arr, unsigned int i)
{
    if (!arr.RawFirst() || i >= arr.InlineSize())
        return ECBase::ECDynArray<AddInRecord>::s_default;
    AddInRecord *volatile *p = &arr.RawFirstRef();
    return (*p)[i];
}

class ProfileFieldText
{
  public:
    __forceinline ProfileFieldText(const wchar_t *value)
    {
        get().ECString::ECString(value);
    }
    __forceinline ~ProfileFieldText() throw()
    {
        get().~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }

  private:
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
};

class WriteStringField
{
  public:
    ProfileFieldText text;
    __forceinline WriteStringField(Gff4::BlockRef &block, unsigned int id) : text(L"")
    {
        block.SetStringById(id, &text.get());
    }
};

class WriteEmptyFields
{
  public:
    __forceinline WriteEmptyFields(Gff4::BlockRef &rec) : field(WriteFirst(rec), Gff4::FieldId::SaveprofileContentUser)
    {
    }

  private:
    WriteStringField field;
    __forceinline Gff4::BlockRef &WriteFirst(Gff4::BlockRef &rec)
    {
        field.WriteStringField::WriteStringField(rec, Gff4::FieldId::SaveprofileContentToken);
        field.~WriteStringField();
        return rec;
    }
};

} // namespace
inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<OnlineFeatures, ReConnectMessage,
                                                        &OnlineFeatures::HandleMessage>
    ReConnectHandler;

static __forceinline ReConnectHandler *ConstructReConnectHandler(void *storage,
                                                                 bool (OnlineFeatures::*fn)(const ReConnectMessage &))
{
    ReConnectHandler *h = new (storage) ReConnectHandler();
    h->SetHandlerFn(fn);
    return h;
}

// FUNCTION: 0x00474290
OnlineFeatures::Achievement::Achievement()
{
    id = -1;
    sortOrder = 0;
    reserved11C = 0;
    currentCount = 0;
    points = 0;
    rowIndex = 0;
    requiredCount = 1;
    tableFlag = 0;
    isNew = 0;
    isOnline = 0;
    isSecret = 0;
    isUnlocked = 0;
    isDefaultGroup = 0;
}

// FUNCTION: 0x004743A0
OnlineFeatures::Achievement::~Achievement()
{
    sortOrder = 0;
    reserved11C = 0;
    currentCount = 0;
    points = 0;
    rowIndex = 0;
    id = 0;
    requiredCount = 1;
    tableFlag = 0;
    isNew = 0;
    isOnline = 0;
    isSecret = 0;
    isUnlocked = 0;
    isDefaultGroup = 0;
}

// From src/Messaging/0x004744B0_ReConnectMessage_GetType.cpp
// FUNCTION: 0x004744B0
void *ReConnectMessage::GetType()
{
    if ((ReConnectMessage::GetType::s_guard & 1) == 0)
    {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x004744E0_ReConnectMessage_InitType.cpp
// FUNCTION: 0x004744E0
void ReConnectMessage::InitType()
{
    if ((ReConnectMessage::GetType::s_guard & 1) == 0)
    {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// folded in the exe with Core::ListQueue<?>::PopFront (0x005671E0)
template <> inline __declspec(noinline) void *Core::ListQueue<void *>::PopFront() throw()
{
    if (!this->empty())
    {
        void *value = this->std::list<void *>::front();
        this->erase(this->begin());
        return value;
    }
    return defaultValue;
}

// The getter (0x00478290, one folded body) is out of line; defined after Update,
// so Update calls it with the standard convention but knows it only reads.
template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return value;
}

template <> ECBase::ECDynArray<OnlineRec84>::ECDynArray(unsigned int count);

template <> inline std::basic_string<wchar_t>::~basic_string()
{
    _Tidy(true);
}

namespace SmartData
{
template <class T> inline __declspec(noinline) void ValueToString(T *value, ECBase::ECString *outString)
{
    std::wstringstream stream;
    stream << *value;
    outString->Assign(stream.str().c_str());
}

} // namespace SmartData
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString result;
    short value = Get();
    SmartData::ValueToString<short>(&value, &result);
    return result;
}

template <> ECBase::ECString SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetText();

// Out of line in the exe for these elements (0x005B74E0, 0x00478240,
// 0x004782A0).
template <> void *ECBase::ECDynArray<int>::At(unsigned int n);

// FUNCTION: 0x00474500
// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass 0x0048D4B0.
inline __declspec(noinline) Messages::ClassInfo *OnlineFeatures::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

namespace ATL
{
__declspec(noreturn) void __cdecl AtlThrowImpl(int hr);

__declspec(noreturn) void __cdecl AtlThrowImpl(int hr);

// FUNCTION: 0x00474560
__declspec(noreturn) void __cdecl AtlThrowImpl(int hr)
{
    throw CAtlException(hr);
}

// FUNCTION: 0x00474580
void __cdecl AtlThrowLastWin32(void)
{
    int hr;

    hr = GetLastError();
    if (hr > 0)
    {
        hr = (hr & 0xffff) | 0x80070000;
    }
    AtlThrowImpl(hr);
}

} // namespace ATL
// FUNCTION: 0x004745A0
PopupData::PopupData()
{
}

// FUNCTION: 0x00474630
PopupData::~PopupData()
{
}

// FUNCTION: 0x004746C0
void OnlineFeatures::BeginConnect()
{
    if (isConnected == 0 && connectPending == 1)
    {
        FeslConnectTarget *target = (FeslConnectTarget *)FUN_0041E260();
        if (target != 0)
        {
            void *arg = p6EE8;
            connectAttempts = connectAttempts + 1;
            connectPending = 0;
            target->vf18(arg);
        }
    }
}

// FUNCTION: 0x00474700
void OnlineFeatures::BeginAccountCreationFlow()
{
    FeslConnectTarget *target = (FeslConnectTarget *)FUN_0041E260();
    target->BeginAccountCreation();
}

// FUNCTION: 0x00474710
unsigned int OnlineFeatures::MapTelemetryCategory(unsigned int code) const
{
    switch (code)
    {
    case TelemetryCategoryGame:
        return TelemetryCategoryGameContinuation;
    case TelemetryCategoryCharacter:
        return TelemetryCategoryCharacterContinuation;
    case TelemetryCategoryEuts:
        return TelemetryCategoryEutsContinuation;
    case TelemetryCategoryHardware:
        return TelemetryCategoryHardwareContinuation;
    case TelemetryCategoryOngm:
        return TelemetryCategoryOngmContinuation;
    default:
        return TelemetryCategoryUnknownContinuation;
    }
}

// FUNCTION: 0x00474770
unsigned char OnlineFeatures::SendOnlineRecords(void *data, int count)
{
    if (count > 0)
    {
        if (FUN_0041E250() != 0)
        {
            if (storeAvailable == 0)
            {
                ServiceHubImpl *t = FUN_0041E250();
                FeslRecordTarget *r = static_cast<FeslRecordTarget *>(t->GetManager0());
                if (r != 0)
                {
                    r->vf54(0, data, count);
                    return 1;
                }
            }
            else
            {
                ServiceHubImpl *t = FUN_0041E250();
                FeslRecordTarget *r = static_cast<FeslRecordTarget *>(t->GetManager5());
                if (r != 0)
                {
                    FeslRecordTarget *s = r->vf28();
                    if (s != 0)
                    {
                        FeslRecordLocal local[1];
                        ServiceHubImpl *t2 = FUN_0041E250();
                        FeslRecordTarget *r2 = static_cast<FeslRecordTarget *>(t2->GetManager5());
                        FeslRecordTarget *s2 = r2->vf28();
                        local[0].value = s2->vf08();
                        local[0].flag = 1;
                        ServiceHubImpl *t3 = FUN_0041E250();
                        FeslRecordTarget *r3 = static_cast<FeslRecordTarget *>(t3->GetManager0());
                        r3->vf54(&local, data, count);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00474870
void OnlineFeatures::SetPrcRebootFlag(unsigned char connecting)
{
    if (connecting == 0 && g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
        }
    }
    prcRebootFlag = connecting;
}

// FUNCTION: 0x004748B0
void OnlineFeatures::OnAuthNotReady()
{
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    connectAttempts = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x8fc, 0x2e,
                       L"No auth ready.");
        }
    }
}

// FUNCTION: 0x00474940
void OnlineFeatures::AcceptTermsOfService(bool termsAccepted)
{
    if (isConnected == 0)
    {
        if (g_clientExoApp != 0)
        {
            IGUISystem *gui = g_clientExoApp->guiSystem;
            if (gui != 0)
            {
                GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gui->Scene(ScriptConst::GUI_LOGIN));
                if (login != 0)
                {
                    login->HandleLoginState(LoginStateConnectionUnavailable);
                    return;
                }
            }
        }
    }
    else
    {
        if (FUN_0041E260() != 0)
        {
            FeslConnectTarget *target = (FeslConnectTarget *)FUN_0041E260();
            return target->AcceptTermsOfService(termsAccepted);
        }
    }
}

// FUNCTION: 0x004749A0
void OnlineFeatures::OnStoreAvailable()
{
    storeAvailable = 1;
}

// FUNCTION: 0x004749B0
void OnlineFeatures::OnAccountCreated(int a)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
            GUI::GUILogin *login =
                static_cast<GUI::GUILogin *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->StoreAccountCreationDetails();
            }
        }
    }
}

// FUNCTION: 0x004749F0
void OnlineFeatures::OnPersonaNameSuggested(void *a, void *b)
{
    Fesl::NameRequest request(static_cast<Fesl::TextListInterface *>(a)->GetAt(0), true, 0, 0);
    FUN_0041E260()->vf21(&request);
}

// FUNCTION: 0x00474A90
OnlineFeatures::Achievement::Achievement(const OnlineFeatures::Achievement &src)
    : str00(src.str00), str1C(src.str1C), isDefaultGroup(src.isDefaultGroup), id(src.id), rowIndex(src.rowIndex),
      points(src.points), str48(src.str48), str64(src.str64), str80(src.str80), str9C(src.str9C), strB8(src.strB8),
      strD4(src.strD4), strF0(src.strF0), isUnlocked(src.isUnlocked), isSecret(src.isSecret), isOnline(src.isOnline),
      isNew(src.isNew), requiredCount(src.requiredCount), currentCount(src.currentCount), tableFlag(src.tableFlag),
      reserved11C(src.reserved11C), sortOrder(src.sortOrder)
{
}

// FUNCTION: 0x00474C10
ECBase::ECDynArray<unsigned int> *OnlineFeatures::GetAchievementList()
{
    return &vec6F00;
}

// FUNCTION: 0x00474C20
bool OnlineFeatures::CanShowOnlineScreen(int scene)
{
    if (g_clientExoApp != 0)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        if (gmc != 0)
        {
            int mode = gmc->currentMode;
            switch (scene)
            {
            case ScriptConst::GUI_LOGIN:
            case ScriptConst::GUI_LOGIN_CONNECTED:
            case ScriptConst::GUI_LOGIN_NEW_ACCOUNT:
            case OnlineSceneTermsOfService:
                if (mode == ScriptConst::GM_COMBAT || mode == ScriptConst::GM_DEAD || mode == ScriptConst::GM_DIALOG ||
                    mode == ScriptConst::GM_CUTSCENE || mode == ScriptConst::GM_LOADING ||
                    mode == ScriptConst::GM_MOVIE)
                {
                    return false;
                }
                break;
            case OnlineSceneAchievementUnlocked:
                if (mode == ScriptConst::GM_DIALOG)
                    return false;
                if (mode == ScriptConst::GM_CUTSCENE)
                    return false;
                if (mode == ScriptConst::GM_LOADING)
                    return false;
                if (mode == ScriptConst::GM_MOVIE)
                    return false;
                if (mode == ScriptConst::GM_GUI)
                    return false;
                {
                    IGUISystem *gs = g_clientExoApp->guiSystem;
                    if (gs != 0)
                    {
                        GUI::GUIScene *o = gs->Scene(OnlineSceneAchievementUnlocked);
                        if (o != 0 && o->shown)
                        {
                            return false;
                        }
                    }
                }
                break;
            }
        }
    }
    return true;
}

// FUNCTION: 0x00474CE0
ECBase::ECString OnlineFeatures::GetOnlineToken()
{
    ECBase::ECString tok(L"");
    if (isLoggedIn == 0)
    {
        return g_emptyString;
    }
    FeslConnectTarget *p = (FeslConnectTarget *)FUN_0041E260();
    tok = ECBase::ECString(p->GetToken());
    return tok;
}

extern const unsigned int DAT_00AF0F9C;

extern const unsigned int DAT_00B0577C;

// FUNCTION: 0x00474DD0
void OnlineFeatures::ApplyAddInChanges(int unused)
{
    EclipseGame *game = EclipseGame::Get();
    AddInsManager *mgr = game->GetAddInManager();
    mgr->ApplyChanges();
}

// FUNCTION: 0x00474E10
inline __declspec(noinline) void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    *(unsigned int *)((unsigned char *)this->data + offset) = *value;
}

// FUNCTION: 0x00474F50 std::vector<Online::DatedRecord>::size

// FUNCTION: 0x00474F80 ECBase::ECDynArray<Achievement>::GetCount

// FUNCTION: 0x00474FB0 ECBase::ECDynArray<AddInRecord>::GetCount

// From src/Messaging/0x00475040_ReConnectMessage_Create.cpp
// FUNCTION: 0x00475040
void *__cdecl ReConnectMessage::Create()
{
    return new ReConnectMessage();
}

// FUNCTION: 0x004750A0 Online::HttpRecord::~HttpRecord
// FUNCTION: 0x00475100 Online::HttpRecord::HttpRecord

void dao_emit_HttpRecord_specials(Online::HttpRecord *dst, const Online::HttpRecord *src)
{
    new (dst) Online::HttpRecord(*src);
    dst->~HttpRecord();
}

namespace
{
typedef OnlineFeatures::Achievement AchievementT;

typedef std::random_access_iterator_tag RandomTag;

typedef std::forward_iterator_tag ForwardTag;

typedef std::_Nonscalar_ptr_iterator_tag NonscalarTag;

typedef std::_Range_checked_iterator_tag CheckedTag;

} // namespace
// FUNCTION: 0x00475170 Online::EntitlementInfo::EntitlementInfo

void dao_emit_EntitlementInfo_copy(Online::EntitlementInfo *dst, const Online::EntitlementInfo *src)
{
    new (dst) Online::EntitlementInfo(*src);
}

// FUNCTION: 0x004752A0 std::_Allocate<OnlineRec84>
template OnlineRec84 *std::_Allocate<OnlineRec84>(unsigned int, OnlineRec84 *);

// FUNCTION: 0x00475300 std::_Allocate<Online::DatedRecord>
template Online::DatedRecord *std::_Allocate<Online::DatedRecord>(unsigned int, Online::DatedRecord *);

// FUNCTION: 0x00475360 std::_Allocate<OnlineFeatures::Achievement>
template AchievementT *std::_Allocate<AchievementT>(unsigned int, AchievementT *);

// FUNCTION: 0x004753C0
ECBase::ECString __cdecl Gff4::ReadChildString(void *block, unsigned int offset)
{
    const Gff4::Block *local = 0;
    const Gff4::Block *b = (const Gff4::Block *)block;
    if (b->FindChild(offset, &local))
    {
        return StringTable::GetStringAtOffset(const_cast<Gff4::Block *>(local), 0);
    }
    return ECBase::ECString();
}

// FUNCTION: 0x00475410
OnlineFeatures::Achievement &OnlineFeatures::Achievement::operator=(const OnlineFeatures::Achievement &src)
{
    str00 = src.str00;
    str1C = src.str1C;
    isDefaultGroup = src.isDefaultGroup;
    id = src.id;
    rowIndex = src.rowIndex;
    points = src.points;
    str48 = src.str48;
    str64 = src.str64;
    str80 = src.str80;
    str9C = src.str9C;
    strB8 = src.strB8;
    strD4 = src.strD4;
    strF0 = src.strF0;
    isUnlocked = src.isUnlocked;
    isSecret = src.isSecret;
    isOnline = src.isOnline;
    isNew = src.isNew;
    requiredCount = src.requiredCount;
    currentCount = src.currentCount;
    tableFlag = src.tableFlag;
    reserved11C = src.reserved11C;
    sortOrder = src.sortOrder;
    return *this;
}

// FUNCTION: 0x00475570 std::_Copy_opt<OnlineRec84*,OnlineRec84*,std::forward_iterator_tag>
template OnlineRec84 *std::_Copy_opt<OnlineRec84 *, OnlineRec84 *>(OnlineRec84 *, OnlineRec84 *, OnlineRec84 *,
                                                                   ForwardTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x004755C0 std::_Copy_opt<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*,std::forward_iterator_tag>
template AchievementT *std::_Copy_opt<AchievementT *, AchievementT *>(AchievementT *, AchievementT *, AchievementT *,
                                                                      ForwardTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x004756E0 std::_Copy_backward_opt<Online::HttpRecord*,Online::HttpRecord*>
template Online::HttpRecord *std::_Copy_backward_opt<Online::HttpRecord *, Online::HttpRecord *>(
    Online::HttpRecord *, Online::HttpRecord *, Online::HttpRecord *, ForwardTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x00475730 std::_Copy_backward_opt<OnlineRec24*,OnlineRec24*>
template OnlineRec24 *std::_Copy_backward_opt<OnlineRec24 *, OnlineRec24 *>(OnlineRec24 *, OnlineRec24 *, OnlineRec24 *,
                                                                            ForwardTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x00475780 std::_Copy_backward_opt<PrereqItem*,PrereqItem*>
template PrereqItem *std::_Copy_backward_opt<PrereqItem *, PrereqItem *>(PrereqItem *, PrereqItem *, PrereqItem *,
                                                                         ForwardTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x004757D0 std::_Copy_backward_opt<OnlineRec84*,OnlineRec84*>
template OnlineRec84 *std::_Copy_backward_opt<OnlineRec84 *, OnlineRec84 *>(OnlineRec84 *, OnlineRec84 *, OnlineRec84 *,
                                                                            ForwardTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x00475820 std::_Copy_backward_opt<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
template AchievementT *std::_Copy_backward_opt<AchievementT *, AchievementT *>(AchievementT *, AchievementT *,
                                                                               AchievementT *, ForwardTag, NonscalarTag,
                                                                               CheckedTag);

// FUNCTION: 0x00475930
void Gff4::Block::SetStringPtr(unsigned int offset, wchar_t **str)
{
    wchar_t *data = *str;
    File *f = this->file;
    int len = wcslen(data) + 1;
    void *blk = f->NewBlockFwd(TypeWord(kFieldTypeString), len, data);
    this->SetChild(offset, blk);
}

// From src/Messaging/0x00475980_ReConnectMessage_Clone.cpp
// FUNCTION: 0x00475980
void *ReConnectMessage::Clone()
{
    return new ReConnectMessage(*this);
}

// From src/Messaging/0x004759F0_ReConnectMessage_GetName.cpp
// FUNCTION: 0x004759F0
void *ReConnectMessage::GetName()
{
    static ECBase::ECString s_name(L"ReConnectMessage");
    return &s_name;
}

namespace
{
// Result names follow the diagnostics in GetFeslErrorText.
enum FeslResult
{
    FeslSuccess = 0,
    FeslNotAuthenticated = 20,
    FeslInvalidFields = 21,
    FeslAuthenticationFailed = 100,
    FeslInvalidCredentials = 101,
    FeslAccountDisabled = 102,
    FeslAccountBanned = 103,
    FeslAccountPending = 105,
    FeslParentalVerificationRequired = 108,
    FeslGameEntitlementRequired = 120,
    FeslTooManyInvalidPasswordAttempts = 121,
    FeslInvalidPassword = 122,
    FeslGameNotRegistered = 123,
    FeslAccountNameConflict = 160,
    FeslEmailBlocked = 161,
    FeslPersonaLimitReached = 163,
    FeslAccountNameDisabled = 164,
    FeslBelowMinimumAccountAge = -165,
    FeslXboxLiveBillingUnavailable = 192,
    FeslServerCannotReachPs3Np = 193,
    FeslThirdPartyProfileActionNotPermitted = 197,
    FeslAccountDeactivated = 250,
    FeslAccountMerged = 251,

    FeslTransactionBufferTooSmall = -100,
    FeslTransactionTimedOut = -102,
    FeslTransactionRequestError = -103,
    FeslTransactionCancelled = -104,
    FeslInvalidTransactionServiceState = -105,
    FeslBlockingTransactionInCallback = -109,
    FeslWrongHttpFileServiceTransaction = -110,
    FeslSharedSenderFailed = -111,
    FeslUnsupportedPlatformMethod = -112,
    FeslInvalidDateTime = -113,
    FeslInvalidTitleParameters = -114,
    FeslNetworkInitializationOrInternalError = -115,

    FeslBackendConnectionFailed = -201,
    FeslBackendSocketCreationFailed = -202,
    FeslBackendHostResolutionFailed = -203,
    FeslGameBrowserInitializationFailed = -211,
    FeslClubManagerInitializationFailed = -212,
    FeslCorruptAchievementManagerParametersData = -213,
    FeslSilentConnectionFailed = -220,
    FeslOnlineAccessRestricted = -221,
    FeslTooFewReachablePingSites = -230,
    FeslXboxLiveConnectionFailed = -250,
    FeslInviteGamertagAccountNotFound = -251,
    FeslInvalidXboxLiveGamertag = -252,
    FeslXboxLiveBusy = -253,
    FeslXboxLiveUpdateRequired = -254,
    FeslPs3NpUnavailable = -260,
    FeslNoNetworkConnection = -262,
    FeslNoValidPs3NpProfile = -263,

    FeslAchievementServerError = -701,
    FeslAchievementClientError = -702,
    FeslCorruptLocalOfflineAwardData = -703,
    FeslAchievementManagerUninitialized = -706,
    FeslAchievementConnectionRequired = -707,
    FeslAchievementUndefinedOnServer = -709,
    FeslServerAwardRequiresConnection = -710,
    FeslServerOnlyAwardRemoval = -711,
    FeslHighestSequenceLevel = -712,
    FeslLowestSequenceLevel = -713,
    FeslHighestLevelInAllSequences = -714,
    FeslLowestLevelInAllSequences = -715,
    FeslIncompatibleOfflineAchievementData = -716,
    FeslAchievementNotAwarded = -717,
    FeslAchievementManagerRequiresXboxLiveSignIn = -719,
    FeslInvalidOfflineAwardTuple = -720,
    FeslAchievementAwardLimitReached = -721,
    FeslSequenceOrAwardGroupNotFound = -722,

    FeslInvalidReportingSessionId = 4001,
    FeslReportingSessionAlreadyStarted = 4002,
    FeslReportingSessionEnded = 4003,
    FeslReporterLimitReached = 4004,
    FeslInvalidRankingStatKey = 4005,
    FeslInvalidTopNMinimumRank = 4006,

    FeslRecordNotFound = 5000,
    FeslRecordAlreadyExists = 5001,
    FeslRecordError = 5002,
    FeslRecordOwnerMustBePlayer = -5003,

    FeslBlobInputFieldsMissing = 7001,
    FeslBlobIdNotFound = 7002,
    FeslBlobOwnerNotFound = 7003,
    FeslInvalidBlobOwnerType = 7004,
    FeslInvalidBlobType = 7005,
    FeslInvalidBlobFormatType = 7006,
    FeslBlobNameAlreadyExists = 7007,
    FeslThumbnailBlobNotFound = 7008,
    FeslInvalidBlobLocale = 7009,
    FeslBlobActionNotPermitted = 7010,
    FeslInvalidCreationStartDate = 7011,
    FeslInvalidCreationEndDate = 7012,
    FeslCreationEndBeforeStart = 7013,
    FeslInvalidUpdateStartDate = 7014,
    FeslInvalidUpdateEndDate = 7015,
    FeslUpdateEndBeforeStart = 7016,
    FeslInvalidBlobContent = 7017,
    FeslBlobContentTooLarge = 7018,
    FeslBlobLimitReached = 7019,

    FeslNoMorePendingResults = 10003,
};

enum FeslFieldReason
{
    FeslFieldInvalidCharacters = 0,
    FeslFieldTooShort = 2,
    FeslFieldTooLong = 3,
    FeslFieldMustStartWithLetter = 4,
    FeslFieldMissing = 5,
    FeslFieldDisallowedText = 7,
    FeslFieldSpecialCharacterRequired = 8,
    FeslFieldAlreadyExists = 12,
    FeslFieldParentalConsentRequired = 15,
    FeslFieldTooYoungEvenWithConsent = 16,
};

struct FeslErrorEntry
{
    const char *name;
    int reason;
    const char *GetName() const
    {
        return name;
    }
    int GetReason() const
    {
        return reason;
    }
};

} // namespace
// FUNCTION: 0x00475A60
void OnlineFeatures::SaveTermsOfService(void *text)
{
    ECBase::ECString full =
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"TOS.txt";
    ECFileAccess::FileAccess *file =
        new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(full), DAT_00AF0440, DAT_00AF0454, 2);
    if (file != 0)
    {
        if (file->handle != INVALID_HANDLE_VALUE)
        {
            ECBase::ECString data((const char *)text);
            file->Write(text, data.size(), 1);
        }
        delete file;
    }
}

// FUNCTION: 0x00475BF0
ECBase::ECString OnlineFeatures::GetFeslErrorText(int code, int count, void *entries)
{
    ECBase::ECString result;
    switch (code)
    {
    case FeslAuthenticationFailed:
        result = "Authentication failure.";
        break;
    case FeslThirdPartyProfileActionNotPermitted:
        result = "Account action for a 3rd-party service profile is not permitted "
                 "on the EA backend.";
        break;
    case FeslInvalidCredentials:
        result = "Unable to log in to the Dragon Age servers. The username or "
                 "password is incorrect. Please try again.";
        break;
    case FeslAccountDisabled:
        result = "The account has been disabled.";
        break;
    case FeslParentalVerificationRequired:
        result = "Account needs parental verification to proceed.";
        break;
    case FeslAccountBanned:
        result = "The account  has been banned.";
        break;
    case FeslAccountPending:
        result = "The account is in the pending state.";
        break;
    case FeslGameEntitlementRequired:
        result = "The user isn't entitled to play this specific game online.";
        break;
    case FeslTooManyInvalidPasswordAttempts:
        result = "The user has made too many login attempts with an invalid password.";
        break;
    case FeslInvalidPassword:
        result = "The user supplied an invalid password.";
        break;
    case FeslGameNotRegistered:
        result = "The user hasn't registered this game.";
        break;
    case FeslAccountDeactivated:
        result = "The specified account has been deactivated by user request.";
        break;
    case FeslAccountMerged:
        result = "The specified account was merged into a second account.";
        break;
    case FeslBelowMinimumAccountAge:
        result = "The user's age is less than the minimum age required to create "
                 "an account.";
        break;
    case FeslAccountNameConflict:
        result = "An EA account record with a conflicting name already exists.";
        break;
    case FeslEmailBlocked:
        result = "The specified e-mail address has been blocked";
        break;
    case FeslAccountNameDisabled:
        result = "The account name has been disabled by customer service.";
        break;
    case FeslPersonaLimitReached:
        result = "This master account already has the maximum number of Personas.";
        break;
    case FeslNotAuthenticated:
        result = "The user hasn't been authenticated yet.";
        break;
    case FeslAchievementConnectionRequired:
        result = "You must be connected to the FESL servers to perform this function.";
        break;
    case FeslAchievementUndefinedOnServer:
        result = "At least one of the specified achievements is not defined on the "
                 "server.";
        break;
    case FeslAchievementClientError:
        result = "An error occurred within the local Achievement Manager. An "
                 "internal client-side Achievement Manager error occurred.";
        break;
    case FeslAchievementServerError:
        result = "An error occurred communicating with the FESL server. An "
                 "internal server-side Achievement Manager error occurred.";
        break;
    case FeslServerAwardRequiresConnection:
        result = "You must be connected to the FESL servers to perform this "
                 "function. This award can only be granted by the server.";
        break;
    case FeslAchievementAwardLimitReached:
        result = "The user has been awarded this achievement that maximum number "
                 "of times.";
        break;
    case FeslSequenceOrAwardGroupNotFound:
        result = "The sequence or award group definition cannot be found.";
        break;
    case FeslInvalidOfflineAwardTuple:
        result = "The OfflineAwardTuple object passed is invalid";
        break;
    case FeslAchievementNotAwarded:
        result = "The specified achievement is not currently awarded to the "
                 "specified user.";
        break;
    case FeslIncompatibleOfflineAchievementData:
        result = "The imported offline achievement data is incompatible with the "
                 "current version of the SDK.";
        break;
    case FeslLowestLevelInAllSequences:
        result = "The user is already at the lowest level in all of the specified "
                 "sequences and therefore cannot be demoted in any.";
        break;
    case FeslHighestLevelInAllSequences:
        result = "The user is already at the highest level in all of the specified "
                 "sequences and therefore cannot be promoted in any.";
        break;
    case FeslLowestSequenceLevel:
        result = "The user is already at the lowest level in the sequence and "
                 "therefore cannot be demoted.";
        break;
    case FeslHighestSequenceLevel:
        result = "The user is already at the highest level in the sequence and "
                 "therefore cannot be promoted.";
        break;
    case FeslServerOnlyAwardRemoval:
        result = "This award can only be removed by the server.";
        break;
    case FeslAchievementManagerUninitialized:
        result = "Achievement Manager has not been initialized.";
        break;
    case FeslCorruptLocalOfflineAwardData:
        result = "The local offline award data passed to Achievement Manager is "
                 "corrupted.";
        break;
    case FeslBlobInputFieldsMissing:
        result = "One or more input fields is missing.";
        break;
    case FeslBlobIdNotFound:
        result = "The specified blob ID could not be found.";
        break;
    case FeslBlobOwnerNotFound:
        result = "The specified blob owner could not be found.";
        break;
    case FeslInvalidBlobOwnerType:
        result = "The specified blob owner type is invalid.";
        break;
    case FeslInvalidBlobType:
        result = "The specified blob type is invalid.";
        break;
    case FeslInvalidBlobFormatType:
        result = "The specified blob format type is invalid.";
        break;
    case FeslBlobNameAlreadyExists:
        result = "A different blob with the same name already exists for the "
                 "specified owner.";
        break;
    case FeslThumbnailBlobNotFound:
        result = "The blob specified for the thumbnail could not be found.";
        break;
    case FeslInvalidBlobLocale:
        result = "The specified locale is invalid.";
        break;
    case FeslBlobActionNotPermitted:
        result = "The current user does not have permission to perform the "
                 "requested action.";
        break;
    case FeslInvalidCreationStartDate:
        result = "The creation start date for a search is invalid.";
        break;
    case FeslInvalidCreationEndDate:
        result = "The creation end date for a search is invalid.";
        break;
    case FeslCreationEndBeforeStart:
        result = "The creation end date is earlier than the creation start date.";
        break;
    case FeslInvalidUpdateStartDate:
        result = "The update start date for a search is invalid.";
        break;
    case FeslInvalidUpdateEndDate:
        result = "The update end date for a search is invalid.";
        break;
    case FeslUpdateEndBeforeStart:
        result = "The update end date is earlier than the update start date.";
        break;
    case FeslInvalidBlobContent:
        result = "The blob content is invalid.";
        break;
    case FeslBlobContentTooLarge:
        result = "The blob content is too large.";
        break;
    case FeslBlobLimitReached:
        result = "The current user already owns the maximum number of blobs.";
        break;
    case FeslNoMorePendingResults:
        result = "There are no more pending results to return.";
        break;
    case FeslBackendConnectionFailed:
        result = "Could not connect to a back-end server.";
        break;
    case FeslBackendSocketCreationFailed:
        result = "Could not create a socket for communicating with the back-end server.";
        break;
    case FeslBackendHostResolutionFailed:
        result = "Could not resolve the host name of a back-end server.";
        break;
    case FeslSilentConnectionFailed:
        result = "Could not complete the connection silently.";
        break;
    case FeslGameBrowserInitializationFailed:
        result = "Could not initialize Game Browser.";
        break;
    case FeslClubManagerInitializationFailed:
        result = "Could not initialize Club Manager.";
        break;
    case FeslCorruptAchievementManagerParametersData:
        result = "The offline award data included in your "
                 "AchievementManagerParameters object is corrupted.";
        break;
    case FeslTooFewReachablePingSites:
        result = "The local  client could not reach the minimum number of ping sites.";
        break;
    case FeslOnlineAccessRestricted:
        result = "Access to online for this user is not allowed (age restriction "
                 "or privileges).";
        break;
    case FeslInvalidTransactionServiceState:
        result = "The transaction cannot be executed while in the current service "
                 "state.";
        break;
    case FeslTransactionBufferTooSmall:
        result = "The buffer in the transaction object isn't large enough to hold "
                 "the request or response data.";
        break;
    case FeslTransactionCancelled:
        result = "The transaction was cancelled by the client.";
        break;
    case FeslNetworkInitializationOrInternalError:
        result = "A network stack initialization or internal subsystem error occurred.";
        break;
    case FeslInvalidDateTime:
        result = "A FeslDateTime object in the transaction contains invalid data.";
        break;
    case FeslInvalidTitleParameters:
        result = "Your TitleParameters object contains invalid data.";
        break;
    case FeslWrongHttpFileServiceTransaction:
        result = "The HTTPFileService transactor was called with a transaction "
                 "object built with some other service.";
        break;
    case FeslInvalidFields: {
        FeslErrorEntry *list = (FeslErrorEntry *)entries;
        for (int i = 0; i < count; ++i)
        {
            switch (list[i].reason)
            {
            case FeslFieldInvalidCharacters:
                result.append("The following supplied information contained some "
                              "invalid characters:");
                break;
            case FeslFieldTooShort:
                result.append("The following supplied information was too short in length:");
                break;
            case FeslFieldTooLong:
                result.append("The following supplied information was too long in length:");
                break;
            case FeslFieldMustStartWithLetter:
                result.append("The following supplied information must begin with a letter:");
                break;
            case FeslFieldMissing:
                result.append("The following information was missing:");
                break;
            case FeslFieldDisallowedText:
                result.append("The following supplied information contained either "
                              "disallowed or profane text:");
                break;
            case FeslFieldSpecialCharacterRequired:
                result.append("The following supplied information must contain a "
                              "special character:");
                break;
            case FeslFieldAlreadyExists:
                result.append("The following supplied information already exists:");
                break;
            case FeslFieldParentalConsentRequired:
                result.append("The following supplied information indicates that the "
                              "user is underage and needs consent:");
                break;
            case FeslFieldTooYoungEvenWithConsent:
                result.append("The following supplied information indicates that the "
                              "user is too young even with consent:");
                break;
            default:
                result.append("The following supplied information was invalid:");
                break;
            }
            result.append("\n");
            ECBase::ECString fieldName(list[i].GetName());
            result.append(fieldName);
            result.append("\n");
        }
        result.append("Please try again.");
        break;
    }
    case FeslBlockingTransactionInCallback:
        result = "Calling a blocking transaction from the callback of a "
                 "non-blocking transaction is not permitted.";
        break;
    case FeslTransactionRequestError:
        result = "The request transaction object contains an error (set in the "
                 "response transaction object).";
        break;
    case FeslSharedSenderFailed:
        result = "An attempt to send a packet through the shared sender failed. "
                 "Used internally.";
        break;
    case FeslTransactionTimedOut:
        result = "The transaction timed out before receiving a response.";
        break;
    case FeslUnsupportedPlatformMethod:
        result = "The method is not supported on the current platform.";
        break;
    case FeslInvalidReportingSessionId:
        result = "The specified session ID doesn't exist or is no longer valid.";
        break;
    case FeslReportingSessionAlreadyStarted:
        result = "This user has already started a game reporting session.";
        break;
    case FeslReportingSessionEnded:
        result = "The reporting session for the specified ID has already ended.";
        break;
    case FeslReporterLimitReached:
        result = "The maximum number of reporters specified when the session ID "
                 "was generated has already been reached.";
        break;
    case FeslInvalidRankingStatKey:
        result = "The ranking stat you're attempting to use is not found. The "
                 "specified statistic key name is invalid (, or too long).";
        break;
    case FeslInvalidTopNMinimumRank:
        result = "For a TopN transaction, the requested minimum rank is either "
                 "less than 1 or greater than the requested maximum rank.";
        break;
    case FeslRecordNotFound:
        result = "The specified record could not be found.";
        break;
    case FeslRecordAlreadyExists:
        result = "The named record for the specified owner already exists.";
        break;
    case FeslRecordError:
        result = "There was a non-specific problem with the record, such as record "
                 "corruption.";
        break;
    case FeslRecordOwnerMustBePlayer:
        result = "The owner type for a persistent record must be a player, not a "
                 "club or blob.";
        break;
    case 26:
    case 99:
        result = "A system error occurred. Try again later. If problem persists, "
                 "contact customer support.";
        break;
    case FeslServerCannotReachPs3Np:
        result = "The FESL server could not reach the PS3 NP service to complete "
                 "authentication.";
        break;
    case FeslPs3NpUnavailable:
        result = "The PS3 NP service is unavailable. ";
        break;
    case FeslNoValidPs3NpProfile:
        result = "No valid PS3 NP profile could be found. ";
        break;
    case FeslNoNetworkConnection:
        result = "A network connection could not be found.";
        break;
    case FeslXboxLiveBillingUnavailable:
        result = "The Xbox Live billing system is unavailable.";
        break;
    case FeslAchievementManagerRequiresXboxLiveSignIn:
        result = "Achievement Manager could not be initialized because the local "
                 "user is not signed in to Xbox Live.";
        break;
    case FeslInviteGamertagAccountNotFound:
        result = "The account information for the gamertag used to accept a game "
                 "invite could not be found.";
        break;
    case FeslXboxLiveUpdateRequired:
        result = "You must install an Xbox Live update before playing online.";
        break;
    case FeslXboxLiveBusy:
        result = "The Xbox Live service is busy. Xbox 360 only.";
        break;
    case FeslInvalidXboxLiveGamertag:
        result = "The local user did not sign in to Xbox Live with a valid gamertag";
        break;
    case FeslXboxLiveConnectionFailed:
        result = "Could not connect to the Xbox Live service.";
        break;
    default:
        ECBase::ECString::Format(&result, L"Error code with no string. (%d)", code);
        break;
    }
    return result;
}

// FUNCTION: 0x00477E60
void OnlineFeatures::OnClientError(int code, int a, int b)
{
    if (a != FeslSuccess)
    {
        ECBase::ECString msg = GetFeslErrorText(a, 0, 0);
    }
}

// FUNCTION: 0x00477EB0
void OnlineFeatures::FormatFeslResultError(void *response, int)
{
    const Fesl::TxnPacket *result = static_cast<const Fesl::TxnPacket *>(response);
    if (result->HasError())
    {
        ECBase::ECString error = GetFeslErrorText(result->GetStatus(), 0, 0);
    }
}

// FUNCTION: 0x00477F10
void OnlineFeatures::SetCurrentAccountName(const ECBase::ECString &name)
{
    str6BE8 = name;
    if (name.size() != 0)
    {
        accountName2 = name;
    }
}

// FUNCTION: 0x00478190 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004781D0 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00478230 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

// FUNCTION: 0x00478240 ECBase::ECDynArray<OnlineFeatures::Achievement>::At
template void *ECBase::ECDynArray<OnlineFeatures::Achievement>::At(unsigned int n);

// FUNCTION: 0x004782A0 ECBase::ECDynArray<?>::At

// From src/Resources/BlockRef.cpp
// FUNCTION: 0x004782F0
void Gff4::BlockRef::SetListUInt8(unsigned int index, unsigned char *value)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        child->WriteByte(size * index + 4, value);
    }
}

// From src/Resources/0x00478340_Gff4_BlockRef_SetUInt8.cpp
// FUNCTION: 0x00478340
void Gff4::BlockRef::SetUInt8(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = (Gff4::Field *)view.FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 0)
            return;
        block->WriteByte(GetFieldOffset(field) + blockOffset, (unsigned char *)value);
    }
}

// From src/Resources/0x004783B0_Gff4_BlockRef_SetInt32.cpp
// FUNCTION: 0x004783B0
inline __declspec(noinline) void Gff4::BlockRef::SetInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int w = field->typeWord;
        bool neg = ((w >> 0x1f) & 1) != 0;
        bool b29 = ((w >> 0x1d) & 1) != 0;
        bool b30 = ((w >> 0x1e) & 1) != 0;
        if (!neg && !b29 && !b30 && (w & 0xffff) == 5)
        {
            block->WriteUint32(GetFieldOffset(field) + blockOffset, (unsigned int *)value);
        }
    }
}

// From src/Resources/0x00478420_Gff4_BlockRef_SetUInt32.cpp
// FUNCTION: 0x00478420
inline __declspec(noinline) void Gff4::BlockRef::SetUInt32(unsigned int fieldId, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        unsigned char a = (unsigned char)(flags >> 31) & 1;
        if (a)
            return;
        unsigned char b = (unsigned char)(flags >> 29) & 1;
        if (b)
            return;
        unsigned char c = (unsigned char)(flags >> 30) & 1;
        if (c)
            return;
        if ((flags & 0xffff) == 4)
        {
            block->WriteUint32(GetFieldOffset(field) + blockOffset, (unsigned int *)value);
        }
    }
}

// FUNCTION: 0x004784F0
ECBase::ECString Gff4::Block::ReadStringChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return ReadChildString(this, offset);
    }
    return ECBase::ECString();
}

// FUNCTION: 0x004785E0
namespace Gff4
{
unsigned int ReadUint32(void *block, unsigned int offset)
{
    return *(unsigned int *)(offset + (int)((Block *)block)->data);
}
} // namespace Gff4

// FUNCTION: 0x004785F0 std::_Copy_opt<OnlineRec84*,OnlineRec84*>
template OnlineRec84 *std::_Copy_opt<OnlineRec84 *, OnlineRec84 *>(OnlineRec84 *, OnlineRec84 *, OnlineRec84 *,
                                                                   RandomTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x00478650 std::_Copy_opt<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
template AchievementT *std::_Copy_opt<AchievementT *, AchievementT *>(AchievementT *, AchievementT *, AchievementT *,
                                                                      RandomTag, NonscalarTag, CheckedTag);

// FUNCTION: 0x004787D0 std::_Uninit_copy<OnlineRec84*,OnlineRec84*>
template OnlineRec84 *std::_Uninit_copy<OnlineRec84 *, OnlineRec84 *>(OnlineRec84 *, OnlineRec84 *, OnlineRec84 *,
                                                                      NonscalarTag, CheckedTag);

// FUNCTION: 0x00478A40
void Gff4::Block::SetString(unsigned int field, std::wstring *text)
{
    const wchar_t *data = text->c_str();
    Gff4::File *file = this->file;
    unsigned int count = wcslen(data) + 1;
    Block *block = file->NewBlockFwd(Gff4::TypeWord(kFieldTypeString), count, (void *)data);
    this->SetChild(field, block);
}

// FUNCTION: 0x00478AA0
void OnlineFeatures::Disconnect()
{
    if (isConnected != 0)
    {
        FeslConnectTarget *target = (FeslConnectTarget *)FUN_0041E260();
        if (target != 0)
        {
            target->Log(5, "Disconnect");
        }
        SetCurrentAccountName(g_emptyString);
    }
}

// FUNCTION: 0x00478AE0
void OnlineFeatures::OnTermsOfServiceDownloaded(void *response, int a)
{
    char local_24[32];
    if (response != 0)
    {
        if (((Fesl::TxnPacket *)response)->GetStatus() == FeslSuccess)
        {
            Fesl::TxnPacket *volatile local_28;
            unsigned char cVar2 = static_cast<unsigned char>(static_cast<Fesl::TxnPacket *>(response)->GetString(
                "version", local_24, (local_28 = static_cast<Fesl::TxnPacket *>(response), 0x20)));
            if (cVar2 == 0)
            {
                local_24[0] = 0;
            }
            char *pcVar4 = local_28->data;
            char *pcVar1 = pcVar4 + 1;
            char c;
            do
            {
                c = *pcVar4;
                pcVar4 = pcVar4 + 1;
            } while (c != 0);
            int len = (int)pcVar4 - (int)pcVar1;
            char *text = (char *)::operator new(len + 1);
            local_28->GetString("tos", text, len);
            text[len] = 0;
            GUI::GUILogin *login =
                static_cast<GUI::GUILogin *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->SetTOSText(text);
                SaveTermsOfService(text);
            }
            if (text != 0)
            {
                ::operator delete(text);
            }
        }
    }
}

// FUNCTION: 0x00478BB0
void OnlineFeatures::SaveLogin()
{
    CClientOptions *opts = g_ClientOptions;
    if (opts != 0)
    {
        if (!opts->attr230.Get() && !opts->attr240.Get())
        {
            opts->attr208.Set(L"");
        }
        else
        {
            opts->attr208.Set(str6BE8);
        }
        opts->SaveToDragonAgeIni();
    }
}

// FUNCTION: 0x00478C70
void OnlineFeatures::LoadSavedLogin()
{
    if (g_ClientOptions != 0)
    {
        ECBase::ECString name(*g_ClientOptions->attr208.GetValueAddress());
        SetCurrentAccountName(name);
    }
}

// FUNCTION: 0x00478D00
void OnlineFeatures::OnTermsOfServiceError(int code)
{
    ECBase::ECString errorText = GetFeslErrorText(code, 0, 0);
    ECBase::ECString copy(*LocString(0x5b691).GetText());
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gui->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->ShowErrorResult(code, 0, 0);
            }
        }
    }
}

// FUNCTION: 0x00478DF0
void OnlineFeatures::OnLoginError(int code)
{
    ReportLoginError(code, this);
}

// FUNCTION: 0x00478E60
void OnlineFeatures::OnAwardGranted(void *award, int errorCode)
{
    char buf[256];
    if (errorCode == FeslSuccess)
    {
        const char *name = static_cast<FeslAwardObject *>(award)->GetName();
        sprintf(buf, "Award %s Granted.", name);
        ECBase::ECString msg(buf);
    }
    else
    {
        const char *name = static_cast<FeslAwardObject *>(award)->GetName();
        sprintf(buf, "Error %d trying to grant award %s", errorCode, name);
        ECBase::ECString msg(buf);
        GetFeslErrorText(errorCode, 0, 0);
    }
}

// FUNCTION: 0x00478F70
void OnlineFeatures::OnAwardRemoved(void *award, int errorCode)
{
    char buf[256];
    if (errorCode == FeslSuccess)
    {
        const char *name = static_cast<FeslAwardObject *>(award)->GetName();
        sprintf(buf, "Award %s Removed.", name);
    }
    else
    {
        const char *name = static_cast<FeslAwardObject *>(award)->GetName();
        sprintf(buf, "Error %d trying to remove award %s", errorCode, name);
        ECBase::ECString text = GetFeslErrorText(errorCode, 0, 0);
    }
}

// FUNCTION: 0x00479010
void OnlineFeatures::LogError(int code, int arg1, int arg2)
{
    ECBase::ECString text = GetFeslErrorText(code, arg1, (void *)arg2);
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0xeb1, 0x2e,
                       L"Plasma: %s", text.c_str());
        }
    }
}

// FUNCTION: 0x004790D0
void OnlineFeatures::HandleContentInstallerComplete(void *uid, int error)
{
    if (error != 0)
    {
        ECBase::ECString msg;
        ECBase::ECString *u = static_cast<ECBase::ECString *>(uid);
        ECBase::ECString::Format(&msg,
                                 L"OnlineFeatures::HandleContentInstallerComplete()"
                                 L" Error! UID:[%ls] Error:[%d]",
                                 u->c_str(), error);
        bool bVar1 = IsLogSuppressed();
        if (!bVar1)
        {
            void *eng = EngineServices::Get();
            if (eng != 0)
            {
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x1c5f, 0x2e,
                           msg.c_str());
            }
        }
    }
}

// FUNCTION: 0x004791B0
const char *OnlineFeatures::GetLocaleLanguageCode()
{
    ECBase::ECString s(*g_ClientOptions->attr118.GetValueAddress());
    s = s.ToUpperAscii();
    if (s == "EN-US")
        return g_localeCodes[0];
    if (s == "FR-FR")
        return g_localeCodes[8];
    if (s == "DE-DE")
        return g_localeCodes[9];
    if (s == "PL-PL")
        return g_localeCodes[16];
    if (s == "RU-RU")
        return g_localeCodes[19];
    if (s == "IT-IT")
        return g_localeCodes[12];
    if (s == "ES-ES")
        return g_localeCodes[20];
    if (s == "HU-HU")
        return g_localeCodes[11];
    if (s == "CS-CZ")
        return g_localeCodes[4];
    return g_localeCodes[0];
}

// FUNCTION: 0x004794B0
void OnlineFeatures::BeginReconnect()
{
    if (g_ClientOptions != 0)
    {
        SmartData::Attribute<bool> *sub = &g_ClientOptions->attr250;
        if (sub->Get() != true)
        {
            sub->Set(true);
            SaveLogin();
        }
    }
    if (isConnected == 0 && connectAttempts == 0)
    {
        connectAttempts = 1;
        connectPending = 1;
        BeginConnect();
        if (dadm.offerResetRequested == 0)
        {
            dadm.RequestOfferReset();
            dadm.offerResetRequested = 1;
        }
    }
}

// FUNCTION: 0x00479530
void OnlineFeatures::ClearSavedLogin()
{
    if (connectAttempts == 0 && connectPending == 0)
    {
        {
            ECBase::ECString name(L"");
            g_ClientOptions->attr208.Set(name);
        }
        {
            ECBase::ECString empty(g_emptyString);
            SetCurrentAccountName(empty);
        }
    }
}

// FUNCTION: 0x00479610
bool OnlineFeatures::HandleMessage(const ::ReConnectMessage &message)
{
    BeginReconnect();
    return true;
}

// FUNCTION: 0x00479620
void OnlineFeatures::ApplyOnlineOptions()
{
    CClientOptions *opts = g_ClientOptions;
    if (opts != 0)
    {
        dadm.autoDownloadOffers = opts->autoDownloadOffers.Get();
        dadm.optionsChanged = 1;
        dadm.autoDownloadOldEntitlements = opts->autoDownloadOldEntitlements.Get();
        dadm.optionsChanged = 1;
        dadm.installPromptInGame = opts->installPromptInGame.Get();
        dadm.optionsChanged = 1;
    }
    ServiceHubImpl *o = FUN_0041E250();
    FeslOptionTarget *in = static_cast<FeslOptionTarget *>(o->GetManager7());
    in->vf08(opts->attr260.Get());
    SaveLogin();
    BeginReconnect();
}

class Command;

// FUNCTION: 0x004796B0
bool __fastcall OpenWebPage(OnlineFeatures *, ECBase::ECString url)
{
    if (url.Find(L"http", 0) >= 0)
    {
        const wchar_t *file = url.c_str();
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x00479910 ECBase::ECDynArray<OnlineRec24>::GetCount

// FUNCTION: 0x00479930 ECBase::ECDynArray<AddInItem>::GetCount

// From src/Resources/0x00479960_Gff4_BlockRef_GetStringById.cpp
// FUNCTION: 0x00479960
ECBase::ECString Gff4::BlockRef::GetStringById(unsigned int id, const ECBase::ECString &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
        return block->ReadStringChecked(blockOffset + GetFieldOffset(field), TypeWord(field->typeWord));
    return defaultValue;
}

// FUNCTION: 0x004799E0
inline __declspec(noinline) void Gff4::BlockRef::SetStringById(unsigned int id, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
    {
        unsigned int tw = field->typeWord;
        bool neg = ((tw >> 31) & 1) != 0;
        if (!neg)
        {
            bool f29 = ((tw >> 29) & 1) != 0;
            if (!f29)
            {
                bool f30 = ((tw >> 30) & 1) != 0;
                if (!f30)
                {
                    if ((tw & 0xffff) == 0xe)
                    {
                        block->SetString(GetFieldOffset(field) + blockOffset, static_cast<std::wstring *>(value));
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00479A90
unsigned int Gff4::Block::ReadUint32Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return ReadUint32(this, offset);
    }
    return 0;
}

struct BlockChildMap : Map<unsigned int, Gff4::Block *>
{
    __declspec(noinline) void BeginInto(Iterator &first) const;

    __declspec(noinline) Iterator Erase(Iterator &current)
    {
        Iterator next;
        if (current.valid)
        {
            current.valid = false;
            next.it = entries.erase(current.it);
            if (next.it != entries.end())
                next.valid = true;
        }
        return next;
    }
};

template <class I> static __forceinline void AssignBlockMapIterator(I &dst, const I &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}

// FUNCTION: 0x00479AB0
unsigned char Gff4::Block::ReadByteChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 1 <= this->size)
    {
        return ReadByte(this, offset);
    }
    return 0;
}

// FUNCTION: 0x00479AD0
void OnlineFeatures::RegisterHandler_ReConnectMessage()
{
    ReConnectHandler *handler = (ReConnectHandler *)::operator new(0x10);
    if (handler)
    {
        handler = ConstructReConnectHandler(handler, &OnlineFeatures::HandleMessage);
    }
    else
    {
        handler = 0;
    }
    if ((ReConnectMessage::GetType::s_guard & 1) == 0)
    {
        ReConnectMessage::GetType::s_guard = ReConnectMessage::GetType::s_guard | 1;
        ReConnectMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &ReConnectMessage::s_classInfo, handler);
}

// FUNCTION: 0x00479B90 std::copy<OnlineRec84*,OnlineRec84*>
template OnlineRec84 *std::copy<OnlineRec84 *, OnlineRec84 *>(OnlineRec84 *, OnlineRec84 *, OnlineRec84 *);

// FUNCTION: 0x00479BC0 std::copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
template AchievementT *std::copy<AchievementT *, AchievementT *>(AchievementT *, AchievementT *, AchievementT *);

// FUNCTION: 0x00479D10 std::fill<OnlineFeatures::Achievement*,OnlineFeatures::Achievement>
template void std::fill<AchievementT *, AchievementT>(AchievementT *, AchievementT *, const AchievementT &);

// FUNCTION: 0x00479D40 std::_Uninit_fill_n<OnlineRec84*,unsigned int,OnlineRec84>
template void std::_Uninit_fill_n<OnlineRec84 *, unsigned int, OnlineRec84>(OnlineRec84 *, unsigned int,
                                                                            const OnlineRec84 &, NonscalarTag,
                                                                            CheckedTag);

// FUNCTION: 0x00479D80 std::_Uninit_copy<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
template AchievementT *std::_Uninit_copy<AchievementT *, AchievementT *>(AchievementT *, AchievementT *, AchievementT *,
                                                                         NonscalarTag, CheckedTag);

// FUNCTION: 0x0047A110 std::_Uninit_copy<PrereqItem*,PrereqItem*>
template PrereqItem *std::_Uninit_copy<PrereqItem *, PrereqItem *>(PrereqItem *, PrereqItem *, PrereqItem *,
                                                                   NonscalarTag, CheckedTag);

// FUNCTION: 0x0047A1B0 std::_Uninit_copy<PRCItem*,PRCItem*>
template PRCItem *std::_Uninit_copy<PRCItem *, PRCItem *>(PRCItem *, PRCItem *, PRCItem *, NonscalarTag, CheckedTag);

// FUNCTION: 0x0047A260
void OnlineFeatures::ClearAchievementStatus(int index)
{
    if (index >= 0)
    {
        if (index < (int)vec6EF0.InlineSize())
        {
            Achievement *p = static_cast<Achievement *>(vec6EF0.At(index));
            p->isNew = 0;
        }
    }
}

// FUNCTION: 0x0047A2B0
void OnlineFeatures::ResetAchievements()
{
    if (FUN_0041E250() != 0)
    {
        ServiceHubImpl *s = FUN_0041E250();
        if (s->GetManager0() != 0)
        {
            FeslRecordTarget *t = static_cast<FeslRecordTarget *>(FUN_0041E250()->GetManager0());
            t->vf10();
        }
    }
    int zero = 0;
    for (unsigned int n = 0; n < vec6EF0.InlineSize(); ++n)
    {
        Achievement *e = AchievementAtInline(vec6EF0, n);
        e->isNew = (unsigned char)zero;
        e = AchievementAtInline(vec6EF0, n);
        e->isOnline = (unsigned char)zero;
        e = AchievementAtInline(vec6EF0, n);
        e->isUnlocked = (unsigned char)zero;
        e = AchievementAtInline(vec6EF0, n);
        e->currentCount = zero;
        e = AchievementAtInline(vec6EF0, n);
        e->strD4.Assign(L"");
    }
}

// FUNCTION: 0x0047A480
void OnlineFeatures::SetSaveLoginOptionAndSave()
{
    if (g_ClientOptions != 0)
    {
        g_ClientOptions->attr240.Set(true);
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *game = EclipseGame::Get();
            OnlineFeatures *of = game->GetOnlineFeatures();
            of->SaveLogin();
        }
    }
}

// FUNCTION: 0x0047A4C0
void OnlineFeatures::OnDisconnected(int errorCode)
{
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    if ((int)connectAttempts > 0 && (int)connectAttempts < 0x14)
    {
        connectPending = 1;
        BeginReconnect();
        return;
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0 && hasLoggedIn.Get() == true)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gui->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->ShowErrorResult(errorCode, 0, 0);
            }
        }
    }
    connectAttempts = 0;
    if (!IsLogSuppressed() && EngineServices::Get())
    {
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x920, 0x2e,
                   L"Connection failed.");
    }
}

// FUNCTION: 0x0047A5C0
unsigned char OnlineFeatures::HasAchievementByIndex(unsigned int index)
{
    if (index < vec6EF0.InlineSize())
    {
        return static_cast<Achievement *>(vec6EF0.At(index))->isUnlocked;
    }
    return 0;
}

static __forceinline void ReplaceAllStr(ECBase::ECString &s, const ECBase::ECString &from, const ECBase::ECString &to)
{
    s.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

// FUNCTION: 0x0047A610
unsigned char OnlineFeatures::HasAchievementByName(const ECBase::ECString &name)
{
    for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i)
    {
        if (vec6EF0[i].str00 == name)
            return vec6EF0[i].isUnlocked;
    }
    return 0;
}

// FUNCTION: 0x0047A700
OnlineFeatures::Achievement OnlineFeatures::GetAchievement(int index)
{
    if (index < 0 || index >= (int)vec6EF0.InlineSize())
    {
        Achievement none;
        return none;
    }
    return *static_cast<Achievement *>(vec6EF0.At(index));
}

// FUNCTION: 0x0047A7F0
ECBase::ECString OnlineFeatures::GetErrorMessage(int code, int a3, int a4)
{
    ECBase::ECString result;
    switch (code)
    {
    case FeslInvalidCredentials:
        result = *LocString(0x5b68b).GetText();
        break;
    case FeslAccountDisabled:
        result = *LocString(0x5b6aa).GetText();
        break;
    case FeslAccountBanned:
        result = *LocString(0x5b6ac).GetText();
        break;
    case FeslAccountPending:
        result = *LocString(0x5b6ad).GetText();
        break;
    case FeslGameEntitlementRequired:
        result = *LocString(0x5b6ae).GetText();
        break;
    case FeslTooManyInvalidPasswordAttempts:
        result = *LocString(0x5b6af).GetText();
        break;
    case FeslInvalidPassword:
        result = *LocString(0x5b6b0).GetText();
        break;
    case FeslGameNotRegistered:
        result = *LocString(0x5b6b1).GetText();
        break;
    case FeslAccountDeactivated:
        result = *LocString(0x5b6b3).GetText();
        break;
    case FeslAccountMerged:
        result = *LocString(0x5b6b4).GetText();
        break;
    case FeslBelowMinimumAccountAge:
        result = *LocString(0x5b6b5).GetText();
        break;
    case FeslAccountNameConflict:
        result = *LocString(0x5b6b6).GetText();
        break;
    case FeslAccountNameDisabled:
        result = *LocString(0x5b6b9).GetText();
        break;
    case FeslPersonaLimitReached:
        result = *LocString(0x5c037).GetText();
        break;
    case FeslNotAuthenticated:
        result = *LocString(0x5c038).GetText();
        break;
    case FeslAchievementConnectionRequired:
        result = *LocString(0x5c039).GetText();
        break;
    case FeslAchievementUndefinedOnServer:
        result = *LocString(0x5c03a).GetText();
        break;
    case FeslAchievementClientError:
        result = *LocString(0x5c03b).GetText();
        break;
    case FeslAchievementServerError:
        result = *LocString(0x5c03c).GetText();
        break;
    case FeslServerAwardRequiresConnection:
        result = *LocString(0x5c03d).GetText();
        break;
    case FeslAchievementAwardLimitReached:
        result = *LocString(0x5c03e).GetText();
        break;
    case FeslSequenceOrAwardGroupNotFound:
        result = *LocString(0x5c03f).GetText();
        break;
    case FeslInvalidOfflineAwardTuple:
        result = *LocString(0x5c040).GetText();
        break;
    case FeslAchievementNotAwarded:
        result = *LocString(0x5c042).GetText();
        break;
    case FeslIncompatibleOfflineAchievementData:
        result = *LocString(0x5c043).GetText();
        break;
    case FeslLowestLevelInAllSequences:
        result = *LocString(0x5c044).GetText();
        break;
    case FeslHighestLevelInAllSequences:
        result = *LocString(0x5c045).GetText();
        break;
    case FeslLowestSequenceLevel:
        result = *LocString(0x5c046).GetText();
        break;
    case FeslHighestSequenceLevel:
        result = *LocString(0x5c047).GetText();
        break;
    case FeslServerOnlyAwardRemoval:
        result = *LocString(0x5c048).GetText();
        break;
    case FeslAchievementManagerUninitialized:
        result = *LocString(0x5c049).GetText();
        break;
    case FeslCorruptLocalOfflineAwardData:
        result = *LocString(0x5c04a).GetText();
        break;
    case FeslNoMorePendingResults:
        result = *LocString(0x5c04b).GetText();
        break;
    case FeslBackendConnectionFailed:
        if (serverClosed == 1)
        {
            result = *LocString(0x71df0).GetText();
        }
        else
        {
            result = *LocString(0x5c04c).GetText();
        }
        break;
    case FeslBackendSocketCreationFailed:
        result = *LocString(0x5c04d).GetText();
        break;
    case FeslBackendHostResolutionFailed:
        result = *LocString(0x5b68e).GetText();
        break;
    case FeslSilentConnectionFailed:
        result = *LocString(0x5c4c6).GetText();
        break;
    case FeslCorruptAchievementManagerParametersData:
        result = *LocString(0x5c4ca).GetText();
        break;
    case FeslTooFewReachablePingSites:
        result = *LocString(0x5c4cb).GetText();
        break;
    case FeslOnlineAccessRestricted:
        result = *LocString(0x5c4cc).GetText();
        break;
    case FeslTransactionCancelled:
        result = *LocString(0x5c4d0).GetText();
        break;
    case FeslNetworkInitializationOrInternalError:
        result = *LocString(0x5c4d1).GetText();
        break;
    case FeslInvalidDateTime:
        result = *LocString(0x5c4d2).GetText();
        break;
    case FeslInvalidTitleParameters:
        result = *LocString(0x5c4d3).GetText();
        break;
    case FeslWrongHttpFileServiceTransaction:
        result = *LocString(0x5c4d4).GetText();
        break;
    case FeslInvalidFields: {
        FeslErrorEntry *list = (FeslErrorEntry *)a4;
        for (int i = 0; i < a3; ++i)
        {
            switch (list[i].reason)
            {
            case FeslFieldInvalidCharacters:
                result.append(*LocString(0x60986).GetText());
                break;
            case FeslFieldTooShort:
                result.append(*LocString(0x60987).GetText());
                break;
            case FeslFieldTooLong:
                result.append(*LocString(0x60988).GetText());
                break;
            case FeslFieldMustStartWithLetter:
                result.append(*LocString(0x60989).GetText());
                break;
            case FeslFieldMissing:
                result.append(*LocString(0x6098a).GetText());
                break;
            case FeslFieldDisallowedText:
                result.append(*LocString(0x6098c).GetText());
                break;
            case FeslFieldSpecialCharacterRequired:
                result.append(*LocString(0x6098d).GetText());
                break;
            case FeslFieldAlreadyExists:
                result.append(*LocString(0x6098e).GetText());
                break;
            case FeslFieldParentalConsentRequired:
                result.append(*LocString(0x6098f).GetText());
                break;
            case FeslFieldTooYoungEvenWithConsent:
                result.append(*LocString(0x60990).GetText());
                break;
            default:
                result.append(*LocString(0x6098b).GetText());
                break;
            }
            result.append("\n");
            ECBase::ECString fieldName(list[i].GetName());
            ReplaceAllStr(fieldName, L"email", *LocString(0x4f7f5).GetText());
            ReplaceAllStr(fieldName, L"password", *LocString(0x4f7f6).GetText());
            result.append(fieldName);
            result.append("\n");
        }
        result.append(*LocString(0x60991).GetText());
        break;
    }
    case FeslTransactionTimedOut:
        result = *LocString(0x5c4d8).GetText();
        break;
    case FeslInvalidReportingSessionId:
        result = *LocString(0x5c4da).GetText();
        break;
    case FeslReportingSessionAlreadyStarted:
        result = *LocString(0x5c4db).GetText();
        break;
    case FeslReportingSessionEnded:
        result = *LocString(0x5c4dc).GetText();
        break;
    case FeslReporterLimitReached:
        result = *LocString(0x5c4dd).GetText();
        break;
    case FeslInvalidRankingStatKey:
        result = *LocString(0x5c4de).GetText();
        break;
    case FeslInvalidTopNMinimumRank:
        result = *LocString(0x5c4df).GetText();
        break;
    case FeslRecordNotFound:
        result = *LocString(0x5c4e0).GetText();
        break;
    case FeslRecordAlreadyExists:
        result = *LocString(0x5c4e1).GetText();
        break;
    case FeslRecordError:
        result = *LocString(0x5c4e2).GetText();
        break;
    case FeslRecordOwnerMustBePlayer:
        result = *LocString(0x5c4e3).GetText();
        break;
    case 26:
    case 99:
        result = *LocString(0x5c4e4).GetText();
        break;
    default:
        result = *LocString(0x5b69a).GetText();
        LogError(code, a3, a4);
        break;
    }
    return result;
}

// FUNCTION: 0x0047BD60
unsigned char OnlineFeatures::AddProfileAccount(Gff4::BlockRef *root, ECBase::ECString *name)
{
    if (root->block != 0)
    {
        Gff4::BlockRef list;
        Gff4::BlockRef elem;
        root->GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
        if (list.block != 0)
        {
            unsigned int n = list.GetListCount();
            list.ResizeList(n + 1);
            list.GetStructListElement(&elem, list.GetListCount() - 1);
            if (elem.block != 0)
            {
                elem.SetStringById(Gff4::FieldId::SaveprofileAccountName, name);
                str6C58 = *name;
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0047BDF0
bool OnlineFeatures::RemoveCurrentAccountProfile()
{
    if (file6F10 != 0)
    {
        Gff4::BlockRef root = file6F10->GetRootRef();
        if (root.block != 0)
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
            if (list.block != 0)
            {
                unsigned int index = 0;
                if (index < list.GetListCount())
                {
                    do
                    {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0)
                        {
                            ECBase::ECString value =
                                elem.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                            if (value == str6C58)
                            {
                                list.RemoveListElement(index);
                                str6C58.Assign(L"");
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    str6C58.Assign(L"");
    return false;
}

// FUNCTION: 0x0047BF60
void OnlineFeatures::SaveProfileAddinList(Gff4::BlockRef *root)
{
    if (EclipseGame::Get())
    {
        AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
        Gff4::BlockRef list;
        root->GetStructListField(&list, Gff4::FieldId::SaveprofileAddinList);
        if (list.block)
        {
            int count = (int)mgr->InlineSize();
            list.ResizeList(count);
            for (int i = 0; i < count; ++i)
            {
                Gff4::BlockRef rec;
                list.GetStructListElement(&rec, i);
                if (rec.block)
                {
                    rec.SetStringById(Gff4::FieldId::SaveprofileContentName, &UncheckedRecord(*mgr, i).w1c);
                    {
                        WriteEmptyFields fields(rec);
                    }
                    unsigned char a = static_cast<unsigned char>(UncheckedRecord(*mgr, i).enabled);
                    rec.SetUInt8(Gff4::FieldId::SaveprofileContentEnabled, &a);
                    a = UncheckedRecord(*mgr, i).b174;
                    rec.SetUInt8(Gff4::FieldId::SaveprofileContentShown, &a);
                }
            }
        }
    }
}

// FUNCTION: 0x0047C180
void OnlineFeatures::SaveProfileOfferList(Gff4::BlockRef *root)
{
    if (offerMgr == 0)
        return;
    ECBase::ECDynArray<AddInItem> *offers = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root->GetStructListField(&list, Gff4::FieldId::SaveprofileOfferList);
    if (offers == 0 || list.block == 0)
        return;
    int count = (int)offers->InlineSize();
    list.ResizeList(count);
    for (int index = 0; index < count; ++index)
    {
        Gff4::BlockRef entry;
        list.GetStructListElement(&entry, index);
        if (entry.block)
        {
            entry.SetStringById(Gff4::FieldId::SaveprofileContentName,
                                &static_cast<AddInItem *>(offers->At(index))->w38);
            unsigned char seen = static_cast<AddInItem *>(offers->At(index))->hasBeenSeen;
            entry.SetUInt8(Gff4::FieldId::SaveprofileContentShown, &seen);
        }
    }
}

// FUNCTION: 0x0047C260
bool OnlineFeatures::BindDefaultProfileToAccount(ECBase::ECString *name)
{
    if (file6F10 != 0)
    {
        Gff4::BlockRef root = file6F10->GetRootRef();
        if (root.block != 0)
        {
            int version = 0;
            if (EngineServices::GetBuildVersion() != 0)
            {
                version = reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion())->GetBuildNumber();
            }
            root.SetInt32(Gff4::FieldId::SaveprofileBuildNumber, &version);
            root.SetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, name);
            Gff4::BlockRef list;
            root.GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
            if (list.block != 0)
            {
                unsigned int index = 0;
                if (index < list.GetListCount())
                {
                    do
                    {
                        Gff4::BlockRef elem;
                        list.GetStructListElement(&elem, index);
                        if (elem.block != 0)
                        {
                            ECBase::ECString str =
                                elem.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                            if (str.EqualsNoCase(L"default"))
                            {
                                EclipseGame *game = EclipseGame::Get();
                                AddInsManager *mgr = game->GetAddInManager();
                                mgr->ApplyChanges();
                                elem.SetStringById(Gff4::FieldId::SaveprofileAccountName, name);
                                return true;
                            }
                        }
                        index = index + 1;
                    } while (index < list.GetListCount());
                }
            }
        }
    }
    return false;
}

void dao_emit_BlockRef_comdats(Gff4::BlockRef *r, unsigned int id, void *v);

// FUNCTION: 0x0047C410
bool OnlineFeatures::SaveProfile(Gff4::BlockRef *profile, ECBase::ECString *name)
{
    if (profile->block)
    {
        unsigned value = 0;
        if (EngineServices::GetBuildVersion())
            value = static_cast<unsigned>(
                reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion())->GetBuildNumber());
        profile->SetInt32(Gff4::FieldId::SaveprofileBuildNumber, &value);
        profile->SetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, name);
        Gff4::BlockRef list;
        profile->GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList);
        if (list.block)
        {
            for (unsigned i = 0; i < list.GetListCount(); ++i)
            {
                Gff4::BlockRef item;
                list.GetStructListElement(&item, i);
                if (item.block)
                {
                    ECBase::ECString str =
                        item.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                    if (str == *name)
                    {
                        item.SetStringById(Gff4::FieldId::SaveprofileAccountName, name);
                        Gff4::BlockRef data;
                        if (FUN_0041E250() && static_cast<FeslRecordTarget *>(FUN_0041E250()->GetManager0()))
                        {
                            unsigned n = static_cast<FeslRecordTarget *>(FUN_0041E250()->GetManager0())->vf1C();
                            unsigned char *bytes = (unsigned char *)::operator new(n);
                            static_cast<FeslRecordTarget *>(FUN_0041E250()->GetManager0())->vf18(bytes, n);
                            if (n > 0)
                            {
                                item.GetStructFieldRef(&data, Gff4::FieldId::SaveprofileLocalAchievementData);
                                if (data.block)
                                {
                                    data.ResizeList(n);
                                    for (unsigned j = 0; j < n; ++j)
                                        data.SetListUInt8(j, bytes + j);
                                }
                            }
                            if (bytes)
                                ::operator delete(bytes);
                        }
                        Gff4::BlockRef ach;
                        item.GetStructListField(&ach, Gff4::FieldId::SaveprofileAchievementList);
                        if (ach.block)
                        {
                            ach.ResizeList(vec6EF0.InlineSize());
                            for (unsigned j = 0; j < vec6EF0.InlineSize(); ++j)
                            {
                                ach.GetStructListElement(&data, j);
                                if (data.block)
                                {
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementID, &j);
                                    value = AchievementAtBarrier(vec6EF0, j).isNew;
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementNew, &value);
                                    value = AchievementAtBarrier(vec6EF0, j).isOnline;
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementOnline, &value);
                                    value = AchievementAtBarrier(vec6EF0, j).currentCount;
                                    data.SetUInt32(Gff4::FieldId::SaveprofileAchievementCount, &value);
                                    data.SetStringById(Gff4::FieldId::SaveprofileAchievementDate,
                                                       &AchievementAtBarrier(vec6EF0, j).strD4);
                                }
                            }
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// From src/Resources/0x0047C8E0_Gff4_BlockRef_GetRawDword.cpp
// FUNCTION: 0x0047C8E0
unsigned int Gff4::BlockRef::GetRawDword(unsigned int fieldId, unsigned int *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadUint32Checked(blockOffset + GetFieldOffset(field),
                                        reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return *defaultValue;
}

namespace
{
class FeslServiceRoot
{
  public:
    virtual TransactorImpl *vf00();
    virtual FeslServiceRoot *vf04();
    virtual __int64 vf08();
    virtual FeslServiceRoot *vf0C();
    virtual void vf10(void *p, void *a, void *b, int c, int d, int e);
    virtual void vf14(char *buf, unsigned int n);
    virtual void vf18();
    virtual FeslServiceRoot *vf1C();
    virtual Fesl::FeslDateTime *vf20();
    virtual FeslServiceRoot *vf24();
    virtual FeslServiceRoot *vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual FeslServiceRoot *vf3C();
    virtual FeslServiceRoot *vf40();
    virtual void vf44();
    virtual FeslServiceRoot *vf48();
};

class FeslTosService
{
  public:
    virtual TransactorImpl *vf00();
    virtual FeslTosService *vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c(void *a, const char *b);
};

class FeslAchItem
{
  public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual unsigned char v1C();
    virtual Fesl::FeslDateTime *v20();
};

class FeslAchList
{
  public:
    virtual void v0();
    virtual void v4();
    virtual FeslAchItem *v8(const char *);
};

class FeslAchCategory
{
  public:
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual FeslAchList *vC();
};

class FeslAchManager
{
  public:
    virtual void v0();
    virtual void v4(void *listener);
    virtual void v8(void *listener);
    virtual void vC();
    virtual void v10();
    virtual void v14(char *buf, unsigned int len);
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void *v24();
    virtual FeslAchCategory *v28(const char *);
};

class FeslAwardCategoryList
{
  public:
    virtual void vf00();
    virtual int vf04();
    virtual void vf08();
    virtual void *vf0C(int index);
};

class FeslAwardCategoryHolder
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void *vf0C();
};

class FeslPersonaManager
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40(const char *);
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C(const char *);
    virtual void vf50(const char *, const char *, bool);
    virtual void vf54(Fesl::NameRequest *);
    virtual void vf58(void *);
    virtual void vf5C();
    virtual void vf60(int, const char *);
};

class FeslCountryList
{
  public:
    virtual int GetCount();
    virtual void *GetEntry(int index);
};

class FeslPersonaList
{
  public:
    virtual int vf00();
    virtual void *vf04(int);
};

class FeslAwardEntry
{
  public:
    virtual void vf00();
    virtual const char *GetName();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual bool IsOffline();
    virtual int GetValue();
    virtual unsigned char GetCountOf();
};

class FeslAwardList
{
  public:
    virtual void vf00();
    virtual int GetCount();
    virtual void vf08();
    virtual FeslAwardEntry *GetAt(int);
};

class FeslAchievementSink
{
  public:
    virtual void vf00(void *list, int count);
};

class FeslShutdownEngine
{
  public:
    virtual void v00();
    virtual void Release(void *who);
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void Log(int level, const char *text);
};

struct GameRecordHalf
{
    int w[16];
};

static __forceinline void CopyNarrowText(char *dst, const char *src)
{
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c);
}

#pragma warning(push)
#pragma warning(disable : 4291)
struct TelemetryString
{
    char storage[sizeof(ECBase::ECString)];
    __forceinline ECBase::ECString *get() const
    {
        return reinterpret_cast<ECBase::ECString *>(const_cast<char *>(storage));
    }
    __forceinline TelemetryString()
    {
        get()->ECBase::ECString::ECString();
    }
    __forceinline TelemetryString(const wchar_t *s)
    {
        get()->ECBase::ECString::ECString(s);
    }
    __forceinline TelemetryString(int (*f)())
    {
        get()->ECBase::ECString::ECString((long)reinterpret_cast<BuildVersion *>(f())->GetBuildNumber(), 0);
    }
    __forceinline TelemetryString(long n, const wchar_t *fmt)
    {
        get()->ECBase::ECString::ECString(n, fmt);
    }
    __forceinline TelemetryString(unsigned long n, const wchar_t *fmt)
    {
        get()->ECBase::ECString::ECString(n, fmt);
    }
    __forceinline TelemetryString(double n, const wchar_t *fmt)
    {
        get()->ECBase::ECString::ECString(n, fmt);
    }
    __forceinline ~TelemetryString()
    {
        get()->~ECString();
    }
};

#pragma warning(pop)
struct AchievementLess
{
    bool operator()(OnlineFeatures::Achievement *a, OnlineFeatures::Achievement *b) const
    {
        const int left = static_cast<int>(a->sortOrder);
        const int right = static_cast<int>(b->sortOrder);
        return left < right || (left == right && a->id < b->id);
    }
};

} // namespace
// From src/Resources/0x0047C940_Gff4_BlockRef_GetListElementByte.cpp
// FUNCTION: 0x0047C940
unsigned char Gff4::BlockRef::GetListElementByte(int index)
{
    Gff4::Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        return child->ReadByteChecked(size * index + 4, TypeWord(offset));
    }
    return 0;
}

// FUNCTION: 0x0047D3B0
void OnlineFeatures::RequestTermsOfService()
{
    if (FUN_0041E250() != 0)
    {
        if (static_cast<FeslTosService *>(FUN_0041E250()->GetService0()) != 0)
        {
            if (static_cast<FeslTosService *>(FUN_0041E250()->GetService0())->vf00() != 0)
            {
                static_cast<FeslTosService *>(FUN_0041E250()->GetService0())->vf1c(p6D14, str6C20.ToNarrow().c_str());
                static_cast<FeslTosService *>(FUN_0041E250()->GetService0())
                    ->vf00()
                    ->SendRequest(static_cast<Fesl::TxnPacket *>(p6D14),
                                  reinterpret_cast<Fesl::AchievementManagerImpl *>(this),
                                  reinterpret_cast<TransactorImpl::DefinitionCallback>(
                                      &OnlineFeatures::OnTermsOfServiceDownloaded),
                                  0, 10000);
            }
        }
    }
}

// FUNCTION: 0x0047D4D0
void OnlineFeatures::SendOnlineTelemetry(int category, int event, ECBase::ECString *text, int part)
{
    extern CClientOptions *g_ClientOptions;
    ServiceHubImpl *FUN_0041E250();

    if (EclipseGame::Get() && EclipseGame::Get()->IsConsoleEnabled())
        return;
    if (!g_ClientOptions || !g_ClientOptions->attr260.Get() || !storeAvailable || !isConnected)
        return;
    if (!FUN_0041E250() || !FUN_0041E250()->GetManager7())
        return;
    const int partNumber = ++part;
    if (partNumber > 99)
        return;

    ECBase::ECString remaining;
    ECBase::ECString value(*text);
    const unsigned prefixLength = 2 + (partNumber > 9);
    if (value.size() >= 16)
    {
        const unsigned length = 15 - prefixLength;
        remaining = value.CheckedSubstring(length, ECBase::ECString::npos);
        ECBase::ECString::Format(&value, L"%d+%s", partNumber, value.Left(length).c_str());
    }
    else if (part > 1)
    {
        const unsigned length = 15 - prefixLength;
        if (value.size() >= length)
            remaining = value.CheckedSubstring(length, ECBase::ECString::npos);
        ECBase::ECString::Format(&value, L"%d+%s", partNumber, value.Left(length).c_str());
    }

    char payload[17];
    memset(payload, 0, sizeof(payload));
    strcpy(payload, value.ToNarrow().c_str());
    Fesl::TelemetryManagerImpl *manager = static_cast<Fesl::TelemetryManagerImpl *>(FUN_0041E250()->GetManager7());
    manager->SubmitEvent(category, event, payload);
    if (remaining.size())
    {
        if (partNumber > 1)
            SendOnlineTelemetry(category, event, &remaining, partNumber);
        else
            SendOnlineTelemetry(MapTelemetryCategory(category), event, &remaining, partNumber);
    }
}

// From src/Online/0x0047DAC0_OnlineFeatures_UnlockAchievementByIndex.cpp
// The pool char string's and the name's words, read inline (the function is
// compiled with inlining off so the narrowed copy's destructor stays out of
// line, 0x004013F0)
struct NarrowAccess : ECBase::PoolCharString
{
    using ECBase::PoolCharString::_Bx;
    using ECBase::PoolCharString::_Myres;
};

struct WideAccess : ECBase::ECString
{
    using ECBase::ECString::_Mysize;
};

static __forceinline void CopyNarrow(char (&buffer)[32], const ECBase::PoolCharString &value)
{
    const NarrowAccess *s = (const NarrowAccess *)&value;
    const char *src;
    if (s->_Myres >= 16)
        src = s->_Bx._Ptr;
    else
        src = s->_Bx._Buf;
    char *dst = buffer;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c);
}

// FUNCTION: 0x0047D7C0
unsigned char OnlineFeatures::UnlockAchievementByName(const ECBase::ECString &name)
{
    if (name.empty())
        return 0;
    for (unsigned i = 0;; ++i)
    {
        if (i >= vec6EF0.size())
            return 0;
        if (vec6EF0[i].str00 == name)
        {
            if (vec6EF0[i].isUnlocked)
                return 1;
            vec6EF0[i].isUnlocked = 1;
            vec6EF0[i].isNew = 1;
            ECBase::ECString &recordName = const_cast<ECBase::ECString &>(name);
            if (recordName.GetLength() > 32)
                recordName = recordName.Left(32);
            char buffer[32];
            strcpy(buffer, recordName.ToNarrow().c_str());
            char *record = buffer;
            unsigned char sent = SendOnlineRecords(&record, 1);
            if (sent)
            {
                ECBase::ECString text;
                ECBase::ECString::Format(&text, L"%d", vec6EF0[i].id);
                SendOnlineTelemetry('GAME', 'ACHI', &text, 0);
            }
            return sent;
        }
    }
}

#pragma inline_depth(0)
// FUNCTION: 0x0047DAC0
unsigned char OnlineFeatures::UnlockAchievementByIndex(unsigned int index)
{
    char buffer[32];
    ECBase::ECDynArray<Achievement> *arr = &vec6EF0;
    if (index < arr->Count())
    {
        if (((Achievement *)arr->At(index))->isUnlocked)
            return 1;
        if (((const WideAccess *)&((Achievement *)arr->At(index))->str00)->_Mysize != 0)
        {
            ((Achievement *)arr->At(index))->isUnlocked = 1;
            ((Achievement *)arr->At(index))->isNew = 1;
            CopyNarrow(buffer, ((Achievement *)vec6EF0.At(index))->str00.ToNarrow());
            char *record = buffer;
            unsigned char sent = SendOnlineRecords(&record, 1);
            if (sent)
            {
                ECBase::ECString text;
                ECBase::ECString::Format(&text, L"%d", ((Achievement *)vec6EF0.At(index))->id);
                SendOnlineTelemetry('GAME', 'ACHI', &text, 0);
            }
            return sent;
        }
    }
    return 0;
}

#pragma inline_depth()
// FUNCTION: 0x0047DC60
void OnlineFeatures::MergeOnlineAchievements()
{
    {
        FeslAchList *list;
        (FeslAchList *volatile &)list = 0;
        if (FUN_0041E250())
        {
            FeslAchManager *manager = (FeslAchManager *)FUN_0041E250()->GetManager0();
            if (manager)
            {
                FeslAchCategory *category = manager->v28("default");
                if (category)
                    (FeslAchList *volatile &)list = category->vC();
            }
        }

        for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i)
        {
            if (vec6EF0[i].isUnlocked)
                vec6EF0[i].isOnline = 1;
            if (list)
            {
                FeslAchItem *award = list->v8(vec6EF0[i].str00.ToNarrow().c_str());
                if (award)
                {
                    if (award->v1C())
                    {
                        vec6EF0[i].isUnlocked = 1;
                        vec6EF0[i].isOnline = 1;
                    }
                    Fesl::FeslDateTime *date = award->v20();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(),
                                                         &static_cast<Achievement *>(vec6EF0.At(i))->strD4);
                }
            }
        }
    }

    {
        FeslAchList *list;
        (FeslAchList *volatile &)list = 0;
        if (FUN_0041E250())
        {
            FeslAchManager *manager = (FeslAchManager *)FUN_0041E250()->GetManager0();
            if (manager)
            {
                FeslAchCategory *category = manager->v28("specialization");
                if (category)
                    (FeslAchList *volatile &)list = category->vC();
            }
        }

        for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i)
        {
            if (vec6EF0[i].isUnlocked)
                vec6EF0[i].isOnline = 1;
            if (list)
            {
                FeslAchItem *award = list->v8(vec6EF0[i].str00.ToNarrow().c_str());
                if (award)
                {
                    if (award->v1C())
                    {
                        vec6EF0[i].isUnlocked = 1;
                        vec6EF0[i].isOnline = 1;
                    }
                    Fesl::FeslDateTime *date = award->v20();
                    if (date && date->year > 1970)
                        DateTimeLocalization::FormatDate(date->ToTime64(), &vec6EF0[i].strD4);
                }
            }
        }
    }
}

// FUNCTION: 0x0047E150
void OnlineFeatures::SyncAchievementsFromAwards()
{
    if (FUN_0041E250())
    {
        FeslAchManager *store = (FeslAchManager *)FUN_0041E250()->GetManager0();
        if (store)
        {
            for (unsigned i = 0; i < vec6EF0.InlineSize(); ++i)
            {
                FeslAchCategory *x = store->v28(AchievementAtInline(vec6EF0, i)->str1C.ToNarrow().c_str());
                if (x)
                {
                    FeslAchList *y = x->vC();
                    if (y)
                    {
                        FeslAchItem *z = y->v8(static_cast<Achievement *>(vec6EF0.At(i))->str00.ToNarrow().c_str());
                        if (z)
                        {
                            unsigned char v = z->v1C();
                            static_cast<Achievement *>(vec6EF0.At(i))->isUnlocked = v;
                            Fesl::FeslDateTime *r = z->v20();
                            if (r && r->year > 0x7b2)
                                DateTimeLocalization::FormatDate(r->ToTime64(),
                                                                 &static_cast<Achievement *>(vec6EF0.At(i))->strD4);
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x0047E370
void OnlineFeatures::OnPersonaListFailed(int errorCode)
{
    ECBase::ECString errorText = GetFeslErrorText(errorCode, 0, 0);
    if (errorCode == FeslInvalidFields)
    {
        ECBase::ECString dragon(L"DragonAge_");
        dragon.append(ECBase::ECString((long)rand(), 0));
        if (dragon.size() > 0x3f)
            dragon = dragon.Left(0x3f);
        Fesl::NameRequest text(dragon.ToNarrow().c_str(), true, 0, 0);
        ((FeslPersonaManager *)FUN_0041E260())->vf54(&text);
    }
    else if (g_clientExoApp != 0)
    {
        IGUISystem *system = g_clientExoApp->guiSystem;
        if (system)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(system->Scene(ScriptConst::GUI_LOGIN));
            if (login)
                login->ShowErrorResult(errorCode, 0, 0);
        }
    }
}

// FUNCTION: 0x0047E560
void OnlineFeatures::OnCountryListReceived(void *countryList)
{
    GUI::GUILogin *gui = 0;
    IGUISystem *gs = 0;
    FeslCountryList *countries = (FeslCountryList *)countryList;
    if (g_clientExoApp != 0)
    {
        gs = g_clientExoApp->guiSystem;
    }
    if (gs != 0)
    {
        gui = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
    }
    if (gui != 0)
    {
        gui->ClearCountryList();
        gui->ClearLanguageList();
        int count = countries->GetCount();
        ECBase::ECString selected(*LocString(0x5c05b).GetText());
        int i = 0;
        if (count > 0)
        {
            do
            {
                const char *code;
                void *entry = countries->GetEntry(i);
                code = (const char *)((char *)entry + 0x80);
                bool isSel = false;
                if (ECBase::ECString(code) == selected)
                    isSel = true;
                gui->AddCountryEntry(code, (const char *)entry, isSel);
                i = i + 1;
            } while (i < count);
        }
        gui->FillLanguageList();
        gui->flag308 = true;
    }
    FeslPersonaManager *target = (FeslPersonaManager *)FUN_0041E260();
    target->vf40(str6C20.ToNarrow().c_str());
    accountCreationAvailable = 1;
    canCreateAccount.Set(true);
}

// FUNCTION: 0x0047E780
void OnlineFeatures::OnPersonaListReceived(void *personaList)
{
    FeslPersonaList *plist = (FeslPersonaList *)personaList;
    isLoggedIn = 1;
    loggedIn.Set(true);
    loggingIn.Set(false);
    if (plist->vf00() > 0)
    {
        ((FeslPersonaManager *)FUN_0041E260())->vf58(plist->vf04(0));
    }
    else
    {
        ECBase::ECString name(L"DragonAge_");
        name.append(ECBase::ECString((long)rand(), 0));
        if (name.size() > 0x3f)
            name = name.Left(0x3f);
        Fesl::NameRequest buffer(name.ToNarrow().c_str(), true, 0, 0);
        ((FeslPersonaManager *)FUN_0041E260())->vf54(&buffer);
    }
}

// FUNCTION: 0x0047E960
void OnlineFeatures::LogAwardList(void *awardList)
{
    if (!awardList)
        return;
    FeslAwardList *list = (FeslAwardList *)awardList;
    int i = 0;
    if (list->GetCount() > 0)
    {
        do
        {
            {
                FeslAwardEntry *e = list->GetAt(i);
                ECBase::ECString name(e->GetName());
                ECBase::ECString line;
                if (e->IsOffline())
                {
                    const wchar_t *p = name.c_str();
                    ECBase::ECString::Format(&line, L"Offline %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
                    line.ToNarrow();
                }
                else
                {
                    const wchar_t *p = name.c_str();
                    ECBase::ECString::Format(&line, L"Online %s = %d (count %d)", p, e->GetCountOf(), e->GetValue());
                    line.ToNarrow();
                }
            }
            ++i;
        } while (i < list->GetCount());
    }
}

// FUNCTION: 0x0047EB30
bool OnlineFeatures::ForScript_IncrementAchievementCountByID(unsigned int index, int inc)
{
    ECBase::ECDynArray<Achievement> *arr = &vec6EF0;
    if (arr->RawFirst() != 0)
    {
        unsigned int count = arr->RawLast() - arr->RawFirst();
        if (index < count)
        {
            unsigned char locked = static_cast<Achievement *>(arr->At(index))->isUnlocked;
            static_cast<Achievement *>(arr->At(index))->currentCount += inc;
            if (static_cast<int>(static_cast<Achievement *>(arr->At(index))->currentCount) >=
                static_cast<Achievement *>(arr->At(index))->requiredCount)
            {
                static_cast<Achievement *>(arr->At(index))->currentCount =
                    static_cast<Achievement *>(arr->At(index))->requiredCount;
                if (!locked)
                {
                    UnlockAchievementByIndex(index);
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x0047EC00
void OnlineFeatures::LoadAchievementDefinitions(void *sink)
{
    if (sink)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x10c);
        if (table)
        {
            int count = table->vf14();
            if (count > 400)
                count = 400;
            int i = 0;
            unsigned rowId = -1;
            int okCount = 0;
            ECBase::ECString name;
            ECBase::ECString description;
            if (count > 0)
            {
                Fesl::AchievementDefinition *row = definitions.entries;
                do
                {
                    if (table->GetIntByIndices(i, 0, (int *)&rowId) &&
                        table->GetStringByRowId(rowId, 0xbb263395, &name) &&
                        table->GetStringByRowId(rowId, 0x781b98a7, &description) && rowId <= 399 && name.size() < 32)
                    {
                        row->SetName(name.ToNarrow().c_str());
                        row->SetDescription(description.ToNarrow().c_str());
                        ++okCount;
                        ++row;
                    }
                    ++i;
                } while (i < count);
            }
            ((FeslAchievementSink *)sink)->vf00(definitions.entries, okCount);
        }
    }
}

// FUNCTION: 0x0047EE30
unsigned int OnlineFeatures::ImportLocalAchievementData(char *buffer, int length)
{
    int version;
    if (buffer == 0 || length == 0 || (sscanf(buffer, "%d", &version), version < 2))
    {
        return 0;
    }

    char *entry = buffer + 0x80;
    buffer[length - 1] = 0;
    unsigned int imported = 0;
    char *end = strstr(entry, "@");
    if (achievementsEnabled != 0 && FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetManager0() != 0)
        {
            static_cast<FeslAchManager *>(FUN_0041E250()->GetManager0())
                ->v8(static_cast<Fesl::AchievementManagerListener *>(this));
        }
    }

    while (end != 0)
    {
        *end = 0;
        int value = 0;
        char name[32], status[32];
        char *separator = strstr(entry, ";");
        *separator = 0;
        sscanf(entry, "%32s", name);
        entry = strstr(separator + 1, ";");
        *entry = 0;
        sscanf(separator + 1, "%32s", status);
        sscanf(entry + 1, "%d", &value);

        if (value > 0)
        {
            unsigned int index = 0;
            for (;;)
            {
                if (index >= vec6EF0.size())
                    goto nextEntry;
                Achievement *achievement = vec6EF0.GetOrDefault(index);
                bool matches = _stricmp(achievement->str00.ToNarrow().c_str(), name) == 0;
                if (matches == true)
                    break;
                ++index;
            }
            Achievement *achievement = vec6EF0.GetOrDefault(index);
            bool matches = _stricmp(achievement->str1C.ToNarrow().c_str(), status) == 0;
            if (!matches)
            {
                char *record = name;
                if (SendOnlineRecords(&record, 1) == 1)
                    ++imported;
            }
        }
    nextEntry:
        entry = end + 1;
        end = strstr(entry, "@");
    }

    if (achievementsEnabled != 0 && FUN_0041E250() != 0)
    {
        if (FUN_0041E250()->GetManager0() != 0)
        {
            static_cast<FeslAchManager *>(FUN_0041E250()->GetManager0())
                ->v4(static_cast<Fesl::AchievementManagerListener *>(this));
        }
    }
    return imported;
}

// FUNCTION: 0x0047F160
void OnlineFeatures::LoadProfileAddinList()
{
    if (!file6F10)
        return;

    AddInsManager *addIns = EclipseGame::Get()->GetAddInManager();
    Gff4::BlockRef root = file6F10->GetRootRef();
    Gff4::BlockRef list;
    root.GetStructListField(&list, Gff4::FieldId::SaveprofileAddinList);
    if (!list.block)
        return;

    int i = 0;
    int installedCount = addIns->size();
    int profileCount = list.GetListCount();
    for (i = 0; i < profileCount; ++i)
    {
        for (int j = 0; j < installedCount; ++j)
        {
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, i);
            ECBase::ECString uid = entry.GetStringById(Gff4::FieldId::SaveprofileContentName, ECBase::ECString());
            if (uid == (*addIns)[j].w1c)
            {
                (*addIns)[j].b174 = entry.GetUInt8(Gff4::FieldId::SaveprofileContentShown,
                                                   reinterpret_cast<unsigned char *>(&ECBase::ECString())) != 0;
            }
        }
    }
}

// FUNCTION: 0x0047F3B0
void OnlineFeatures::LoadProfileOfferList()
{
    if (file6F10 == 0)
    {
        return;
    }
    Gff4::BlockRef root = file6F10->GetRootRef();
    if (offerMgr == 0)
    {
        return;
    }
    ECBase::ECDynArray<AddInItem> *arr = offerMgr->GetAddInItems();
    Gff4::BlockRef list;
    root.GetStructListField(&list, Gff4::FieldId::SaveprofileOfferList);
    if (arr == 0 || list.block == 0)
    {
        return;
    }
    int count = (int)arr->GetCount();
    int listCount = (int)list.GetListCount();
    for (int k = 0; k < listCount; ++k)
    {
        for (int j = 0; j < count; ++j)
        {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, k);
            ECBase::ECString name = elem.GetStringById(Gff4::FieldId::SaveprofileContentName, ECBase::ECString());
            if (name == (*arr)[j].w38)
            {
                (*arr)[j].hasBeenSeen = elem.GetUInt8(Gff4::FieldId::SaveprofileContentShown,
                                                      reinterpret_cast<unsigned char *>(&ECBase::ECString())) != 0;
            }
        }
    }
}

// FUNCTION: 0x0047F5F0
bool OnlineFeatures::ForScript_UpdateOnlineStatistic(ECBase::ECString name, int type, int flags, float value,
                                                     ECBase::ECString text)
{
    if (storeAvailable)
    {
        Fesl::StatUpdate update;
        Fesl::StatValue stat;
        if (name.size() > 0x40)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"Stat name specified is too long. Truncating to %d characters", 0x40);
            msg.ToNarrow();
            name = name.Left(0x40);
        }
        if (text.size() > 0xff)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg, L"Stat Text specified is too long. Truncating to %d characters", 0xff);
            msg.ToNarrow();
            text = text.Left(0xff);
        }
        update.owner =
            Fesl::StatOwner(static_cast<Fesl::AccountManager *>(FUN_0041E250()->GetManager5())->vf28()->vf08(), 1);
        update.count = 1;
        ATL::CW2AEX<128> narrowName(name.c_str());
        ATL::CW2AEX<128> narrowText(text.c_str());
        stat.name = narrowName;
        stat.type = type;
        stat.flags = flags;
        if (type != 5)
        {
            stat.value = value;
            stat.text = text.size() ? (char *)narrowText : 0;
        }
        else
        {
            stat.value = 0.0f;
            stat.text = 0;
        }
        update.stats = &stat;
        static_cast<Fesl::StatService *>(FUN_0041E250()->GetService16())->vf0C(p6D0C, &update, 1);
        if (((Fesl::TxnPacket *)p6D0C)->HasError() != 1 && ((Fesl::TxnPacket *)p6D0C)->GetStatus() == FeslSuccess)
        {
            static_cast<FeslServiceRoot *>(FUN_0041E250()->GetService16())
                ->vf00()
                ->SendRequest(
                    static_cast<Fesl::TxnPacket *>(p6D0C), reinterpret_cast<Fesl::AchievementManagerImpl *>(this),
                    reinterpret_cast<TransactorImpl::DefinitionCallback>(&OnlineFeatures::FormatFeslResultError), 0,
                    10000);
            return true;
        }
        GetFeslErrorText((int)((Fesl::TxnPacket *)p6D0C)->GetStatus(), 0, 0);
    }
    return false;
}

// From src/Online/0x0047FA60_OnlineFeatures_OnStatisticReceived.cpp
// FUNCTION: 0x0047FA60
void OnlineFeatures::OnStatisticReceived(void *result, void *userData)
{
    Fesl::TxnPacket *statResult = (Fesl::TxnPacket *)result;
    if (!statResult->HasError())
    {
        ECBase::ECString error = GetFeslErrorText(statResult->GetStatus(), 0, 0);
        Fesl::StatsReader iterator;
        iterator.Attach(statResult);

        Fesl::StatsReader::Stat data;
        data.value = 0.0f;
        data.key[0] = 0;
        data.text[0] = 0;
        typedef unsigned char (Fesl::StatsReader::*ReadNextStatFn)(Fesl::StatsReader::Stat *);
        const ReadNextStatFn readNext = reinterpret_cast<ReadNextStatFn>(
            static_cast<void (Fesl::StatsReader::*)(Fesl::StatsReader::Stat *)>(&Fesl::StatsReader::FUN_004288E0));
        while ((iterator.*readNext)(&data))
        {
            ECBase::ECString name(data.key);
            ECBase::ECString text(data.text);
            ECBase::ECString line;
            ECBase::ECString::Format(&line, L"Stat Name (%s), Stat Value (%f), Stat Text(%s)\n", name.c_str(),
                                     data.value, text.c_str());
            line.ToNarrow();
        }
    }
    else
    {
        ECBase::ECString error = GetFeslErrorText(statResult->GetStatus(), 0, 0);
    }
}

// FUNCTION: 0x0047FC70
void OnlineFeatures::RegisterMessageHandlers()
{
    OnlineFeatures *self = (OnlineFeatures *)MessageRegistry::Get();
    self->RegisterHandler_ReConnectMessage();
}

// FUNCTION: 0x0047FDE0 std::vector<OnlineRec84>::_Ufill
template OnlineRec84 *std::vector<OnlineRec84>::_Ufill(OnlineRec84 *, unsigned int, const OnlineRec84 &);

// FUNCTION: 0x0047FE20 std::vector<OnlineRec84>::erase
template std::vector<OnlineRec84>::iterator std::vector<OnlineRec84>::erase(std::vector<OnlineRec84>::iterator);

// FUNCTION: 0x0047FF00
void OnlineFeatures::SendHardwareTelemetry()
{
    TelemetryString version(EngineServices::GetBuildVersion);
    {
        PROCESS_MEMORY_COUNTERS counters;
        SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventGameVersion, version.get(), 0);
        struct
        {
            DWORD type;
            DWORD reserved;
        } value;
        DWORD size = 256;
        value.type = 1;
        {
            HKEY key;
            wchar_t data[256];
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", 0,
                              KEY_QUERY_VALUE, &key) == ERROR_SUCCESS)
            {
                LONG result = RegQueryValueExW(key, L"~MHz", 0, &value.type, (BYTE *)data, &size);
                RegCloseKey(key);
                if (result == ERROR_SUCCESS && size - 1 <= 255)
                {
                    unsigned mhz = *(DWORD *)data;
                    TelemetryString text;
                    ECBase::ECString::Format(text.get(), L"%u", mhz);
                    SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventCpuSpeed, text.get(), 0);
                }
            }
            size = 256;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\DirectX", 0, KEY_QUERY_VALUE, &key) ==
                ERROR_SUCCESS)
            {
                value.type = 1;
                LONG result = RegQueryValueExW(key, L"Version", 0, &value.type, (BYTE *)data, &size);
                RegCloseKey(key);
                if (result == ERROR_SUCCESS && size - 1 <= 255)
                {
                    TelemetryString text((wchar_t *)data);
                    SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventDirectXVersion, text.get(), 0);
                }
            }
        }
        unsigned gpu = D3DDriver::D3DGraphicsDriverManager::Get()->vf24();
        if (gpu > 0)
        {
            TelemetryString text((unsigned long)gpu, 0);
            SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventGpu, text.get(), 0);
        }
        CClientOptions *options = g_ClientOptions;
        if (options)
        {
            int width = options->resolutionWidth.Get();
            int height = options->resolutionHeight.Get();
            TelemetryString text;
            ECBase::ECString::Format(text.get(), L"%ix%i", width, height);
            SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventResolution, text.get(), 0);
        }
        GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters));
        TelemetryString memory((double)counters.WorkingSetSize + (double)counters.PagefileUsage, 0);
        *memory.get() = memory.get()->Left(memory.get()->find(L'.', 0));
        SendOnlineTelemetry(TelemetryCategoryHardware, TelemetryEventProcessMemory, memory.get(), 0);
        TelemetryString sound;
        if (SoundManager::Get()->GetSpeakerModeName(sound.get()))
            SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventSpeakerMode, sound.get(), 0);
    }
}

// FUNCTION: 0x00480300
void OnlineFeatures::OnAwardsRetrieved(int errorCode)
{
    int zero = 0;
    if (errorCode != FeslSuccess)
    {
        ECBase::ECString msg = GetFeslErrorText(errorCode, zero, (void *)zero);
        msg.ToNarrow();
        awardsReceived = 0;
    }
    else
    {
        if (FUN_0041E250() != 0)
        {
            FeslAchManager *b = (FeslAchManager *)FUN_0041E250()->GetManager0();
            if (b != (FeslAchManager *)zero)
            {
                FeslAwardCategoryList *c = (FeslAwardCategoryList *)b->v24();
                if (c != (FeslAwardCategoryList *)zero)
                {
                    int i = 0;
                    if (c->vf04() > 0)
                    {
                        do
                        {
                            FeslAwardCategoryHolder *d = (FeslAwardCategoryHolder *)c->vf0C(i);
                            if (d != 0)
                            {
                                void *award = d->vf0C();
                                if (award != 0)
                                {
                                    awardsReceived = 1;
                                    LogAwardList(award);
                                }
                            }
                            i = i + 1;
                        } while (i < c->vf04());
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00480440
unsigned char OnlineFeatures::LoadProfile(Gff4::BlockRef *root, ECBase::ECString *name, unsigned char useDefault)
{
    if (offerMgr)
        offerMgr->ClearSecondOffers();
    Gff4::BlockRef list;
    if (root->block && (root->GetStructListField(&list, Gff4::FieldId::SaveprofileProfileList), list.block))
    {
        unsigned char found = 0;
        ECBase::ECString first;
        for (unsigned i = 0; i < list.GetListCount(); ++i)
        {
            Gff4::BlockRef entry;
            list.GetStructListElement(&entry, i);
            if (entry.block)
            {
                ECBase::ECString profile =
                    entry.GetStringById(Gff4::FieldId::SaveprofileAccountName, ECBase::ECString());
                if (!i)
                    first = profile;
                if (profile == *name)
                {
                    if (entry.HasField(Gff4::FieldId::SaveprofileLocalAchievementData) && FUN_0041E250() &&
                        FUN_0041E250()->GetManager0())
                    {
                        Gff4::BlockRef data;
                        entry.GetStructFieldRef(&data, Gff4::FieldId::SaveprofileLocalAchievementData);
                        if (data.block)
                        {
                            unsigned n = data.GetListCount();
                            if (n > 0)
                            {
                                char *buf = (char *)::operator new(n);
                                for (unsigned j = 0; j < n; ++j)
                                    buf[j] = data.GetListElementByte(j);
                                ((FeslAchManager *)FUN_0041E250()->GetManager0())->v14(buf, n);
                                for (unsigned j = 0; j < n; ++j)
                                    buf[j] = data.GetListElementByte(j);
                                ImportLocalAchievementData(buf, n);
                                if (buf)
                                    ::operator delete(buf);
                            }
                        }
                    }
                    Gff4::BlockRef items;
                    entry.GetStructListField(&items, Gff4::FieldId::SaveprofileAchievementList);
                    if (items.block)
                    {
                        for (unsigned j = 0; j < items.GetListCount(); ++j)
                        {
                            Gff4::BlockRef item;
                            items.GetStructListElement(&item, j);
                            if (item.block)
                            {
                                unsigned id = item.GetRawDword(Gff4::FieldId::SaveprofileAchievementID,
                                                               reinterpret_cast<unsigned int *>(&ECBase::ECString()));
                                if (id < 400 && id < vec6EF0.InlineSize())
                                {
                                    if (item.GetRawDword(Gff4::FieldId::SaveprofileAchievementNew,
                                                         reinterpret_cast<unsigned int *>(&ECBase::ECString())))
                                        static_cast<Achievement *>(vec6EF0.At(id))->isNew = 1;
                                    if (item.GetRawDword(Gff4::FieldId::SaveprofileAchievementOnline,
                                                         reinterpret_cast<unsigned int *>(&ECBase::ECString())))
                                        static_cast<Achievement *>(vec6EF0.At(id))->isOnline = 1;
                                    static_cast<Achievement *>(vec6EF0.At(id))->currentCount =
                                        item.GetRawDword(Gff4::FieldId::SaveprofileAchievementCount,
                                                         reinterpret_cast<unsigned int *>(&ECBase::ECString()));
                                    static_cast<Achievement *>(vec6EF0.At(id))->strD4 = item.GetStringById(
                                        Gff4::FieldId::SaveprofileAchievementDate, ECBase::ECString());
                                }
                            }
                        }
                    }
                    strB = *name;
                    found = 1;
                }
                ApplyAddInChanges((int)&entry);
            }
        }
        if (found == 1)
            return 1;
        if (useDefault && first.size())
            return LoadProfile(root, &first, 0);
    }
    return 0;
}

// FUNCTION: 0x00480980
bool OnlineFeatures::ForScript_GetOnlineStatistic(ECBase::ECString name, int flags)
{
    if (storeAvailable)
    {
        char buf[128];
        buf[0] = 0;
        memset(buf + 1, 0, 127);
        struct
        {
            char *p;
            unsigned lo, hi;
            int one;
            int unused;
        } args;
        args.p = buf;
        args.lo = 0;
        args.hi = 0;
        args.one = 0;
        *(unsigned __int64 *)&args.lo = static_cast<FeslServiceRoot *>(FUN_0041E250()->GetManager5())->vf28()->vf08();
        args.one = 1;
        CopyNarrowText(buf, name.ToNarrow().c_str());
        static_cast<FeslServiceRoot *>(FUN_0041E250()->GetService16())->vf10(p6D0C, &args.lo, &args.p, 1, flags, 0);
        if (((Fesl::TxnPacket *)p6D0C)->HasError() != 1 && ((Fesl::TxnPacket *)p6D0C)->GetStatus() == FeslSuccess)
        {
            static_cast<FeslServiceRoot *>(FUN_0041E250()->GetService16())
                ->vf00()
                ->SendRequest(
                    static_cast<Fesl::TxnPacket *>(p6D0C), reinterpret_cast<Fesl::AchievementManagerImpl *>(this),
                    reinterpret_cast<TransactorImpl::DefinitionCallback>(&OnlineFeatures::OnStatisticReceived), 0,
                    10000);
            return true;
        }
        GetFeslErrorText((int)((Fesl::TxnPacket *)p6D0C)->GetStatus(), 0, 0);
    }
    return false;
}

// FUNCTION: 0x00480C90 std::vector<OnlineFeatures::Achievement>::_Destroy
template void std::vector<AchievementT>::_Destroy(AchievementT *, AchievementT *);

// FUNCTION: 0x00480CC0 std::vector<OnlineFeatures::Achievement>::_Tidy
template void std::vector<AchievementT>::_Tidy();

// FUNCTION: 0x00480D50 std::vector<OnlineFeatures::Achievement>::erase
template std::vector<AchievementT>::iterator std::vector<AchievementT>::erase(std::vector<AchievementT>::iterator);

// FUNCTION: 0x00480DD0 std::vector<Online::HttpRecord>::_Ufill
template Online::HttpRecord *std::vector<Online::HttpRecord>::_Ufill(Online::HttpRecord *, unsigned int,
                                                                     const Online::HttpRecord &);

// FUNCTION: 0x00480E50 std::vector<PrereqItem>::_Ufill
template PrereqItem *std::vector<PrereqItem>::_Ufill(PrereqItem *, unsigned int, const PrereqItem &);

// FUNCTION: 0x00480E90 std::vector<PRCItem>::_Ufill
template PRCItem *std::vector<PRCItem>::_Ufill(PRCItem *, unsigned int, const PRCItem &);

// FUNCTION: 0x00480ED0 std::vector<OnlineFeatures::Achievement>::_Ufill
template AchievementT *std::vector<AchievementT>::_Ufill(AchievementT *, unsigned int, const AchievementT &);

// FUNCTION: 0x00480F10 std::vector<Online::HttpRecord>::_Ucopy
template Online::HttpRecord *std::vector<Online::HttpRecord>::_Ucopy<Online::HttpRecord *>(Online::HttpRecord *,
                                                                                           Online::HttpRecord *,
                                                                                           Online::HttpRecord *);

// FUNCTION: 0x00480F40 std::vector<OnlineRec24>::_Ucopy
template OnlineRec24 *std::vector<OnlineRec24>::_Ucopy<OnlineRec24 *>(OnlineRec24 *, OnlineRec24 *, OnlineRec24 *);

// FUNCTION: 0x00480FB0
void OnlineFeatures::OnLoginFailed(int code, int arg1, int arg2)
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *sys = g_clientExoApp->guiSystem;
        if (sys != 0)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(sys->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->ShowErrorResult(code, arg1, (const wchar_t *)arg2);
            }
        }
    }
    if (str6C58.size() != 0)
    {
        RemoveCurrentAccountProfile();
        Gff4::BlockRef ref = file6F10->GetRootRef();
        if (ref.block != 0)
        {
            LoadProfile(&ref, &strB, 1);
        }
    }
}

// FUNCTION: 0x00481030
unsigned char OnlineFeatures::LoadProfileFile(ECFileAccess::FileAccess *file, int a2)
{
    if (file->handle != INVALID_HANDLE_VALUE)
    {
        Gff4::RootedFile *old = file6F10;
        if (old != 0)
        {
            old->~RootedFile();
            ::operator delete(old);
            file6F10 = 0;
        }
        unsigned int size = file->Size();
        if (!file->Size())
            return 0;
        void *buf = ::operator new(size);
        if (file->Read(buf, 1, size) == size)
        {
            Gff4::RootedFile *rf = new Gff4::RootedFile();
            file6F10 = rf;
            if (!rf)
                return 0;
            if (!rf->Load(buf, size))
            {
                Gff4::RootedFile *old = file6F10;
                if (old)
                {
                    old->~RootedFile();
                    ::operator delete(old);
                    file6F10 = 0;
                }
                return 0;
            }
            if (!file6F10->IsRootBlockValid())
            {
                Gff4::RootedFile *old = file6F10;
                if (old)
                {
                    old->~RootedFile();
                    ::operator delete(old);
                    file6F10 = 0;
                }
                return 0;
            }
            Gff4::BlockRef ref = file6F10->GetRootRef();
            if (ref.block)
            {
                if (EngineServices::GetBuildVersion())
                    reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion())->GetBuildNumber();
                unsigned int value = 0;
                ref.GetRawDword(Gff4::FieldId::SaveprofileBuildNumber, &value);
                ECBase::ECString name =
                    ref.GetStringById(Gff4::FieldId::SaveprofileLastUsedProfile, ECBase::ECString());
                LoadProfile(&ref, &name, 1);
            }
        }
        if (buf)
            ::operator delete(buf);
        profileLoaded = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00481B20 std::vector<PrereqItem>::_Ucopy
template PrereqItem *std::vector<PrereqItem>::_Ucopy<PrereqItem *>(PrereqItem *, PrereqItem *, PrereqItem *);

#ifdef DeleteFile
#undef DeleteFile
#endif

extern const unsigned int DAT_00AF0444;

namespace ECFileAccess
{
bool __cdecl DeleteFile(const ECBase::ECString &path);

} // namespace ECFileAccess
// DADM's destructor, inline in ~OnlineFeatures after this file's out-of-line container members;
// its out-of-line copy is for the constructors' unwinding.
// FUNCTION: 0x00481CF0 DADM::~DADM
__forceinline DADM::~DADM() throw()
{
}

// FUNCTION: 0x00481D30
bool OnlineFeatures::LoadProfile()
{
    ECBase::ECString path;
    bool needDelete = false;
    path = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"Profile.dap";
    path = ECFileAccess::Aliases::Get()->Path(path);
    {
        ECFileAccess::FileAccess file(path, DAT_00AF0444, DAT_00AF0458, 2);
        if (!LoadProfileFile(&file, (int)&path))
        {
            if (!IsLogSuppressed() && EngineServices::Get())
            {
                ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x14d4, 0x2e,
                           L"LoadProfile() : Failed to load profile save file: %ls", path.c_str());
            }
            if (file.handle != (void *)-1)
            {
                if (file.Size() == 0)
                {
                    needDelete = true;
                }
            }
        }
    }
    if (needDelete)
    {
        ECFileAccess::DeleteFile(path);
    }
    SyncAchievementsFromAwards();
    LoadProfileOfferList();
    LoadProfileAddinList();
    return false;
}

// FUNCTION: 0x00482290 ECBase::ECDynArray<OnlineRec24>::RemoveAt

// FUNCTION: 0x004824E0 std::vector<OnlineRec84>::_Buy
template bool std::vector<OnlineRec84>::_Buy(unsigned int);

// FUNCTION: 0x00482530 std::vector<Online::DatedRecord>::_Buy
template bool std::vector<Online::DatedRecord>::_Buy(unsigned int);

// FUNCTION: 0x00482580 std::vector<OnlineFeatures::Achievement>::_Buy
template bool std::vector<AchievementT>::_Buy(unsigned int);

// FUNCTION: 0x004841D0 std::vector<OnlineRec84>::insert
template std::vector<OnlineRec84>::iterator std::vector<OnlineRec84>::insert(std::vector<OnlineRec84>::iterator,
                                                                             const OnlineRec84 &);

// FUNCTION: 0x00484280 std::vector<OnlineFeatures::Achievement>::resize
template void std::vector<AchievementT>::resize(unsigned int, AchievementT);

// FUNCTION: 0x004844D0
AddInItem::~AddInItem()
{
}

// FUNCTION: 0x00484600
AddInRecord::~AddInRecord()
{
}

// FUNCTION: 0x00484970 std::vector<OnlineRec84>::resize
template __declspec(noinline) void std::vector<OnlineRec84>::resize(unsigned int);

// FUNCTION: 0x004849C0 std::vector<OnlineRec84>::push_back
template __declspec(noinline) void std::vector<OnlineRec84>::push_back(const OnlineRec84 &);

// From
// src/Resources/0x00484A70_ECFileAccess_ImageTextInfo_ImageTextInfo_constECFileAccess_ImageTextInfo.cpp
// FUNCTION: 0x00484A70
ECFileAccess::ImageTextInfo::ImageTextInfo(const ImageTextInfo &other) : WStringMap<ECBase::ECString>(other)
{
}

// FUNCTION: 0x00484AE0
Online::XMLAttributesPair::~XMLAttributesPair()
{
}

// From src/Resources/0x00484B40_ECFileAccess_ImageTextInfo_ImageTextInfo.cpp
// FUNCTION: 0x00484B40
ECFileAccess::ImageTextInfo::ImageTextInfo(ECBase::ECString value)
{
    defaultValue = value;
}

typedef Online::StringMap::_Mybase NameValueHash;

// From src/Resources/0x00484BF0_ECFileAccess_ImageTextInfo_ImageTextInfo.cpp
// FUNCTION: 0x00484BF0
ECFileAccess::ImageTextInfo::~ImageTextInfo()
{
}

// FUNCTION: 0x00484C80 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,ECBase::ECString,ECBase::ECHashParams<ECBase::ECString>,std::allocator<std::pair<ECBase::ECString const ,ECBase::ECString> >,0> >::_Hash
template __declspec(noinline) NameValueHash::_Hash(const Online::StringMap::key_compare &,
                                                   const Online::StringMap::allocator_type &);

// FUNCTION: 0x00485450 ECBase::ECDynArray<OnlineRec24>::Clear

// FUNCTION: 0x00485690 ECBase::ECDynArray<OnlineRec84>::ECDynArray
template <> inline __declspec(noinline) ECBase::ECDynArray<OnlineRec84>::ECDynArray(unsigned int count)
{
    if (count > 0)
    {
        this->resize(count);
    }
}

// The container members the original kept out of line (their callers call them).
// FUNCTION: 0x00485770 std::vector<OnlineFeatures::Achievement>::resize
template __declspec(noinline) void std::vector<OnlineFeatures::Achievement>::resize(unsigned int);

// FUNCTION: 0x00485C80
Online::DatedRecord::DatedRecord(const DatedRecord &other)
    : date(other.date), first(other.first), second(other.second), flag44(other.flag44), flag45(other.flag45),
      value48(other.value48), value4C(other.value4C), imageTextInfo(other.imageTextInfo)
{
}

// From src/Online/0x00485DE0_Online_DatedRecord_operator.cpp
// FUNCTION: 0x00485DE0
namespace Online
{
DatedRecord &DatedRecord::operator=(const DatedRecord &other)
{
    date = other.date;
    this->first = other.first;
    this->second = other.second;
    this->flag44 = other.flag44;
    this->flag45 = other.flag45;
    this->value48 = other.value48;
    this->value4C = other.value4C;
    this->imageTextInfo = other.imageTextInfo;
    return *this;
}
} // namespace Online

// FUNCTION: 0x00485EF0
AddInItem::AddInItem()
    : w00(""), w1c(""), w38(""), w54(""), w70(""), w8c(""), wa8(""), wc4(""), we0(""), wfc(""), w118(""),
      presentationFlags(-1), offerType(-1), priority(-1), flag140(0), isBioWare(0), price(-1), value148(-1), w14c(""),
      w168(""), w184(""), itemFlags(0), hasBeenSeen(0), coreMounted(0), moduleMounted(0), offerSourceMounted(0),
      isGameVersionCompatible(0), textureQuality(0), v1b0(0), v1c0(0)
{
}

// FUNCTION: 0x004860C0 Gff4::Template::Template

// From src/Resources/0x004860F0_Gff4_Template_AddField.cpp
// FUNCTION: 0x004860F0
void Gff4::Template::AddField(unsigned int id, FieldType typeWord)
{
    if (typeWord.lo != 0xffff || typeWord.Flag())
    {
        Field b = Field();
        b.typeWord = typeWord.value;
        b.label = id;
        fields.push_back(b);
        fieldCount = fields.size();
    }
}

// FUNCTION: 0x00486170
AddInRecord::AddInRecord()
    : w00(), w1c(), w38(), w54(), w70(), w8c(), wa8(), wc4(), we0(), wfc(), w118(), w134(), b15e(0), b15f(1), b160(0),
      i164(0), b16c(1), b174(0), b175(0), b176(0), b177(1), i178(0), w17c(), w198(), w1b4(), w1d0(), w1ec(), w208(),
      w224(), w240(), w25c(), w278(), v294(0)
{
}

// FUNCTION: 0x00486350
void OnlineFeatures::Shutdown()
{
    if (isShutDown == 0)
    {
        dadm.Shutdown();
        ECBase::ECDynArray<int> *la = &vec11C;
        while (la->InlineSize() != 0)
        {
            la->RemoveAt(0);
        }
        la = &vec6B80;
        while (la->InlineSize() != 0)
        {
            la->RemoveAt(0);
        }
        if (Fesl::Allocator::GetInstance() != 0)
        {
            if (httpManager != 0)
            {
                httpManager->queue.Clear(false);
                httpManager->Abort();
                httpManager->Shutdown();
            }
            if (gameRecordsEnabled != 0)
            {
                Fesl::TxnPacket *b = (Fesl::TxnPacket *)p6CE0;
                if (b != 0)
                {
                    delete b;
                    p6CE0 = 0;
                }
                b = (Fesl::TxnPacket *)p6CE4;
                if (b != 0)
                {
                    delete b;
                    p6CE4 = 0;
                }
                gameRecordsEnabled = 0;
            }
            if (achievementsEnabled != 0 && FUN_0041E250() != 0)
            {
                if (FUN_0041E250()->GetManager0() != 0)
                {
                    ((FeslAchManager *)FUN_0041E250()->GetManager0())->v8((char *)this + 4);
                    achievementsEnabled = 0;
                }
            }
            if (statsEnabled != 0)
            {
                Fesl::TxnPacket *b = (Fesl::TxnPacket *)p6D0C;
                if (b != 0)
                {
                    delete b;
                    p6D0C = 0;
                }
                b = (Fesl::TxnPacket *)p6D10;
                if (b != 0)
                {
                    delete b;
                    p6D10 = 0;
                }
                statsEnabled = 0;
            }
            Fesl::TxnPacket *b14 = (Fesl::TxnPacket *)p6D14;
            if (b14 != 0)
            {
                delete b14;
                p6D14 = 0;
            }
            if (lockerManager != 0)
            {
                if (lockerManager->lockerApi != 0)
                {
                    DirtySDK::LockerApiAbort(lockerManager->lockerApi);
                }
                lockerManager->Disconnect();
            }
            if (offerMgr != 0)
            {
                offerMgr->ReleaseAllOfferSources();
            }
            FeslShutdownEngine *eng = (FeslShutdownEngine *)FUN_0041E260();
            if (eng != 0)
            {
                eng->Log(5, "Shutdown");
                while (isConnected != 0)
                {
                    FUN_0042EBD0();
                    Sleep(100);
                }
                eng->Release(this);
            }
            LockerManager *lm = lockerManager;
            if (lm != 0)
            {
                lm->~LockerManager();
                ::operator delete(lm);
                lockerManager = 0;
            }
            OfferManager *om = offerMgr;
            if (om != 0)
            {
                om->~OfferManager();
                ::operator delete(om);
                offerMgr = 0;
            }
            if (contentManager != 0)
            {
                delete contentManager;
                contentManager = 0;
            }
            if (contentManager2 != 0)
            {
                delete contentManager2;
                contentManager2 = 0;
            }
            HttpManager *hm = httpManager;
            if (hm != 0)
            {
                hm->~HttpManager();
                ::operator delete(hm);
                httpManager = 0;
            }
            FUN_00427E20();
            Fesl::Allocator::Shutdown();
            if (p6EE8 != 0)
            {
                ::operator delete(p6EE8);
                p6EE8 = 0;
            }
        }
        Gff4::RootedFile *rf = file6F10;
        if (rf != 0)
        {
            rf->~RootedFile();
            ::operator delete(rf);
            file6F10 = 0;
        }
        isShutDown = 1;
    }
}

// FUNCTION: 0x00486640
void OnlineFeatures::QueueGameRecord(void *first, void *second, int *value)
{
    OnlineRec84 rec;
    rec.first.Set(static_cast<const char *>(first));
    rec.second.Set(static_cast<const char *>(second));
    rec.value = *value;
    vec6CE8.push_back(rec);
}

// FUNCTION: 0x004866D0
void OnlineFeatures::OnConnectionLost(int code)
{
    bool reconnecting = false;
    if (isLoggedIn == 1)
    {
        reconnecting = true;
    }
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    isLoggedIn = 0;
    storeAvailable = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0)
    {
        contentManager->SetWalletBalance(WalletBalanceUnavailable);
    }
    if (httpManager != 0)
    {
        httpManager->queue.Clear(false);
        httpManager->Abort();
    }
    if (lockerManager != 0)
    {
        if (lockerManager->lockerApi != 0)
        {
            DirtySDK::LockerApiAbort(lockerManager->lockerApi);
        }
        lockerManager->Disconnect();
    }
    connectAttempts = 1;
    connectPending = 1;
    BeginConnect();
    if (reconnecting)
    {
        if (g_clientExoApp != 0)
        {
            IGUISystem *gs = g_clientExoApp->guiSystem;
            if (gs != 0)
            {
                GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
                if (login != 0)
                {
                    login->ShowErrorResult(code, 0, 0);
                }
            }
        }
    }
    if (!IsLogSuppressed() && EngineServices::Get() != 0)
    {
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x96c, 0x2e,
                   L"Online connection lost.");
    }
}

// FUNCTION: 0x00486830
void OnlineFeatures::OnConnectionClosed()
{
    isConnected = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    connectAttempts = 0;
    isLoggedIn = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    storeAvailable = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0)
    {
        contentManager->SetWalletBalance(WalletBalanceUnavailable);
    }
    if (httpManager != 0)
    {
        httpManager->queue.Clear(false);
        httpManager->Abort();
    }
    if (lockerManager != 0)
    {
        DirtySDK::LockerApiRef *v = lockerManager->lockerApi;
        if (v != 0)
        {
            DirtySDK::LockerApiAbort(v);
        }
        lockerManager->Disconnect();
    }
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x99e, 0x2e,
                       L"Online connection closed.");
        }
    }
}

// FUNCTION: 0x00486930
void OnlineFeatures::OnTermsOfServiceReceived(void *text)
{
    if (g_clientExoApp != 0)
    {
        GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (gui != 0)
        {
            gui->HideAndUnstack(ScriptConst::GUI_LOGIN);
            GUI::GUILogin *login =
                static_cast<GUI::GUILogin *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->SetTOSText(text);
                if (login->flag308)
                {
                    vec11C.push_back(ScriptConst::GUI_LOGIN_NEW_ACCOUNT);
                    return;
                }
                gui->CloseScene(ScriptConst::GUI_LOGIN_CONNECTING);
                vec11C.push_back(OnlineSceneTermsOfService);
            }
        }
    }
}

// FUNCTION: 0x004869D0
void OnlineFeatures::OnAuthFailed(int a, int b, int c)
{
    loggingIn.Set(false);
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->ShowErrorResult(a, b, (const wchar_t *)c);
            }
        }
    }
    if (loginOnConnect != 0)
    {
        loginOnConnect = 0;
        int sceneId = ScriptConst::GUI_LOGIN;
        vec11C.push_back(sceneId);
    }
    if (str6C58.size() != 0)
    {
        RemoveCurrentAccountProfile();
        Gff4::BlockRef ref = file6F10->GetRootRef();
        if (ref.block != 0)
        {
            LoadProfile(&ref, &strB, 1);
        }
    }
}

static __forceinline void DiscardNarrow(const ECBase::ECString &msg)
{
    msg.ToNarrow();
}

// From src/Online/0x00486A90_Online_DatedRecord_DatedRecord.cpp
// FUNCTION: 0x00486A90
namespace Online
{
DatedRecord::DatedRecord() : imageTextInfo(ECBase::ECString())
{
}
} // namespace Online

// FUNCTION: 0x00486B80
__declspec(noinline) void OnlineFeatures::InitializeOfflineAchievements()
{
    C2DASource *table = (C2DASource *)g_rules->gdaStore->FindTable(0x10c);
    if (table)
    {
        int count = table->vf14();
        if (count > 400)
        {
            ECBase::ECString msg;
            ECBase::ECString::Format(&msg,
                                     L"InitializeOfflineAchievements(): Error. Too many achievements! (%d "
                                     L"> %d). Skipping additional achievements.",
                                     count, 400);
            msg.ToNarrow();
            if (!IsLogSuppressed() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x13de, 0,
                           msg.c_str());
            count = 400;
        }
        int id = -1, maxid = 0;
        int scanRow = 0;
        if (count > 0)
        {
            do
            {
                if (table->GetIntByIndices(scanRow, 0, &id) && id > maxid)
                    maxid = id;
                ++scanRow;
            } while (scanRow < count);
            if (maxid >= 400)
            {
                ECBase::ECString msg;
                ECBase::ECString::Format(&msg,
                                         L"InitializeOfflineAchievements(): Error. Achievement ID is too "
                                         L"large! (%d > %d). Skipping additional achievements.",
                                         id, 400);
                msg.ToNarrow();
                if (!IsLogSuppressed() && EngineServices::Get())
                    ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x13f4, 0x2e,
                               msg.c_str());
            }
        }
        ECBase::ECDynArray<Achievement *> &list = *reinterpret_cast<ECBase::ECDynArray<Achievement *> *>(&vec6F00);
        list.Clear(false);
        ECBase::ECDynArray<Achievement> &items = vec6EF0;
        unsigned achievementCount = items.InlineSize();
        if (achievementCount < (unsigned)(maxid + 1))
            items.resize(maxid + 1);
        ECBase::ECString name, group, extra;
        int a = -1, b = -1, c = -1, d = -1, e = -1, f = 0, g = 0, h = 1, j = 0, k = -1;
        for (int i = 0; i < count; i++)
        {
            if (!table->GetIntByIndices(i, 0, &id) || !table->GetStringByRowId(id, 0xbb263395, &name) ||
                !table->GetStringByRowId(id, 0x781b98a7, &group))
                continue;
            table->GetIntByRowId(id, 0xa77dbfd8, &a);
            table->GetIntByRowId(id, 0x50a903b6, &b);
            table->GetIntByRowId(id, 0x364dee94, &c);
            table->GetIntByRowId(id, 0xc2ce7b64, &d);
            table->GetIntByRowId(id, 0x04dda99a, &e);
            table->GetIntByRowId(id, 0x6266d022, &f);
            table->GetStringByRowId(id, 0xbcddb871, &extra);
            table->GetIntByRowId(id, 0x40eaea0e, &g);
            table->GetIntByRowId(id, 0xe43d219b, &h);
            table->GetIntByRowId(id, 0x1b551776, &j);
            table->GetIntByRowId(id, 0x931e39a0, &k);
            items[id].id = id;
            items[id].str00 = name;
            items[id].str1C = group;
            if (h >= 0)
            {
                if (id < 0 || id >= 400)
                {
                    ECBase::ECString msg;
                    ECBase::ECString::Format(&msg,
                                             L"InitializeOfflineAchievements(): There was an Achievement.2da "
                                             L"error. The 2da contains an Invalid ID (%d)! Skipping "
                                             L"achievement",
                                             id);
                    msg.ToNarrow();
                }
                else if (name.size() >= 32)
                {
                    ECBase::ECString msg;
                    ECBase::ECString::Format(&msg,
                                             L"InitializeOfflineAchievements(): There was an Achievement.2da "
                                             L"error. AchievementID=%d (%s) in the Achievement.2da is too "
                                             L"long (>= 32 characters)! Skipping achievement",
                                             id, name.c_str());
                    DiscardNarrow(msg);
                }
                else
                {
                    static_cast<Achievement *>(items.At(id))->rowIndex = i;
                    static_cast<Achievement *>(items.At(id))->sortOrder = k;
                    if (group == "default")
                        static_cast<Achievement *>(items.At(id))->isDefaultGroup = 1;
                    static_cast<Achievement *>(items.At(id))->str48 = *LocString(a).GetText();
                    static_cast<Achievement *>(items.At(id))->str64 = *LocString(b).GetText();
                    static_cast<Achievement *>(items.At(id))->str80 = *LocString(c).GetText();
                    static_cast<Achievement *>(items.At(id))->str9C = *LocString(d).GetText();
                    if (e > 0)
                        static_cast<Achievement *>(items.At(id))->strB8 = *LocString(e).GetText();
                    static_cast<Achievement *>(items.At(id))->strF0 = extra;
                    static_cast<Achievement *>(items.At(id))->points = f;
                    if (g)
                        static_cast<Achievement *>(items.At(id))->isSecret = 1;
                    else
                        static_cast<Achievement *>(items.At(id))->isSecret = 0;
                    if (j)
                        static_cast<Achievement *>(items.At(id))->tableFlag = 1;
                    else
                        static_cast<Achievement *>(items.At(id))->tableFlag = 0;
                    if (!offlineAchievementsInitialized ||
                        static_cast<Achievement *>(items.At(id))->requiredCount == -1)
                    {
                        static_cast<Achievement *>(items.At(id))->isUnlocked = 0;
                        static_cast<Achievement *>(items.At(id))->requiredCount = h;
                        static_cast<Achievement *>(items.At(id))->currentCount = 0;
                    }
                    Achievement *p = static_cast<Achievement *>(items.At(id));
                    list.push_back(p);
                }
            }
            else
            {
                items[id].requiredCount = -1;
            }
        }
    }
    ECBase::ECDynArray<Achievement *> &list = *reinterpret_cast<ECBase::ECDynArray<Achievement *> *>(&vec6F00);
    std::sort(list.begin(), list.end(), AchievementLess());
    offlineAchievementsInitialized = 1;
}

namespace Gff4
{
// Retain the original nontrivial value-copy calling convention.

// FUNCTION: 0x00487570
void __fastcall DefineSaveprofileAddinStructFields(void *context, SaveprofileTemplateArg builder,
                                                   SaveprofileFileArg file)
{
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentName, Gff4::FieldType(kFieldTypeString));
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentToken, Gff4::FieldType(kFieldTypeString));
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentUser, Gff4::FieldType(kFieldTypeString));
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentEnabled, Gff4::FieldType(kFieldTypeUint8));
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentShown, Gff4::FieldType(kFieldTypeUint8));
}

// FUNCTION: 0x004875F0
void __fastcall DefineSaveprofileAddinTokenStructFields(void *context, SaveprofileTemplateArg builder,
                                                        SaveprofileFileArg file)
{
    Gff4::FieldType a(kFieldTypeString);
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentName, a);
    Gff4::FieldType b(kFieldTypeString);
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentToken, b);
}

// FUNCTION: 0x00487630
void __fastcall DefineSaveprofileOfferStructFields(void *context, SaveprofileTemplateArg builder,
                                                   SaveprofileFileArg file)
{
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentName, FieldType(kFieldTypeString));
    builder.builder->AddField(Gff4::FieldId::SaveprofileContentShown, FieldType(kFieldTypeUint8));
}

namespace
{
// Preserve the original argument construction ABI using the verified field
// value.

}
// FUNCTION: 0x00487670
int __fastcall DefineSaveprofileProfileStructFields(void *context, SaveprofileTemplateArg builder,
                                                    SaveprofileFileArg file)
{
    builder.builder->AddField(Gff4::FieldId::SaveprofileAccountName, Gff4::FieldType(kFieldTypeString));
    builder.builder->AddField(Gff4::FieldId::SaveprofileLocalAchievementData, Gff4::FieldType(0x80000000));
    return file.file->AddTemplate(builder.builder);
}

// FUNCTION: 0x004876B0
void __fastcall DefineSaveprofileAchievementStructFields(void *context, SaveprofileTemplateArg builder,
                                                         SaveprofileFileArg file)
{
    builder.builder->AddField(Gff4::FieldId::SaveprofileAchievementID, Gff4::FieldType(kFieldTypeUint32));
    builder.builder->AddField(Gff4::FieldId::SaveprofileAchievementNew, Gff4::FieldType(kFieldTypeUint32));
    builder.builder->AddField(Gff4::FieldId::SaveprofileAchievementOnline, Gff4::FieldType(kFieldTypeUint32));
    builder.builder->AddField(Gff4::FieldId::SaveprofileAchievementCount, Gff4::FieldType(kFieldTypeUint32));
    builder.builder->AddField(Gff4::FieldId::SaveprofileAchievementDate, Gff4::FieldType(kFieldTypeString));
}

struct FileArgument
{
    Gff4::RootedFile *file;
};

int __fastcall DefineSaveprofileProfileStruct(void *context, void *unused, RootedFile *file);

int __fastcall DefineSaveprofileAddinStruct(void *context, void *unused, RootedFile *file);

int __fastcall DefineSaveprofileOfferStruct(void *context, void *unused, RootedFile *file);

static __forceinline void AddProfileTemplateField(Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, FieldType(type));
}

} // namespace Gff4

namespace
{
class FeslLogoutTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C(const char *);
    virtual void vf50(const char *, const char *, bool);
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60(int level, const char *msg);
};

} // namespace
// FUNCTION: 0x00487730
void __cdecl OnlineFeatures::OnGameRecordCallback(void *response, void *owner)
{
    OnlineFeatures *self = (OnlineFeatures *)owner;
    if (response != 0)
    {
        if (!static_cast<Fesl::TxnPacket *>(response)->HasError())
        {
            Fesl::GameRecord obj;
            obj.Read(static_cast<Fesl::TxnPacket *>(response));
            GameRecordHalf first;
            GameRecordHalf second;
            memcpy(&first, obj.sessionId, sizeof(first));
            memcpy(&second, obj.gameId, sizeof(second));
            int value = obj.state;
            self->QueueGameRecord(&first, &second, &value);
        }
    }
}

// The obfuscated built-in passwords of the DLC archives, one per content id (100..150). Their bytes are not in the
// repository: tools/extract_keys.py defines every `// KEYDATA` array from the user's own exe at build time
// (build/generated/keys.cpp).
extern const char DAT_00AEB320[9]; // KEYDATA

extern const char DAT_00AEB314[9]; // KEYDATA

extern const char DAT_00AEB308[9]; // KEYDATA

extern const char DAT_00AEB2FC[9]; // KEYDATA

extern const char DAT_00AEB2F0[9]; // KEYDATA

extern const char DAT_00AEB2E4[9]; // KEYDATA

extern const char DAT_00AEB2D8[9]; // KEYDATA

extern const char DAT_00AEB2CC[9]; // KEYDATA

extern const char DAT_00AEB2C0[9]; // KEYDATA

extern const char DAT_00AEB2B4[9]; // KEYDATA

extern const char DAT_00AEB2A8[9]; // KEYDATA

extern const char DAT_00AEB29C[9]; // KEYDATA

extern const char DAT_00AEB290[9]; // KEYDATA

extern const char DAT_00AEB284[9]; // KEYDATA

extern const char DAT_00AEB278[9]; // KEYDATA

extern const char DAT_00AEB26C[9]; // KEYDATA

extern const char DAT_00AEB260[9]; // KEYDATA

extern const char DAT_00AEB254[9]; // KEYDATA

extern const char DAT_00AEB248[9]; // KEYDATA

extern const char DAT_00AEB23C[9]; // KEYDATA

extern const char DAT_00AEB230[9]; // KEYDATA

extern const char DAT_00AEB224[9]; // KEYDATA

extern const char DAT_00AEB218[9]; // KEYDATA

extern const char DAT_00AEB20C[9]; // KEYDATA

extern const char DAT_00AEB200[9]; // KEYDATA

extern const char DAT_00AEB1F4[9]; // KEYDATA

extern const char DAT_00AEB1E8[9]; // KEYDATA

extern const char DAT_00AEB1DC[9]; // KEYDATA

extern const char DAT_00AEB1D0[9]; // KEYDATA

extern const char DAT_00AEB1C4[9]; // KEYDATA

extern const char DAT_00AEB1B8[9]; // KEYDATA

extern const char DAT_00AEB1AC[9]; // KEYDATA

extern const char DAT_00AEB1A0[9]; // KEYDATA

extern const char DAT_00AEB194[9]; // KEYDATA

extern const char DAT_00AEB188[9]; // KEYDATA

extern const char DAT_00AEB17C[9]; // KEYDATA

extern const char DAT_00AEB170[9]; // KEYDATA

extern const char DAT_00AEB164[9]; // KEYDATA

extern const char DAT_00AEB158[9]; // KEYDATA

extern const char DAT_00AEB14C[9]; // KEYDATA

extern const char DAT_00AEB140[9]; // KEYDATA

extern const char DAT_00AEB134[9]; // KEYDATA

extern const char DAT_00AEB128[9]; // KEYDATA

extern const char DAT_00AEB11C[9]; // KEYDATA

extern const char DAT_00AEB110[9]; // KEYDATA

extern const char DAT_00AEB104[9]; // KEYDATA

extern const char DAT_00AEB0F8[9]; // KEYDATA

extern const char DAT_00AEB0EC[9]; // KEYDATA

extern const char DAT_00AEB0E0[9]; // KEYDATA

// the character at i, clamped to the terminator past the end (the string's checked element access)
static __forceinline wchar_t &PasswordCharAt(ECBase::ECString &s, unsigned int i)
{
    if (i <= s.size())
        return s[i];
    return s[s.size()];
}

// FUNCTION: 0x004877D0
ECBase::ECString OnlineFeatures::GetResultText(int key)
{
    ECBase::ECString &s = textTable.entries[(unsigned int)key];
    if (s != (const wchar_t *)0)
        return textTable.entries[(unsigned int)key];
    return textTable.entries[0];
}

// FUNCTION: 0x00487840
bool OnlineFeatures::UnlockErfSource(ECResMan::ErfSource *erfSource)
{
    ECResMan::ErfSource *source = erfSource;
    bool result = false;
    ECBase::ECString password;
    int id = erfSource->id;
    switch (id)
    {
    case 100:
        password = DAT_00AEB320;
        break;
    case 101:
        password = DAT_00AEB314;
        break;
    case 102:
        password = DAT_00AEB308;
        break;
    case 103:
        password = DAT_00AEB2FC;
        break;
    case 104:
        password = DAT_00AEB2F0;
        break;
    case 105:
        password = DAT_00AEB2E4;
        break;
    case 106:
        password = DAT_00AEB2D8;
        break;
    case 107:
        password = DAT_00AEB2CC;
        break;
    case 108:
        password = DAT_00AEB2C0;
        break;
    case 109:
        password = DAT_00AEB2B4;
        break;
    case 110:
        password = DAT_00AEB2A8;
        break;
    case 111:
        password = DAT_00AEB29C;
        break;
    case 112:
        password = DAT_00AEB290;
        break;
    case 113:
        password = DAT_00AEB284;
        break;
    case 114:
        password = DAT_00AEB278;
        break;
    case 115:
        password = DAT_00AEB26C;
        break;
    case 116:
        password = DAT_00AEB260;
        break;
    case 117:
        password = DAT_00AEB254;
        break;
    case 118:
        password = DAT_00AEB248;
        break;
    case 119:
        password = DAT_00AEB23C;
        break;
    case 120:
        password = DAT_00AEB230;
        break;
    case 121:
        password = DAT_00AEB224;
        break;
    case 122:
        password = DAT_00AEB218;
        break;
    case 123:
        password = DAT_00AEB20C;
        break;
    case 124:
        password = DAT_00AEB200;
        break;
    case 125:
        password = DAT_00AEB1F4;
        break;
    case 126:
        password = DAT_00AEB1E8;
        break;
    case 127:
        password = DAT_00AEB1DC;
        break;
    case 128:
        password = DAT_00AEB1D0;
        break;
    case 129:
        password = DAT_00AEB1C4;
        break;
    case 130:
        password = DAT_00AEB1B8;
        break;
    case 131:
        password = DAT_00AEB1AC;
        break;
    case 132:
        password = DAT_00AEB1A0;
        break;
    case 133:
        password = DAT_00AEB194;
        break;
    case 134:
        password = DAT_00AEB188;
        break;
    case 135:
        password = DAT_00AEB17C;
        break;
    case 136:
        password = DAT_00AEB170;
        break;
    case 138:
        password = DAT_00AEB164;
        break;
    case 139:
        password = DAT_00AEB158;
        break;
    case 140:
        password = DAT_00AEB14C;
        break;
    case 142:
        password = DAT_00AEB140;
        break;
    case 143:
        password = DAT_00AEB134;
        break;
    case 144:
        password = DAT_00AEB128;
        break;
    case 145:
        password = DAT_00AEB11C;
        break;
    case 146:
        password = DAT_00AEB110;
        break;
    case 147:
        password = DAT_00AEB104;
        break;
    case 148:
        password = DAT_00AEB0F8;
        break;
    case 149:
        password = DAT_00AEB0EC;
        break;
    case 150:
        password = DAT_00AEB0E0;
        break;
    }
    if (password.length() == 0)
    {
        if (offerMgr != 0 && offerMgr->GetDecodedOfferTextById(id, &password))
        {
            result = erfSource->SetKeyFromPassword(&password);
            offerMgr->SetOfferSeen(id, result);
        }
    }
    else
    {
        // the built-in password decodes to digits: two letters per digit
        for (unsigned int i = 0; i < password.length(); ++i)
            PasswordCharAt(password, i) = (PasswordCharAt(password, i) - L'A') / 2 + L'0';
        result = erfSource->SetKeyFromPassword(&password);
        if (offerMgr != 0)
            offerMgr->SetOfferSeen(id, result);
    }
    if (!result && vec6C90.IndexOf(source) == -1)
        vec6C90.push_back(source);
    return result;
}

// FUNCTION: 0x004885D0
void OnlineFeatures::UnlockPendingErfSources()
{
    if (vec6C90.size() != 0)
    {
        g_addInsManager.ClearAddInSeenFlags();
        for (unsigned int index = 0; index < vec6C90.size(); index = index + 1)
        {
            ECResMan::ErfSource *src = static_cast<const ECBase::ECDynArray<ECResMan::ErfSource *> &>(vec6C90)[index];
            if (UnlockErfSource(src))
            {
                vec6C90.RemoveAt(index);
                index = index - 1;
                src->LoadDirectory();
            }
        }
    }
}

// Preserve the calls made by the executable's VC8 hash_map subscript.
template __declspec(noinline) MessageFactoryEntries::iterator MessageFactoryEntries::_Mybase::lower_bound(
    const unsigned int &);

template __declspec(noinline) std::pair<MessageFactoryEntries::iterator, bool> MessageFactoryEntries::_Mybase::insert(
    const MessageFactoryEntries::value_type &);

// FUNCTION: 0x00488930
Online::TextTable::TextTable(ECBase::ECString s)
{
    text = s;
}

// FUNCTION: 0x00488AC0 stdext::hash_map<unsigned int, Messages::MessageFactoryEntry>::operator[]
template __declspec(noinline) Messages::MessageFactoryEntry &MessageFactoryEntries::operator[](const unsigned int &);

namespace Gff4
{
unsigned int GetPrimitiveSize(unsigned int type);

} // namespace Gff4
// FUNCTION: 0x00488CF0
void OnlineFeatures::ProcessHttpResponses()
{
    HttpManager *manager = httpManager;
    if (manager != 0)
    {
        ECBase::ECDynArray<OnlineRec24> *responses = &manager->records;
        if (responses == 0)
            return;
        int n = responses->InlineSize();
        int idx = n - 1;
        if (idx >= 0)
        {
            do
            {
                OnlineRec24 *response = responses->GetOrDefault(idx);
                if (response->id == HttpRequestServerStatus)
                {
                    if (response->status == HTTP_STATUS_OK)
                    {
                        ECBase::ECString *sb = &response->payload;
                        long result = sb->WideToLongSigned();
                        if (result == 0)
                        {
                            unsigned char connected = isConnected;
                            serverClosed = connected ? 0 : (result == 0);
                            SmartData::Attribute<bool> *opt = &g_ClientOptions->shownServerClosed;
                            bool shownBefore = opt->Get();
                            if (!shownBefore)
                            {
                                opt->Set(true);
                                g_ClientOptions->SaveToDragonAgeIni();
                                GUI::DragonAgeGUISystem *gui =
                                    static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
                                if (gui != 0)
                                {
                                    PopupData pop;
                                    pop.first.SetStringId(0x71df0);
                                    *(unsigned char *)&pop.showInputBox = false;
                                    pop.locs28[0].SetStringId(0x4f76b);
                                    ((ECBase::ECString *)&pop.slots[0])->Assign(L"GUI.DialogBoxClosed");
                                    gui->ShowPopup(&pop);
                                }
                            }
                        }
                    }
                    else
                    {
                        serverClosed = isConnected ? false : response->status != HTTP_STATUS_OK;
                    }
                    responses->RemoveAt(idx);
                }
                idx = idx - 1;
            } while (idx >= 0);
        }
        dadm.HandleOfferResponses(responses);
        int countBefore = responses->InlineSize();
        offerMgr->ProcessResponses(responses);
        int countAfter = responses->InlineSize();
        if (countBefore != countAfter && g_clientExoApp->GetModule() == 0)
        {
            UnlockPendingErfSources();
        }
        unsigned int responseIndex = 0;
        unsigned int responseCount = responses->GetCount();
        if (responseCount > 0)
        {
            do
            {
                responseIndex = responseIndex + 1;
                responseCount = responses->GetCount();
            } while (responseIndex < responseCount);
        }
        responses->Clear(false);
    }
}

// FUNCTION: 0x00488F80
int __fastcall Gff4::DefineSaveprofileAddinStruct(void *context, void *, RootedFile *file)
{
    Template t(0x4e494441);
    SaveprofileTemplateArg builderArg = {&t};
    SaveprofileFileArg fileArg = {file};
    DefineSaveprofileAddinStructFields(context, builderArg, fileArg);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489020
int __fastcall Gff4::DefineSaveprofileAddinTokenStruct(void *context, SaveprofileFileArg arg)
{
    Template t(0x54444441);
    SaveprofileTemplateArg builderArg = {&t};
    DefineSaveprofileAddinTokenStructFields(context, builderArg, arg);
    return arg.file->AddTemplate(&t);
}

// FUNCTION: 0x004890C0
int __fastcall Gff4::DefineSaveprofileOfferStruct(void *context, void *, RootedFile *file)
{
    Template t(0x5246464f);
    SaveprofileTemplateArg builderArg = {&t};
    SaveprofileFileArg fileArg = {file};
    DefineSaveprofileOfferStructFields(context, builderArg, fileArg);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489160
int __fastcall Gff4::DefineSaveprofileAchievementStruct(void *context, SaveprofileFileArg arg)
{
    Template t(0x56484341);
    SaveprofileTemplateArg builderArg = {&t};
    DefineSaveprofileAchievementStructFields(context, builderArg, arg);
    return arg.file->AddTemplate(&t);
}

// FUNCTION: 0x00489200
Online::NameValueMap::NameValueMap(ECBase::ECString name) : ECHashMap(WithDefaultValue, name)
{
}

// FUNCTION: 0x00489290 MessageFactoryRegistry::RegisterText<ReConnectMessage>

// FUNCTION: 0x004893B0
void __cdecl ParseBoolFromWString(void *text, bool *out)
{
    std::wstringstream stream(std::ios_base::in | std::ios_base::out);
    static_cast<ECBase::ECString *>(text)->WriteTo(stream);
    stream >> *out;
}

// From src/Data/0x00489CB0_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x00489460
void __cdecl FormatBoolToWString(bool *value, void *out)
{
    std::wstringstream stream;
    stream << *value;
    static_cast<ECBase::ECString *>(out)->Assign(stream.str().c_str());
}

// FUNCTION: 0x004895E0 std::copy<Online::DatedRecord*,Online::DatedRecord*>
template Online::DatedRecord *std::copy<Online::DatedRecord *, Online::DatedRecord *>(Online::DatedRecord *,
                                                                                      Online::DatedRecord *,
                                                                                      Online::DatedRecord *);

// From src/Online/0x004B1CB0_Online_HttpRequest_BuildHeaders.cpp
// FUNCTION: 0x00489640
Online::HttpRequest::HttpRequest(unsigned type, bool withDefaults)
    : enabled(1), type(type), parameters(ECBase::ECString()), headers(ECBase::ECString())
{
    if (withDefaults)
        AddDefaultParameters();
}

// FUNCTION: 0x004896D0
void OnlineFeatures::Update()
{
    FUN_0042EBD0();
    if (contentManager)
        contentManager->ClearDirtyFlags();
    if (storeAvailable && lockerManager)
        lockerManager->Update();
    if (offerMgr)
        offerMgr->Update();
    if (contentManager)
        contentManager->ShowPendingPopup();
    DADM *d = &dadm;
    if (d->state != 0 && d->state != 1)
        d->Update();
    if (httpManager)
    {
        httpManager->Update();
        if ((int)httpManager->records.size() > 0)
            ProcessHttpResponses();
    }
    if (vec11C.size() && CanShowOnlineScreen(static_cast<const ECBase::ECDynArray<int> &>(vec11C)[0]) && g_clientExoApp)
    {
        GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (gui)
        {
            gui->ShowAndPushScene(*(int *)vec11C.At(0));
            ((ECBase::ECDynArray<unsigned int> *)&vec11C)->RemoveAt(0);
        }
    }
    if (vec6B80.size() && CanShowOnlineScreen(0x37) && g_clientExoApp && g_clientExoApp->guiSystem &&
        *(int *)vec6B80.At(0) >= 0 && *(int *)vec6B80.At(0) < (int)vec6EF0.GetCount())
    {
        ECBase::ECString title(*LocString(0x5b89b).GetText());
        ECBase::ECString name(((Achievement *)vec6EF0.At(*(int *)vec6B80.At(0)))->str48);
        ECBase::ECString desc(((Achievement *)vec6EF0.At(*(int *)vec6B80.At(0)))->strF0);
        if (g_clientExoApp->guiSystem->ShowAchievementUnlocked(&title, &name, &desc, g_ClientOptions->attr190.Get()))
            ((ECBase::ECDynArray<unsigned int> *)&vec6B80)->RemoveAt(0);
    }
    if (!isConnected && connectPending == 1)
        BeginConnect();
    if (g_clientExoApp)
    {
        GameModeController *mode = g_clientExoApp->gameModeController;
        if (mode && addInChangesPending && mode->currentMode == 8 && EclipseGame::Get())
        {
            AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
            for (unsigned int i = 0; i < mgr->GetCount(); ++i)
                if (((AddInRecord *)mgr->At(i))->b15e)
                    ((AddInRecord *)mgr->At(i))->b16c = true;
            vec6C90.Clear(false);
            ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
            if (resources)
                resources->UnloadModuleResources();
            EclipseGame::Get()->GetAddInManager()->ApplyChanges();
            addInChangesPending = false;
            if (prcRebootFlag)
            {
                SetPrcRebootFlag(0);
                g_clientExoApp->SendResumeGame();
            }
        }
    }
}

// FUNCTION: 0x00489AE0
int __fastcall Gff4::DefineSaveprofileProfileStruct(void *context, void *, RootedFile *file)
{
    SaveprofileFileArg fileArg = {file};
    unsigned int token = DefineSaveprofileAddinTokenStruct(context, fileArg);
    unsigned int achievement = DefineSaveprofileAchievementStruct(context, fileArg);
    Template t(0x464f5250);
    SaveprofileTemplateArg builderArg = {&t};
    DefineSaveprofileProfileStructFields(context, builderArg, fileArg);
    AddFieldInline(t, Gff4::FieldId::SaveprofileAchievementList, achievement | 0xc0000000);
    AddFieldInline(t, Gff4::FieldId::SaveprofileAddinTokenList, token | 0xc0000000);
    return file->AddTemplate(&t);
}

// FUNCTION: 0x00489BC0
MessageFactoryRegistry *MessageFactoryRegistry::Get()
{
    static MessageFactoryRegistry s_instance;
    return &s_instance;
}

// FUNCTION: 0x00489C40 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x00489C80 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x00489CB0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString result;
    bool value = Get();
    FormatBoolToWString(&value, &result);
    return result;
}

void EmitAttributeBoolGetText(SmartData::Attribute<bool, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetText();
}

// FUNCTION: 0x00489E20
bool OnlineFeatures::DefineProfileFields(Gff4::RootedFile *file)
{
    typedef int(__fastcall * DefineSchemaFn)(OnlineFeatures *, Gff4::FileArgument);
    Gff4::FileArgument argument = {file};
    unsigned int profile =
        (unsigned int)reinterpret_cast<DefineSchemaFn>(&Gff4::DefineSaveprofileProfileStruct)(this, argument);
    unsigned int addin =
        (unsigned int)reinterpret_cast<DefineSchemaFn>(&Gff4::DefineSaveprofileAddinStruct)(this, argument);
    unsigned int offer =
        (unsigned int)reinterpret_cast<DefineSchemaFn>(&Gff4::DefineSaveprofileOfferStruct)(this, argument);
    Gff4::Template t(0);
    Gff4::AddProfileTemplateField(t, Gff4::FieldId::SaveprofileLastUsedProfile, 0xe);
    Gff4::AddProfileTemplateField(t, Gff4::FieldId::SaveprofileBuildNumber, 5);
    Gff4::AddProfileTemplateField(t, Gff4::FieldId::SaveprofileInitialBuildNumber, 5);
    Gff4::AddProfileTemplateField(t, Gff4::FieldId::SaveprofileProfileList, profile | 0xc0000000);
    Gff4::AddProfileTemplateField(t, Gff4::FieldId::SaveprofileAddinList, addin | 0xc0000000);
    Gff4::AddProfileTemplateField(t, Gff4::FieldId::SaveprofileOfferList, offer | 0xc0000000);
    file->DefineRootTemplate(&t);
    return file->CommitRootBlock();
}

// FUNCTION: 0x0048A030
bool OnlineFeatures::LoadOrCreateProfile()
{
    ECBase::ECString path =
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"Profile.dap";
    ECFileAccess::FileAccess file(path, DAT_00AF0440, DAT_00AF0458, 2);
    if (file.handle == INVALID_HANDLE_VALUE)
    {
        // Create the default profile and its achievement records.
        if (!file6F10)
        {
            file6F10 = new Gff4::RootedFile;
            if (!file6F10)
                return false;
        }
        file6F10->SetFileTypeAndVersion(0x56415350, 0x302e3156);
        file6F10->SetPlatform(0x20204350);
        if (DefineProfileFields(file6F10))
        {
            ECBase::ECString name(L"default");
            Gff4::BlockRef root = file6F10->GetRootRef();
            if (root.block)
            {
                unsigned value = 0;
                if (EngineServices::GetBuildVersion())
                    value = reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion())->GetBuildNumber();
                strB = name;
                root.SetStringById(0x6592, &name);
                root.SetInt32(0x6590, &value);
                root.SetInt32(0x6591, &value);
                SaveProfileAddinList(&root);
                SaveProfileOfferList(&root);
                Gff4::BlockRef list;
                root.GetStructListField(&list, 0x6593);
                if (list.block)
                {
                    list.ResizeList(1);
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, 0);
                    if (item.block)
                    {
                        item.SetStringById(0x6594, &name);
                        if (FUN_0041E250() && GetProfileAchievementManager())
                        {
                            unsigned size = GetProfileAchievementManager()->PrimarySlot1C();
                            unsigned char *data = new unsigned char[size];
                            GetProfileAchievementManager()->PrimarySlot18(reinterpret_cast<char *>(data), size);
                            if (size > 0)
                            {
                                Gff4::BlockRef bytes;
                                item.GetStructFieldRef(&bytes, 0x6595);
                                if (bytes.block)
                                {
                                    bytes.ResizeList(size);
                                    for (unsigned j = 0; j < size; ++j)
                                        bytes.SetListUInt8(j, data + j);
                                }
                            }
                            if (data)
                                delete[] data;
                        }
                        Gff4::BlockRef achievements;
                        item.GetStructListField(&achievements, 0x6596);
                        if (achievements.block)
                        {
                            achievements.ResizeList(vec6EF0.GetCount());
                            value = 0;
                            for (unsigned i = 0; i < vec6EF0.GetCount(); value = ++i)
                            {
                                Gff4::BlockRef entry;
                                achievements.GetStructListElement(&entry, i);
                                if (entry.block)
                                {
                                    entry.SetUInt32(0x6597, &value);
                                    value = static_cast<Achievement *>(vec6EF0.At(i))->isNew;
                                    entry.SetUInt32(0x6598, &value);
                                    value = static_cast<Achievement *>(vec6EF0.At(i))->isOnline;
                                    entry.SetUInt32(0x6599, &value);
                                    value = static_cast<Achievement *>(vec6EF0.At(i))->currentCount;
                                    entry.SetUInt32(0x659a, &value);
                                    entry.SetStringById(0x659b, &static_cast<Achievement *>(vec6EF0.At(i))->strD4);
                                }
                            }
                        }
                    }
                }
            }
        }
        ECBase::ECDynArray<unsigned char> bytes(0);
        if (!file6F10->Write(bytes))
            return false;
        ECFileAccess::FileAccess output(path, DAT_00AF0440, DAT_00AF0454, 2);
        if (output.handle == INVALID_HANDLE_VALUE)
            return false;
        output.Write(bytes.DataOrNull(), bytes.size(), 1);
    }
    else
    {
        if (!file6F10)
            return false;
        Gff4::BlockRef root = file6F10->GetRootRef();
        // Older profiles can lack the list fields from the current profile schema.
        if (!root.HasField(0x65f4) || !root.HasField(0x65f5))
        {
            DefineProfileFields(file6F10);
            root = file6F10->GetRootRef();
        }
        if (root.block)
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.block)
            {
                for (unsigned i = 0; i < list.GetListCount(); ++i)
                {
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, i);
                    if (item.block)
                    {
                        Gff4::BlockRef sub;
                        item.GetStructListField(&sub, 0x65ff);
                        if (!sub.block)
                        {
                            DefineProfileFields(file6F10);
                            root = file6F10->GetRootRef();
                        }
                        break;
                    }
                }
            }
        }
        SaveProfile(&root, &strB);
        SaveProfileAddinList(&root);
        SaveProfileOfferList(&root);
        ECBase::ECDynArray<unsigned char> bytes(0);
        if (!file6F10->Write(bytes))
            return false;
        file.Write(const_cast<unsigned char *>(bytes.GetData()), bytes.size(), 1);
    }
    profileLoaded = true;
    return true;
}

// FUNCTION: 0x0048A770
bool OnlineFeatures::SelectProfileForAccount()
{
    if (strB.EqualsNoCase(L"default") != 1)
    {
        if (!(strB == strA))
        {
            LoadOrCreateProfile();
            ResetAchievements();
            if (file6F10 != 0)
            {
                Gff4::BlockRef root = file6F10->GetRootRef();
                if (root.block != 0)
                {
                    ECBase::ECString copy(strB);
                    if (LoadProfile(&root, &strA, 0))
                    {
                        strB = copy;
                        return true;
                    }
                    AddProfileAccount(&root, &strA);
                    return true;
                }
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x0048A880
ListWithDefault::ListWithDefault(ListDefault fallback) : Core::ListQueue<ListDefault>(fallback)
{
}

// FUNCTION: 0x0048A900
ListWithDefault::~ListWithDefault()
{
}

// FUNCTION: 0x0048A970
inline IniFile::IniFile() : sections(ListDefault())
{
}

#pragma inline_depth(0)
void dao_emit_IniFile_specials(void *mem)
{
    IniFile *p = ::new (mem) IniFile();
    p->~IniFile();
}

#pragma inline_depth()
extern const wchar_t *g_iniUnassigned; // 0x00BF4890

Messages::ClassInfo OnlineFeatures::s_classInfo = {-1, 0};

using ECBase::ECString;

extern unsigned char g_enablePlasmaLogging;

namespace OC3Ent
{
namespace Face
{
void *__cdecl FUN_00A084C0(unsigned int size);

void __cdecl FUN_00A084D0(void *p, size_t size);

} // namespace Face
} // namespace OC3Ent
void __cdecl FUN_0042C040(Fesl::Allocator::AllocFn, Fesl::Allocator::FreeFn);

void FUN_0042C2D0();

Fesl::TitleParametersImpl *FUN_0042ECA0(const char *sku, const char *version, const char *clientString, int port,
                                        int environment);

extern ECString g_emptyString;

extern Fesl::LegacyCommand DAT_00BF19E4;

struct FeslObject;

int FUN_004310B0(FeslObject *);

static __forceinline Fesl::ServiceRegistrar *Registrar(Fesl::TitleParametersImpl *title)
{
    return static_cast<Fesl::ServiceRegistrar *>(title->GetSubobject1D8());
}

static __forceinline Fesl::FrameworkParametersImpl *Framework(Fesl::TitleParametersImpl *title)
{
    return static_cast<Fesl::FrameworkParametersImpl *>(title->GetFrameworkParameters());
}

static __forceinline Fesl::TxnService *SummaryService()
{
    return static_cast<Fesl::TxnService *>(FUN_0041E250()->GetService10());
}

static __forceinline TransactorImpl *SummaryTransactor()
{
    return SummaryService()->vf00();
}

static void IgnoreFlush()
{
}

// FUNCTION: 0x0048A9D0
inline IniFile::~IniFile()
{
    Clear();
}

// FUNCTION: 0x0048AA40
bool OnlineFeatures::Initialize(void *locale)
{
    SmartData::TokenManager::Get()->RegisterToken(L"OnlineFeatures", this);
    RegisterClass();
    MessageFactoryRegistry::Get()->RegisterText<ReConnectMessage>(L"ReConnectMessage");
    AddNamedMember(L"LoggedIn", &loggedIn);
    AddNamedMember(L"LoggingIn", &loggingIn);
    AddNamedMember(L"Connected", &connected);
    AddNamedMember(L"CanCreateAccount", &canCreateAccount);
    AddNamedMember(L"AccountName", &accountName);
    AddNamedMember(L"HasLoggedIn", &hasLoggedIn);

    FUN_0042C040(reinterpret_cast<Fesl::Allocator::AllocFn>(&OC3Ent::Face::FUN_00A084C0),
                 reinterpret_cast<Fesl::Allocator::FreeFn>(&OC3Ent::Face::FUN_00A084D0));
    FUN_0042C2D0();
    Fesl::Debug::GetInstance()->SetFlushCallback(IgnoreFlush);
    Fesl::Debug::GetInstance()->SetOutputCallback(0, OnlineDebugOutput);
    g_enablePlasmaLogging = false;
    CClientOptions *options = g_ClientOptions;
    if (options && options->debugOptions.enablePlasmaLogging.Get())
        g_enablePlasmaLogging = true;

    LoadSavedLogin();
    if (httpManager)
    {
        delete httpManager;
        httpManager = 0;
    }
    httpManager = new HttpManager;
    httpManager->CreateSession();
    if (httpManager)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x14f, 0x2e,
                       L"Server Closed Status requested.");
        Online::HttpRequest request(0x1a, true);
        request.parameters[ECString(L"game")] = ECString(L"dao");
        request.parameters[ECString(L"platform")] = ECString(L"pc");
        httpManager->QueueRequest(&request);
    }
    offerMgr = new OfferManager;
    contentManager = new ContentManager;
    if (contentManager)
        contentManager->Refresh(1, 1);
    contentManager2 = new PRCGUIShared;

    ECString value;
    IniFile ini;
    for (unsigned i = 0; i < 9; ++i)
    {
        if (ini.ReadIniString(value, L".\\URLs.ini", L"URLs", ECString(static_cast<unsigned long>(i), 0).c_str()) ==
            true)
        {
            const unsigned key = i;
            textTable.entries[key] = value;
            if (!IsLogSuppressed() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x176, 0x2e,
                           L"Read URL (%d) from ini: %s", i, value.c_str());
        }
    }

    str6C74.Assign(L"Unknown");
    {
        IniFile skuIni;
        ECString sku;
        if (skuIni.ReadIniString(sku, L"data\\sku.ini", L"SKU", L"SKU"))
            str6C74 = sku;
    }

    Fesl::TitleParametersImpl *title =
        FUN_0042ECA0("134835", "1.0", "dragonage-pc", 0x46a1, textTable.entries[1].WideToLongSigned());
    Registrar(title)->RegisterTelemetryManager();
    if (achievementsEnabled)
    {
        Registrar(title)->RegisterAchievementManager();
        InitializeOfflineAchievements();
        LoadAchievementDefinitions(title->GetAchievementManagerParameters());
    }
    if (gameRecordsEnabled)
    {
        Registrar(title)->RegisterGameSummaryService();
        p6CE0 = new Fesl::TxnPacket;
        p6CE4 = new Fesl::TxnPacket;
    }
    if (statsEnabled)
    {
        Registrar(title)->RegisterRankingService();
        p6D0C = new Fesl::TxnPacket;
        p6D10 = new Fesl::TxnPacket;
    }
    p6D14 = new Fesl::TxnPacket;
    unsigned settings = Framework(title)->GetOptions();
    Framework(title)->SetOptions(settings);
    if (!p6EE8)
    {
        Fesl::SessionSettings *config = new Fesl::SessionSettings(static_cast<const char *>(locale), 2, 0, 0);
        p6EE8 = config;
        if (config)
            config->enabled = true;
        else
            return false;
    }

    bool result = false;
    if (!FUN_004310B0(reinterpret_cast<FeslObject *>(title)))
    {
        static_cast<Fesl::TelemetryManagerImpl *>(FUN_0041E250()->GetManager7())->SetEnabled(1);
        if (achievementsEnabled)
        {
            static_cast<Fesl::AchievementManager *>(FUN_0041E250()->GetManager0())->AddListener(this);
            LoadProfile();
        }
        if (strB.EqualsNoCase(L"default") != true)
            strA = strB;
        else
            strA.Assign(L"");
        accountName.Set(strA);
        Fesl::ConnectionManagerImpl *connection = FUN_0041E260();
        if (connection)
        {
            connection->AddConnectionListener(this);
            if (options->attr250.Get())
            {
                connectPending = 1;
                BeginConnect();
                loginOnConnect =
                    (options->attr230.Get() || options->attr240.Get()) && strA.size() && str6BE8.size() ? 1 : 0;
                if (options->attr240.Get())
                    options->attr240.Set(false);
                else if (!options->attr230.Get())
                    SetPrcRebootFlag(0);
                if (!loginOnConnect)
                    SetCurrentAccountName(g_emptyString);
            }
            else
                LoadOrCreateProfile();
            if (gameRecordsEnabled && FUN_0041E250() && SummaryService() && SummaryTransactor())
                SummaryTransactor()->RegisterCommandHandler(&DAT_00BF19E4, OnGameRecordCallback, this);
            result = true;
        }
    }
    bool autoDownload = true;
    bool downloadOld = false;
    bool installPrompt = true;
    if (options)
    {
        autoDownload = options->autoDownloadOffers.Get();
        installPrompt = options->installPromptInGame.Get();
        downloadOld = options->autoDownloadOldEntitlements.Get();
    }
    dadm.Initialize(autoDownload, true, downloadOld, true, installPrompt);
    return result;
}

// FUNCTION: 0x0048B940
void OnlineFeatures::Login()
{
    if (isConnected == 1)
    {
        if (isLoggedIn != 0)
            return;
        if (str6BE8.size() == 0)
        {
            if (strA.size() < 6 || strA.size() > 0x40 || str6BB0.size() == 0)
                goto fail;
            if ((int)strA.find_first_of(L"@", 0) < 0)
                goto fail;
            if ((int)strA.find_first_of(L".", 0) >= 0)
                goto success;
        fail: {
            loggingIn.Set(false);
            if (g_clientExoApp != 0)
            {
                IGUISystem *gs = g_clientExoApp->guiSystem;
                if (gs != 0)
                {
                    GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
                    if (login != 0)
                    {
                        login->ShowErrorResult(FeslInvalidPassword, 0, 0);
                        return;
                    }
                }
            }
        }
        success:
            SelectProfileForAccount();
            FeslLogoutTarget *p = (FeslLogoutTarget *)FUN_0041E260();
            p->vf50(strA.ToNarrow().c_str(), str6BB0.ToNarrow().c_str(), true);
        }
        else
        {
            FeslLogoutTarget *p = (FeslLogoutTarget *)FUN_0041E260();
            p->vf4C(str6BE8.ToNarrow().c_str());
        }
    }
    else
    {
        loginOnConnect = 1;
        connectPending = 1;
        BeginConnect();
    }
}

// FUNCTION: 0x0048BB70
void OnlineFeatures::Logout()
{
    if (isLoggedIn != 0)
    {
        LoadOrCreateProfile();
        ECBase::ECString name("");
        SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventLogout, &name, 0);
        FUN_0042EBD0();
        if (httpManager != 0)
        {
            httpManager->queue.Clear(false);
            httpManager->Abort();
        }
        if (lockerManager != 0)
        {
            DirtySDK::LockerApiRef *v = lockerManager->lockerApi;
            if (v != 0)
            {
                DirtySDK::LockerApiAbort(v);
            }
            lockerManager->Disconnect();
        }
        GUI::GUILogin *login = static_cast<GUI::GUILogin *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_LOGIN));
        if (login != 0)
        {
            login->ResetAccountCreationChoices();
        }
        FeslLogoutTarget *p = (FeslLogoutTarget *)FUN_0041E260();
        if (p != 0)
        {
            p->vf60(5, "Logout");
        }
        SetCurrentAccountName(g_emptyString);
        if (g_ClientOptions != 0)
        {
            g_ClientOptions->attr230.Set(false);
        }
        SaveLogin();
        LockerManager *lm = lockerManager;
        if (lm != 0)
        {
            lm->~LockerManager();
            ::operator delete(lm);
            lockerManager = 0;
        }
        loginOnConnect = 0;
    }
    else
    {
        FeslLogoutTarget *p = (FeslLogoutTarget *)FUN_0041E260();
        p->vf2C();
    }
}

// FUNCTION: 0x0048BD00
bool OnlineFeatures::CreateAccount(ECBase::ECString a, ECBase::ECString b, int day, char month, int year,
                                   ECBase::ECString c, ECBase::ECString d, bool flag1, int flag2)
{
    if (!isConnected)
    {
        IGUISystem *gui;
        if (g_clientExoApp && (gui = g_clientExoApp->guiSystem))
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gui->Scene(ScriptConst::GUI_LOGIN));
            if (login)
                login->HandleLoginState(LoginStateConnectionUnavailable);
        }
        return false;
    }

    Fesl::FeslDate date;
    int m = month;
    int dday = day;
    int y = year;
    date.SetDate(m, dday, y);
    strA = a;
    accountName.Set(strA);

    Fesl::AccountInfo fields(a.ToNarrow().c_str(), b.ToNarrow().c_str(), &date, "", c.ToNarrow().c_str(), "",
                             (char)flag1, (char)flag2);
    fields.SetLanguage(d.ToNarrow().c_str());

    IGUISystem *gui;
    if (g_clientExoApp && (gui = g_clientExoApp->guiSystem))
        gui->ShowScene(ScriptConst::GUI_LOGIN_CONNECTING);
    SelectProfileForAccount();
    if (FUN_0041E260())
    {
        FUN_0041E260()->vf13(reinterpret_cast<int>(&fields), true);
    }
    return false;
}

// FUNCTION: 0x0048C040
void OnlineFeatures::OnLoginSuccess(void *name)
{
    if (name != 0)
    {
        ECBase::ECString accountName(static_cast<const char *>(name));
        SetCurrentAccountName(accountName);
    }
    SaveLogin();
    ECBase::ECString empty("");
    SendOnlineTelemetry(TelemetryCategoryGame, TelemetryEventLogin, empty, 0);
    isConnected = 1;
    serverClosed = 0;
    accountCreationAvailable = 0;
    canCreateAccount.Set(false);
    connectAttempts = 0;
    connected.Set(true);
    hasLoggedIn.Set(true);
    storeAvailable = 1;
    if (offerMgr != 0)
    {
        offerMgr->RequestWalletBalance();
    }
    if (g_clientExoApp != 0)
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            GUI::GUILogin *login = static_cast<GUI::GUILogin *>(gs->Scene(ScriptConst::GUI_LOGIN));
            if (login != 0)
            {
                login->SetEmail(strA);
                login->HandleLoginState(LoginStateSuccess);
            }
        }
    }
    if (lockerManager == 0)
    {
        lockerManager = new LockerManager();
    }
    lockerManager->AcquireLockerUrl();
    lockerManager->Connect();
    LockerManager *lm = lockerManager;
    lm->transferDelay = 50;
    dadm.RequestEntitlementRefresh();
    MergeOnlineAchievements();

    bool profileChanged = true;
    if (profileLoaded)
    {
        ECBase::ECString &profileName = strB;
        if (profileName.EqualsNoCase(L"default") || profileName == strA)
        {
            profileChanged = false;
        }
        else if (!str6C58.empty())
        {
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
            if (gui != 0)
            {
                ECBase::ECString text(*LocString(0x6071d).GetText());
                PopupData pop;
                pop.first.AssignText(text);
                *(unsigned char *)&pop.showInputBox = false;
                pop.locs28[0].SetStringId(0x4f76b);
                pop.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&pop);
            }
        }
        if (profileName.EqualsNoCase(L"default"))
        {
            BindDefaultProfileToAccount(&strA);
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
            if (gui != 0)
            {
                ECBase::ECString text(*LocString(0x6071c).GetText());
                PopupData pop;
                pop.first.AssignText(text);
                *(unsigned char *)&pop.showInputBox = false;
                pop.locs28[0].SetStringId(0x4f76b);
                pop.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&pop);
            }
        }
        else if (profileName != &strA && offerMgr != 0)
        {
            offerMgr->ClearSecondOffers();
            offerMgr->ClearOffers();
        }
        profileName = strA;
        {
            ECBase::ECString cleared("");
            str6C58 = cleared;
        }
        LoadOrCreateProfile();
    }
    SendHardwareTelemetry();
    GUI::GUICommunityFeatures *community =
        static_cast<GUI::GUICommunityFeatures *>(g_clientExoApp->guiSystem->Scene(OnlineSceneCommunityFeatures));
    if (community != 0 && community->shown)
    {
        if (profileChanged)
        {
            community->attr108.Set(2);
        }
        else
        {
            community->attr108.Set(1);
        }
    }
    if (subscribeToNewsletter)
    {
        Online::HttpRequest request(HttpRequestNewsletter, true);
        if (httpManager != 0)
        {
            httpManager->QueueRequest(&request);
        }
    }
    subscribeToNewsletter = 0;
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x8ec, 0x2e,
                       L"Login successful.");
        }
    }
}

// FUNCTION: 0x0048C590
void OnlineFeatures::LogoutByPlayer()
{
    connectPending = 1;
    Logout();
}

// FUNCTION: 0x0048C5A0
void OnlineFeatures::OnConnected()
{
    isConnected = 1;
    serverClosed = 0;
    connectAttempts = 0;
    connected.Set(true);
    loggingIn.Set(false);
    if (loginOnConnect == 1)
    {
        Login();
    }
    if (createAccountOnConnect != 0)
    {
        createAccountOnConnect = 0;
        BeginAccountCreationFlow();
    }
}

// FUNCTION: 0x0048C610
void OnlineFeatures::OnAchievementListReceived(Fesl::AchievementGrantList *list, int result,
                                               Fesl::AwardResultMapImpl<Fesl::AchievementGrant> *)
{
    if (result == FeslSuccess && list != 0)
    {
        int i = 0;
        int count = static_cast<int>(list->Count());
        if (count > 0)
        {
            do
            {
                const Fesl::AchievementGrant *entry = list->At(i);
                if (entry != 0)
                {
                    ECBase::ECString nameW(entry->GetName());
                    ECBase::ECString valueW(entry->vf08());
                    if (valueW == L"default" && g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0)
                    {
                        unsigned int j = 0;
                        ECBase::ECDynArray<Achievement> *arr = &vec6EF0;
                        while (j < arr->InlineSize())
                        {
                            if (static_cast<Achievement *>(arr->At(j))->str00 == nameW)
                            {
                                __int64 t;
                                _time64(&t);
                                DateTimeLocalization::FormatDate(t, &static_cast<Achievement *>(arr->At(j))->strD4);
                                if (storeAvailable != 0)
                                {
                                    static_cast<Achievement *>(arr->At(j))->isOnline = 1;
                                }
                                int idx = (int)j;
                                vec6B80.push_back(idx);
                            }
                            ++j;
                        }
                    }
                }
                ++i;
            } while (i < static_cast<int>(list->Count()));
        }
        if (static_cast<int>(list->Count()) > 0)
        {
            LoadOrCreateProfile();
        }
    }
    else
    {
        ECBase::ECString err = GetFeslErrorText(result, 0, 0);
    }
}

// FUNCTION: 0x0048C870 std::vector<Online::DatedRecord>::_Tidy
template void std::vector<Online::DatedRecord>::_Tidy();

// FUNCTION: 0x0048C9B0
void OnlineFeatures::CancelLogin()
{
    connectPending = 1;
    createAccountOnConnect = 1;
    Logout();
}

// FUNCTION: 0x0048CE60
OnlineFeatures::~OnlineFeatures()
{
    Shutdown();
}

// FUNCTION: 0x0048D090
Messages::ClassInfo *OnlineFeatures::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0048D160 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0048D190 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0048D4B0
__declspec(noinline) void OnlineFeatures::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        OnlineFeatures::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x0048D590 std::vector<OnlineRec84>::clear
template void std::vector<OnlineRec84>::clear();

// FUNCTION: 0x0048DE90 ECBase::ECDynArray<OnlineRec84>::ECDynArray
template ECBase::ECDynArray<OnlineRec84>::ECDynArray(const ECBase::ECDynArray<OnlineRec84> &);

// FUNCTION: 0x0048DEF0 ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray
template ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray(
    const ECBase::ECDynArray<OnlineFeatures::Achievement> &);

// FUNCTION: 0x0048E6D0 std::deque<unsigned int>::deque

// FUNCTION: 0x0048E7D0
Online::TextTable::TextTable(const TextTable &other)
    : entries(other.entries), reserved0C(other.reserved0C), text(other.text)
{
}

// FUNCTION: 0x0048E840
DADM::DADM(const DADM &other)
    : documentsPath(other.documentsPath), state(other.state), offerResetRequested(other.offerResetRequested),
      isBusy(other.isBusy), heartBeatSocket(other.heartBeatSocket), address(other.address),
      addressLen(other.addressLen), controlSocket((memcpy(heartbeat, other.heartbeat, 10), other.controlSocket)),
      pendingPacketSize((memcpy(recvBuffer, other.recvBuffer, sizeof(recvBuffer)), other.pendingPacketSize)),
      hasPendingPacketSize(other.hasPendingPacketSize), packet(other.packet),
      offerXmlRequestPending(other.offerXmlRequestPending), entitlementRefreshPending(other.entitlementRefreshPending),
      autoDownloadOffers(other.autoDownloadOffers), autoDownloadNewEntitlements(other.autoDownloadNewEntitlements),
      autoDownloadOldEntitlements(other.autoDownloadOldEntitlements), autoInstall(other.autoInstall),
      installPromptInGame(other.installPromptInGame), offersXmlLoaded(other.offersXmlLoaded),
      optionsChanged(other.optionsChanged), isConfigured(other.isConfigured),
      contentOperationFailed(other.contentOperationFailed), addInWarningShown(other.addInWarningShown),
      failureLimitReached(other.failureLimitReached), queue(other.queue), tcpPort(other.tcpPort),
      udpPort(other.udpPort), disconnectCount(other.disconnectCount), connectFailureCount(other.connectFailureCount),
      contentEntries(other.contentEntries), messages(other.messages), offers(other.offers)
{
}

// FUNCTION: 0x0048EA50 std::vector<Online::DatedRecord>::clear
template void std::vector<Online::DatedRecord>::clear();

// FUNCTION: 0x0048EC20 ECBase::ECDynArray<Online::DatedRecord>::ECDynArray
template ECBase::ECDynArray<Online::DatedRecord>::ECDynArray(const ECBase::ECDynArray<Online::DatedRecord> &);

// FUNCTION: 0x0048EC80
OnlineFeatures::OnlineFeatures(const OnlineFeatures &other)
    : SmartData::SmartObject(other), subscribeToNewsletter(other.subscribeToNewsletter),
      addInChangesPending(other.addInChangesPending), isShutDown(other.isShutDown), loggedIn(other.loggedIn),
      loggingIn(other.loggingIn), connected(other.connected), canCreateAccount(other.canCreateAccount),
      accountName(other.accountName), hasLoggedIn(other.hasLoggedIn), isConnected(other.isConnected),
      isLoggedIn(other.isLoggedIn), storeAvailable(other.storeAvailable), reservedFlagDF(other.reservedFlagDF),
      achievementsEnabled(other.achievementsEnabled), gameRecordsEnabled(other.gameRecordsEnabled),
      telemetryEnabled(other.telemetryEnabled), loginOnConnect(other.loginOnConnect),
      connectPending(other.connectPending), createAccountOnConnect(other.createAccountOnConnect),
      accountCreationAvailable(other.accountCreationAvailable), connectAttempts(other.connectAttempts),
      serverClosed(other.serverClosed), prcRebootFlag(other.prcRebootFlag), textTable(other.textTable),
      vec11C(other.vec11C), vec12C(other.vec12C), awardsReceived(other.awardsReceived), definitions(other.definitions),
      vec6B80(other.vec6B80), profileLoaded(other.profileLoaded), strA(other.strA), str6BB0(other.str6BB0),
      str6BCC(other.str6BCC), str6BE8(other.str6BE8), accountName2(other.accountName2), str6C20(other.str6C20),
      strB(other.strB), str6C58(other.str6C58), str6C74(other.str6C74), vec6C90(other.vec6C90),
      gameRecordBuffer(other.gameRecordBuffer), p6CE0(other.p6CE0), p6CE4(other.p6CE4), vec6CE8(other.vec6CE8),
      vec6CF8(other.vec6CF8), statsEnabled(other.statsEnabled), p6D0C(other.p6D0C), p6D10(other.p6D10),
      p6D14(other.p6D14), lockerManager(other.lockerManager), offerMgr(other.offerMgr),
      contentManager(other.contentManager), contentManager2(other.contentManager2), httpManager(other.httpManager),
      dadm(other.dadm), p6EE8(other.p6EE8), offlineAchievementsInitialized(other.offlineAchievementsInitialized),
      vec6EF0(other.vec6EF0), vec6F00(other.vec6F00), file6F10(other.file6F10)
{
}

// FUNCTION: 0x0048F190
OnlineFeatures *OnlineFeatures::Clone()
{
    return new OnlineFeatures(*this);
}

unsigned char g_enablePlasmaLogging;

// FUNCTION: 0x0048F200
OnlineFeatures::OnlineFeatures()
    : subscribeToNewsletter(0), addInChangesPending(0), isShutDown(0), loggedIn(false), loggingIn(false),
      connected(false), canCreateAccount(false), accountName(ECBase::ECString()), hasLoggedIn(false), isConnected(0),
      isLoggedIn(0), storeAvailable(0), loginOnConnect(0), accountCreationAvailable(0), connectAttempts(0),
      serverClosed(0), prcRebootFlag(0), textTable(ECBase::ECString()), vec11C(0), vec12C(0), awardsReceived(0),
      vec6B80(0), profileLoaded(0), vec6C90(0), vec6CE8(0), vec6CF8(0), httpManager(0), p6EE8(0),
      offlineAchievementsInitialized(0), vec6EF0(0), vec6F00(0)
{
    achievementsEnabled = 1;
    gameRecordsEnabled = 1;
    telemetryEnabled = 1;
    statsEnabled = 1;
    p6D0C = 0;
    p6D10 = 0;
    p6D14 = 0;
    lockerManager = new LockerManager();
    offerMgr = 0;
    contentManager = 0;
    contentManager2 = 0;
    loggedIn.Set(false);
    loggingIn.Set(false);
    connected.Set(false);
    canCreateAccount.Set(false);
    hasLoggedIn.Set(false);
    connectPending = 0;
    createAccountOnConnect = 0;
    g_enablePlasmaLogging = 0;
    file6F10 = 0;
    textTable.entries[0].Assign(L"https://biostore.bioware.com/dao_prc/1.0");
    textTable.entries[1] = ECBase::ECString(1L, 0);
    textTable.entries[2].Assign(L"https://biostore.bioware.com/dao_prc/1.0/balance.php");
    textTable.entries[3].Assign(L"https://biostore.bioware.com/dao_prc/1.0/purchase.php");
    textTable.entries[4].Assign(L"https://biostore.bioware.com/dao_prc/1.0/getEntitlements.php");
    textTable.entries[5].Assign(L"https://biostore.bioware.com/dao_prc/1.0/cms_activation.php");
    textTable.entries[6].Assign(L"https://biostore.bioware.com/dao_prc/1.0/offers.php");
    textTable.entries[7].Assign(L"https://biostore.bioware.com/dao_prc/1.0/newsletter.php");
    textTable.entries[8].Assign(L"http://biostore.bioware.com/serverStatus.php");
    str6C74.Assign(L"");
}

// VC8 emits the covariant return thunk for the MessageReceiver vftable.
// FUNCTION: 0x0048F710 OnlineFeatures::Clone

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// the exe folds these trivial Fesl listener callbacks with Stub::NoOp / NoOp_4 / NoOp_8 / NoOp_12 / 0x0041D430
void OnlineFeatures::vf00(int, int)
{
}

void OnlineFeatures::vf08()
{
}

void OnlineFeatures::vf18(int)
{
}

void OnlineFeatures::vf34(int)
{
}

void OnlineFeatures::vf4C(int)
{
}

void OnlineFeatures::vf50()
{
}

void OnlineFeatures::vf54(int)
{
}

__declspec(noinline) void OnlineFeatures::OnOfferBanned(void *)
{
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
__declspec(noinline) void OnlineFeatures::RefreshEntitlements()
{
}

void OnlineFeatures::vf60(int, int, int)
{
}

void OnlineFeatures::vf64(int, int, int, int)
{
}

void OnlineFeatures::vf04(Fesl::AchievementAward *, int)
{
}

void OnlineFeatures::vf08(Fesl::AchievementAward *, int)
{
}

void OnlineFeatures::vf0C(void *, int)
{
}

void OnlineFeatures::vf10(void *, int)
{
}

void OnlineFeatures::vf1C(void *, int)
{
}

void OnlineFeatures::vf24(int)
{
}

void OnlineFeatures::vf30(void *, int, void *)
{
}

void OnlineFeatures::vf34(void *, int, void *)
{
}

#pragma bss_seg(push, ".bss$inf1")
static float DAT_00c2398c = std::numeric_limits<float>::infinity();
#pragma bss_seg(pop)

#pragma bss_seg(push, ".bss$inf2")
static double DAT_00c23990 = std::numeric_limits<double>::infinity();
#pragma bss_seg(pop)

// FUNCTION: 0x00ACE7C0 `dynamic initializer for 'DAT_00c2398c''
// FUNCTION: 0x00ACE7D0 `dynamic initializer for 'DAT_00c23990''
