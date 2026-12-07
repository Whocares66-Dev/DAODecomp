// The original translation unit of the object 0x0064DBA0..0x00679670 (tools/tu_map.py cuts it at 0x0064DC00,
// 0x0064DC30 and 0x00653650), functions in exe order.

#include "PCH/ScriptingPCH.h"
#include "SmartData/Attribute.h"

class CCCreature;

template <> CCCreature *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Get() const throw();
template <> bool SmartData::Attribute<bool>::Get() const throw();
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::Get() const;
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > &std::
    basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::insert(
        size_type, const std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > &,
        size_type, size_type);
template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::reserve(size_type);

#define LOCSTRING_ASSIGN
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
// Script command ID constants emitted at 0x00B06EAC..0x00B07BD8 (3,372 bytes, 843 u32s).

#include "AutoLevelUpMessage.h"
#include "MapWithDescriptor.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include <new>
#include "OpenStoreMessage.h"
#include "CVirtualMachineCommands.h"
#include "ScriptCommand.h"
#include "EngineServices.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CScriptEvent.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CResGFF.h"
#include "CGameEffect.h"
#include <CNetLayer.h>
#include <string.h>
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "CTlkTable.h"
#include "AIMaster.h"
#include "CGameObject.h"
#include "CCObject.h"
#include "VMCommandHandler.h"
#include "ECBase/ECDynArray.h"
class CreatureProperty;
template <> void *ECBase::ECDynArray<CreatureProperty *>::At(unsigned int);
template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int);
template <>
void *ECBase::ECDynArray<
    std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > *>::At(unsigned int);
#include "CCArea.h"
#include "CCModule.h"
#include "CDataArrays.h"
#include "LocString.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
#include <string>
#include "CVirtualMachine.h"
#include <windows.h>
#include "RandomGenerator.h"
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
#include "Math/Vector3.h"
#include <dao_x87.h>
#include "CAmbientDialogManager.h"
#include "SoundManager.h"
#include "PartyTactics.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferEffects.h"
#include "OnlineFeatures.h"
#include "EC/WorldTimer.h"
#include "C2DASource.h"
#include "CRules.h"
#include "CCItem.h"
#include "AttachRuneToItemMessage.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "EffectsHolder.h"
#include "RootMotion.h"
#include "AnimBase.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "CClientOptions.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"
#include "ShowPartyPickerMessage.h"
#include "DetachRuneFromItemMessage.h"
#include "ItemMove.h"
#include "GameModeDialogData.h"
#include "CCParty.h"
#include "ResRef.h"
#include "Math/Vector4f.h"
#include "Console/Console.h"
#include "CResRef.h"
#include "GameModeController.h"
#include "PlotManager.h"
#include "PartyTacticEntry.h"
#include "FloatyLayer.h"
#include "Journal.h"
#include "MapLocation.h"
#include "SaveGame.h"
#include "ThreatTable.h"
#include "Store.h"
#include "CAppearance.h"
#include "Pathfinding/World.h"
#include "MovementParameters.h"
#include "MovementPath.h"
#include <intrin.h>
#include "ECMemory/ECMemory.h"
#include "CCSoundObject.h"
#include "EffectList.h"
#include "CCWayPoint.h"
#include "CCPlaceable.h"
#include "SaveGameMessage.h"
#include "MessageRegistry.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIPaperdoll.h"
#include "IGUISystem.h"
#include "SetFullScreenGUIMessage.h"
#include "PopupData.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICharacterRecord.h"
#include "CCPlayer.h"
#include "EC/ChunkManager.h"
#include "MapObject.h"
#include "Equipment.h"
#include "ItemPossessor.h"
#include "ECLog.h"
#include "ScriptStackValue.h"
#include "MusicController.h"
#include "Inventory.h"
#include "Money.h"
#include "Backpack.h"
#include "MeleeRings.h"
#include "ThreatEntry.h"
#include "Geometry.h"
#include "EffectMatcherVector.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include "ScriptArray.h"
#include "CCAreaOfEffectObject.h"
#include "IniFile.h"
#include "ListItemLocation.h"
#include "BuyDownloadMessage.h"
#include "AddInsManager.h"
template <> unsigned int ECBase::ECDynArray<AddInRecord>::GetCount();
#include "ContentManager.h"
#include "GUI/GUIGeneralScoreboard.h"
#include "Notifications.h"
#include "WorldMap.h"
#include "CCCreatureStats.h"
#include "CGameObjectArray.h"
#include "GroupHostility.h"
#include "GUI/GUISystem.h"
#include "GUI/GUIDeath.h"
#include "GdaStore.h"
#include "GUI/GUILoading.h"
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "GUI/InvokeCallbackMessage.h"
#include "DisplayFloatyMessage.h"
#include "ShowCraftingGUIMessage.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "CameraControllerExplore.h"
#include "ModuleResourceManager.h"
#include "General/Token.h"
#include "SmartData/TokenManager.h"
#include "GameModeCharGen.h"
#include "GUI/GUICharGen.h"
#include "GUI/GUILevelUp.h"
#include "CreatureProperties.h"
#include "ExploredAreaMap.h"
#include "ArmyControl.h"
#include "TutorialControl.h"
#include "CreatureProperty.h"
#include "GUI/ShowContainerGUIMessage.h"
#include "SEffectsHolder.h"
#include "GdaTables.h"
#include "GameModeMovie.h"
#include "ArrivalPoint.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "IRoomLayout.h"
#include "ClusterEntry.h"
#include "FixedArray.h"
#include "Math/Sphere.h"
#include "ECBase/ECDynArrayOps.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Field.h"
#include "CreaturePropertyDepletable.h"
#include "Gff4/RootedFile.h"
#include "Gff4/FieldIds.h"
#include "TakeScreenshotMessage.h"
#include "VC8StringOperations.h"
#include "AnimationEvent.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "CRoom.h"
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "CurrentActionQueue.h"
#include "ClientAIMaster.h"
#include "VisualEffectParams.h"
#include "ObjectTimer.h"
#include "LodManager.h"
#include "AnimationRequest.h"
#include "Animation/AnimationManager.h"
#include "VfxManager.h"
#include "GraphicsStructures/Object.h"
#include "ObjectMap.h"
#include "EventListener.h"
#include "AnimationPlacement.h"
#include "ItemRepository.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include "Math/Vector3f.h"
#include <float.h>
#include "World.h"
#include "GameModeLoadingState.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"
#include "EquipSlotKey.h"
#include "CSAreaList.h"
#include "CResIFO.h"
#include "SharedCharacterStage.h"
#include "Resources.h"
#include "ScriptCache.h"
#include "Core/Vector.h"
#include "Gff4/ImageView.h"
#include "GameModeLoading.h"
#include "GameModeLoadingData.h"
#include "OfferManager.h"
#include "WorldDatabase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "RimLoadedMessage.h"
#include "Pathfinding/AreaGridMap.h"
#include "ClientScriptCommand.h"
#include <LocString.h>
#include "MovementController.h"
#include "LockerUploadRequest.h"
#include "GraphicsStructures/Array.h"
#include "ItemLocation.h"
#include "GameModeExplore.h"
#include <vector>
#include "GameModeCutsceneData.h"
#include "Math/VectorUA4f.h"
#include "Rect.h"
#include "ByteArray.h"
#include "FilteredGroupedItemView.h"
#include "ECBase/ECStringHashParams.h"
#include "CCCreatureAppearance.h"
#include "CItem.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "CCreatureAttribute.h"
#include "Ability.h"
#include "AbilityChains.h"
#include "AbilityInstance.h"
#include "Abilities.h"
#include "GuiAbilityRecords.h"
#include "QuickslotEntry.h"
#include "ECStack.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include <algorithm>
#include <wchar.h>
#include "WStringMap.h"
#include "CCTrigger.h"
#include "IAreaLayout.h"
#include "ECResMan/ResMan.h"
#include <utility>
#include "EffectsManager.h"
#include "KDCreatureNode.h"
#include "Core/ListQueue.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::vector<unsigned int>::resize(size_type);
template __declspec(noinline) void std::vector<int>::resize(size_type);
#ifdef GetObject
#undef GetObject
#endif

extern const unsigned int COMMAND_PRINTINTEGER = 0;
extern const unsigned int COMMAND_PRINTFLOAT = 1;
extern const unsigned int COMMAND_PRINTSTRING = 2;
extern const unsigned int COMMAND_PRINTOBJECT = 3;
extern const unsigned int COMMAND_PRINTVECTOR = 4;
extern const unsigned int COMMAND_PRINTTOLOG = 5;
extern const unsigned int COMMAND_LOGTRACE = 143;
extern const unsigned int COMMAND_PRINTTOLOGANDFLUSH = 130;
extern const unsigned int COMMAND_WARNING = 674;
extern const unsigned int COMMAND_PROBE = 680;
extern const unsigned int COMMAND_GETTIME = 705;
extern const unsigned int COMMAND_GETLOWRESTIMER = 176;
extern const unsigned int COMMAND_PRINTTOSCREEN = 81;
extern const unsigned int COMMAND_PRINTTOLOGWINDOW = 82;
extern const unsigned int COMMAND_PRINTRESOURCE = 733;
extern const unsigned int COMMAND_SENDTORUNDB = 174;
extern const unsigned int COMMAND_SENDGAMEEVENTTORUNDB = 175;
extern const unsigned int COMMAND_TAKESCREENSHOT = 599;
extern const unsigned int COMMAND_SCREENSHOT = 820;
extern const unsigned int COMMAND_GETDEBUGHELPERSENABLED = 331;
extern const unsigned int COMMAND_ASSIGNFUNCTION = 6;
extern const unsigned int COMMAND_DELAYFUNCTION = 7;
extern const unsigned int COMMAND_EXECUTESCRIPT = 8;
extern const unsigned int COMMAND_GETM2DASTRING = 9;
extern const unsigned int COMMAND_GETM2DARESOURCE = 13;
extern const unsigned int COMMAND_GETM2DAINT = 667;
extern const unsigned int COMMAND_GETM2DAFLOAT = 138;
extern const unsigned int COMMAND_GETM2DAROWS = 11;
extern const unsigned int COMMAND_GETM2DACOLUMNS = 12;
extern const unsigned int COMMAND_GETTLKTABLESTRING = 14;
extern const unsigned int COMMAND_GETGAMEDIFFICULTY = 15;
extern const unsigned int COMMAND_GETGRAPHICSDETAILLEVEL = 851;
extern const unsigned int COMMAND_DEBUGSPAWNDEBUGGER = 16;
extern const unsigned int COMMAND_CONSOLECOMMAND = 704;
extern const unsigned int COMMAND_GETCURRENTSCRIPTNAME = 145;
extern const unsigned int COMMAND_GETCURRENTSCRIPTRESOURCE = 308;
extern const unsigned int COMMAND_GETGAMEPLOTASSIST = 602;
extern const unsigned int COMMAND_GETHASHEDM2DAINT = 841;
extern const unsigned int COMMAND_GETM2DAROWIDFROMROWINDEX = 856;
extern const unsigned int COMMAND_GETFACING = 17;
extern const unsigned int COMMAND_SETFACING = 18;
extern const unsigned int COMMAND_GETORIENTATION = 656;
extern const unsigned int COMMAND_SETORIENTATION = 657;
extern const unsigned int COMMAND_GETPOSITION = 21;
extern const unsigned int COMMAND_SETPOSITION = 22;
extern const unsigned int COMMAND_SETFACINGPOSITION = 23;
extern const unsigned int COMMAND_SETFACINGOBJECT = 24;
extern const unsigned int COMMAND_GETANGLEBETWEENOBJECTS = 161;
extern const unsigned int COMMAND_RANDOM = 25;
extern const unsigned int COMMAND_RANDOMFLOAT = 767;
extern const unsigned int COMMAND_ABS = 26;
extern const unsigned int COMMAND_FABS = 27;
extern const unsigned int COMMAND_COS = 28;
extern const unsigned int COMMAND_SIN = 29;
extern const unsigned int COMMAND_TAN = 30;
extern const unsigned int COMMAND_ACOS = 31;
extern const unsigned int COMMAND_ASIN = 32;
extern const unsigned int COMMAND_ATAN = 33;
extern const unsigned int COMMAND_LOG = 34;
extern const unsigned int COMMAND_POW = 35;
extern const unsigned int COMMAND_SQRT = 36;
extern const unsigned int COMMAND_GETDISTANCEBETWEENOBJECTS = 37;
extern const unsigned int COMMAND_GETDISTANCEBETWEENLOCATIONS = 38;
extern const unsigned int COMMAND_INTRIGGER = 39;
extern const unsigned int COMMAND_ISVECTOREMPTY = 40;
extern const unsigned int COMMAND_VECTOR = 41;
extern const unsigned int COMMAND_GETVECTORMAGNITUDE = 42;
extern const unsigned int COMMAND_GETVECTORNORMALIZE = 43;
extern const unsigned int COMMAND_ANGLETOVECTOR = 44;
extern const unsigned int COMMAND_VECTORTOANGLE = 45;
extern const unsigned int COMMAND_CHECKLINEOFSIGHTOBJECT = 46;
extern const unsigned int COMMAND_CHECKLINEOFSIGHTPOSITION = 47;
extern const unsigned int COMMAND_INTTOFLOAT = 48;
extern const unsigned int COMMAND_FLOATTOINT = 49;
extern const unsigned int COMMAND_INTTOSTRING = 50;
extern const unsigned int COMMAND_TOSTRING = 149;
extern const unsigned int COMMAND_STRINGTOINT = 51;
extern const unsigned int COMMAND_FLOATTOSTRING = 52;
extern const unsigned int COMMAND_STRINGTOFLOAT = 53;
extern const unsigned int COMMAND_OBJECTTOSTRING = 54;
extern const unsigned int COMMAND_VECTORTOSTRING = 55;
extern const unsigned int COMMAND_STRINGTOVECTOR = 56;
extern const unsigned int COMMAND_INTTOHEXSTRING = 57;
extern const unsigned int COMMAND_HEXSTRINGTOINT = 58;
extern const unsigned int COMMAND_CHARTOINT = 59;
extern const unsigned int COMMAND_INTTOCHAR = 60;
extern const unsigned int COMMAND_FEETTOMETERS = 61;
extern const unsigned int COMMAND_YARDSTOMETERS = 62;
extern const unsigned int COMMAND_RESOURCETOSTRING = 732;
extern const unsigned int COMMAND_SPLITSTRING = 383;
extern const unsigned int COMMAND_GETLOCALINT = 63;
extern const unsigned int COMMAND_SETLOCALINT = 64;
extern const unsigned int COMMAND_DELETELOCALINT = 65;
extern const unsigned int COMMAND_GETLOCALFLOAT = 66;
extern const unsigned int COMMAND_SETLOCALFLOAT = 67;
extern const unsigned int COMMAND_DELETELOCALFLOAT = 68;
extern const unsigned int COMMAND_GETLOCALSTRING = 69;
extern const unsigned int COMMAND_SETLOCALSTRING = 70;
extern const unsigned int COMMAND_DELETELOCALSTRING = 71;
extern const unsigned int COMMAND_GETLOCALOBJECT = 72;
extern const unsigned int COMMAND_SETLOCALOBJECT = 73;
extern const unsigned int COMMAND_DELETELOCALOBJECT = 74;
extern const unsigned int COMMAND_GETLOCALLOCATION = 75;
extern const unsigned int COMMAND_SETLOCALLOCATION = 76;
extern const unsigned int COMMAND_DELETELOCALLOCATION = 77;
extern const unsigned int COMMAND_GETLOCALPLAYER = 78;
extern const unsigned int COMMAND_SETLOCALPLAYER = 79;
extern const unsigned int COMMAND_DELETELOCALPLAYER = 80;
extern const unsigned int COMMAND_GETLOCALEVENT = 84;
extern const unsigned int COMMAND_SETLOCALEVENT = 85;
extern const unsigned int COMMAND_DELETELOCALEVENT = 86;
extern const unsigned int COMMAND_GETLOCALCOMMAND = 87;
extern const unsigned int COMMAND_SETLOCALCOMMAND = 88;
extern const unsigned int COMMAND_DELETELOCALCOMMAND = 89;
extern const unsigned int COMMAND_GETLOCALEFFECT = 90;
extern const unsigned int COMMAND_SETLOCALEFFECT = 91;
extern const unsigned int COMMAND_DELETELOCALEFFECT = 92;
extern const unsigned int COMMAND_GETLOCALITEMPROPERTY = 93;
extern const unsigned int COMMAND_SETLOCALITEMPROPERTY = 94;
extern const unsigned int COMMAND_DELETELOCALITEMPROPERTY = 95;
extern const unsigned int COMMAND_GETLOCALRESOURCE = 736;
extern const unsigned int COMMAND_SETLOCALRESOURCE = 737;
extern const unsigned int COMMAND_GETSTRINGLENGTH = 96;
extern const unsigned int COMMAND_STRINGUPPERCASE = 97;
extern const unsigned int COMMAND_STRINGLOWERCASE = 98;
extern const unsigned int COMMAND_STRINGRIGHT = 99;
extern const unsigned int COMMAND_STRINGLEFT = 100;
extern const unsigned int COMMAND_INSERTSTRING = 101;
extern const unsigned int COMMAND_SUBSTRING = 102;
extern const unsigned int COMMAND_FINDSUBSTRING = 103;
extern const unsigned int COMMAND_ISSTRINGEMPTY = 104;
extern const unsigned int COMMAND_GETSTRINGBYSTRID = 179;
extern const unsigned int COMMAND_SIGNALEVENT = 105;
extern const unsigned int COMMAND_EVENT = 106;
extern const unsigned int COMMAND_ISEVENTVALID = 107;
extern const unsigned int COMMAND_GETCURRENTEVENT = 108;
extern const unsigned int COMMAND_GETEVENTCREATOR = 109;
extern const unsigned int COMMAND_SETEVENTCREATOR = 110;
extern const unsigned int COMMAND_GETEVENTTYPE = 111;
extern const unsigned int COMMAND_SETEVENTTYPE = 112;
extern const unsigned int COMMAND_GETEVENTINTEGER = 113;
extern const unsigned int COMMAND_SETEVENTINTEGER = 114;
extern const unsigned int COMMAND_GETEVENTFLOAT = 115;
extern const unsigned int COMMAND_SETEVENTFLOAT = 116;
extern const unsigned int COMMAND_GETEVENTOBJECT = 117;
extern const unsigned int COMMAND_SETEVENTOBJECT = 118;
extern const unsigned int COMMAND_GETEVENTSTRING = 119;
extern const unsigned int COMMAND_SETEVENTSTRING = 120;
extern const unsigned int COMMAND_GETEVENTLOCATION = 131;
extern const unsigned int COMMAND_SETEVENTLOCATION = 132;
extern const unsigned int COMMAND_SETEVENTRESOURCE = 734;
extern const unsigned int COMMAND_GETEVENTRESOURCE = 735;
extern const unsigned int COMMAND_HANDLEEVENT = 121;
extern const unsigned int COMMAND_SETEVENTSCRIPT = 122;
extern const unsigned int COMMAND_ENABLEEVENT = 123;
extern const unsigned int COMMAND_REGISTEREVENTLISTENER = 124;
extern const unsigned int COMMAND_UNREGISTEREVENTLISTENER = 125;
extern const unsigned int COMMAND_GETEVENTTARGET = 126;
extern const unsigned int COMMAND_DELAYEVENT = 128;
extern const unsigned int COMMAND_HANDLEEVENT_STRING = 133;
extern const unsigned int COMMAND_ISOBJECTVALID = 206;
extern const unsigned int COMMAND_GETOBJECTTYPE = 207;
extern const unsigned int COMMAND_GETRESREF = 208;
extern const unsigned int COMMAND_GETNAMESTRREF = 838;
extern const unsigned int COMMAND_GETTAG = 209;
extern const unsigned int COMMAND_SETTAG = 210;
extern const unsigned int COMMAND_GETOBJECTBYTAG = 211;
extern const unsigned int COMMAND_CREATEPOOL = 213;
extern const unsigned int COMMAND_CREATEOBJECT = 306;
extern const unsigned int COMMAND_CREATEITEMONOBJECT = 212;
extern const unsigned int COMMAND_DESTROYOBJECT = 214;
extern const unsigned int COMMAND_ISDESTROYABLE = 215;
extern const unsigned int COMMAND_SETDESTROYABLE = 216;
extern const unsigned int COMMAND_ISPLOT = 217;
extern const unsigned int COMMAND_SETPLOT = 218;
extern const unsigned int COMMAND_ISIMMORTAL = 219;
extern const unsigned int COMMAND_SETIMMORTAL = 220;
extern const unsigned int COMMAND_GETAILEVEL = 221;
extern const unsigned int COMMAND_SETAILEVEL = 222;
extern const unsigned int COMMAND_GETAREA = 223;
extern const unsigned int COMMAND_GETMODULE = 224;
extern const unsigned int COMMAND_UNREGISTERED_225 = 225;
extern const unsigned int COMMAND_ISITEMIDENTIFIED = 226;
extern const unsigned int COMMAND_SETITEMIDENTIFIED = 227;
extern const unsigned int COMMAND_GETITEMIDENTIFYLOREDIFFICULTY = 228;
extern const unsigned int COMMAND_SETITEMIDENTIFYLOREDIFFICULTY = 229;
extern const unsigned int COMMAND_RESTOREOBJECT = 230;
extern const unsigned int COMMAND_GETCREATURESTEALTHMODE = 231;
extern const unsigned int COMMAND_ISCREATURESKILLSUCCESSFUL = 232;
extern const unsigned int COMMAND_ISCONJURING = 731;
extern const unsigned int COMMAND_SETACTIVE = 140;
extern const unsigned int COMMAND_GETACTIVE = 141;
extern const unsigned int COMMAND_SETAIMLOOPDURATION = 394;
extern const unsigned int COMMAND_SETATTACKDURATION = 353;
extern const unsigned int COMMAND_GETALLOBJECTSINSHAPE = 673;
extern const unsigned int COMMAND_FILTEROBJECTSINSHAPE = 197;
extern const unsigned int COMMAND_GETCREATURESINMELEERING = 205;
extern const unsigned int COMMAND_GETMELEERINGPOSITION = 606;
extern const unsigned int COMMAND_PLAYOVERLAYANIMATION = 196;
extern const unsigned int COMMAND_SETFORCEVISIBLE = 187;
extern const unsigned int COMMAND_FIREPROJECTILE = 193;
extern const unsigned int COMMAND_FIREHOMINGPROJECTILE = 370;
extern const unsigned int COMMAND_SETPROJECTILEIMPACTEVENT = 371;
extern const unsigned int COMMAND_SETINTERACTIVE = 676;
extern const unsigned int COMMAND_GETINTERACTIVE = 677;
extern const unsigned int COMMAND_GETISHUMANOID = 363;
extern const unsigned int COMMAND_SCALEEQUIPPEDITEMS = 386;
extern const unsigned int COMMAND_ISMOVING = 388;
extern const unsigned int COMMAND_UPDATETHREATTABLE = 204;
extern const unsigned int COMMAND_CLEARENEMYTHREAT = 203;
extern const unsigned int COMMAND_CLEARTHREATTABLE = 202;
extern const unsigned int COMMAND_GETTHREATTABLESIZE = 201;
extern const unsigned int COMMAND_GETTHREATENEMY = 200;
extern const unsigned int COMMAND_GETTHREATVALUEBYINDEX = 199;
extern const unsigned int COMMAND_GETTHREATVALUEBYOBJECTID = 198;
extern const unsigned int COMMAND_GETHEALTH = 233;
extern const unsigned int COMMAND_SETHEALTH = 234;
extern const unsigned int COMMAND_GETMAXHEALTH = 235;
extern const unsigned int COMMAND_SETMAXHEALTH = 236;
extern const unsigned int COMMAND_ISDEAD = 237;
extern const unsigned int COMMAND_HASDEATHEFFECT = 326;
extern const unsigned int COMMAND_GETCREATURESTAMINA = 238;
extern const unsigned int COMMAND_SETCREATURESTAMINA = 239;
extern const unsigned int COMMAND_GETCREATUREMAXSTAMINA = 240;
extern const unsigned int COMMAND_SETCREATUREMAXSTAMINA = 241;
extern const unsigned int COMMAND_GETCREATUREMANA = 242;
extern const unsigned int COMMAND_SETCREATUREMANA = 243;
extern const unsigned int COMMAND_GETCREATUREMAXMANA = 244;
extern const unsigned int COMMAND_SETCREATUREMAXMANA = 245;
extern const unsigned int COMMAND_GETCREATUREATTRIBUTE = 248;
extern const unsigned int COMMAND_GETCREATUREPROPERTY = 738;
extern const unsigned int COMMAND_GETCREATUREPROPERTYTYPE = 739;
extern const unsigned int COMMAND_SETCREATUREPROPERTY = 740;
extern const unsigned int COMMAND_UPDATECREATUREPROPERTY = 741;
extern const unsigned int COMMAND_HASSPELL = 249;
extern const unsigned int COMMAND_ADDSPELL = 250;
extern const unsigned int COMMAND_REMOVESPELL = 251;
extern const unsigned int COMMAND_GETHASABILITY = 252;
extern const unsigned int COMMAND_ISABILITYAVAILABLE = 610;
extern const unsigned int COMMAND_GETABILITYCOUNT = 615;
extern const unsigned int COMMAND_GETABILITYLIST = 859;
extern const unsigned int COMMAND_ADDABILITY = 253;
extern const unsigned int COMMAND_REMOVEABILITY = 254;
extern const unsigned int COMMAND_CLEARABILITYLIST = 320;
extern const unsigned int COMMAND_GETCREATURESKILLRANK = 255;
extern const unsigned int COMMAND_SETCREATURESKILLRANK = 256;
extern const unsigned int COMMAND_SETCREATUREXP = 257;
extern const unsigned int COMMAND_GETCREATUREXP = 258;
extern const unsigned int COMMAND_ADDCREATUREXP = 259;
extern const unsigned int COMMAND_REMOVECREATUREXP = 260;
extern const unsigned int COMMAND_GETCREATUREALIGNMENT = 261;
extern const unsigned int COMMAND_SETCREATUREALIGNMENT = 262;
extern const unsigned int COMMAND_GETCREATURERANK = 183;
extern const unsigned int COMMAND_SETCREATURERANK = 766;
extern const unsigned int COMMAND_GETCANDIEPERMANENTLY = 184;
extern const unsigned int COMMAND_GETCOMBATANTTYPE = 763;
extern const unsigned int COMMAND_GETCREATURETREASURECATEGORY = 315;
extern const unsigned int COMMAND_SETCLASSRANK = 325;
extern const unsigned int COMMAND_GETCLASSRANK = 623;
extern const unsigned int COMMAND_CLEARPROPERTIES = 333;
extern const unsigned int COMMAND_SHOWASALLYONMAP = 364;
extern const unsigned int COMMAND_BACKGROUNDDEFAULTSINDEX = 637;
extern const unsigned int COMMAND_GETCREATUREGENDER = 263;
extern const unsigned int COMMAND_SETCREATUREGENDER = 264;
extern const unsigned int COMMAND_GETCREATURESIZE = 265;
extern const unsigned int COMMAND_SETCREATURESIZE = 266;
extern const unsigned int COMMAND_GETCREATURESPEED = 267;
extern const unsigned int COMMAND_SETCREATURESPEED = 268;
extern const unsigned int COMMAND_GETCREATURERACIALTYPE = 269;
extern const unsigned int COMMAND_SETCREATURERACIALTYPE = 270;
extern const unsigned int COMMAND_GETCREATUREAGE = 271;
extern const unsigned int COMMAND_SETCREATUREAGE = 272;
extern const unsigned int COMMAND_SETCREATUREAPPEARANCE = 274;
extern const unsigned int COMMAND_GETNAME = 275;
extern const unsigned int COMMAND_SETNAME = 276;
extern const unsigned int COMMAND_SETLOCNAME = 307;
extern const unsigned int COMMAND_GETRANDOMNAME = 277;
extern const unsigned int COMMAND_GETCREATUREGORELEVEL = 719;
extern const unsigned int COMMAND_SETCREATUREGORELEVEL = 720;
extern const unsigned int COMMAND_GETAPPEARANCETYPE = 150;
extern const unsigned int COMMAND_SETAPPEARANCETYPE = 178;
extern const unsigned int COMMAND_GETITEMHERALDRY = 171;
extern const unsigned int COMMAND_SETITEMHERALDRY = 172;
extern const unsigned int COMMAND_SETCREATUREISGHOST = 643;
extern const unsigned int COMMAND_SETCREATUREISSTATUE = 642;
extern const unsigned int COMMAND_SETCREATURES_TIME_BEFORE_DECAY = 702;
extern const unsigned int COMMAND_SETBODYBAG_DECAY_DELAY = 698;
extern const unsigned int COMMAND_GETAREAPROPERTIES = 278;
extern const unsigned int COMMAND_SETAREAPROPERTIES = 649;
extern const unsigned int COMMAND_UNREGISTERED_279 = 279;
extern const unsigned int COMMAND_GETOBJECTSINAREA = 707;
extern const unsigned int COMMAND_DOAREATRANSITION = 745;
extern const unsigned int COMMAND_LINKAREAMINIMAPS = 357;
extern const unsigned int COMMAND_SETSHAREDCHARAREANAME = 858;
extern const unsigned int COMMAND_GETAREAOFEFFECTCREATOR = 280;
extern const unsigned int COMMAND_GETCLUSTERCENTER = 445;
extern const unsigned int COMMAND_GETAOEFLAGS = 334;
extern const unsigned int COMMAND_SETAOEFLAGS = 335;
extern const unsigned int COMMAND_ISINAOE = 336;
extern const unsigned int COMMAND_GETCREATURESINAOE = 337;
extern const unsigned int COMMAND_GETABILITIESDUETOAOES = 389;
extern const unsigned int COMMAND_SETINDIVIDUALIMPACTAOEEVENT = 845;
extern const unsigned int COMMAND_GETOPENSTATE = 281;
extern const unsigned int COMMAND_ISUSEABLE = 282;
extern const unsigned int COMMAND_SETUSEABLE = 283;
extern const unsigned int COMMAND_ISCONTAINER = 284;
extern const unsigned int COMMAND_SETCONTAINER = 285;
extern const unsigned int COMMAND_GETPLACEABLESTATE = 286;
extern const unsigned int COMMAND_SETPLACEABLESTATE = 287;
extern const unsigned int COMMAND_GETTRANSITIONTARGET = 288;
extern const unsigned int COMMAND_SETTRANSITIONTARGET = 289;
extern const unsigned int COMMAND_ISDOORCOMMANDPOSSIBLE = 290;
extern const unsigned int COMMAND_SETPLACEABLEACTIONRESULT = 151;
extern const unsigned int COMMAND_GETPLACEABLEACTION = 152;
extern const unsigned int COMMAND_GETPLACEABLEBASETYPE = 153;
extern const unsigned int COMMAND_GETPLACEABLEAUTOREMOVEKEY = 154;
extern const unsigned int COMMAND_GETPLACEABLEKEYREQUIRED = 155;
extern const unsigned int COMMAND_GETPLACEABLEKEYTAG = 156;
extern const unsigned int COMMAND_GETPLACEABLEPICKLOCKLEVEL = 157;
extern const unsigned int COMMAND_GETPLACEABLETREASURERANK = 818;
extern const unsigned int COMMAND_GETPLACEABLETREASURECATEGORY = 817;
extern const unsigned int COMMAND_GETPLACEABLEPOPUPTEXT = 356;
extern const unsigned int COMMAND_GETCREATUREBODYBAG = 827;
extern const unsigned int COMMAND_GETITEMVALUE = 291;
extern const unsigned int COMMAND_GETITEMTYPE = 292;
extern const unsigned int COMMAND_GETITEMDEFENSEVALUE = 293;
extern const unsigned int COMMAND_ISWEAPONRANGED = 294;
extern const unsigned int COMMAND_ISITEMDROPPABLE = 295;
extern const unsigned int COMMAND_SETITEMDROPPABLE = 296;
extern const unsigned int COMMAND_ISITEMSTOLEN = 297;
extern const unsigned int COMMAND_SETITEMSTOLEN = 298;
extern const unsigned int COMMAND_GETMAXITEMSTACKSIZE = 299;
extern const unsigned int COMMAND_SETMAXITEMSTACKSIZE = 650;
extern const unsigned int COMMAND_GETITEMSTACKSIZE = 300;
extern const unsigned int COMMAND_SETITEMSTACKSIZE = 301;
extern const unsigned int COMMAND_HASITEMPROPERTY = 302;
extern const unsigned int COMMAND_GETITEMATTACKRATING = 134;
extern const unsigned int COMMAND_GETBASEITEMTYPE = 135;
extern const unsigned int COMMAND_GETITEMMATERIALTYPE = 136;
extern const unsigned int COMMAND_SETITEMMATERIALTYPE = 137;
extern const unsigned int COMMAND_GETITEMMATERIALPROGRESSION = 369;
extern const unsigned int COMMAND_GETITEMSININVENTORY = 180;
extern const unsigned int COMMAND_GETITEMABILITYID = 190;
extern const unsigned int COMMAND_SETITEMABILITYID = 191;
extern const unsigned int COMMAND_GETITEMSTAT = 305;
extern const unsigned int COMMAND_ISITEMSTEALABLE = 641;
extern const unsigned int COMMAND_CANUSEITEM = 812;
extern const unsigned int COMMAND_SETCRREATURECANUSEITEM = 813;
extern const unsigned int COMMAND_SETITEMDAMAGED = 645;
extern const unsigned int COMMAND_GETITEMDAMAGED = 646;
extern const unsigned int COMMAND_GETITEMUNIQUE = 368;
extern const unsigned int COMMAND_GETITEMSUBITEMS = 821;
extern const unsigned int COMMAND_ADDITEMSUBITEM = 822;
extern const unsigned int COMMAND_REMOVEITEMSUBITEM = 823;
extern const unsigned int COMMAND_LOADITEMSFROMTEMPLATE = 340;
extern const unsigned int COMMAND_GETITEMEQUIPSLOT = 358;
extern const unsigned int COMMAND_SETITEMIRREMOVABLE = 375;
extern const unsigned int COMMAND_ISITEMIRREMOVABLE = 376;
extern const unsigned int COMMAND_SETITEMINDESTRUCTIBLE = 377;
extern const unsigned int COMMAND_ISITEMINDESTRUCTIBLE = 378;
extern const unsigned int COMMAND_ADDITEMPROPERTY = 303;
extern const unsigned int COMMAND_REMOVEITEMPROPERTY = 304;
extern const unsigned int COMMAND_GETITEMPROPERTIES = 316;
extern const unsigned int COMMAND_GETITEMPROPERTYPOWER = 784;
extern const unsigned int COMMAND_GETPARTYPOOLLIST = 395;
extern const unsigned int COMMAND_ADDTOPARTY = 396;
extern const unsigned int COMMAND_REMOVEFROMPARTY = 397;
extern const unsigned int COMMAND_GETPARTYSIZE = 398;
extern const unsigned int COMMAND_GETPARTYLIST = 504;
extern const unsigned int COMMAND_GETFOLLOWERSTATE = 399;
extern const unsigned int COMMAND_SETFOLLOWERSTATE = 706;
extern const unsigned int COMMAND_GETFOLLOWERSUBSTATE = 400;
extern const unsigned int COMMAND_SETFOLLOWERSUBSTATE = 144;
extern const unsigned int COMMAND_ISFOLLOWERLOCKED = 146;
extern const unsigned int COMMAND_SETFOLLOWERLOCKED = 147;
extern const unsigned int COMMAND_GETFOLLOWPARTYLEADER = 768;
extern const unsigned int COMMAND_SETFOLLOWPARTYLEADER = 769;
extern const unsigned int COMMAND_ISCONTROLLED = 714;
extern const unsigned int COMMAND_ISFOLLOWER = 129;
extern const unsigned int COMMAND_ADJUSTFOLLOWERAPPROVAL = 324;
extern const unsigned int COMMAND_GETFOLLOWERAPPROVAL = 622;
extern const unsigned int COMMAND_SETFOLLOWERAPPROVALENABLED = 382;
extern const unsigned int COMMAND_SETFOLLOWERAPPROVALDESCRIPTION = 829;
extern const unsigned int COMMAND_GETPARTYLEADER = 624;
extern const unsigned int COMMAND_SETPARTYLEADER = 625;
extern const unsigned int COMMAND_ADDNONPARTYFOLLOWER = 351;
extern const unsigned int COMMAND_REMOVENONPARTYFOLLOWER = 352;
extern const unsigned int COMMAND_GETFOLLOWERWOULDBELOCATION = 728;
extern const unsigned int COMMAND_SETCAMERAZOOM = 849;
extern const unsigned int COMMAND_GETPACKAGE = 317;
extern const unsigned int COMMAND_GETPACKAGEAI = 318;
extern const unsigned int COMMAND_ISPARTYAIENABLED = 787;
extern const unsigned int COMMAND_GETNUMTACTICS = 772;
extern const unsigned int COMMAND_SETNUMTACTICS = 773;
extern const unsigned int COMMAND_ISTACTICENABLED = 774;
extern const unsigned int COMMAND_GETTACTICTARGETTYPE = 775;
extern const unsigned int COMMAND_GETTACTICTARGETOBJECT = 372;
extern const unsigned int COMMAND_GETTACTICCONDITION = 776;
extern const unsigned int COMMAND_GETTACTICCONDITIONOBJECT = 373;
extern const unsigned int COMMAND_GETTACTICCOMMAND = 777;
extern const unsigned int COMMAND_GETTACTICCOMMANDPARAM = 778;
extern const unsigned int COMMAND_GETTACTICCOMMANDITEM = 374;
extern const unsigned int COMMAND_SETTACTICENTRY = 319;
extern const unsigned int COMMAND_GETTACTICPRESETID = 365;
extern const unsigned int COMMAND_SETTACTICPRESETID = 366;
extern const unsigned int COMMAND_ADDTACTICPRESETID = 367;
extern const unsigned int COMMAND_GETITEMINEQUIPSLOT = 401;
extern const unsigned int COMMAND_ADDITEMTOINVENTORY = 402;
extern const unsigned int COMMAND_REMOVEITEMFROMINVENTORY = 403;
extern const unsigned int COMMAND_REMOVEITEMSBYTAG = 379;
extern const unsigned int COMMAND_COUNTITEMSBYTAG = 380;
extern const unsigned int COMMAND_ADDGOLD = 406;
extern const unsigned int COMMAND_REMOVEGOLD = 407;
extern const unsigned int COMMAND_GETGOLD = 408;
extern const unsigned int COMMAND_SETGOLD = 409;
extern const unsigned int COMMAND_OPENINVENTORY = 410;
extern const unsigned int COMMAND_GETITEMPOSSESSEDBY = 675;
extern const unsigned int COMMAND_SWITCHWEAPONSET = 273;
extern const unsigned int COMMAND_GETACTIVEWEAPONSET = 167;
extern const unsigned int COMMAND_EQUIPITEM = 392;
extern const unsigned int COMMAND_UNEQUIPITEM = 393;
extern const unsigned int COMMAND_GETWEAPONSUNSHEATHEDSTATUS = 160;
extern const unsigned int COMMAND_SETCANCHANGEEQUIPMENT = 391;
extern const unsigned int COMMAND_GETMAXINVENTORYSIZE = 404;
extern const unsigned int COMMAND_SETMAXINVENTORYSIZE = 405;
extern const unsigned int COMMAND_STOREPARTYINVENTORY = 345;
extern const unsigned int COMMAND_STOREFOLLOWERINVENTORY = 346;
extern const unsigned int COMMAND_RESTOREPARTYINVENTORY = 347;
extern const unsigned int COMMAND_RESTOREFOLLOWERINVENTORY = 348;
extern const unsigned int COMMAND_MOVEITEM = 349;
extern const unsigned int COMMAND_MOVEALLITEMS = 350;
extern const unsigned int COMMAND_GETTRAPDETECTIONDIFFICULTY = 411;
extern const unsigned int COMMAND_SETTRAPDETECTIONDIFFICULTY = 412;
extern const unsigned int COMMAND_GETTRAPDISARMDIFFICULTY = 413;
extern const unsigned int COMMAND_SETTRAPDISARMDIFFICULTY = 414;
extern const unsigned int COMMAND_ISTRAPDETECTED = 415;
extern const unsigned int COMMAND_SETTRAPDETECTED = 416;
extern const unsigned int COMMAND_ISTRAPDISARMED = 417;
extern const unsigned int COMMAND_SETTRAPDISARMED = 418;
extern const unsigned int COMMAND_ISTRAPPED = 419;
extern const unsigned int COMMAND_SETTRAPPED = 420;
extern const unsigned int COMMAND_ISLOCKED = 421;
extern const unsigned int COMMAND_SETLOCKED = 422;
extern const unsigned int COMMAND_GETUNLOCKDIFFICULTY = 423;
extern const unsigned int COMMAND_SETUNLOCKDIFFICULTY = 424;
extern const unsigned int COMMAND_ISKEYREQUIRED = 425;
extern const unsigned int COMMAND_SETKEYREQUIRED = 426;
extern const unsigned int COMMAND_ISREMOVEKEYAFTERUSE = 427;
extern const unsigned int COMMAND_SETREMOVEKEYAFTERUSE = 428;
extern const unsigned int COMMAND_GETUNLOCKKEYTAG = 429;
extern const unsigned int COMMAND_SETUNLOCKKEYTAG = 430;
extern const unsigned int COMMAND_GETTRAPCREATOR = 431;
extern const unsigned int COMMAND_SETTRAPCREATOR = 432;
extern const unsigned int COMMAND_GETNEARESTOBJECT = 433;
extern const unsigned int COMMAND_GETNEARESTOBJECTTOLOCATION = 434;
extern const unsigned int COMMAND_GETNEARESTOBJECTBYTAG = 435;
extern const unsigned int COMMAND_GETNEARESTOBJECTBYGROUP = 436;
extern const unsigned int COMMAND_GETNEARESTOBJECTBYHOSTILITY = 127;
extern const unsigned int COMMAND_GETSINGLENEARESTOBJECTBYTAG = 360;
extern const unsigned int COMMAND_ISPERCEIVINGHOSTILE = 164;
extern const unsigned int COMMAND_ISPARTYPERCEIVINGHOSTILE = 165;
extern const unsigned int COMMAND_TRIGGERPERCEPTION = 166;
extern const unsigned int COMMAND_GETPERCEIVEDCREATURELIST = 169;
extern const unsigned int COMMAND_ISPERCEIVING = 170;
extern const unsigned int COMMAND_CLEARPERCEPTIONLIST = 446;
extern const unsigned int COMMAND_SPEAKONELINERCONVERSATION = 437;
extern const unsigned int COMMAND_GETPCSPEAKER = 438;
extern const unsigned int COMMAND_GETLASTSPEAKER = 439;
extern const unsigned int COMMAND_BEGINCONVERSATION = 440;
extern const unsigned int COMMAND_SETCUSTOMTOKEN = 441;
extern const unsigned int COMMAND_INCONVERSATION = 442;
extern const unsigned int COMMAND_GETCONVERSATIONENTRYPARAMETER = 443;
extern const unsigned int COMMAND_HASCONVERSATION = 444;
extern const unsigned int COMMAND_DIALOGISAMBIENT = 344;
extern const unsigned int COMMAND_BEGINSLIDESHOW = 632;
extern const unsigned int COMMAND_CLEARAMBIENTDIALOGS = 626;
extern const unsigned int COMMAND_OPENSTORE = 447;
extern const unsigned int COMMAND_STOREGETMONEY = 448;
extern const unsigned int COMMAND_STORESETMONEY = 449;
extern const unsigned int COMMAND_STOREGETMAXBUYPRICE = 450;
extern const unsigned int COMMAND_STORESETMAXBUYPRICE = 451;
extern const unsigned int COMMAND_STOREGETMARKUP = 452;
extern const unsigned int COMMAND_STORESETMARKUP = 453;
extern const unsigned int COMMAND_STOREGETMARKDOWN = 313;
extern const unsigned int COMMAND_STORESETMARKDOWN = 314;
extern const unsigned int COMMAND_OPENITEMUPGRADEGUI = 636;
extern const unsigned int COMMAND_LOCATION = 454;
extern const unsigned int COMMAND_ISLOCATIONVALID = 455;
extern const unsigned int COMMAND_ISLOCATIONSAFE = 456;
extern const unsigned int COMMAND_GETSAFELOCATION = 659;
extern const unsigned int COMMAND_GETLOCATION = 457;
extern const unsigned int COMMAND_SETLOCATION = 458;
extern const unsigned int COMMAND_GETPOSITIONFROMLOCATION = 459;
extern const unsigned int COMMAND_SETLOCATIONPOSITION = 460;
extern const unsigned int COMMAND_GETAREAFROMLOCATION = 461;
extern const unsigned int COMMAND_SETLOCATIONAREA = 462;
extern const unsigned int COMMAND_GETFACINGFROMLOCATION = 463;
extern const unsigned int COMMAND_SETLOCATIONFACING = 658;
extern const unsigned int COMMAND_GETORIENTATIONFROMLOCATION = 464;
extern const unsigned int COMMAND_SETLOCATIONORIENTATION = 465;
extern const unsigned int COMMAND_GETGROUPHOSTILITY = 466;
extern const unsigned int COMMAND_SETGROUPHOSTILITY = 467;
extern const unsigned int COMMAND_ISHOSTILE = 468;
extern const unsigned int COMMAND_GETGROUPID = 469;
extern const unsigned int COMMAND_SETGROUPID = 470;
extern const unsigned int COMMAND_SETREACTIONOVERRIDE = 471;
extern const unsigned int COMMAND_RESETREACTION = 669;
extern const unsigned int COMMAND_SETTEAMID = 806;
extern const unsigned int COMMAND_GETTEAMID = 807;
extern const unsigned int COMMAND_GETTEAM = 808;
extern const unsigned int COMMAND_SENDMESSAGETOPLAYER = 472;
extern const unsigned int COMMAND_SENDMESSAGETOPLAYERBYSTRREF = 473;
extern const unsigned int COMMAND_SENDMESSAGETOGM = 474;
extern const unsigned int COMMAND_SENDFEEDBACKTOPLAYER = 475;
extern const unsigned int COMMAND_SENDFEEDBACKTOPLAYERBYSTRREF = 476;
extern const unsigned int COMMAND_PLAYSOUND = 477;
extern const unsigned int COMMAND_STOPSOUND = 478;
extern const unsigned int COMMAND_PLAYSOUNDSET = 479;
extern const unsigned int COMMAND_SOUNDOBJECTPLAY = 480;
extern const unsigned int COMMAND_SOUNDOBJECTSTOP = 481;
extern const unsigned int COMMAND_SOUND_NOTUSED1 = 482;
extern const unsigned int COMMAND_SOUND_NOTUSED2 = 483;
extern const unsigned int COMMAND_PLAYMUSIC = 484;
extern const unsigned int COMMAND_STOPMUSIC = 485;
extern const unsigned int COMMAND_MUSIC_SETINTENSITY = 486;
extern const unsigned int COMMAND_ACTIVATE_SOUND_BY_TAG = 487;
extern const unsigned int COMMAND_SET_MUSIC_VOLUME_STATE_BY_TAG = 488;
extern const unsigned int COMMAND_SOUND_NOTUSED5 = 489;
extern const unsigned int COMMAND_SOUND_NOTUSED6 = 490;
extern const unsigned int COMMAND_SOUND_NOTUSED7 = 491;
extern const unsigned int COMMAND_SOUND_NOTUSED8 = 492;
extern const unsigned int COMMAND_SOUND_NOTUSED9 = 493;
extern const unsigned int COMMAND_SOUND_NOTUSED10 = 494;
extern const unsigned int COMMAND_SETSOUNDSET = 182;
extern const unsigned int COMMAND_SETTIME = 495;
extern const unsigned int COMMAND_GETTIMEHOUR = 496;
extern const unsigned int COMMAND_GETTIMEMINUTE = 497;
extern const unsigned int COMMAND_GETTIMESECOND = 498;
extern const unsigned int COMMAND_GETTIMEMILLISECOND = 499;
extern const unsigned int COMMAND_GETTIMEPLAYEDSECOND = 830;
extern const unsigned int COMMAND_ISHERO = 500;
extern const unsigned int COMMAND_ISGM = 501;
extern const unsigned int COMMAND_GETHERO = 502;
extern const unsigned int COMMAND_GETCONTROLLED = 168;
extern const unsigned int COMMAND_ISPLAYERVALID = 503;
extern const unsigned int COMMAND_GETPARTY = 83;
extern const unsigned int COMMAND_GETPLAYERPUBLICCDKEY = 505;
extern const unsigned int COMMAND_GETPLAYERIPADDRESS = 506;
extern const unsigned int COMMAND_GETPLAYERNAME = 507;
extern const unsigned int COMMAND_GETSTARTLOCATION = 508;
extern const unsigned int COMMAND_KICKPLAYER = 509;
extern const unsigned int COMMAND_BANPLAYER = 510;
extern const unsigned int COMMAND_UNBANPLAYER = 511;
extern const unsigned int COMMAND_ENDGAME = 512;
extern const unsigned int COMMAND_AUTOSAVE = 513;
extern const unsigned int COMMAND_SAVEGAME = 514;
extern const unsigned int COMMAND_EXPORTCHARACTER = 515;
extern const unsigned int COMMAND_EXPORTALLCHARACTERS = 516;
extern const unsigned int COMMAND_EXPLOREAREA = 517;
extern const unsigned int COMMAND_UNEXPLOREAREA = 518;
extern const unsigned int COMMAND_DISABLEMINIMAP = 519;
extern const unsigned int COMMAND_EXPLOREOBJECTRADIUS = 520;
extern const unsigned int COMMAND_UNEXPLOREOBJECTRADIUS = 521;
extern const unsigned int COMMAND_SAVEGAMEPOSTCAMPAIGN = 832;
extern const unsigned int COMMAND_SETWORLDMAPGUISTATUS = 752;
extern const unsigned int COMMAND_SETWORLDMAPLOCATIONSTATUS = 753;
extern const unsigned int COMMAND_SETWORLDMAPPLAYERLOCATION = 754;
extern const unsigned int COMMAND_SETWORLDMAPPRIMARY = 755;
extern const unsigned int COMMAND_SETWORLDMAPSECONDARY = 756;
extern const unsigned int COMMAND_OPENPRIMARYWORLDMAP = 757;
extern const unsigned int COMMAND_CLOSEPRIMARYWORLDMAP = 387;
extern const unsigned int COMMAND_OPENFADEMAP = 309;
extern const unsigned int COMMAND_REVEALCURRENTMAP = 332;
extern const unsigned int COMMAND_WORLDMAPSTARTTRAVELLING = 696;
extern const unsigned int COMMAND_WORLDMAPCOMPLETERANDOMENCOUNTER = 697;
extern const unsigned int COMMAND_SETWORLDMAPLOCATIONLOCNAME = 600;
extern const unsigned int COMMAND_GETATTACKTARGET = 522;
extern const unsigned int COMMAND_GETSPELLTARGETOBJECT = 523;
extern const unsigned int COMMAND_GETSPELLTARGETLOCATION = 524;
extern const unsigned int COMMAND_SETCOMBATSTATE = 525;
extern const unsigned int COMMAND_GETCOMBATSTATE = 526;
extern const unsigned int COMMAND_SETMODALABILITY = 725;
extern const unsigned int COMMAND_ISMODALABILITYACTIVE = 726;
extern const unsigned int COMMAND_SPAWNBODYBAG = 672;
extern const unsigned int COMMAND_SETATTACKRESULT = 691;
extern const unsigned int COMMAND_SETABILITYRESULT = 715;
extern const unsigned int COMMAND_RETRIEVEATTACKIMPACTDAMAGEEFFECT = 695;
extern const unsigned int COMMAND_GETWEAPONATTACKRATING = 693;
extern const unsigned int COMMAND_GETWEAPONBASEDAMAGE = 699;
extern const unsigned int COMMAND_GETCREATURESTRENGTHMODIFIER = 700;
extern const unsigned int COMMAND_GETWEAPONSTRENGTHMODIFIER = 701;
extern const unsigned int COMMAND_GETWEAPONARMOURPENETRATION = 703;
extern const unsigned int COMMAND_ENABLEWEAPONTRAIL = 185;
extern const unsigned int COMMAND_SETCOOLDOWN = 194;
extern const unsigned int COMMAND_GETREMAININGCOOLDOWN = 195;
extern const unsigned int COMMAND_GETCONDITIONEDABILITIES = 816;
extern const unsigned int COMMAND_CANUSECONDITIONEDABILITY = 819;
extern const unsigned int COMMAND_GETWEAPONSTYLE = 354;
extern const unsigned int COMMAND_GETGAMEMODE = 529;
extern const unsigned int COMMAND_SETGAMEMODE = 530;
extern const unsigned int COMMAND_SHOWSTARTMENU = 362;
extern const unsigned int COMMAND_TOGGLEGAMEPAUSE = 188;
extern const unsigned int COMMAND_GETAUTOPAUSECOMBATSTATUS = 189;
extern const unsigned int COMMAND_COMMAND = 531;
extern const unsigned int COMMAND_ISCOMMANDVALID = 532;
extern const unsigned int COMMAND_ADDCOMMAND = 533;
extern const unsigned int COMMAND_ISCOMMANDPLAYERISSUED = 628;
extern const unsigned int COMMAND_REMOVECOMMANDBYINDEX = 534;
extern const unsigned int COMMAND_REMOVECOMMAND = 535;
extern const unsigned int COMMAND_INSERTCOMMAND = 537;
extern const unsigned int COMMAND_CLEARALLCOMMANDS = 538;
extern const unsigned int COMMAND_GETPREVIOUSCOMMAND = 20;
extern const unsigned int COMMAND_GETCURRENTCOMMAND = 539;
extern const unsigned int COMMAND_CLEARCURRENTCOMMAND = 540;
extern const unsigned int COMMAND_GETCOMMANDBYINDEX = 536;
extern const unsigned int COMMAND_GETCOMMANDTYPE = 541;
extern const unsigned int COMMAND_SETCOMMANDTYPE = 542;
extern const unsigned int COMMAND_GETCOMMANDPRIORITY = 730;
extern const unsigned int COMMAND_GETCOMMANDID = 543;
extern const unsigned int COMMAND_GETCOMMANDINT = 544;
extern const unsigned int COMMAND_SETCOMMANDINT = 545;
extern const unsigned int COMMAND_GETCOMMANDFLOAT = 546;
extern const unsigned int COMMAND_SETCOMMANDFLOAT = 547;
extern const unsigned int COMMAND_GETCOMMANDBOOL = 548;
extern const unsigned int COMMAND_SETCOMMANDBOOL = 549;
extern const unsigned int COMMAND_GETCOMMANDOBJECT = 550;
extern const unsigned int COMMAND_SETCOMMANDOBJECT = 551;
extern const unsigned int COMMAND_GETCOMMANDSTRING = 552;
extern const unsigned int COMMAND_SETCOMMANDSTRING = 553;
extern const unsigned int COMMAND_GETCOMMANDVECTOR = 554;
extern const unsigned int COMMAND_SETCOMMANDVECTOR = 555;
extern const unsigned int COMMAND_COMMANDRANDOMWALK = 558;
extern const unsigned int COMMAND_COMMANDMOVETOLOCATION = 559;
extern const unsigned int COMMAND_COMMANDMOVETOMULTILOCATIONS = 644;
extern const unsigned int COMMAND_COMMANDMOVETOOBJECT = 560;
extern const unsigned int COMMAND_COMMANDMOVEAWAYFROMOBJECT = 561;
extern const unsigned int COMMAND_COMMANDFLY = 811;
extern const unsigned int COMMAND_COMMANDEQUIPITEM = 562;
extern const unsigned int COMMAND_COMMANDUNEQUIPITEM = 563;
extern const unsigned int COMMAND_COMMANDPICKUPITEM = 564;
extern const unsigned int COMMAND_COMMANDPUTDOWNITEM = 565;
extern const unsigned int COMMAND_COMMANDSHEATHEWEAPONS = 158;
extern const unsigned int COMMAND_COMMANDUNSHEATHEWEAPONS = 159;
extern const unsigned int COMMAND_COMMANDSWITCHWEAPONSET = 162;
extern const unsigned int COMMAND_COMMANDATTACK = 566;
extern const unsigned int COMMAND_COMMANDSPEAKSTRING = 567;
extern const unsigned int COMMAND_COMMANDSPEAKSTRINGBYSTRREF = 568;
extern const unsigned int COMMAND_COMMANDPLAYANIMATION = 569;
extern const unsigned int COMMAND_COMMANDOPENDOOR = 570;
extern const unsigned int COMMAND_COMMANDCLOSEDOOR = 571;
extern const unsigned int COMMAND_COMMANDUNLOCK = 572;
extern const unsigned int COMMAND_COMMANDLOCK = 573;
extern const unsigned int COMMAND_COMMANDCASTSPELLATOBJECT = 574;
extern const unsigned int COMMAND_COMMANDCASTSPELLATLOCATION = 575;
extern const unsigned int COMMAND_COMMANDGIVEITEM = 576;
extern const unsigned int COMMAND_COMMANDTAKEITEM = 577;
extern const unsigned int COMMAND_COMMANDWAIT = 578;
extern const unsigned int COMMAND_COMMANDSTARTCONVERSATION = 579;
extern const unsigned int COMMAND_COMMANDJUMPTOOBJECT = 580;
extern const unsigned int COMMAND_COMMANDJUMPTOLOCATION = 581;
extern const unsigned int COMMAND_COMMANDUSEABILITY = 582;
extern const unsigned int COMMAND_COMMANDUSESKILL = 583;
extern const unsigned int COMMAND_COMMANDUSEITEM = 584;
extern const unsigned int COMMAND_COMMANDDOFUNCTION = 585;
extern const unsigned int COMMAND_COMMANDUSEOBJECT = 586;
extern const unsigned int COMMAND_COMMANDMOVEAWAYFROMLOCATION = 588;
extern const unsigned int COMMAND_COMMANDFORCEMOVETOLOCATION = 589;
extern const unsigned int COMMAND_COMMANDFORCEMOVETOOBJECT = 590;
extern const unsigned int COMMAND_COMMANDFORCEFOLLOWOBJECT = 591;
extern const unsigned int COMMAND_COMMANDEXAMINE = 592;
extern const unsigned int COMMAND_SETCOMMANDRESULT = 716;
extern const unsigned int COMMAND_COMMANDDOEVENT = 721;
extern const unsigned int COMMAND_GETCOMMANDQUEUESIZE = 724;
extern const unsigned int COMMAND_COMMANDDEATHBLOW = 246;
extern const unsigned int COMMAND_COMMANDTURN = 327;
extern const unsigned int COMMAND_SETROAMLOCATION = 824;
extern const unsigned int COMMAND_SETROAMRADIUS = 825;
extern const unsigned int COMMAND_GETROAMLOCATION = 826;
extern const unsigned int COMMAND_INTERACTWITHOBJECT = 587;
extern const unsigned int COMMAND_EFFECT = 19;
extern const unsigned int COMMAND_GETEFFECTVALID = 595;
extern const unsigned int COMMAND_APPLYEFFECTATLOCATION = 596;
extern const unsigned int COMMAND_APPLYEFFECTONOBJECT = 597;
extern const unsigned int COMMAND_APPLYEFFECTONPARTY = 148;
extern const unsigned int COMMAND_REMOVEEFFECT = 598;
extern const unsigned int COMMAND_REMOVEEFFECTSBYCREATOR = 139;
extern const unsigned int COMMAND_REMOVEEFFECTSBYPARAMETERS = 593;
extern const unsigned int COMMAND_REMOVEALLEFFECTS = 594;
extern const unsigned int COMMAND_GETEFFECTTYPE = 604;
extern const unsigned int COMMAND_GETEFFECTDURATIONTYPE = 608;
extern const unsigned int COMMAND_GETEFFECTCREATOR = 612;
extern const unsigned int COMMAND_SETEFFECTCREATOR = 613;
extern const unsigned int COMMAND_GETEFFECTID = 614;
extern const unsigned int COMMAND_GETEFFECTFLAGS = 605;
extern const unsigned int COMMAND_GETEFFECTANIMATION = 607;
extern const unsigned int COMMAND_SETEFFECTFLAGS = 609;
extern const unsigned int COMMAND_SETEFFECTANIMATION = 611;
extern const unsigned int COMMAND_GETEFFECTABILITYID = 620;
extern const unsigned int COMMAND_SETEFFECTABILITYID = 621;
extern const unsigned int COMMAND_GETCURRENTEFFECT = 681;
extern const unsigned int COMMAND_SETISCURRENTEFFECTVALID = 682;
extern const unsigned int COMMAND_GETEFFECTINTEGER = 683;
extern const unsigned int COMMAND_SETEFFECTINTEGER = 684;
extern const unsigned int COMMAND_GETEFFECTFLOAT = 685;
extern const unsigned int COMMAND_SETEFFECTFLOAT = 686;
extern const unsigned int COMMAND_GETEFFECTOBJECT = 687;
extern const unsigned int COMMAND_SETEFFECTOBJECT = 688;
extern const unsigned int COMMAND_GETEFFECTSTRING = 689;
extern const unsigned int COMMAND_SETEFFECTSTRING = 690;
extern const unsigned int COMMAND_GETEFFECTS = 712;
extern const unsigned int COMMAND_GETHASEFFECT = 177;
extern const unsigned int COMMAND_GETEFFECTSBYCREATOR = 713;
extern const unsigned int COMMAND_GETVISUALEFFECTLOCATION = 186;
extern const unsigned int COMMAND_GETEFFECTSFLAGS = 192;
extern const unsigned int COMMAND_SETEFFECTENGINEINTEGER = 655;
extern const unsigned int COMMAND_SETEFFECTENGINEFLOAT = 761;
extern const unsigned int COMMAND_SETEFFECTENGINEOBJECT = 762;
extern const unsigned int COMMAND_SETEFFECTENGINEVECTOR = 727;
extern const unsigned int COMMAND_EFFECTAREAOFEFFECT = 634;
extern const unsigned int COMMAND_EFFECTVISUALEFFECT = 635;
extern const unsigned int COMMAND_ADDITEMVFX = 780;
extern const unsigned int COMMAND_GETITEMVFXS = 781;
extern const unsigned int COMMAND_REMOVEITEMVFX = 782;
extern const unsigned int COMMAND_REMOVEALLITEMVFXS = 783;
extern const unsigned int COMMAND_EFFECTDAMAGE = 833;
extern const unsigned int COMMAND_EFFECTIMPACT = 834;
extern const unsigned int COMMAND_EFFECTMODIFYPROPERTY = 835;
extern const unsigned int COMMAND_SETPHYSICSCONTROLLER = 839;
extern const unsigned int COMMAND_EFFECTMODIFYPROPERTYHOSTILE = 847;
extern const unsigned int COMMAND_APPLYEFFECTMODIFYPROPERTY = 854;
extern const unsigned int COMMAND_REMOVEEFFECTMODIFYPROPERTY = 855;
extern const unsigned int COMMAND_LOADCUTSCENE = 647;
extern const unsigned int COMMAND_PLAYCUTSCENE = 648;
extern const unsigned int COMMAND_PLAYMOVIE = 173;
extern const unsigned int COMMAND_SETMAPPINSTATE = 652;
extern const unsigned int COMMAND_GETMAPPINSTATE = 653;
extern const unsigned int COMMAND_GETPARTYPLOTFLAG = 660;
extern const unsigned int COMMAND_SETPARTYPLOTFLAG = 661;
extern const unsigned int COMMAND_GETPARTYPLOTVAR = 662;
extern const unsigned int COMMAND_SETPARTYPLOTVAR = 663;
extern const unsigned int COMMAND_GETPLOTRESREF = 742;
extern const unsigned int COMMAND_GETPLOTGUID = 853;
extern const unsigned int COMMAND_GETPLOTFLAGNAME = 743;
extern const unsigned int COMMAND_GETPLOTREWARDID = 181;
extern const unsigned int COMMAND_SETSTORYPLOT = 750;
extern const unsigned int COMMAND_SETPLOTGIVER = 751;
extern const unsigned int COMMAND_SHOWDEATHSCREEN = 771;
extern const unsigned int COMMAND_SETDEATHHINT = 321;
extern const unsigned int COMMAND_SETLOADHINT = 322;
extern const unsigned int COMMAND_SETLOADIMAGE = 361;
extern const unsigned int COMMAND_SETCONTROLLABLE = 814;
extern const unsigned int COMMAND_SETPRIMARYCONTROLLED = 815;
extern const unsigned int COMMAND_GETPLOTSUMMARY = 381;
extern const unsigned int COMMAND_CLOSEQUESTGROUP = 846;
extern const unsigned int COMMAND_REMOVEQUEST = 850;
extern const unsigned int COMMAND_GETPLOTENTRY2DA = 664;
extern const unsigned int COMMAND_GETPLOTNAME = 665;
extern const unsigned int COMMAND_GETPLOTPRIORITY = 666;
extern const unsigned int COMMAND_GETARRAYSIZE = 708;
extern const unsigned int COMMAND_UNREGISTERED_709 = 709;
extern const unsigned int COMMAND_UNREGISTERED_710 = 710;
extern const unsigned int COMMAND_UNREGISTERED_711 = 711;
extern const unsigned int COMMAND_DISPLAYPORTRAITMESSAGE = 770;
extern const unsigned int COMMAND_DISPLAYFLOATYMESSAGE = 744;
extern const unsigned int COMMAND_SIGNALDAMAGE = 359;
extern const unsigned int COMMAND_STARTCHARGEN = 746;
extern const unsigned int COMMAND_PRELOADCHARGEN = 390;
extern const unsigned int COMMAND_DISPLAYSTATUSMESSAGE = 747;
extern const unsigned int COMMAND_SETQUICKSLOT = 748;
extern const unsigned int COMMAND_GETQUICKSLOT = 330;
extern const unsigned int COMMAND_SETQUICKSLOTBAR = 328;
extern const unsigned int COMMAND_LOCKQUICKSLOTBAR = 329;
extern const unsigned int COMMAND_SHOWFLOATYICON = 749;
extern const unsigned int COMMAND_GETCANLEVELUP = 633;
extern const unsigned int COMMAND_SETCANLEVELUP = 760;
extern const unsigned int COMMAND_GETAUTOLEVELUP = 384;
extern const unsigned int COMMAND_SETAUTOLEVELUP = 385;
extern const unsigned int COMMAND_GETMAXLEVEL = 840;
extern const unsigned int COMMAND_OPENCHANTERSGUI = 779;
extern const unsigned int COMMAND_SHOWGENERALSCOREBOARDGUI = 788;
extern const unsigned int COMMAND_SHOWCHAMPIONSHIPSCOREBOARDGUI = 789;
extern const unsigned int COMMAND_SHOWTOURNAMENTSCOREBOARDGUI = 790;
extern const unsigned int COMMAND_ADDGENERALSCOREBOARDENTRY = 791;
extern const unsigned int COMMAND_SETCHAMPIONSHIPSCOREBOARDENTRY = 792;
extern const unsigned int COMMAND_SETTOURNAMENTSCOREBOARDENTRY = 793;
extern const unsigned int COMMAND_SHOWPARTYPICKERGUI = 794;
extern const unsigned int COMMAND_SETPARTYPICKERGUISTATUS = 311;
extern const unsigned int COMMAND_GETPARTYPICKERGUISTATUS = 312;
extern const unsigned int COMMAND_SHOWTUTORIAL = 310;
extern const unsigned int COMMAND_SETTRAININGMODE = 842;
extern const unsigned int COMMAND_BEGINTRAININGSTEP = 843;
extern const unsigned int COMMAND_SHOWPOPUP = 323;
extern const unsigned int COMMAND_SHOWCRAFTINGGUI = 355;
extern const unsigned int COMMAND_SHOWSPECUNLOCKEDNOTIFICATION = 722;
extern const unsigned int COMMAND_SHOWAREAUNLOCKEDNOTIFICATION = 723;
extern const unsigned int COMMAND_SETGAMECOMPLETIONPERCENTAGE = 844;
extern const unsigned int COMMAND_HIGHLIGHTGUIELEMENT = 848;
extern const unsigned int COMMAND_REQUESTTARGET = 860;
extern const unsigned int COMMAND_SETATMOSPHERE = 800;
extern const unsigned int COMMAND_SETATMOSPHERE_RGB = 801;
extern const unsigned int COMMAND_RESETATMOSPHERE = 802;
extern const unsigned int COMMAND_FB_SETEFFECTRESOURCE = 803;
extern const unsigned int COMMAND_FB_SETEFFECTENABLED = 804;
extern const unsigned int COMMAND_SETLOOKATENABLED = 805;
extern const unsigned int COMMAND_SETSTEALTHENABLED = 758;
extern const unsigned int COMMAND_GETSTEALTHENABLED = 759;
extern const unsigned int COMMAND_READINIENTRY = 809;
extern const unsigned int COMMAND_GETPLATFORM = 694;
extern const unsigned int COMMAND_SETCHEATUSEDFLAG = 627;
extern const unsigned int COMMAND_SHOWALLCODEXENTRIES = 619;
extern const unsigned int COMMAND_ISPACKAGELOADED = 862;
extern const unsigned int COMMAND_SETCREATURECANBETRACKED = 764;
extern const unsigned int COMMAND_GETCREATURECANBETRACKED = 765;
extern const unsigned int COMMAND_SETPLOTACTIONSET = 810;
extern const unsigned int COMMAND_SETPLOTACTIONSENABLED = 795;
extern const unsigned int COMMAND_SETPLOTACTIONSTATE = 796;
extern const unsigned int COMMAND_GETPLOTACTIONSTATE = 797;
extern const unsigned int COMMAND_SETPLOTACTIONCOUNT = 798;
extern const unsigned int COMMAND_GETPLOTACTIONCOUNT = 799;
extern const unsigned int COMMAND_SETPLOTACTIONCOOLDOWN = 861;
extern const unsigned int COMMAND_DEBUGSENDRAWINPUTEVENT = 338;
extern const unsigned int COMMAND_DEBUGSETCURSORPOSITION = 339;
extern const unsigned int COMMAND_GETAUTOLEVELFOLLOWERS = 341;
extern const unsigned int COMMAND_GETSHOWSPECIALMOVEFLOATIES = 601;
extern const unsigned int COMMAND_INITHEARTBEAT = 342;
extern const unsigned int COMMAND_ENDHEARTBEAT = 343;
extern const unsigned int COMMAND_UNLOCKACHIEVEMENT = 638;
extern const unsigned int COMMAND_UNLOCKACHIEVEMENTBYID = 616;
extern const unsigned int COMMAND_GETHASACHIEVEMENT = 629;
extern const unsigned int COMMAND_GETHASACHIEVEMENTBYID = 603;
extern const unsigned int COMMAND_GETACHIEVEMENTCOUNT = 618;
extern const unsigned int COMMAND_INCREMENTACHIEVEMENTCOUNT = 617;
extern const unsigned int COMMAND_UPDATESTAT = 639;
extern const unsigned int COMMAND_GETSTAT = 640;
extern const unsigned int COMMAND_SENDTELEMTRY = 630;
extern const unsigned int COMMAND_UPLOADSCREENSHOT = 631;
extern const unsigned int COMMAND_LOGSTORYEVENT = 837;
extern const unsigned int COMMAND_GETPRCENABLED = 828;
extern const unsigned int COMMAND_BUYDOWNLOAD = 831;
extern const unsigned int COMMAND_ISPRCAVAILABLE = 836;
extern const unsigned int COMMAND_OPENJOURNALPRCTAB = 852;
extern const unsigned int COMMAND_ISPRC = 857;
extern const unsigned int NUM_COMMANDS = 863;

Messages::ClassInfo AutoLevelUpMessage::s_classInfo = {-1, 0};

int AutoLevelUpMessage::GetType::s_guard;

Messages::ClassInfo OpenStoreMessage::s_classInfo = {-1, 0};

unsigned int OpenStoreMessage::GetType::s_guard;

void operator delete(void *p) throw();

class CNetLayer;

extern CClientExoApp *g_clientExoApp;

CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static __forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

__forceinline ECBase::ECString LookupText(int id)
{
    ECBase::ECString tmp;
    g_tlkTable->tlkFlag = DAT_00AF1110;
    g_tlkTable->GetString(id, static_cast<ECBase::ECString *>(&tmp), 0);
    return tmp;
}

extern "C" unsigned long __stdcall GetTickCount();

#pragma intrinsic(_ReadWriteBarrier)
#undef GetObject
#undef FindResource
#define Refresh()                                                                                                      \
    Refresh();                                                                                                         \
    void *FindResource(void *name)
#undef Refresh
#define LoadEnvironmentTables()                                                                                        \
    LoadEnvironmentTables();                                                                                           \
    void *FindTableByName(void *name)
#undef LoadEnvironmentTables

namespace ScriptType = Scripting::ScriptType;

namespace VMError = Scripting::VMError;

template <class T> static __forceinline ScriptVariableTable *GetVariables(T *object, ScriptVariableTable T::*member)
{
    return &(object->*member);
}

namespace
{
// Handler IDs from the CVirtualMachineCommands dispatch table.
enum ServerCommandId
{
    kGetArea = 0xdf,
    kGetAttackTarget = 0x20a,
    kUnlockAchievementById = 0x268,
    kUnlockAchievement = 0x27e,
    kSetEffectInteger = 0x2ac,
    kSetEffectFloat = 0x2ae,
    kSetEffectObject = 0x2b0,
    kSetEffectString = 0x2b2,
};

} // namespace

extern "C" void _ReadWriteBarrier(void);

struct __declspec(align(16)) VecAligned
{
    float x;
    float y;
    float z;
    float w;
};

struct PowArgs
{
    float first;
    float second;
};

__declspec(align(16)) struct Vec3f
{
    float x;
    float y;
    float z;
};

int _ftol2_sse();

struct ECObject
{
    char pad0[0x20];
    int areaId;
};

void ForScript_PreloadCharGen();

extern Renderer::FrameBufferEffects *g_currentFrameBufferEffects;

extern CRules *g_rules;

extern const bool DAT_00AF1111;

static __forceinline void SetTlkFlagAndGet(CTlkTable *t, unsigned char flag, int id, ECBase::ECString *out)
{
    t->tlkFlag = flag;
    t->GetString(id, out, 0);
}

extern CClientOptions *g_ClientOptions;

class CCObject;

void __cdecl SetFacing(CCObject *param_1, Vector3 *param_2);

struct __declspec(align(16)) Vec3
{
    float x;
    float y;
    float z;
};

extern const float g_lineOfSightEyeHeight;

Messages::ClassInfo ShowPartyPickerMessage::s_classInfo = {-1, 0};

unsigned int ShowPartyPickerMessage::GetType::s_guard;

#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#undef LOCSTRING_ASSIGN

template __declspec(noinline) void std::vector<int>::push_back(const int &value);

extern const int DAT_00B5940C;

extern const unsigned char DAT_00B593FC;

extern const unsigned char DAT_00B59400;

extern const unsigned char DAT_00B59403;

extern const int g_invalidTeamId;

__forceinline ScriptVariableTable *TableAt(int base, int offset)
{
    return (ScriptVariableTable *)(base + offset);
}

static __forceinline ResRef CopyResRef(const void *p)
{
    return *static_cast<const ResRef *>(p);
}

void __cdecl SetFacing(CCObject *object, Vector3 *facing);

extern const bool DAT_00B59409;

extern int g_timeBeforeDecay;

extern unsigned int g_inventoryFlags;

#pragma intrinsic(_WriteBarrier)

bool __cdecl IsObjectNearCameraFocus(CCObject *obj);

unsigned char __cdecl IsObjectOnScreen(CCObject *object, const Math::Vector4f *offset, int marginX, int marginY);

int __stdcall GetCreatureProperty(float *value);

class InventoryFlagsGuard
{
  public:
    __forceinline InventoryFlagsGuard(unsigned int bits) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= bits;
    }
    __forceinline ~InventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }

  private:
    unsigned int saved;
};

static __forceinline unsigned int ReadObjectId(const volatile int &id)
{
    return id;
}

static __forceinline bool TryGetObjectProperty(CCObject *obj, int propertyId, int &result)
{
    switch (propertyId)
    {
    case 0x8d:
        result = (unsigned char)static_cast<SEffectsHolder *>(obj)->IsActive() != 0;
        return true;
    case 0xc0:
        result = obj->GetEffectsFlags();
        return true;
    case 0x2a5:
        result = obj->interactive != 0;
        return true;
    }
    return false;
}

static __forceinline bool TryGetCreatureProperty(CCCreature *creature, int propertyId, const int &first,
                                                 const int &second, int &result)
{
    if (creature == 0)
        return false;
    switch (propertyId)
    {
    case 0xa0:
        if (creature->combatData)
            result = creature->combatData->WeaponsDrawn();
        return true;
    case 0xa4:
        result = creature->IsPerceivingHostiles();
        return true;
    case 0xa5: {
        CCParty *party = creature->GetParty();
        if (party)
            result = party->IsPerceivingHostiles();
        return true;
    }
    case 0x146:
        result = creature->HasTopDeathEffect(first > 0);
        return true;
    case 0x162:
        result = creature->GetWeaponStyle();
        return true;
    case 0x267: {
        CCCreatureStats *stats = (CCCreatureStats *)creature->stats.Get();
        result = stats->CountAbilities(first, second);
        return true;
    }
    case 0x2f7:
        result = creature->stealthMode;
        return true;
    case 0x2fd:
        result = creature->trackable;
        return true;
    }

    return false;
}

extern ECBase::ECString g_partyPickerName;

static __forceinline void ReplaceEffectResourceSuffix(ECBase::ECString &resource, const ECBase::ECString &suffix,
                                                      const ECBase::ECString &replacement)
{
    resource.ReplaceFirst(const_cast<ECBase::ECString *>(&suffix), const_cast<ECBase::ECString *>(&replacement), 0);
}

static __forceinline const ECBase::ECString &NamedCreatureTag(const ECBase::ECString &tag)
{
    return tag;
}

static __forceinline float ReadManaOrStaminaCurrent(CreatureProperties &properties)
{
    if (properties.InlineSize() > 8)
    {
        CreatureProperty **slot;
        if (8 < properties.size())
        {
            if (properties.size() <= 8)
                _invalid_parameter_noinfo();
            slot = properties.RawFirst() + 8;
        }
        else
        {
            slot = &ECBase::ECDynArray<CreatureProperty *>::s_default;
        }
        if (*slot != 0)
            return (*properties.GetProperty(8))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline float ReadManaOrStaminaTotal(CreatureProperties &properties)
{
    if (properties.InlineSize() > 8)
    {
        CreatureProperty **slot;
        if (8 < properties.size())
        {
            if (properties.size() <= 8)
                _invalid_parameter_noinfo();
            slot = properties.RawFirst() + 8;
        }
        else
        {
            slot = &ECBase::ECDynArray<CreatureProperty *>::s_default;
        }
        if (*slot != 0)
            return (*properties.GetProperty(8))->GetTotal();
    }
    return 0.0f;
}

extern ECBase::ECString g_emptyString;

namespace ECResMan
{
bool IsValidResourceName(const ECBase::ECString &name, bool strictSingleDot);

}

namespace Items
{
unsigned int MaskToSlot(unsigned int mask);

}

static __forceinline Messages::MessageReceiver *GuiSystemOf(CClientExoApp *app)
{
    return app->guiSystem;
}

// Save schema templates destroy the field array inline and call the vector
// cleanup out of line.

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

extern const double DAT_00ADE210;

static __forceinline void AddSaveField(Gff4::Template *saveTemplate, unsigned int id)
{
    saveTemplate->AddField(id, Gff4::FieldType(0xa000ffff));
}

// The out-of-line element accessor (ECDynArray<CreatureProperty*>::At
// 0x00642E20), dereferenced.
static __forceinline CreatureProperty *PropertyAt(ECBase::ECDynArray<CreatureProperty *> &properties,
                                                  unsigned int index)
{
    return *static_cast<CreatureProperty **>(properties.At(index));
}

static __forceinline int StackPushString(const ECBase::ECString &s)
{
    return g_pVirtualMachine->StackPushString(const_cast<ECBase::ECString *>(&s));
}

static __forceinline const Vector3 *AsConstVector3(const Math::Vector4f *v)
{
    return reinterpret_cast<const Vector3 *>(v);
}

extern Renderer::FrameBufferEffects *g_currentFrameBufferEffects;

extern Eclipse::IGraphicsInternal *g_graphics;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

namespace
{
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

} // namespace

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void *object);

}

extern LodManager g_lodManager;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

bool IsLogSuppressed();

void *operator new(unsigned int size);

void operator delete(void *p);

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

template <class T> __forceinline void DeleteAndClear(T *&ptr)
{
    if (ptr)
    {
        delete ptr;
        ptr = 0;
    }
}

template <>
inline __declspec(noinline) std::vector<int>::iterator std::vector<int>::insert(std::vector<int>::iterator _Where,
                                                                                const int &_Val)
{
    size_type _Off = size() == 0 ? 0 : _Where - begin();
    const int saved = _Val;
    insert(_Where, (size_type)1, saved);
    return (begin() + _Off);
}

__forceinline int MaxInt(int a, int b)
{
    return a < b ? b : a;
}

// The exe inlines the release (PreloadCifResources 0x00602780).
inline Resources::~Resources()
{
    Release();
}

void __cdecl _invalid_parameter_noinfo();

extern const unsigned char DAT_00B593FA;

extern const unsigned char DAT_00B59402;

extern const unsigned int DAT_00AF0468;

template <class T> static __forceinline T &DynArrayGetNoCheck(ECBase::ECDynArray<T> &arr, unsigned int i)
{
    if (i < arr.InlineSize())
    {
        _ReadWriteBarrier();
        return *(T *)(i * sizeof(T) + (char *)arr.RawFirstRef());
    }
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> static __forceinline bool DynArrayIsValid(const ECBase::ECDynArray<T> &arr, unsigned int i)
{
    return arr.RawFirst() != 0 && i < arr.InlineSize();
}

template <class T> static __forceinline unsigned VolatileDynSize(volatile ECBase::ECDynArray<T> *arr)
{
    ECBase::ECDynArray<T> *nc = const_cast<ECBase::ECDynArray<T> *>(arr);
    T *p = *static_cast<T *volatile *>(&nc->RawFirstRef());
    return p ? (unsigned)(*static_cast<T *volatile *>(&nc->RawLastRef()) - p) : 0;
}

template <class T> static __forceinline T &VolatileDynAt(volatile ECBase::ECDynArray<T> *arr, unsigned index)
{
    if (index < VolatileDynSize(arr))
        return const_cast<ECBase::ECDynArray<T> *>(arr)->RawFirst()[index];
    return ECBase::ECDynArray<T>::s_default;
}

struct SmallImage
{
    unsigned char *data;
    unsigned size;
    SmallImage(void *d, unsigned s) : data((unsigned char *)d), size(s)
    {
    }
};

Messages::ClassInfo GUI::InvokeCallbackMessage::s_classInfo = {-1, 0};

static __forceinline ScriptVariableTable *GetVariables(CCObject *object, ScriptVariableTable CCObject::*member)
{
    return &(object->*member);
}

// The inline message lifetime in this command tears down the Message base
// directly.
class CraftingMessageScope;

inline void *operator new(size_t, CraftingMessageScope *storage) throw()
{
    return storage;
}

class CraftingMessageScope
{
  public:
    __forceinline ShowCraftingGUIMessage *get()
    {
        return reinterpret_cast<ShowCraftingGUIMessage *>(storage);
    }

    __forceinline CraftingMessageScope(const int &value)
    {
        int requestedMode = value;
        ShowCraftingGUIMessage *message = new (this) ShowCraftingGUIMessage;
        message->craftingSkillId = requestedMode;
    }

    ~CraftingMessageScope()
    {
        static_cast<Messages::Message *>(get())->Message::~Message();
    }

  private:
    unsigned int storage[sizeof(ShowCraftingGUIMessage) / sizeof(unsigned int)];
};

static __forceinline unsigned int FirstObjectId(ECBase::ECDynArray<unsigned int> &objects) throw()
{
    return *static_cast<unsigned int *>(objects.At(0));
}

static __forceinline void AddSaveField(Gff4::Template &schema, unsigned int id, unsigned int value)
{
    schema.AddField(id, value);
}

static __forceinline Vector3 *AsVector3(Math::Vector4f *v)
{
    return reinterpret_cast<Vector3 *>(v);
}

struct RawScriptVariableKey
{
    unsigned storage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    __forceinline ScriptVariableKey &ref()
    {
        return *reinterpret_cast<ScriptVariableKey *>(storage);
    }
};

// By-value 16-byte position helper: the argument copies decide the load order.
struct PositionCopy
{
    float x, y, z, w;
    __forceinline PositionCopy()
    {
    }
    __forceinline PositionCopy(const PositionCopy &v)
    {
        *(__m128 *)this = *(__m128 *)&v;
    }
};

__forceinline PositionCopy Subtract(PositionCopy b, PositionCopy a)
{
    __declspec(align(16)) PositionCopy d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&b, *(__m128 *)&a);
    return d;
}

static __forceinline ScriptVariableTable *GetVariables(int object, ScriptVariableTable CCArea::*member)
{
    return &(reinterpret_cast<CCArea *>(object)->*member);
}

static __forceinline ScriptVariableTable *GetVariables(int object, ScriptVariableTable CCModule::*member)
{
    return &(reinterpret_cast<CCModule *>(object)->*member);
}

struct __declspec(align(16)) VectorStorage
{
    Vector3f value;
    VectorStorage()
    {
    }
    __forceinline VectorStorage &operator=(const VectorStorage &other)
    {
        *(__m128 *)this = *(__m128 *)&other;
        return *this;
    }
};

CVirtualMachine *g_pVirtualMachine;

inline unsigned int &RuneSlot(ECBase::ECDynArray<unsigned int> &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return a.s_default;
}

__forceinline bool ContainsRune(ECBase::ECDynArray<unsigned int> *a, unsigned int count, unsigned int i)
{
    for (; i < count; ++i)
    {
        if (RuneSlot(*a, i) != 0xffffffff)
            return true;
    }
    return false;
}

extern const unsigned int DAT_00AF046C;

struct CCommandRec
{
    int unk0;
    CDataArrays *data;
};

__declspec(align(16)) struct Vec4Out
{
    float x;
    float y;
    float z;
    float w;
};

void __cdecl Free(void *p);

namespace
{
enum FieldTypeCode
{
    kFieldTypeSint8 = 1,
    kFieldTypeString = 14,
    kFieldTypeTlkString = 17
};

} // namespace

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int value)
{
    t.AddField(id, Gff4::FieldType(value));
}

template <class T> void ECBase::ECDynArray<T>::append(const ECDynArray *other)
{
    this->reserve(this->size() + other->size());
    this->insert(this->end(), other->begin(), other->end());
}

// The array has no destructor work beyond the vector's out-of-line cleanup.

template <>
inline __declspec(noinline) Equipment *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Get()
    const throw()
{
    return this->value;
}

extern const unsigned int g_quickbarFieldIds[5];

int GetAbilityType(unsigned int ability, int hint);

static __forceinline void UnregisterNamedMember(CCCreatureStats *self, const ECBase::ECString &name)
{
    SmartData::IAttribute *table = self;
    table->RemoveMember(table->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void RegisterNamedMember(SmartData::IAttribute &table, const ECBase::ECString &name, void *attr)
{
    unsigned int crc = Crc32Wide(name.c_str(), name.size());
    table.AddMember(crc, attr);
    table.SetMemberName((void *)&name, crc);
}

static CreatureProperty *const s_nullProp = 0;

static __forceinline CreatureProperty *const *PropPtrConst(ECBase::ECDynArray<CreatureProperty *> &props,
                                                           unsigned int index)
{
    if (index < props.InlineSize())
    {
        return &props.CheckedAt(index);
    }
    return &s_nullProp;
}

static __forceinline CreatureProperty *const *PropPtr(ECBase::ECDynArray<CreatureProperty *> &props, unsigned int index)
{
    if (index < props.InlineSize())
    {
        return &props.CheckedAt(index);
    }
    return &ECBase::ECDynArray<CreatureProperty *>::s_default;
}

static __forceinline float LookupPropBase(CreatureProperties &props, unsigned int index)
{
    CreatureProperty *const *e = PropPtrConst(props, index);
    if (*e != 0)
    {
        return (*props.GetProperty(index))->GetBase();
    }
    return 0.0f;
}

static __forceinline void StorePropBase(CreatureProperties &props, unsigned int index, float value)
{
    CreatureProperty *const *e = PropPtrConst(props, index);
    if (*e != 0)
    {
        (*props.GetProperty(index))->SetBase(value);
    }
    else
    {
        props.dirty = true;
    }
}

static __forceinline void MapFirst(const Map<int, QuickslotEntry *> &bar, Map<int, QuickslotEntry *>::Iterator &cursor)
{
    if (bar.entries.empty())
    {
        cursor.valid = false;
    }
    else
    {
        cursor.it = const_cast<Map<int, QuickslotEntry *>::Tree &>(bar.entries).begin();
        cursor.valid = true;
    }
}

static __forceinline float InlineGetCurrent(CreatureProperties &props, unsigned int id)
{
    if (id < 1000 && id < props.InlineSize() && *PropPtr(props, id))
    {
        return (*props.GetProperty(id))->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < props.heroicProperties.InlineSize() &&
             *((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline float InlineGetCurrentDirect(CreatureProperties &props, unsigned int id)
{
    if (id < 1000 && id < props.InlineSize() && *PropPtr(props, id))
    {
        return (*PropPtr(props, id))->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < props.heroicProperties.InlineSize() &&
             *((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline float InlineGetModifier(CreatureProperties &props, unsigned int id)
{
    if (id < 1000 && id < props.InlineSize() && *PropPtr(props, id))
    {
        return (*props.GetProperty(id))->GetModifier();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < props.heroicProperties.InlineSize() &&
             *((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))->GetModifier();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetModifier();
    }
    return 0.0f;
}

static __forceinline float InlineSaveCurrent(CreatureProperties &props, unsigned int i)
{
    return !(i < props.InlineSize()) || !*PropPtr(props, i) ? 0.0f : (*props.GetProperty(i))->GetCurrent();
}

static __forceinline float InlineSaveCurrentDirect(CreatureProperties &props, unsigned int i)
{
    return !(i < props.InlineSize()) || !*PropPtr(props, i) ? 0.0f : (*PropPtr(props, i))->GetCurrent();
}

static __forceinline C2DASource *FindAbilityTable(GdaStore *s)
{
    return s->FindTable(1);
}

static __forceinline void AdvanceQuickbarCursor(CCCreatureStats *stats, Map<int, QuickslotEntry *> *e)
{
    unsigned int last = (unsigned int)e->entries.size() - 1;
    _ReadWriteBarrier();
    if ((unsigned int)stats->quickbarCursor >= last)
    {
        stats->PublishQuickslotReasons();
        stats->quickbarCursor = 0;
    }
    else
    {
        stats->quickbarCursor = stats->quickbarCursor + 1;
    }
}

static __forceinline ThreatEntry MakeDefaultThreatEntry()
{
    ThreatEntry entry;
    entry.id = -1;
    entry.threat = 0.0;
    entry.proximity = 0.0;
    return entry;
}

unsigned int GUI::InvokeCallbackMessage::GetType::s_guard;

template __declspec(noinline) void std::vector<Command *>::resize(size_type n); // 0x0063D330

// Temporarily co-located with its sole caller (0x006502B0) until DAOAddressLibrary
// renames 0x004C25D0 from std::basic_string::insert to ECBase::ECString::Insert.
// FUNCTION: 0x004C25D0
__declspec(noinline) void ECBase::ECString::Insert(const ECString &value, unsigned position)
{
    if (position <= size())
        insert(position, value, 0, npos);
}

// FUNCTION: 0x0064DBA0
void Journal::SetStoryPlot(ECBase::ECString w0)
{
    storyPlot.operator=(w0);
}

// FUNCTION: 0x0064DC00
GUI::ShowContainerGUIMessage::ShowContainerGUIMessage(unsigned int container, unsigned char canAddItems)
    : Messages::Message()
{
    this->container = container;
    this->canAddItems = canAddItems;
}

// From src/Messaging/0x0064DC30_AutoLevelUpMessage_AutoLevelUpMessage.cpp
// FUNCTION: 0x0064DC30
inline __declspec(noinline) AutoLevelUpMessage::AutoLevelUpMessage(int value)
{
    this->value = value;
}

// From src/Messaging/0x0064DC50_AutoLevelUpMessage_GetType.cpp
// FUNCTION: 0x0064DC50
void *AutoLevelUpMessage::GetType()
{
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard = AutoLevelUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DC90_AutoLevelUpMessage_InitType.cpp
// FUNCTION: 0x0064DC90
void AutoLevelUpMessage::InitType()
{
    if ((AutoLevelUpMessage::GetType::s_guard & 1) == 0)
    {
        AutoLevelUpMessage::GetType::s_guard = AutoLevelUpMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00652650_AutoLevelUpMessage_Clone.cpp
// FUNCTION: 0x00652650
void *AutoLevelUpMessage::Clone()
{
    return new AutoLevelUpMessage(*this);
}

// From src/Messaging/0x0064DCF0_OpenStoreMessage_GetType.cpp
// FUNCTION: 0x0064DCF0
void *OpenStoreMessage::GetType()
{
    if ((OpenStoreMessage::GetType::s_guard & 1) == 0)
    {
        OpenStoreMessage::GetType::s_guard = OpenStoreMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DD20_OpenStoreMessage_InitType.cpp
// FUNCTION: 0x0064DD20
void OpenStoreMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Scripting/0x0064DD40_CVirtualMachineCommands_Register.cpp
// FUNCTION: 0x0064DD40
void CVirtualMachineCommands::Register(int index, CommandHandler handler, const char *name)
{
    commandTable[index] = handler;
}

// From src/Scripting/0x0064DD60_CVirtualMachineCommands_ExecuteCommand.cpp
// FUNCTION: 0x0064DD60
int CVirtualMachineCommands::ExecuteCommand(int index, int arg)
{
    if (index < 0x35f && commandTable[index] != 0)
    {
        return (this->*commandTable[index])(index, arg);
    }
    return VMError::InvalidCommand;
}

// From src/Scripting/0x0064DD90_CScriptLocation_CScriptLocation_copy.cpp
// FUNCTION: 0x0064DD90
CScriptLocation &CScriptLocation::operator=(const CScriptLocation &src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    orientation.x = src.orientation.x;
    orientation.y = src.orientation.y;
    orientation.z = src.orientation.z;
    area = src.area;
    return *this;
}

// FUNCTION: 0x0064DDD0
ECBase::ECString CVirtualMachineCommands::GetGameDefinedStructureName(int type)
{
    if (type == 0)
    {
        return "event";
    }
    if (type == 1)
    {
        return "location";
    }
    if (type == 2)
    {
        return "command";
    }
    if (type == 3)
    {
        return "effect";
    }
    if (type == 4)
    {
        return "itemproperty";
    }
    if (type == 5)
    {
        return "player";
    }
    return "";
}

// From src/Messaging/0x0064DEA0_ShowPartyPickerMessage_GetType.cpp
// FUNCTION: 0x0064DEA0
void *ShowPartyPickerMessage::GetType()
{
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064DEE0_ShowPartyPickerMessage_InitType.cpp
// FUNCTION: 0x0064DEE0
void ShowPartyPickerMessage::InitType()
{
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// The implicit destructor (a jump to Message's); the linker folds every message class's copy into this one.
// FUNCTION: 0x0064DF40 ShowPartyPickerMessage::~ShowPartyPickerMessage

// From src/Scripting/0x0064DF50_ScriptCommand_PRINTINTEGER.cpp
// FUNCTION: 0x0064DF50
int ScriptCommand::PRINTINTEGER(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064DFA0_ScriptCommand_PRINTFLOAT.cpp
// FUNCTION: 0x0064DFA0
int ScriptCommand::PRINTFLOAT(int, int)
{
    float f;
    int args[3];
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return VMError::StackUnderflow;
    if (args[1] < 0x12)
    {
        if (args[1] < 0)
            args[1] = 0;
    }
    else
    {
        args[1] = 0x12;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return VMError::StackUnderflow;
    if (args[0] < 9)
    {
        if (args[0] < 0)
            args[0] = 0;
    }
    else
    {
        args[0] = 9;
    }
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s;
    if (args[2] == 0)
    {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> %%%1d.%02df\n", args[1], args[0]);
    }
    else
    {
        if (args[1] >= 10)
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%2d.%02df\n", args[1], args[0]);
        else
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%1d.%02df\n", args[1], args[0]);
    }
    return 0;
}

// From src/Scripting/0x0064E0F0_ScriptCommand_PRINTSTRING.cpp
// FUNCTION: 0x0064E0F0
int ScriptCommand::PRINTSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E1A0_ScriptCommand_PRINTOBJECT.cpp
// FUNCTION: 0x0064E1A0
int ScriptCommand::PRINTOBJECT(int, int)
{
    void *obj;
    int value;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    int m = g_pVirtualMachine->StackPopInteger(&value) != 0 ? -1 : 0;
    int t = m & -VMError::StackUnderflow;
    _ReadWriteBarrier();
    return t + VMError::StackUnderflow;
}

// From src/Scripting/0x0064E1F0_ScriptCommand_PRINTVECTOR.cpp
// FUNCTION: 0x0064E1F0
int ScriptCommand::PRINTVECTOR(int, int)
{
    VecAligned v;
    int flag;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064E250_ScriptCommand_PRINTTOLOGANDFLUSH.cpp
// FUNCTION: 0x0064E250
int ScriptCommand::PRINTTOLOGANDFLUSH(int, int)
{
    void *s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return VMError::StackUnderflow;
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x0064E290_ScriptCommand_PRINTTOSCREEN.cpp
// FUNCTION: 0x0064E290
int ScriptCommand::PRINTTOSCREEN(int, int)
{
    ECBase::ECString s;
    float f = 15.0f;
    int n = 12;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E370_ScriptCommand_PRINTTOLOGWINDOW.cpp
// FUNCTION: 0x0064E370
int ScriptCommand::PRINTTOLOGWINDOW(int, int argc)
{
    ECBase::ECString msg;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString second;
    bool flag = true;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopString(&second) == 0)
            return VMError::StackUnderflow;
    }
    return 0;
}

// From src/Scripting/0x0064E450_ScriptCommand_IgnoreString.cpp
// FUNCTION: 0x0064E450
int ScriptCommand::IgnoreString(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E4E0_ScriptCommand_SENDGAMEEVENTTORUNDB.cpp
// FUNCTION: 0x0064E4E0
int ScriptCommand::SENDGAMEEVENTTORUNDB(int, int argc)
{
    ECBase::ECString w0;
    int v0, v1, v2, v3, v4;
    v3 = -1;
    v0 = -1;
    ECBase::ECString wA;
    ECBase::ECString wB;
    ECBase::ECString wC;
    ECBase::ECString wD;
    ECBase::ECString wE;
    ECBase::ECString wF;
    v1 = 0;
    v2 = 0;
    v4 = 0;
    if (!g_pVirtualMachine->StackPopInteger(&v1))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&v3))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&v0))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&v2))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&v4))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&wD))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&wE))
        return VMError::StackUnderflow;
    if (argc >= 8)
    {
        if (!g_pVirtualMachine->StackPopString(&wA))
            return VMError::StackUnderflow;
    }
    else
    {
        ECBase::ECString::Format(&wA, L"xE");
    }
    return 0;
}

// From src/Scripting/0x0064E7B0_ScriptCommand_SCREENSHOT.cpp
// FUNCTION: 0x0064E7B0
int ScriptCommand::SCREENSHOT(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E8B0_ScriptCommand_PROBE.cpp
// FUNCTION: 0x0064E8B0
int ScriptCommand::PROBE(int, int)
{
    ECBase::ECString s;
    float f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E960_ScriptCommand_GETLOWRESTIMER.cpp
// FUNCTION: 0x0064E960
int ScriptCommand::GETLOWRESTIMER(int, int)
{
    DWORD t = GetTickCount();
    int r = g_pVirtualMachine->StackPushInteger((int)t);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064E990_ScriptCommand_CONSOLECOMMAND.cpp
// FUNCTION: 0x0064E990
int ScriptCommand::CONSOLECOMMAND(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    Console::Console *c = (Console::Console *)Console::Console::Get();
    b = c->ExecuteCommand(a, false);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064EAB0_ScriptCommand_RANDOM.cpp
// FUNCTION: 0x0064EAB0
int ScriptCommand::RANDOM(int, int)
{
    int range;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger(&range) == 0)
        return VMError::StackUnderflow;
    if (range != 0)
    {
        RandomGenerator *gen = (RandomGenerator *)EngineServices::GetRandomGenerator();
        result = gen->Next();
        result = result % range;
        if (range < 0)
            result = -result;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB20_ScriptCommand_RANDOMFLOAT.cpp
// FUNCTION: 0x0064EB20
int ScriptCommand::RANDOMFLOAT(int, int)
{
    static unsigned s_seed;
    s_seed = s_seed * 0x343fd + 0x269ec3;
    unsigned v = (s_seed >> 0x10) & 0x7fff;
    float f = (float)((double)(int)v * 3.0518509447574615e-05);
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB80_ScriptCommand_ABS.cpp
// FUNCTION: 0x0064EB80
int ScriptCommand::ABS(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushInteger(abs(v));
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EBD0_ScriptCommand_FABS.cpp
// FUNCTION: 0x0064EBD0
int ScriptCommand::FABS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = fabs(v);
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC30_ScriptCommand_COS.cpp
// FUNCTION: 0x0064EC30
int ScriptCommand::COS(int, int)
{
    float v;
    int r = g_pVirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float c = (float)cos((double)v);
    r = g_pVirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC90_ScriptCommand_SIN.cpp
// FUNCTION: 0x0064EC90
int ScriptCommand::SIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)sin((double)value);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ECF0_ScriptCommand_TAN.cpp
// FUNCTION: 0x0064ECF0
int ScriptCommand::TAN(int, int)
{
    float a;
    float b;
    if (g_pVirtualMachine->StackPopFloat(&a) == 0)
        return VMError::StackUnderflow;
    b = tanf(a);
    if (g_pVirtualMachine->StackPushFloat(b) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ED50_ScriptCommand_ACOS.cpp
// FUNCTION: 0x0064ED50
int ScriptCommand::ACOS(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)acos(value);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EDB0_ScriptCommand_ASIN.cpp
// FUNCTION: 0x0064EDB0
int ScriptCommand::ASIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = (float)asin((float)(value * 0.017453279346227646));
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EE20_ScriptCommand_ATAN.cpp
// FUNCTION: 0x0064EE20
int ScriptCommand::ATAN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float radians = (float)((double)value * 0.017453279346227646);
    float result = (float)atan((double)radians);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EE90_ScriptCommand_LOG.cpp
// FUNCTION: 0x0064EE90
int ScriptCommand::LOG(int, int)
{
    float r;
    float x;
    if (g_pVirtualMachine->StackPopFloat(&x) == 0)
        return VMError::StackUnderflow;
    r = 0.0f;
    if (x > 0.0f)
    {
        r = (float)log(x);
    }
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EF00_ScriptCommand_POW.cpp
// FUNCTION: 0x0064EF00
int ScriptCommand::POW(int, int)
{
    PowArgs a;
    if (g_pVirtualMachine->StackPopFloat(&a.first) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&a.second) == 0)
        return VMError::StackUnderflow;
    float value;
    if (a.first != 0.0 || a.second >= 0.0)
        value = (float)pow(a.first, a.second);
    else
        value = 0.0;
    if (g_pVirtualMachine->StackPushFloat(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EFA0_ScriptCommand_SQRT.cpp
// FUNCTION: 0x0064EFA0
int ScriptCommand::SQRT(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result;
    if (value > 0.0f)
    {
        result = (float)sqrt(value);
    }
    else
        result = 0.0f;
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F010_ScriptCommand_ISVECTOREMPTY.cpp
// FUNCTION: 0x0064F010
int ScriptCommand::ISVECTOREMPTY(int, int)
{
    Vec3f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    int empty = 0;
    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f)
        empty = 1;
    if (g_pVirtualMachine->StackPushInteger(empty) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F0A0_ScriptCommand_VECTOR.cpp
// FUNCTION: 0x0064F0A0
int ScriptCommand::VECTOR(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.y) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.z) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushVector((float *)&v) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F120_ScriptCommand_GETVECTORMAGNITUDE.cpp
// FUNCTION: 0x0064F120
int ScriptCommand::GETVECTORMAGNITUDE(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return VMError::StackUnderflow;
    float z = v.z;
    float y = v.y;
    float x = v.x;
    float d = sqrtf(x * x + y * y + z * z);
    return g_pVirtualMachine->StackPushFloat(d) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F1B0_ScriptCommand_GETVECTORNORMALIZE.cpp
// FUNCTION: 0x0064F1B0
int ScriptCommand::GETVECTORNORMALIZE(int, int)
{
    VecAligned in;
    VecAligned out;
    VecAligned tmp;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float *)&in) == 0)
        return VMError::StackUnderflow;
    if (in.x != 0.0f && in.y != 0.0f && in.z != 0.0f)
    {
        Vector3 *r = Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&in);
        *(__m128 *)&out = *(__m128 *)r;
    }
    return g_pVirtualMachine->StackPushVector((float *)&out) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F260_ScriptCommand_ANGLETOVECTOR.cpp
// FUNCTION: 0x0064F260
int ScriptCommand::ANGLETOVECTOR(int, int)
{
    float angle;
    float s;
    float c;
    float rad;
    VecAligned v;
    VecAligned t;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    rad = (float)((double)(-angle) * 0.017453279346227646);
    DAO_SinCos(rad, &s, &c);
    t.x = s;
    t.y = c;
    t.z = 0.0f;
    *(__m128 *)&v = *(__m128 *)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F310_ScriptCommand_VECTORTOANGLE.cpp
// FUNCTION: 0x0064F310
int ScriptCommand::VECTORTOANGLE(int, int)
{
    Math::Vector4f v;
    Math::Vector4f n;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f *p = Vector3::Normalized(&n, &v);
    v.v = p->v;
    float angle = Vector3::ToAngle(*AsConstVector3(&v));
    if (g_pVirtualMachine->StackPushFloat(angle) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0064F3A0_ScriptCommand_INTTOFLOAT.cpp
// FUNCTION: 0x0064F3A0
int ScriptCommand::INTTOFLOAT(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    float f = (float)v;
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F3F0_ScriptCommand_FLOATTOINT.cpp
// FUNCTION: 0x0064F3F0
int ScriptCommand::FLOATTOINT(int, int)
{
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    int v = (int)f;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F440_ScriptCommand_INTTOSTRING.cpp
// FUNCTION: 0x0064F440
int ScriptCommand::INTTOSTRING(int, int)
{
    int v;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&s)->IntToWide(v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F510_ScriptCommand_StringToInt.cpp
// FUNCTION: 0x0064F510
int ScriptCommand::StringToInt(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = ((ECBase::ECString *)&s)->WideToLongSigned();
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From
// src/Messaging/0x0064F5D0_DisplayFloatyMessage_DisplayFloatyMessage_FromArgs.cpp
// FUNCTION: 0x0064F5D0
DisplayFloatyMessage::DisplayFloatyMessage(int object, const ECBase::ECString &t, int style, int colour, float duration)
    : objectId(object), text(t)
{
    this->style = style;
    this->colour = colour;
    this->duration = duration;
}

// From src/Messaging/0x0064F650_DisplayFloatyMessage_GetType.cpp
// FUNCTION: 0x0064F650
void *DisplayFloatyMessage::GetType()
{
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0)
    {
        DisplayFloatyMessage::GetType::s_guard = DisplayFloatyMessage::GetType::s_guard | 1;
        {
            if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
            {
                Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
                Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
            }
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0064F690_DisplayFloatyMessage_InitType.cpp
// FUNCTION: 0x0064F690
void DisplayFloatyMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0064F6F0_DisplayFloatyMessage_Read.cpp
// FUNCTION: 0x0064F6F0
void DisplayFloatyMessage::Read(void *stream)
{
    Messages::DataStream *s = static_cast<Messages::DataStream *>(stream);
    s->ReadUInt32(&this->objectId);
    s->ReadString(&this->text);
    s->ReadUInt32(&this->style);
    s->ReadUInt32(&this->colour);
    s->ReadFloat(&this->duration);
}

// From
// src/Messaging/0x0064F740_DisplayFloatyMessage_DisplayFloatyMessage_constDisplayFloatyMessage.cpp
// FUNCTION: 0x0064F740
DisplayFloatyMessage::DisplayFloatyMessage(const DisplayFloatyMessage &other)
    : Messages::GameMessage(other), objectId(other.objectId), text(other.text)
{
    style = other.style;
    colour = other.colour;
    duration = other.duration;
}

// From src/Scripting/0x0064F7C0_ScriptCommand_STRINGTOFLOAT.cpp
// FUNCTION: 0x0064F7C0
int ScriptCommand::STRINGTOFLOAT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    float f = ((ECBase::ECString *)&s)->WideToFloat();
    if (g_pVirtualMachine->StackPushFloat(f) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F890_ScriptCommand_OBJECTTOSTRING.cpp
// FUNCTION: 0x0064F890
int ScriptCommand::OBJECTTOSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopObject(&v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%d", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

class __declspec(novtable) DisplayFloatyMessage;

// From src/Messaging/0x0064F970_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x0064F970
DisplayFloatyMessage::~DisplayFloatyMessage()
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DisplayFloatyMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayFloatyMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DisplayFloatyMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DisplayFloatyMessage::vf20(int, int, int, int)
{
}

// From src/Scripting/0x0064F9D0_ScriptCommand_VECTORTOSTRING.cpp
// FUNCTION: 0x0064F9D0
int ScriptCommand::VECTORTOSTRING(int, int)
{
    Math::Vector4f vec;
    vec.x = 0.0;
    vec.y = 0.0;
    vec.z = 0.0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopVector(&vec.x) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", vec.x, vec.y, vec.z);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FAD0_ScriptCommand_STRINGTOVECTOR.cpp
// FUNCTION: 0x0064FAD0
int ScriptCommand::STRINGTOVECTOR(int, int)
{
    __declspec(align(16)) float v[4];
    ECBase::ECString s;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", &v[0], &v[1], &v[2]);
    if (g_pVirtualMachine->StackPushVector(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FBC0_ScriptCommand_INTTOHEXSTRING.cpp
// FUNCTION: 0x0064FBC0
int ScriptCommand::INTTOHEXSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"0x%08x", v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FCA0_ScriptCommand_INTTOCHAR.cpp
// FUNCTION: 0x0064FCA0
int ScriptCommand::INTTOCHAR(int, int)
{
    char v[4];
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger((int *)v) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&s)->IntToWide(v[0]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FD70_ScriptCommand_FEETTOMETERS.cpp
// FUNCTION: 0x0064FD70
int ScriptCommand::FEETTOMETERS(int, int)
{
    float feet;
    if (g_pVirtualMachine->StackPopFloat(&feet) == 0)
        return VMError::StackUnderflow;
    float meters = feet * 0.30480000376701355;
    return g_pVirtualMachine->StackPushFloat(meters) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064FDD0_ScriptCommand_YARDSTOMETERS.cpp
// FUNCTION: 0x0064FDD0
int ScriptCommand::YARDSTOMETERS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = (float)((double)v * 0.9114000201225281);
    if (g_pVirtualMachine->StackPushFloat(r) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064FE30_ScriptCommand_STRINGUPPERCASE.cpp
// FUNCTION: 0x0064FE30
int ScriptCommand::STRINGUPPERCASE(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&src)->ToUpperAscii(dst);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FF30_ScriptCommand_STRINGLOWERCASE.cpp
// FUNCTION: 0x0064FF30
int ScriptCommand::STRINGLOWERCASE(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    ((ECBase::ECString *)&a)->ToLowerAscii(b);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650030_ScriptCommand_STRINGRIGHT.cpp
// FUNCTION: 0x00650030
int ScriptCommand::STRINGRIGHT(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int n;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    b = ((ECBase::ECString *)&a)->Right(n);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650170_ScriptCommand_STRINGLEFT.cpp
// FUNCTION: 0x00650170
int ScriptCommand::STRINGLEFT(int, int)
{
    ECBase::ECString s;
    ECBase::ECString r;
    int n;
    if (!g_pVirtualMachine->StackPopString(&s))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&n))
        return VMError::StackUnderflow;
    r = ((ECBase::ECString *)&s)->Left(n);
    if (!g_pVirtualMachine->StackPushString(&r))
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006502B0
int ScriptCommand::INSERTSTRING(int, int)
{
    ECBase::ECString insertion;
    ECBase::ECString text;
    int position;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&insertion) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&position) == 0)
        return Scripting::VMError::StackUnderflow;
    text.Insert(insertion, position);
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006503F0
int ScriptCommand::SUBSTRING(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    int pos;
    int count;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&count) == 0)
        return Scripting::VMError::StackUnderflow;
    dst = src.CheckedSubstring(pos, count);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650550_ScriptCommand_FINDSUBSTRING.cpp
// FUNCTION: 0x00650550
int ScriptCommand::FINDSUBSTRING(int, int)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_pVirtualMachine->StackPopString(&haystack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&needle) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&pos) == 0)
        return VMError::StackUnderflow;
    int r = haystack.find(needle, pos);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650680_ScriptCommand_GETSTRINGBYSTRID.cpp
// FUNCTION: 0x00650680
int ScriptCommand::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    LocString s(id);
    void *text = s.GetText();
    if (g_pVirtualMachine->StackPushString((ECBase::ECString *)text) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650740_ScriptCommand_GETEVENTINTEGER.cpp
// FUNCTION: 0x00650740
int ScriptCommand::GETEVENTINTEGER(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    int iStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    iStack = -1;
    if (pCStack != 0)
        iStack = pCStack->GetInteger(uStack);
    if (g_pVirtualMachine->StackPushInteger(iStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x006507C0_ScriptCommand_SETEVENTINTEGER.cpp
// FUNCTION: 0x006507C0
int ScriptCommand::SETEVENTINTEGER(int, int)
{
    CDataArrays *cs;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&cs) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    if (cs != 0)
        cs->SetInteger(a, b);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, cs) == 0)
        return VMError::StackOverflow;
    if (cs != 0)
        delete cs;
    return 0;
}

// From src/Scripting/0x00650860_ScriptCommand_GETEVENTFLOAT.cpp
// FUNCTION: 0x00650860
int ScriptCommand::GETEVENTFLOAT(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    fStack = pCStack->GetFloat(uStack);
    if (g_pVirtualMachine->StackPushFloat(fStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x006508F0_ScriptCommand_SETEVENTFLOAT.cpp
// FUNCTION: 0x006508F0
int ScriptCommand::SETEVENTFLOAT(int, int)
{
    CDataArrays *pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)&pCStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&fStack) == 0)
        return VMError::StackUnderflow;
    pCStack->SetFloat(uStack, fStack);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, pCStack) == 0)
        return VMError::StackOverflow;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}

// From src/Scripting/0x00650990_ScriptCommand_GETEVENTOBJECT.cpp
// FUNCTION: 0x00650990
int ScriptCommand::GETEVENTOBJECT(int, int)
{
    CDataArrays *pStack;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)(int *)&pStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    int obj = pStack->GetObject(idx);
    if (g_pVirtualMachine->StackPushObject(obj) == 0)
        return VMError::StackOverflow;
    delete pStack;
    return 0;
}

// From src/Scripting/0x00650A10_ScriptCommand_SETEVENTOBJECT.cpp
// FUNCTION: 0x00650A10
int ScriptCommand::SETEVENTOBJECT(int, int)
{
    CDataArrays *pStack;
    int idx;
    int obj;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                   (void **)(int *)&pStack) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    pStack->SetObject(idx, obj);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure,
                                                    (void *)(int)pStack) == 0)
        return VMError::StackOverflow;
    delete pStack;
    return 0;
}

// From src/Scripting/0x00650AB0_ScriptCommand_GETEVENTSTRING.cpp
// FUNCTION: 0x00650AB0
int ScriptCommand::GETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays *arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    s = *(ECBase::ECString *)arr->GetString(idx);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// From src/Scripting/0x00650BC0_ScriptCommand_SETEVENTSTRING.cpp
// FUNCTION: 0x00650BC0
int ScriptCommand::SETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays *arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    arr->SetString(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Event - ScriptType::EngineStructure, arr) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    return 0;
}

// From src/Messaging/0x00650CE0_TakeScreenshotMessage_TakeScreenshotMessage.cpp
// FUNCTION: 0x00650CE0
TakeScreenshotMessage::TakeScreenshotMessage() : Messages::GameMessage(), hideInterface(false)
{
}

// From src/Messaging/0x00650D60_TakeScreenshotMessage_GetType.cpp
// FUNCTION: 0x00650D60
void *TakeScreenshotMessage::GetType()
{
    if ((TakeScreenshotMessage::GetType::s_guard & 1) == 0)
    {
        TakeScreenshotMessage::GetType::s_guard = TakeScreenshotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00650DA0_TakeScreenshotMessage_InitType.cpp
// FUNCTION: 0x00650DA0
void TakeScreenshotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00650E00_TakeScreenshotMessage_Read.cpp
// FUNCTION: 0x00650E00
void TakeScreenshotMessage::Read(void *stream)
{
    ((Messages::DataStream *)stream)->ReadBool(&this->hideInterface);
    ((Messages::DataStream *)stream)->ReadString(&this->title);
    ((Messages::DataStream *)stream)->ReadString(&this->description);
    ((Messages::DataStream *)stream)->ReadString(&this->screenshotType);
    ((Messages::DataStream *)stream)->ReadString(&this->storyEventIdText);
}

// From
// src/Messaging/0x00650E50_TakeScreenshotMessage_TakeScreenshotMessage_constTakeScreenshotMessage.cpp
// FUNCTION: 0x00650E50
TakeScreenshotMessage::TakeScreenshotMessage(const TakeScreenshotMessage &other)
    : Messages::GameMessage(other), hideInterface(other.hideInterface), title(other.title),
      description(other.description), screenshotType(other.screenshotType), storyEventIdText(other.storyEventIdText)
{
}

// The original destructor omits the derived vftable store.
class __declspec(novtable) TakeScreenshotMessage;

// From src/Messaging/0x00650EF0_TakeScreenshotMessage_TakeScreenshotMessage.cpp
// FUNCTION: 0x00650EF0
TakeScreenshotMessage::~TakeScreenshotMessage()
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TakeScreenshotMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TakeScreenshotMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TakeScreenshotMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void TakeScreenshotMessage::vf20(int, int, int, int)
{
}

// From src/Core/0x00650F70_General_Token_GetValue.cpp
// FUNCTION: 0x00650F70
// The token is the manager: GetObject 0x005C6230 is TokenManager's, called with
// this; the key's id comes from the member table at +4 (slot 6, GetMemberId).
unsigned int SmartData::TokenManager::GetObjectByName(unsigned int key)
{
    SmartData::IAttribute *tokensAttr = &tokens;
    return (unsigned int)GetObject(tokensAttr->GetMemberId((void *)key));
}

// From src/Scripting/0x00650F90_ScriptCommand_GETAREAFROMLOCATION.cpp
// FUNCTION: 0x00650F90
int ScriptCommand::GETAREAFROMLOCATION(int, int)
{
    void *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure, &obj) == 0)
        return VMError::StackUnderflow;
    int v = ((ECObject *)obj)->areaId;
    if (g_pVirtualMachine->StackPushObject(v) == 0)
        return VMError::StackOverflow;
    if (obj == 0)
        return 0;
    delete static_cast<CScriptLocation *>(obj);
    return 0;
}

// From src/Scripting/0x00651000_ScriptCommand_SETLOCATIONAREA.cpp
// FUNCTION: 0x00651000
int ScriptCommand::SETLOCATIONAREA(int, int)
{
    CScriptLocation *obj = 0;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                   (void **)(int *)&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return VMError::StackUnderflow;
    obj->area = value;
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                    (void *)(int)obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00651090_ScriptCommand_ISCOMMANDPLAYERISSUED.cpp
// FUNCTION: 0x00651090
int ScriptCommand::ISCOMMANDPLAYERISSUED(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Command - ScriptType::EngineStructure, (void **)&obj) ==
        0)
        return VMError::StackUnderflow;
    int value = 0;
    if (obj != 0)
        value = *(int *)(obj + 0x10);
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006510F0_ScriptCommand_CLEARAMBIENTDIALOGS.cpp
// FUNCTION: 0x006510F0
int ScriptCommand::CLEARAMBIENTDIALOGS(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CAmbientDialogManager::Get()->Clear(obj, obj == -1, 1);
    if (g_pVirtualMachine->StackPushInteger(1) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x00651150_ScriptCommand_PopEquipSlotAndWeaponSet.cpp
// FUNCTION: 0x00651150
bool ScriptCommand::PopEquipSlotAndWeaponSet(int *a, int *b)
{
    if (g_pVirtualMachine->StackPopInteger(a) == 0)
        return false;
    if (g_pVirtualMachine->StackPopInteger(b) != 0)
        return true;
    return false;
}

// From src/Scripting/0x00651190_ScriptCommand_STOPSOUND.cpp
// FUNCTION: 0x00651190
int ScriptCommand::STOPSOUND(int, int)
{
    ECBase::ECString path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return VMError::StackUnderflow;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}

// From src/Scripting/0x00651240_ScriptCommand_PLAYCUTSCENE.cpp
// FUNCTION: 0x00651240
int ScriptCommand::PLAYCUTSCENE(int, int)
{
    int obj = -1;
    int r = g_pVirtualMachine->StackPopObject(&obj);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00651270_ScriptCommand_GetEffectValue.cpp
// FUNCTION: 0x00651270
int ScriptCommand::GetEffectValue(int id, int)
{
    CDataArrays *arr = 0;
    unsigned int idx;
    float f;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)(int *)&arr) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (id == 0x2ab)
    {
        int v = -1;
        if (arr)
            v = arr->GetInteger(idx);
        if (g_pVirtualMachine->StackPushInteger(v) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (id == 0x2ad)
    {
        f = -1.0f;
        if (arr)
            f = arr->GetFloat(idx);
        if (g_pVirtualMachine->StackPushFloat(f) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (id == 0x2af)
    {
        int v = -1;
        if (arr)
            v = arr->GetObject(idx);
        if (g_pVirtualMachine->StackPushObject(v) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (id == 0x2b1)
    {
        ECBase::ECString s;
        if (arr)
        {
            ECBase::ECString *p = arr->GetString(idx);
            s = *p;
        }
        if (g_pVirtualMachine->StackPushString(&s) == 0)
            return Scripting::VMError::StackOverflow;
    }
    if (arr)
        delete arr;
    return 0;
}

// From src/Scripting/0x00651430_ScriptCommand_SetEffectValue.cpp
// FUNCTION: 0x00651430
int ScriptCommand::SetEffectValue(int param, int)
{
    CDataArrays *arr = 0;
    int id;
    union {
        int i;
        float f;
    } value;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, (void **)&arr) ==
        0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (param == kSetEffectInteger)
    {
        if (g_pVirtualMachine->StackPopInteger(&value.i) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetInteger(id, value.i);
    }
    else if (param == kSetEffectFloat)
    {
        if (g_pVirtualMachine->StackPopFloat(&value.f) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetFloat(id, value.f);
    }
    else if (param == kSetEffectObject)
    {
        if (g_pVirtualMachine->StackPopObject(&value.i) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetObject(id, value.i);
    }
    else if (param == kSetEffectString)
    {
        ECBase::ECString s;
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return VMError::StackUnderflow;
        if (arr != 0)
            arr->SetString(id, &s);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, arr) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    return 0;
}

// From src/Scripting/0x00651610_ScriptCommand_GETPARTY.cpp
// FUNCTION: 0x00651610
int ScriptCommand::GETPARTY(int, int)
{
    void *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushObject(-1);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651650_ScriptCommand_GETTACTICPRESETID.cpp
// FUNCTION: 0x00651650
int ScriptCommand::GETTACTICPRESETID(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
        result = t->GetPresetId();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006516B0_ScriptCommand_SETTACTICPRESETID.cpp
// FUNCTION: 0x006516B0
int ScriptCommand::SETTACTICPRESETID(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
        t->SetPresetId(id);
    return 0;
}

// From src/Scripting/0x00651710_ScriptCommand_ADDTACTICPRESETID.cpp
// FUNCTION: 0x00651710
int ScriptCommand::ADDTACTICPRESETID(int, int)
{
    int obj;
    int presetId;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&presetId) == 0)
        return VMError::StackUnderflow;
    PartyTactics *tactics = PartyTactics::Of(obj);
    if (tactics != 0)
        tactics->AddPresetId(presetId);
    return 0;
}

// From src/Scripting/0x00651770_ScriptCommand_PRELOADCHARGEN.cpp
// FUNCTION: 0x00651770
int ScriptCommand::PRELOADCHARGEN(int, int)
{
    ForScript_PreloadCharGen();
    return 0;
}

// From src/Scripting/0x00651780_ScriptCommand_SHOWTUTORIAL.cpp
// FUNCTION: 0x00651780
int ScriptCommand::SHOWTUTORIAL(int, int)
{
    int value = 0;
    int r = g_pVirtualMachine->StackPopInteger(&value);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// FUNCTION: 0x006517B0
bool __stdcall EffectMatcher::IdIs(CGameEffect *effect, int value)
{
    return effect->id == value;
}

// FUNCTION: 0x006517D0
bool __stdcall EffectMatcher::CreatorIs(CGameEffect *effect, int value)
{
    return effect->creatorId == value;
}

// FUNCTION: 0x006517F0
bool __stdcall EffectMatcher::AbilityIs(CGameEffect *effect, int value)
{
    return effect->abilityId == value;
}

// FUNCTION: 0x00651810
bool __stdcall EffectMatcher::TypeIs(CGameEffect *effect, int value)
{
    return effect->effectType == value;
}

// FUNCTION: 0x00651830
bool __stdcall EffectMatcher::IgnoreDeathIs(CGameEffect *effect, int value)
{
    return effect->GetIgnoreDeath() == value;
}

// FUNCTION: 0x00651850
int __stdcall EffectMatcher::AbilityIsInjury(CGameEffect *effect, int)
{
    if (effect->abilityId > 500000 && effect->abilityId < 500100)
        return 1;
    return 0;
}

// From src/Scripting/0x00651880_ScriptCommand_FB_SETEFFECTRESOURCE.cpp
// FUNCTION: 0x00651880
int ScriptCommand::FB_SETEFFECTRESOURCE(int, int)
{

    ECBase::ECString name;
    ECBase::ECString res;
    float value;
    if (!g_pVirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&res))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopFloat(&value))
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *e = g_currentFrameBufferEffects->Find(&name);
        if (e == 0)
            return 0;
        {
            Renderer::FBFloat32Resource *r = (Renderer::FBFloat32Resource *)e->FindResource(&res);
            if (r != 0 && r->kind == 3)
                r->SetValue(value);
        }
    }
    return 0;
}

// From src/Scripting/0x006519B0_ScriptCommand_FB_SETEFFECTENABLED.cpp
// FUNCTION: 0x006519B0
int ScriptCommand::FB_SETEFFECTENABLED(int, int)
{
    ECBase::ECString name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *fx = g_currentFrameBufferEffects->Find(&name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}

// From src/Game/0x00651A90_CCObject_SetEventScript.cpp
// FUNCTION: 0x00651A90
void CCObject::SetEventScript(void *name)
{
    eventScriptName = *(ECBase::ECString *)name;
    eventScriptSet = 1;
}

// From src/Scripting/0x00651AB0_ScriptCommand_GETPLATFORM.cpp
// FUNCTION: 0x00651AB0
int ScriptCommand::GETPLATFORM(int, int)
{
    int r = g_pVirtualMachine->StackPushInteger(ScriptConst::PLATFORM_PC);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651AD0_ScriptCommand_DEBUGSENDRAWINPUTEVENT.cpp
// FUNCTION: 0x00651AD0
int ScriptCommand::DEBUGSENDRAWINPUTEVENT(int, int)
{
    int v = 0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x00651B90_ScriptCommand_DEBUGSETCURSORPOSITION.cpp
// FUNCTION: 0x00651B90
int ScriptCommand::DEBUGSETCURSORPOSITION(int, int)
{
    int a = 0;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x00651BE0_ScriptCommand_UnlockAchievement.cpp
// FUNCTION: 0x00651BE0
int ScriptCommand::UnlockAchievement(int id, int)
{
    ECBase::ECString name;
    int index;
    if (id == kUnlockAchievement)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByName(name);
    }
    else if (id == kUnlockAchievementById)
    {
        if (g_pVirtualMachine->StackPopInteger(&index) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByIndex(index);
    }
    return 0;
}

// From src/Scripting/0x00651CF0_ScriptCommand_GetHasAchievement.cpp
// FUNCTION: 0x00651CF0
int ScriptCommand::GetHasAchievement(int cmd, int argc)
{
    bool found = false;
    ECBase::ECString name;
    int idx;
    if (cmd == 0x275)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return Scripting::VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
        {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(name) != 0)
                found = true;
        }
    }
    else if (cmd == 0x25b)
    {
        if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
            return Scripting::VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
        {
            if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(idx) != 0)
                found = true;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(found) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00651E20_ScriptCommand_INCREMENTACHIEVEMENTCOUNT.cpp
// FUNCTION: 0x00651E20
int ScriptCommand::INCREMENTACHIEVEMENTCOUNT(int, int)
{
    int a = 0;
    int r = -1;
    int b = 1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        r = EclipseGame::Get()->GetOnlineFeatures()->ForScript_IncrementAchievementCountByID(a, b);
    }
    if (g_pVirtualMachine->StackPushInteger(r) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00651EC0_ScriptCommand_UPDATESTAT.cpp
// FUNCTION: 0x00651EC0
int ScriptCommand::UPDATESTAT(int, int)
{
    ECBase::ECString s1;
    ECBase::ECString s2;
    float f = 0.0f;
    int i1;
    int i2;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_UpdateOnlineStatistic(s1, i1, i2, f, s2);
    }
    return 0;
}

// From src/Scripting/0x00652050_ScriptCommand_GETSTAT.cpp
// FUNCTION: 0x00652050
int ScriptCommand::GETSTAT(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_GetOnlineStatistic(s, v);
    }
    if (g_pVirtualMachine->StackPushFloat(0.0f) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00652170_ScriptCommand_SENDTELEMTRY.cpp
// FUNCTION: 0x00652170
int ScriptCommand::SENDTELEMTRY(int, int)
{
    ECBase::ECString s;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, &s, 0);
    return 0;
}

// From src/Scripting/0x00652260_ScriptCommand_ISPRC.cpp
// FUNCTION: 0x00652260
int ScriptCommand::ISPRC(int, int)
{
    ECBase::ECString s;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Game/0x00652340_EquipSlotKey_EquipSlotKey.cpp
// FUNCTION: 0x00652340
EquipSlotKey::EquipSlotKey(int *pair)
{
    index = 0;
    group = 0;
    slot = pair[0];
    weaponSet = pair[1];
    unk10 = -1;
    unk14 = -1;
}

// FUNCTION: 0x00652370
void CCModule::SetSharedCharAreaName(ECBase::ECString name)
{
    sharedCharAreaName = name;
}

// FUNCTION: 0x006523D0
void CCModule::SetSharedChar2DAName(ECBase::ECString name)
{
    partyPicker = name;
}

// FUNCTION: 0x00652430
template <> void FixedArray<float>::Resize(unsigned int count)
{
    if (count > 0)
    {
        float *dst = new float[count]();
        unsigned int n = count < this->count ? count : this->count;
        for (unsigned int i = 0; i < n; ++i)
        {
            dst[i] = static_cast<float *>(data)[i];
        }
        ::operator delete(data);
        data = dst;
        this->count = count;
    }
    else
    {
        Free();
    }
}

// The executor calls this checked float lookup at 0x00671E0D and 0x00671E82.
// Its out-of-range result is the float array default at 0x00C34AA4.
// FUNCTION: 0x00652550
template <> inline __declspec(noinline) float *FixedArray<float>::At(unsigned int index) const
{
    return index >= count ? &FixedArray<float>::s_default : static_cast<float *>(data) + index;
}

// From src/GUI/0x00652570_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00652570
GUI::InvokeCallbackMessage::InvokeCallbackMessage(const ECBase::ECString &movie, const ECBase::ECString &function,
                                                  const ECBase::ECString &argument)
    : Messages::GameMessage(), movieName(movie), functionName(function), argument(argument)
{
}

// The original destructor omits the derived vftable store.

namespace GUI
{
class __declspec(novtable) InvokeCallbackMessage;

}

// FUNCTION: 0x00652600
void MapLocation::SetLocName(void *update)
{
    static_cast<const LocString *>(update)->CopyTo(name.GetValueAddress());
    name.NotifyObservers();
}

// From src/Messaging/0x006526C0_AutoLevelUpMessage_GetName.cpp
// FUNCTION: 0x006526C0
void *AutoLevelUpMessage::GetName()
{
    static ECBase::ECString s_name(L"AutoLevelUpMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void AutoLevelUpMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AutoLevelUpMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void AutoLevelUpMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void AutoLevelUpMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void AutoLevelUpMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&value);
}

// FUNCTION: 0x00652730
void GUI::GUILoading::ForScript_SetLoadHint(LocString *hint)
{
    hint->CopyTo(GUILoading_data.GetValueAddress());
    GUILoading_data.NotifyObservers();
}

// From src/Messaging/0x00652780_OpenStoreMessage_Clone.cpp
// FUNCTION: 0x00652780
void *OpenStoreMessage::Clone()
{
    return new OpenStoreMessage(*this);
}

// From src/Messaging/0x006527F0_OpenStoreMessage_GetName.cpp
// FUNCTION: 0x006527F0
void *OpenStoreMessage::GetName()
{
    static ECBase::ECString s_name(L"OpenStoreMessage");
    return &s_name;
}

// From
// src/Scripting/0x00652860_CVirtualMachineCommands_CVirtualMachineCommands.cpp
// FUNCTION: 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands() throw()
{
    if (commandTable != 0)
    {
        operator delete(commandTable);
        commandTable = 0;
    }
}

// FUNCTION: 0x00652890
void CVirtualMachineCommands::ReportError(void *scriptName, int error)
{
    ECBase::ECString unused;
    ECBase::ECString name;
    CCObject *obj = g_clientExoApp->GetObjectById(selfId);
    if (obj != 0)
    {
        name = obj->tagText;
    }
}

// From
// src/Scripting/0x00652940_CVirtualMachineCommands_SaveGameDefinedStructure.cpp
// FUNCTION: 0x00652940
int CVirtualMachineCommands::SaveGameDefinedStructure(int type, void *structure, void *gff, void *gffStruct)
{
    int kind = type;
    int buf[3];
    ((CResGFF *)gff)->AddStructField(&type, gffStruct, "GameDefinedStrct", kind);
    if (kind == 0)
    {
        return ((CScriptEvent *)structure)->WriteToResGFF(gff, (unsigned int)&type);
    }
    if (kind == 1)
    {
        return ((CScriptLocation *)structure)->WriteToGff(gff, &type);
    }
    if (kind == 2)
    {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        return ((Command *)structure)->Write((CResGFF *)gff, &type, *(Gff4::BlockRef *)buf);
    }
    if (kind == 3)
    {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        ((CGameEffect *)structure)->WriteToSave(gff, (unsigned int)&type, buf);
        return kind - 2;
    }
    if (kind == 4)
    {
        buf[0] = 0;
        buf[1] = 0;
        buf[2] = 0;
        ((CGameEffect *)structure)->WriteToSave(gff, (unsigned int)&type, buf);
        return kind - 3;
    }
    if (kind == 5)
    {
        ((CResGFF *)gff)->WriteFieldDWORD(gffStruct, (unsigned int)structure, "PlayerID");
        return kind - 4;
    }
    return 0;
}

// FUNCTION: 0x00652A60
int CVirtualMachineCommands::LoadGameDefinedStructure(int type, void **out, void *reader, int fieldId)
{
    Gff4::BlockRef b;
    int parent = (volatile int &)fieldId;
    CResGFF *gff = (CResGFF *)(void *volatile &)reader;
    gff->GetStruct(&fieldId, (unsigned int *)parent, "GameDefinedStrct");
    if (type == 0)
    {
        CScriptEvent *p = new CScriptEvent();
        *out = p;
        return p->ReadFromResGFF(gff, (unsigned int)&fieldId);
    }
    if (type == 1)
    {
        CScriptLocation *p = new CScriptLocation();
        *out = p;
        return p->ReadFromGff(gff, (unsigned int)&fieldId);
    }
    if (type == 2)
    {
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        reader = 0;
        if (handler != 0)
        {
            Command *c = handler->NewCommand();
            *out = c;
            b.block = 0;
            b.blockOffset = 0;
            b.offset = 0;
            reader = (void *)c->Read(gff, (int)&fieldId, b);
        }
        return (int)reader;
    }
    else if (type == 3)
    {
        CGameEffect *p = new CGameEffect(0);
        *out = p;
        b.block = 0;
        b.blockOffset = 0;
        b.offset = 0;
        p->ReadFromSave(gff, (unsigned int)&fieldId, &b);
        return 1;
    }
    else if (type == 4)
    {
        CGameEffect *p = new CGameEffect(0);
        *out = p;
        Gff4::BlockRef b;
        b.block = 0;
        b.blockOffset = 0;
        b.offset = 0;
        p->ReadFromSave(gff, (unsigned int)&fieldId, &b);
        return 1;
    }
    else if (type == 5)
    {
        *out = (void *)gff->ReadFieldDWORD((void *)parent, "PlayerID", (int *)&reader, 0);
        return 1;
    }
    return 0;
}

// From
// src/Scripting/0x00652CF0_CVirtualMachineCommands_CompareGameDefinedStructure.cpp
// FUNCTION: 0x00652CF0
int CVirtualMachineCommands::CompareGameDefinedStructure(int type, void *a, void *b)
{
    if (a != 0 && b != 0)
    {
        if (type == 0)
        {
            return ((CScriptEvent *)a)->Equals(b);
        }
        if (type == 1)
        {
            return (unsigned char)((CScriptLocation *)a)->Equals((const CScriptLocation *)b);
        }
        if (type == 2)
        {
            return ((Command *)a)->operator==(*(const Command *)b);
        }
        if (type == 3)
        {
            return ((CGameEffect *)a)->id == ((CGameEffect *)b)->id;
        }
        if (type == 4)
        {
            return ((CGameEffect *)a)->id == ((CGameEffect *)b)->id;
        }
        if (type == 5)
        {
            return a == b;
        }
    }
    return 0;
}

// FUNCTION: 0x00652D60
void *CVirtualMachineCommands::CreateGameDefinedStructure(int type)
{
    if (type == 0)
    {
        return new CScriptEvent();
    }
    if (type == 1)
    {
        return new CScriptLocation();
    }
    if (type == 2)
    {
        void *result = 0;
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        if (handler != 0)
        {
            result = handler->NewCommand();
        }
        return result;
    }
    if (type == 3)
    {
        return new CGameEffect(0);
    }
    if (type == 4)
    {
        return new CGameEffect(0);
    }
    return 0;
}

// FUNCTION: 0x00652EA0
void CVirtualMachineCommands::DescribeObject(unsigned int objectId, int *status, void **outLabel, void **outValue)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    ECBase::ECString *fourth;
    ECBase::ECString *third;
    ECBase::ECString *second = 0;
    ECBase::ECString *first;
    if (obj == 0)
    {
        *status = 0;
        return;
    }
    first = new ECBase::ECString;
    second = new ECBase::ECString;
    third = new ECBase::ECString;
    fourth = new ECBase::ECString;
    ECBase::ECString s1;
    GetText(g_tlkTable, 0x3c6, &s1);
    *first = s1;
    ECBase::ECString s2;
    GetText(g_tlkTable, 0x1bd3, &s2);
    *third = s2;
    if (obj->AsModule())
    {
        ECBase::ECString t;
        GetText(g_tlkTable, 0xbe9, &t);
        *second = t;
        *status = 1;
        *outLabel = first;
        *outValue = second;
        delete third;
        delete fourth;
    }
    else if (obj->AsArea())
    {
        ECBase::ECString t;
        GetText(g_tlkTable, 0x1ccd, &t);
        *second = t;
        *status = 1;
        *outLabel = first;
        *outValue = second;
        delete third;
        delete fourth;
    }
    else if (obj->AsObject() != 0)
    {
        *fourth = obj->AsObject()->tagText;
        *status = 2;
        if (obj->GetCreature())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x1c49, &t);
            *second = t;
        }
        else if (obj->AsItem())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x19ba, &t);
            *second = t;
        }
        else if (obj->AsWayPoint())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x19bc, &t);
            *second = t;
        }
        else if (obj->AsTrigger())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0x1bff, &t);
            *second = t;
        }
        else if (obj->AsPlaceable())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0xbea, &t);
            *second = t;
        }
        else if (obj->AsAreaOfEffectObject())
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0xbeb, &t);
            *second = t;
        }
        else
        {
            ECBase::ECString t;
            GetText(g_tlkTable, 0xbec, &t);
            *second = t;
        }
        outLabel[0] = first;
        outValue[0] = second;
        outLabel[1] = third;
        outValue[1] = fourth;
    }
    else
    {
        ECBase::ECString t;
        GetText(g_tlkTable, 0xbec, &t);
        *second = t;
        *status = 1;
        *outLabel = first;
        *outValue = second;
        delete third;
        delete fourth;
    }
}

// From src/Messaging/0x006533D0_ShowPartyPickerMessage_Clone.cpp
// FUNCTION: 0x006533D0
void *ShowPartyPickerMessage::Clone()
{
    return new ShowPartyPickerMessage(*this);
}

// FUNCTION: 0x00653440
int CVirtualMachineCommands::ConnectDebugger()
{
    ECBase::ECString host("127.0.0.1");
    int result = g_clientExoApp->netLayer->ConnectTcpSocket(0, &host, 0x1402);
    EclipseGame *game = EclipseGame::Get();
    if (result != 0)
    {
        game->InitDebugHooks();
    }
    else if (game->LaunchDebugServer())
    {
        result = g_clientExoApp->netLayer->ConnectTcpSocket(result, &host, 0x1402);
        if (result != 0)
            EclipseGame::Get()->InitDebugHooks();
    }
    return result;
}

// From src/Messaging/0x00653520_ShowPartyPickerMessage_GetName.cpp
// FUNCTION: 0x00653520
void *ShowPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowPartyPickerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowPartyPickerMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowPartyPickerMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowPartyPickerMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowPartyPickerMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowPartyPickerMessage::vf20(int, int, int, int)
{
}

// From src/Scripting/0x00653590_CVirtualMachineCommands_DisconnectDebugger.cpp
// FUNCTION: 0x00653590
void CVirtualMachineCommands::DisconnectDebugger()
{
    g_clientExoApp->netLayer->CloseTcpSocket(0);
    EclipseGame::Get()->InitDebugHooks();
}

// From src/Scripting/0x006535C0_CVirtualMachineCommands_SendToDebugger.cpp
// FUNCTION: 0x006535C0
void CVirtualMachineCommands::SendToDebugger(void *buffer, int length)
{
    g_clientExoApp->netLayer->SendTcpSocket(0, buffer, length);
}

// From src/Scripting/0x006535F0_CVirtualMachineCommands_ReceiveFromDebugger.cpp
// FUNCTION: 0x006535F0
int CVirtualMachineCommands::ReceiveFromDebugger(void *buffer, void *length)
{
    int local = 0;
    CNetLayer *net = g_clientExoApp->netLayer;
    int result = net->ReceiveTcpSocket(&local, buffer, length);
    if (result != 0 && result != 1)
    {
        *(int *)length = 4;
        **(char **)buffer = 0x44;
        (*(char **)buffer)[1] = 0x30;
        (*(char **)buffer)[2] = 0x58;
        (*(char **)buffer)[3] = 0x65;
        result = 1;
    }
    return result;
}

// From src/Scripting/0x00653650_ScriptCommand_PRINTRESOURCE.cpp
// FUNCTION: 0x00653650
int ScriptCommand::PRINTRESOURCE(int, int)
{
    CScriptEvent::ResourceName name;
    int value;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x00653700
int ScriptCommand::TAKESCREENSHOT(int, int argc)
{
    int mode = 0;
    int id1 = 0;
    int id2 = 0;
    int id3 = 0;
    ECBase::ECString name;
    ECBase::ECString text;
    if (argc > 0)
    {
        if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
            return -639;
        if (!(g_pVirtualMachine->StackPopInteger(&id1) && g_pVirtualMachine->StackPopInteger(&id2) &&
              g_pVirtualMachine->StackPopInteger(&id3) && g_pVirtualMachine->StackPopString(&name)))
            return -639;
    }
    if (g_ClientOptions->autoScreenshots.Get() == 0)
        return 0;
    switch (id3)
    {
    case 0:
        text = *LocString(0x615f3).GetText();
        break;
    case 1:
        text = *LocString(0x615f2).GetText();
        break;
    case 2:
        text = *LocString(0x61bbc).GetText();
        if (text.size() == 0)
            text = *LocString(0x615f3).GetText();
        break;
    case 3:
        text = *LocString(0x61bbb).GetText();
        if (text.size() == 0)
            text = *LocString(0x615f2).GetText();
        break;
    }
    bool bad = !LocString(id1).EnsureResolved() || !LocString(id2).EnsureResolved();
    if (!bad)
    {
        TakeScreenshotMessage msg;
        msg.hideInterface = mode != 0;
        msg.title = *LocString(id1).GetText();
        msg.description = *LocString(id2).GetText();
        msg.screenshotType = text;
        msg.storyEventIdText = name;
        GameModeController *gm = g_clientExoApp->gameModeController;
        gm->HandleMessage_TakeScreenshotMessage(msg);
        if (g_ClientOptions->autoScreenshotsNotification.Get() && g_clientExoApp->GetParty() != 0)
        {
            LocString *alert;
            CCParty *party;
            (alert = &LocString(0x60afc), party = g_clientExoApp->GetParty(),
             party->notifications.AddScreenshotAlert(reinterpret_cast<unsigned int>(alert->GetText()),
                                                     reinterpret_cast<unsigned int>(&g_emptyString), 0));
        }
    }
    return 0;
}

// From src/Scripting/0x00653C30_ScriptCommand_GETDEBUGHELPERSENABLED.cpp
// FUNCTION: 0x00653C30
int ScriptCommand::GETDEBUGHELPERSENABLED(int, int)
{
    int iVar1 = g_pVirtualMachine->StackPushInteger(0);
    return iVar1 != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00653C50_ScriptCommand_GETTIME.cpp
// FUNCTION: 0x00653C50
int ScriptCommand::GETTIME(int, int)
{
    int t = 0;
    if (g_clientExoApp != 0)
    {
        EC::WorldTimer *w = g_clientExoApp->worldTimer;
        if (w != 0)
            t = (int)w->GetTotalSeconds();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00653C90_ScriptCommand_ASSIGNFUNCTION.cpp
// FUNCTION: 0x00653C90
int ScriptCommand::ASSIGNFUNCTION(int, int)
{
    CVirtualMachineScript *iStack_8 = 0;
    int iStack_4;
    if (g_pVirtualMachine->StackPopObject(&iStack_4) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopCommand(&iStack_8) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(iStack_4) != 0)
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, selfId, iStack_4, 1, iStack_8);
    return 0;
}

// From src/Scripting/0x00653D20_ScriptCommand_DELAYFUNCTION.cpp
// FUNCTION: 0x00653D20
int ScriptCommand::DELAYFUNCTION(int, int)
{
    float f;
    CVirtualMachineScript *cmd = 0;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopCommand(&cmd) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(selfId) != 0)
    {
        EC::WorldTimer *wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(f);
        EC::WorldTimer *wt2 = g_clientExoApp->worldTimer;
        int ms = wt2->SecondsToDayMilliseconds(f);
        g_clientExoApp->aiMaster->AddEventDeltaTime(days, ms, selfId, selfId, 1, cmd);
    }
    return 0;
}

// From src/Scripting/0x00653DE0_ScriptCommand_EXECUTESCRIPT.cpp
// FUNCTION: 0x00653DE0
int ScriptCommand::EXECUTESCRIPT(int, int)
{
    ECBase::ECString name;
    int objectId;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString copy(name);
    CGameObject *found = g_clientExoApp->GetGameObjectById(objectId);
    if (found != 0)
        g_pVirtualMachine->RunScript(&copy, objectId, true, -1);
    else
        g_pVirtualMachine->RunScript(&copy, -1, false, -1);
    return 0;
}

// From src/Scripting/0x00653EF0_ScriptCommand_GETM2DASTRING.cpp
// FUNCTION: 0x00653EF0
int ScriptCommand::GETM2DASTRING(int, int argc)
{
    ECBase::ECString columnName;
    ECBase::ECString result;
    int handle = -1;
    ECBase::ECString tableName;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&handle) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&columnName) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return VMError::StackUnderflow;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopString(&tableName) == 0)
            return VMError::StackUnderflow;
    }
    if (g_rules != 0)
    {
        C2DASource *table;
        if (handle != -1)
        {
            GdaStore *store = g_rules->gdaStore;
            table = store->FindTable(handle);
        }
        else
        {
            GdaStore *store = g_rules->gdaStore;
            table = store->FindTableByName(&tableName);
        }
        if (table != 0)
        {
            table->GetStringByRowId(row, columnName.Trim(L" \t").ToLowerAscii().Crc32(), &result);
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654150_ScriptCommand_GETM2DARESOURCE.cpp
// FUNCTION: 0x00654150
int ScriptCommand::GETM2DARESOURCE(int, int argc)
{
    ECBase::ECString column;
    CScriptEvent::ResourceName result;
    int tableId = -1;
    ECBase::ECString name;
    int row;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&column) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableId != -1)
    {
        table = g_rules->gdaStore->FindTable(tableId);
    }
    else
    {
        CRules *rules = g_rules;
        GdaStore *store = rules->gdaStore;
        table = store->FindTableByName(&name);
    }
    if (table != 0)
    {
        unsigned int hash = column.Trim(L" \t").ToLowerAscii().Crc32();
        table->GetStringByRowId(row, hash, &result);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006543B0_ScriptCommand_GETM2DAROWIDFROMROWINDEX.cpp
// FUNCTION: 0x006543B0
int ScriptCommand::GETM2DAROWIDFROMROWINDEX(int, int argc)
{
    int tableIdx = -1;
    if (g_pVirtualMachine->StackPopInteger(&tableIdx) == 0)
        return VMError::StackUnderflow;
    int rowIdx = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString name;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableIdx != -1)
    {
        GdaStore *s = g_rules->gdaStore;
        table = (C2DASource *)s->FindTable(tableIdx);
    }
    else
    {
        GdaStore *s = g_rules->gdaStore;
        table = (C2DASource *)s->FindTableByName(&name);
    }
    int outRow = -1;
    if (table != 0)
        table->GetIntByRowIndex(rowIdx, 0x66fbc936, &outRow);
    if (g_pVirtualMachine->StackPushInteger(outRow) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006544F0_ScriptCommand_GETM2DAINT.cpp
// FUNCTION: 0x006544F0
int ScriptCommand::GETM2DAINT(int, int argc)
{
    unsigned int tableIdx = -1;
    ECBase::ECString name;
    int rowIdx = 0;
    int out = 0;
    ECBase::ECString name2;
    if (g_pVirtualMachine->StackPopInteger((int *)&tableIdx) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return VMError::StackUnderflow;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopString(&name2) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table = 0;
    if (tableIdx != -1)
    {
        table = g_rules->gdaStore->FindTable(tableIdx);
    }
    else
    {
        GdaStore *store = g_rules->gdaStore;
        table = (C2DASource *)store->FindTableByName(&name2);
    }
    if (table != 0)
    {
        table->GetIntByRowId(rowIdx, name.Trim(L" \t").ToLowerAscii().Crc32(), &out);
    }
    if (g_pVirtualMachine->StackPushInteger(out) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654700_ScriptCommand_GETHASHEDM2DAINT.cpp
// FUNCTION: 0x00654700
int ScriptCommand::GETHASHEDM2DAINT(int, int)
{
    int tableId;
    unsigned int row;
    int rowId;
    int value;
    tableId = -1;
    row = 0;
    rowId = 0;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&row) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return VMError::StackUnderflow;
    if (tableId != -1)
    {
        GdaStore *store = g_rules->gdaStore;
        C2DASource *t = store->FindTable(tableId);
        if (t != 0)
            t->GetIntByRowId(rowId, row, &value);
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x006547C0_ScriptCommand_GETM2DAFLOAT.cpp
// FUNCTION: 0x006547C0
int ScriptCommand::GETM2DAFLOAT(int, int argc)
{
    int tableId = -1;
    ECBase::ECString colName;
    float value = 0.0f;
    int rowId = 0;
    ECBase::ECString tableName;
    if (!g_pVirtualMachine->StackPopInteger(&tableId))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&colName))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&rowId))
        return VMError::StackUnderflow;
    if (argc > 3 && !g_pVirtualMachine->StackPopString(&tableName))
        return VMError::StackUnderflow;
    C2DASource *table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else
    {
        GdaStore *store = g_rules->gdaStore;
        table = store->FindTableByName(&tableName);
    }
    if (table)
        table->GetFloatByRowId(rowId, colName.Trim(L" \t").ToLowerAscii().Crc32(), &value);
    if (!g_pVirtualMachine->StackPushFloat(value))
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006549D0_ScriptCommand_GETM2DAROWS.cpp
// FUNCTION: 0x006549D0
int ScriptCommand::GETM2DAROWS(int, int argc)
{
    int tableId = -1;
    int value = 0;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else
    {
        GdaStore *store = g_rules->gdaStore;
        table = static_cast<C2DASource *>(store->FindTableByName(&name));
    }
    if (table != 0)
    {
        value = table->vf14();
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654AE0_ScriptCommand_GETM2DACOLUMNS.cpp
// FUNCTION: 0x00654AE0
int ScriptCommand::GETM2DACOLUMNS(int, int)
{
    int id = -1;
    int count = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(id);
    if (table != 0)
        count = table->GetColumnCount();
    return g_pVirtualMachine->StackPushInteger(count) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654B50_ScriptCommand_GETTLKTABLESTRING.cpp
// FUNCTION: 0x00654B50
int ScriptCommand::GETTLKTABLESTRING(int, int)
{
    CScriptEvent::ResourceName s1;
    ECBase::ECString s2;
    int flag;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    if (flag != DAT_00AF1110 && flag != DAT_00AF1111)
        flag = DAT_00AF1110;
    SetTlkFlagAndGet(g_tlkTable, (unsigned char)flag, id, &s1);
    s2 = s1;
    if (g_pVirtualMachine->StackPushString(&s2) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654CB0_ScriptCommand_GETGAMEDIFFICULTY.cpp
// FUNCTION: 0x00654CB0
int ScriptCommand::GETGAMEDIFFICULTY(int, int)
{
    int v = g_ClientOptions->attr68.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654CE0_ScriptCommand_GETGRAPHICSDETAILLEVEL.cpp
// FUNCTION: 0x00654CE0
int ScriptCommand::GETGRAPHICSDETAILLEVEL(int, int)
{
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00654D10_ScriptCommand_DEBUGSPAWNDEBUGGER.cpp
// FUNCTION: 0x00654D10
int ScriptCommand::DEBUGSPAWNDEBUGGER(int, int)
{
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0 && m->flag194 != 0)
        g_pVirtualMachine->RequestDebuggerBreak(1);
    return 0;
}

// From src/Scripting/0x00654D40_ScriptCommand_GETCURRENTSCRIPTNAME.cpp
// FUNCTION: 0x00654D40
int ScriptCommand::GETCURRENTSCRIPTNAME(int, int)
{
    ECBase::ECString *n = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    int r = g_pVirtualMachine->StackPushString(n);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654D70_ScriptCommand_GETCURRENTSCRIPTRESOURCE.cpp
// FUNCTION: 0x00654D70
int ScriptCommand::GETCURRENTSCRIPTRESOURCE(int, int)
{
    ECBase::ECString *name = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    ECBase::ECString resource(ECBase::ECString(*name + L".ncs"));
    if (g_pVirtualMachine->StackPushResource(&resource) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x00654E40
int ScriptCommand::ADDITEMSUBITEM(int, int)
{
    int obj;
    int obj2;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&obj2) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return VMError::StackUnderflow;
    CCItem *item = (CCItem *)g_clientExoApp->GetItemById(obj);
    if (item != 0)
    {
        AttachRuneToItemMessage msg;
        msg.slotIndex = val;
        msg.runeItemId = obj2;
        item->HandleMessage_AttachRuneToItemMessage(&msg);
    }
    return 0;
}

// From src/Scripting/0x00654F30_ScriptCommand_REMOVEITEMSUBITEM.cpp
// FUNCTION: 0x00654F30
int ScriptCommand::REMOVEITEMSUBITEM(int, int)
{
    int itemId;
    int rune;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rune) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = (CCItem *)((CClientExoApp *)g_clientExoApp)->GetItemById(itemId);
    if (item != 0)
    {
        DetachRuneFromItemMessage msg;
        msg.slotIndex = rune;
        item->HandleMessage_DetachRuneFromItemMessage(&msg);
    }
    return 0;
}

// From src/Scripting/0x00655000_ScriptCommand_GetAreaOrAttackTarget.cpp
// FUNCTION: 0x00655000
int ScriptCommand::GetAreaOrAttackTarget(int param_1, int)
{
    int id = 0xffffffff;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (param_1 == kGetArea)
            value = obj->areaId;
        CCCreature *c = obj->GetCreature();
        if (c != 0 && param_1 == kGetAttackTarget && c->combatData != 0)
            value = c->combatData->attackTargetId;
    }
    return g_pVirtualMachine->StackPushObject(value) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00655090_ScriptCommand_GETFACING.cpp
// FUNCTION: 0x00655090
int ScriptCommand::GETFACING(int, int argc)
{
    volatile float facing = -1.0f;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int dir = 1;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&dir) == 0)
        return VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        __declspec(align(16)) Vector3 v;
        v.x = p->orientation.x;
        v.y = p->orientation.y;
        v.z = p->orientation.z;
        if (dir == 1)
            v.y = v.y * -1.0;
        facing = Vector3::ToAngle(v);
    }
    return g_pVirtualMachine->StackPushFloat(facing) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x00655170
void __cdecl SetFacing(CCObject *param_1, Vector3 *param_2)
{
    if (!param_1->IsActive())
    {
        param_1->SetOrientation((const __m128 *)param_2);
        return;
    }
    CCCreature *pvVar3 = param_1->GetCreature();
    if (pvVar3 != 0)
    {
        pvVar3->movementController.SetDesiredFacing(&param_2->x);
        return;
    }
    param_1->SetFacingAngle(Vector3::ToAngle(*param_2));
}

// From src/Scripting/0x006551D0_ScriptCommand_SETFACING.cpp
// FUNCTION: 0x006551D0
int ScriptCommand::SETFACING(int, int argc)
{
    int flag;
    float angle;
    int obj;
    __declspec(align(16)) Vector3 v;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    flag = 1;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    Vector3::FromAngle(&v.x, angle);
    if (flag == 1)
        v.y = v.y * -1.0;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        SetFacing(o, &v);
    return 0;
}

// From src/Scripting/0x00655290_ScriptCommand_GETORIENTATION.cpp
// FUNCTION: 0x00655290
int ScriptCommand::GETORIENTATION(int, int)
{
    int id;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CGameObject *o = g_clientExoApp->GetGameObjectById(id);
    if (o != 0)
    {
        if (o->AsObject() != 0)
        {
            CCObject *co = o->AsObject();
            if (co != 0)
            {
                if (co->AsObject() != 0)
                {
                    v.v = co->orientation.v;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector((float *)&v) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00655340_ScriptCommand_SETORIENTATION.cpp
// FUNCTION: 0x00655340
int ScriptCommand::SETORIENTATION(int, int)
{
    int obj;
    Math::Vector4f v;
    Math::Vector4f tmp;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *o = g_clientExoApp->GetGameObjectById(obj);
    if (o != 0)
    {
        if (o->AsObject() != 0)
        {
            CCObject *p = o->AsObject();
            if (p != 0)
            {
                if (p->AsObject() != 0)
                {
                    Math::Vector4f *normalized = Vector3::Normalized(&tmp, &v);
                    v.v = normalized->v;
                    p->SetOrientation(&v.v);
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00655400_ScriptCommand_GETPOSITION.cpp
// FUNCTION: 0x00655400
int ScriptCommand::GETPOSITION(int, int)
{
    int id;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *object = obj->AsObject();
            if (object != 0)
            {
                if (object->AsObject() != 0)
                {
                    v.v = object->position.v;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector(&v.x) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006554B0_ScriptCommand_SETPOSITION.cpp
// FUNCTION: 0x006554B0
int ScriptCommand::SETPOSITION(int, int)
{
    Math::Vector4f pos;
    float objF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int flag;
    Math::Vector4f out;
    if (g_pVirtualMachine->StackPopObject((int *)&objF) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = (CCObject *)g_clientExoApp->GetGameObjectById(*(int *)&objF);
    if (obj == 0)
        return 0;
    if (obj->AsObject() == 0)
        return 0;
    CCObject *o = obj->AsObject();
    if (o == 0)
        return 0;
    if (o->AsObject() == 0)
        return 0;
    if (flag == 0 || o->objectType != 6)
    {
        o->SetPosition((Math::Vector4f *)&pos, false);
        return 0;
    }
    CCCreature *c = o->GetCreature();
    CCArea *area = o->Area();
    if (area != 0 && c != 0)
    {
        if (c->InPartyByte())
        {
            if (!c->IsControlled())
            {
                CCCreature *controlled = g_clientExoApp->GetControlledCreature();
                if (controlled != 0)
                {
                    Math::Vector4f diff;
                    _mm_store_ps((float *)&diff,
                                 _mm_sub_ps(_mm_load_ps((float *)&pos), _mm_load_ps((float *)&controlled->position)));
                    if (Vector3::LengthSquared2D((float *)&diff) < 0.01f)
                        c->PlaceInPartyFormation(controlled, &pos.x);
                }
            }
        }
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        int r = area->GetSafeLocation((Math::Vector4f *)&pos, 5.0f, c->Movement(), 1, (Math::Vector4f *)&out, true, 1,
                                      0.0f);
        if (r == 1)
        {
            ((EffectsHolder *)(SEffectsHolder *)c)->RemoveSyncEffects();
            c->syncAlign.SetRate(0.0f);
            c->syncAlign.StopPartnerRate();
            AnimBase *anim = c->GetAnimation();
            anim->rootMotion.Reset();
            c->SetPosition((Math::Vector4f *)&out, false);
            return 0;
        }
    }
    return 0;
}

// From src/Scripting/0x006556B0_ScriptCommand_SETFACINGPOSITION.cpp
// FUNCTION: 0x006556B0
int ScriptCommand::SETFACINGPOSITION(int, int)
{
    int id;
    Math::Vector4f tmp;
    Math::Vector4f diff;
    Math::Vector4f pos;
    CGameObject *obj;
    Vector3 *n;

    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    diff.x = 0.0;
    diff.y = 0.0;
    diff.z = 0.0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return Scripting::VMError::StackUnderflow;
    obj = g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    if (obj->AsObject() == 0)
        return 0;
    CCObject *co = obj->AsObject();
    if (co == 0)
        return 0;
    if (co->AsObject() == 0)
        return 0;
    *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)&pos, *(__m128 *)&co->position);
    Math::Vector4f *norm = Vector3::Normalized(&tmp, &diff);
    diff.v = norm->v;
    SetFacing(co, AsVector3(&diff));
    return 0;
}

// From src/Scripting/0x00655790_ScriptCommand_SETFACINGOBJECT.cpp
// FUNCTION: 0x00655790
int ScriptCommand::SETFACINGOBJECT(int, int argc)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    int id1;
    int id2;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return Scripting::VMError::StackUnderflow;
    flag = 1;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CGameObject *a = g_clientExoApp->GetGameObjectById(id1);
    CGameObject *b = g_clientExoApp->GetGameObjectById(id2);
    if (a != 0 && a->AsObject() != 0 && b != 0 && b->AsObject() != 0)
    {
        CCObject *self = a->AsObject();
        CCObject *other = b->AsObject();
        if (self != 0 && self->AsObject() != 0 && other != 0 && other->AsObject() != 0)
        {
            __m128 d = _mm_sub_ps(_mm_load_ps(&other->position.x), _mm_load_ps(&self->position.x));
            _mm_store_ps(&v.x, d);
            Math::Vector4f tmp;
            Math::Vector4f *n = Vector3::Normalized(&tmp, &v);
            v.v = n->v;
            if (flag == 0)
            {
                tmp.x = -v.x;
                tmp.y = -v.y;
                tmp.z = -v.z;
                _mm_store_ps(&v.x, _mm_load_ps(&tmp.x));
            }

            SetFacing(self, AsVector3(&v));
        }
    }
    return 0;
}

struct AngleObjectVectors
{
    Math::Vector4f pa;
    Math::Vector4f pb;
    Math::Vector4f dir;
    __forceinline AngleObjectVectors()
    {
    }
};

// From src/Scripting/0x00655910_ScriptCommand_GETANGLEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655910
int ScriptCommand::GETANGLEBETWEENOBJECTS(int, int)
{
    int a;
    int b;
    float angle;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p1 = g_clientExoApp->GetObjectById(a);
    CCObject *p2 = g_clientExoApp->GetObjectById(b);
    angle = 0.0f;
    if (p1 != 0 && p2 != 0)
    {
        AngleObjectVectors pair;

        pair.pa.x = p1->position.x;
        pair.pa.y = p1->position.y;
        pair.pa.z = p1->position.z;
        pair.pb.x = p2->position.x;
        pair.pb.y = p2->position.y;
        pair.pb.z = p2->position.z;
        *(__m128 *)&pair.pb = _mm_sub_ps(*(__m128 *)&pair.pa, *(__m128 *)&pair.pb);
        pair.dir.x = p1->orientation.x;
        pair.dir.y = p1->orientation.y;
        pair.dir.z = p1->orientation.z;
        Vector3::Normalized(&pair.pa, &pair.pb);
        angle = Vector3::SignedAngleBetween(&pair.dir, &pair.pa) + 180.0;
    }
    return g_pVirtualMachine->StackPushFloat(angle) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00655A50_ScriptCommand_GETDISTANCEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655A50
int ScriptCommand::GETDISTANCEBETWEENOBJECTS(int, int)
{
    float dist = -1.0f;
    int id1;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    int id2;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -0x27f;
    CCObject *o1 = (CCObject *)g_clientExoApp->GetGameObjectById(id1);
    CCObject *o2 = (CCObject *)g_clientExoApp->GetGameObjectById(id2);
    if (o1 != 0 && o1->AsObject() != 0 && o2 != 0 && o2->AsObject() != 0)
    {
        o1 = o1->AsObject();
        o2 = o2->AsObject();
        if (o1 != 0 && o2 != 0 && o1->AsObject() != 0 && o2->AsObject() != 0)
        {
            __declspec(align(16)) Math::Vector4f diff;
            *(__m128 *)&diff = *(__m128 *)&Subtract(*(PositionCopy *)&o2->position, *(PositionCopy *)&o1->position);
            dist = Vector3::Magnitude(*(Vector3 *)&diff);
        }
    }
    return g_pVirtualMachine->StackPushFloat(dist) ? 0 : -0x27e;
}

struct LocationVectorPair
{
    Math::Vector4f vb;
    Math::Vector4f va;
    __forceinline LocationVectorPair()
    {
    }
};

// From src/Scripting/0x00655B70_ScriptCommand_GETDISTANCEBETWEENLOCATIONS.cpp
// FUNCTION: 0x00655B70
int ScriptCommand::GETDISTANCEBETWEENLOCATIONS(int, int)
{
    LocationVectorPair p;
    CScriptLocation *a;
    CScriptLocation *b;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int *)&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int *)&b) == 0)
        return Scripting::VMError::StackUnderflow;
    float d = -1.0f;
    if (a->area == b->area)
    {
        p.va.x = a->position.x;
        p.va.y = a->position.y;
        p.va.z = a->position.z;
        float bx = b->position.x;
        _WriteBarrier();
        __m128 m1 = _mm_load_ps(&p.va.x);
        p.vb.x = bx;
        p.vb.y = b->position.y;
        p.vb.z = b->position.z;
        _mm_store_ps(&p.va.x, _mm_sub_ps(_mm_load_ps(&p.vb.x), m1));
        d = sqrtf(p.va.y * p.va.y + p.va.x * p.va.x + p.va.z * p.va.z);
    }
    if (g_pVirtualMachine->StackPushFloat(d) == 0)
        return Scripting::VMError::StackOverflow;
    delete a;
    delete b;
    return 0;
}

// From src/Scripting/0x00655CA0_ScriptCommand_CHECKLINEOFSIGHTPOSITION.cpp
// FUNCTION: 0x00655CA0
int ScriptCommand::CHECKLINEOFSIGHTPOSITION(int, int)
{
    Vec3 from;
    Vec3 to;
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    int value = 0;
    if (g_pVirtualMachine->StackPopVector((float *)&from) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector((float *)&to) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(this->selfId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *o = obj->AsObject();
            CCArea *area = o->Area();
            if (area != 0)
            {
                from.z = from.z + g_lineOfSightEyeHeight;
                to.z = to.z + g_lineOfSightEyeHeight;
                value = area->LineOfSight(&from, &to, 0, -1, 0x24) ? 1 : 0;
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Messaging/0x00655D90_DisplayFloatyMessage_Clone.cpp
// FUNCTION: 0x00655D90
void *DisplayFloatyMessage::Clone()
{
    return new DisplayFloatyMessage(*this);
}

// From src/Messaging/0x00655E00_DisplayFloatyMessage_GetName.cpp
// FUNCTION: 0x00655E00
void *DisplayFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayFloatyMessage");
    return &s_name;
}

// From src/Scripting/0x00655E90_ScriptCommand_RESOURCETOSTRING.cpp
// FUNCTION: 0x00655E90
int ScriptCommand::RESOURCETOSTRING(int, int)
{
    CScriptEvent::ResourceName res;
    ECBase::ECString str;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return VMError::StackUnderflow;
    str = res;
    if (g_pVirtualMachine->StackPushString(&str) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00655FA0_ScriptCommand_GETLOCALINT.cpp
// FUNCTION: 0x00655FA0
int ScriptCommand::GETLOCALINT(int, int)
{
    RawScriptVariableKey keyStorage;
    ScriptVariableKey &key = keyStorage.ref();
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
    }

    int value = 0;
    if (backend != 0)
    {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalInt(&key);
    }

    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656120_ScriptCommand_SETLOCALINT.cpp
// FUNCTION: 0x00656120
int ScriptCommand::SETLOCALINT(int, int)
{
    ECBase::ECString name;
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopString(&name) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        ScriptVariableTable *b = 0;
        if (go->objectType == 4)
        {
            char *p = (char *)go->AsArea();
            b = (ScriptVariableTable *)(p + 0x260);
        }
        else if (go->objectType == 3)
        {
            char *p = (char *)go->AsModule();
            b = (ScriptVariableTable *)(p + 0x394);
        }
        else if (go->AsObject() != 0)
        {
            b = GetVariables(go->AsObject(), &CCObject::scriptVariables);
        }
        if (b != 0)
        {
            RawScriptVariableKey keyStorage;
            ScriptVariableKey &key = keyStorage.ref();
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b->ForScript_SetLocalInt(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656290_ScriptCommand_GETLOCALFLOAT.cpp
// FUNCTION: 0x00656290
int ScriptCommand::GETLOCALFLOAT(int, int)
{
    union {
        ScriptVariableKey *alignment;
        unsigned char bytes[sizeof(ScriptVariableKey)];
    } keyStorage;
    ScriptVariableKey &key = *reinterpret_cast<ScriptVariableKey *>(&keyStorage);
    float value;
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->typeId == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->typeId == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
    }

    value = 0.0f;
    if (backend != 0)
    {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalFloat(&key);
    }

    if (g_pVirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656420_ScriptCommand_SETLOCALFLOAT.cpp
// FUNCTION: 0x00656420
int ScriptCommand::SETLOCALFLOAT(int, int)
{
    ECBase::ECString name;
    unsigned int key[2];
    int objectId;
    float value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopString(&name) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
    {
        return VMError::StackUnderflow;
    }
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea(), &CCArea::variableTable);
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule(), &CCModule::variableTable);
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                return 0;
            }
            backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
        }
        if (backend != 0)
        {
            reinterpret_cast<ScriptVariableKey *>(key)->ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(),
                                                                                  &name, 1);
            backend->ForScript_SetLocalFloat((const ScriptVariableKey *)&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656590_ScriptCommand_GETLOCALSTRING.cpp
// FUNCTION: 0x00656590
int ScriptCommand::GETLOCALSTRING(int, int)
{
    unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    ECBase::ECString args;
    ECBase::ECString result;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&args) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        ScriptVariableTable *sb;
        if (go->objectType == 4)
        {
            CCArea *area = reinterpret_cast<CCArea *>(go->AsArea());
            sb = &area->variableTable;
        }
        else if (go->objectType == 3)
        {
            CCModule *module = reinterpret_cast<CCModule *>(go->AsModule());
            sb = &module->variableTable;
        }
        else
        {
            if (go->AsObject() == 0)
                goto done;
            CCObject *object = go->AsObject();
            sb = &object->scriptVariables;
        }
        if (sb != 0)
        {
            reinterpret_cast<ScriptVariableKey *>(keyStorage)
                ->ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &args, 1);
            result = sb->ForScript_GetLocalString(reinterpret_cast<const ScriptVariableKey *>(keyStorage));
        }
    }
done:
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656750_ScriptCommand_SETLOCALSTRING.cpp
// FUNCTION: 0x00656750
int ScriptCommand::SETLOCALSTRING(int, int)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int id;
    RawScriptVariableKey keyStorage;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = TableAt(obj->AsArea(), 0x260);
        }
        else if (obj->objectType == 3)
        {
            backend = TableAt(obj->AsModule(), 0x394);
        }
        else
        {
            if (obj->AsObject() == 0)
                return 0;
            backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
        }
        if (backend != 0)
        {
            ScriptVariableKey &key = keyStorage.ref();
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalString(&key, &value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x006568D0_ScriptCommand_GETLOCALOBJECT.cpp
// FUNCTION: 0x006568D0
int ScriptCommand::GETLOCALOBJECT(int, int)
{
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    int value;
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->typeId == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->typeId == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
    }

    value = -1;
    if (backend != 0)
    {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalObject(&key);
    }

    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656A50_ScriptCommand_SETLOCALOBJECT.cpp
// FUNCTION: 0x00656A50
int ScriptCommand::SETLOCALOBJECT(int, int)
{
    ECBase::ECString name;
    unsigned int keyStorage[2];
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            int r = obj->AsArea();
            backend = (ScriptVariableTable *)(r + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int r = obj->AsModule();
            backend = (ScriptVariableTable *)(r + 0x394);
        }
        else
        {
            if (obj->AsObject() == 0)
                backend = 0;
            else
            {
                char *r = (char *)obj->AsObject();
                backend = (ScriptVariableTable *)(r + 0x2e0);
            }
        }
        if (backend != 0)
        {
            ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalObject(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656BC0_ScriptCommand_GETLOCALLOCATION.cpp
// FUNCTION: 0x00656BC0
int ScriptCommand::GETLOCALLOCATION(int, int)
{
    ECBase::ECString name;
    CScriptLocation *found = 0;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *table = 0;
        if (obj->objectType == 4)
        {
            table = GetVariables(obj->AsArea(), &CCArea::variableTable);
        }
        else if (obj->objectType == 3)
        {
            table = GetVariables(obj->AsModule(), &CCModule::variableTable);
        }
        else if (obj->AsObject() != 0)
        {
            table = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
        }
        if (table != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            found = table->ForScript_GetLocalLocation(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, found) == 0)
        return -638;
    if (found != 0)
    {
        found->~CScriptLocation();
        ::operator delete(found);
    }
    return 0;
}

// From src/Scripting/0x00656D60_ScriptCommand_SETLOCALLOCATION.cpp
// FUNCTION: 0x00656D60
int ScriptCommand::SETLOCALLOCATION(int, int)
{
    ECBase::ECString name;
    unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
    ScriptVariableKey &key = *reinterpret_cast<ScriptVariableKey *>(keyStorage);
    int id;
    CScriptLocation *loc;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
    {
        return -639;
    }
    if (g_pVirtualMachine->StackPopString(&name) == 0)
    {
        return -639;
    }
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int *)&loc) == 0)
    {
        return -639;
    }
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable *self = 0;
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            int base = obj->AsArea();
            self = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int base = obj->AsModule();
            self = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                char *base = (char *)obj->AsObject();
                self = (ScriptVariableTable *)(base + 0x2e0);
            }
        }

        if (self != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            self->ForScript_SetLocalLocation(&key, (CScriptLocation *)loc, 0, true);
        }
    }
    delete loc;
    return 0;
}

// From src/Scripting/0x00656EF0_ScriptCommand_GETLOCALPLAYER.cpp
// FUNCTION: 0x00656EF0
int ScriptCommand::GETLOCALPLAYER(int, int)
{
    int id;
    RawScriptVariableKey keyStorage;
    ScriptVariableKey *key = &keyStorage.ref();
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj)
    {
        if (obj->objectType == 4)
            backend = TableAt(obj->AsArea(), 0x260);
        else if (obj->objectType == 3)
            backend = TableAt(obj->AsModule(), 0x394);
        else if (obj->AsObject())
            backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
    }
    unsigned int result = 0xffffffff;
    if (backend != 0)
    {
        key->ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        result = backend->ForScript_GetLocalPlayer(key);
    }
    // Exe quirk: pushes the player ID value cast to void *, whereas SETLOCALPLAYER pops an
    // int * and dereferences *structure; consistent only because CopyGameDefinedStructure
    // (0x00674AF0) returns source unchanged for type 5 (Player).
    if (g_pVirtualMachine->StackPushEngineStructure(5, (void *)result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657070_ScriptCommand_SETLOCALPLAYER.cpp
// FUNCTION: 0x00657070
int ScriptCommand::SETLOCALPLAYER(int, int)
{
    ECBase::ECString name;
    int objectId;
    int *structure;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    // Exe quirk: mixes pointer and value with GETLOCALPLAYER (pops type 5 as int * and
    // dereferences *structure, then deletes it); consistent only because
    // CopyGameDefinedStructure (0x00674AF0) returns source verbatim for type 5 (Player).
    if (g_pVirtualMachine->StackPopEngineStructure(5, (void **)(int *)&structure) == 0)
        return -639;
    CGameObject *go = g_clientExoApp->GetGameObjectById(objectId);
    if (go != 0)
    {
        ScriptVariableTable *sb;
        if (go->objectType == 4)
        {
            char *p = (char *)go->AsArea();
            p += 0x260;
            sb = (ScriptVariableTable *)p;
        }
        else if (go->objectType == 3)
        {
            char *p = (char *)go->AsModule();
            p += 0x394;
            sb = (ScriptVariableTable *)p;
        }
        else
        {
            if (go->AsObject() == 0)
                sb = 0;
            else
            {
                char *p = (char *)go->AsObject();
                p += 0x2e0;
                sb = (ScriptVariableTable *)p;
            }
        }
        if (sb != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            sb->ForScript_SetLocalPlayer(&key, *structure, 0, true);
        }
    }
    ::operator delete(structure);
    return 0;
}

// From src/Scripting/0x006571F0_ScriptCommand_GETLOCALEVENT.cpp
// FUNCTION: 0x006571F0
int ScriptCommand::GETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    CScriptEvent *b = 0;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *sb = 0;
        if (obj->objectType == 4)
        {
            unsigned int p = (unsigned int)obj->AsArea();
            sb = (ScriptVariableTable *)(p + 0x260);
        }
        else if (obj->objectType == 3)
        {
            unsigned int p = (unsigned int)obj->AsModule();
            sb = (ScriptVariableTable *)(p + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                sb = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (sb != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEvent(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void *)(int)b) == 0)
        return Scripting::VMError::StackOverflow;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x00657380_ScriptCommand_SETLOCALEVENT.cpp
// FUNCTION: 0x00657380
int ScriptCommand::SETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    CScriptEvent *st;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&st) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                backend = 0;
            }
            else
            {
                backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (backend != 0)
        {
            unsigned int keyStorage[2];
            ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEvent(&key, (CScriptEvent *)(const CScriptEvent *)st, 0, true);
        }
    }
    if (st != 0)
    {
        delete st;
    }
    return 0;
}

// From src/Scripting/0x00657500_ScriptCommand_GETLOCALCOMMAND.cpp
// FUNCTION: 0x00657500
int ScriptCommand::GETLOCALCOMMAND(int, int)
{
    int obj;
    ECBase::ECString name;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    ScriptVariableTable *sb = 0;
    Command *b = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        if (go->typeId == 4)
        {
            char *p = (char *)go->AsArea();
            sb = (ScriptVariableTable *)(p + 0x260);
        }
        else if (go->typeId == 3)
        {
            char *p = (char *)go->AsModule();
            sb = (ScriptVariableTable *)(p + 0x394);
        }
        else
        {
            if (go->AsObject() != 0)
            {
                sb = GetVariables(go->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (sb != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalCommand(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Command - ScriptType::EngineStructure, b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657670_ScriptCommand_GETLOCALEFFECT.cpp
// FUNCTION: 0x00657670
int ScriptCommand::GETLOCALEFFECT(int, int)
{
    ECBase::ECString name;
    int objId;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    CGameEffect *b = 0;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *sb = 0;
        if (obj->objectType == 4)
        {
            unsigned int p = (unsigned int)obj->AsArea();
            sb = (ScriptVariableTable *)(p + 0x260);
        }
        else if (obj->objectType == 3)
        {
            unsigned int p = (unsigned int)obj->AsModule();
            sb = (ScriptVariableTable *)(p + 0x394);
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                sb = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (sb != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEffect(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, (void *)(int)b) == 0)
        return Scripting::VMError::StackOverflow;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x00657800_ScriptCommand_SETLOCALEFFECT.cpp
// FUNCTION: 0x00657800
int ScriptCommand::SETLOCALEFFECT(int, int)
{
    ECBase::ECString name;
    int objId;
    CGameEffect *st;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&st) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            int base = obj->AsArea();
            backend = (ScriptVariableTable *)(base + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int base = obj->AsModule();
            backend = (ScriptVariableTable *)(base + 0x394);
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                backend = 0;
            }
            else
            {
                backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (backend != 0)
        {
            unsigned int keyStorage[2];
            ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEffect(&key, st, 0, true);
        }
    }
    if (st != 0)
    {
        delete st;
    }
    return 0;
}

// From src/Scripting/0x00657980_ScriptCommand_GETLOCALRESOURCE.cpp
// FUNCTION: 0x00657980
int ScriptCommand::GETLOCALRESOURCE(int, int)
{
    int id;
    unsigned int keyStorage[2];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    ECBase::ECString name;
    CScriptEvent::ResourceName result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable *sb;
    if (obj == 0)
    {
        sb = 0;
    }
    else if (obj->typeId == 4)
    {
        int base = obj->AsArea();
        sb = (ScriptVariableTable *)(base + 0x260);
    }
    else if (obj->typeId == 3)
    {
        int base = obj->AsModule();
        sb = (ScriptVariableTable *)(base + 0x394);
    }
    else if (obj->AsObject() == 0)
    {
        sb = 0;
    }
    else
    {
        sb = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
    }
    if (sb)
    {
        key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        result = sb->ForScript_GetLocalResource(&key);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657B40_ScriptCommand_SETLOCALRESOURCE.cpp
// FUNCTION: 0x00657B40
int ScriptCommand::SETLOCALRESOURCE(int, int)
{
    int id;
    ECBase::ECString name;
    CScriptEvent::ResourceName res;
    unsigned int keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned int)];
    ScriptVariableKey &key = *(ScriptVariableKey *)keyStorage;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            int r = (int)obj->AsArea();
            backend = (ScriptVariableTable *)(r + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int r = (int)obj->AsModule();
            backend = (ScriptVariableTable *)(r + 0x394);
        }
        else
        {
            backend = 0;
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (backend != 0)
        {
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalResource(&key, &res, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00657CC0_ScriptCommand_GETSTRINGLENGTH.cpp
// FUNCTION: 0x00657CC0
int ScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushInteger(s.size()) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657D80_ScriptCommand_ISSTRINGEMPTY.cpp
// FUNCTION: 0x00657D80
int ScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    CVirtualMachine *vm = g_pVirtualMachine;
    int empty = (s.size() == 0);
    if (vm->StackPushInteger(empty) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657E40_ScriptCommand_SIGNALEVENT.cpp
// FUNCTION: 0x00657E40
int ScriptCommand::SIGNALEVENT(int, int argc)
{
    int id;
    CScriptEvent *st;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&st) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(id) != 0)
    {
        AIMaster *ai = g_clientExoApp->aiMaster;
        if (ai != 0)
        {
            if (flag == 0)
            {
                ai->AddEventDeltaTime(0, 0, this->selfId, id, 10, st);
                return 0;
            }
            ai->DeliverNow(this->selfId, id, 10, st);
            return 0;
        }
    }
    if (st != 0)
        delete st;
    return 0;
}

// From src/Scripting/0x00657F30_ScriptCommand_DELAYEVENT.cpp
// FUNCTION: 0x00657F30
int ScriptCommand::DELAYEVENT(int, int argc)
{
    float seconds;
    int objId;
    CScriptEvent *obj;
    if (g_pVirtualMachine->StackPopFloat(&seconds) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name;
    if (argc >= 4)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CGameObject *id = g_clientExoApp->GetGameObjectById(objId);
    AIMaster *ai = 0;
    if (id != 0)
        ai = g_clientExoApp->aiMaster;
    if (id == 0 || ai == 0)
    {
        if (obj != 0)
        {
            delete obj;
            obj = 0;
        }
    }
    else
    {
        if (name.size() != 0 && obj != 0)
            obj->ownScript = name;
        EC::WorldTimer *wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(seconds);
        wt = g_clientExoApp->worldTimer;
        int ms = wt->SecondsToDayMilliseconds(seconds);
        ai->AddEventDeltaTime(days, ms, this->selfId, objId, 10, obj);
        obj = 0;
    }
    return 0;
}

// From src/Scripting/0x006580D0_ScriptCommand_EVENT.cpp
// FUNCTION: 0x006580D0
int ScriptCommand::EVENT(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptEvent *ev = new CScriptEvent();
    ev->type = value;
    ev->creator = this->selfId;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void *)(int)ev) == 0)
        return Scripting::VMError::StackOverflow;
    delete ev;
    return 0;
}

// From src/Scripting/0x006581B0_ScriptCommand_ISEVENTVALID.cpp
// FUNCTION: 0x006581B0
int ScriptCommand::ISEVENTVALID(int, int)
{
    CScriptEvent *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int r = 0;
    if (obj != 0 && obj->type != 0)
        r = 1;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658210_ScriptCommand_GETCURRENTEVENT.cpp
// FUNCTION: 0x00658210
int ScriptCommand::GETCURRENTEVENT(int, int)
{
    int target = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(selfId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *p = obj->AsObject();
            if (p != 0)
                target = (int)p->currentScriptEvent;
        }
        else if (obj->objectType == 4)
        {
            CCArea *p = (CCArea *)obj->AsArea();
            if (p != 0)
                target = (int)p->currentEvent;
        }
        else if (obj->objectType == 3)
        {
            CCModule *p = (CCModule *)obj->AsModule();
            if (p != 0)
                target = (int)p->currentEvent;
        }
    }
    return g_pVirtualMachine->StackPushEngineStructure(0, (void *)target) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006582A0_ScriptCommand_GETEVENTCREATOR.cpp
// FUNCTION: 0x006582A0
int ScriptCommand::GETEVENTCREATOR(int, int)
{
    CScriptEvent *obj = 0;
    int id = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        id = obj->creator;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658310_ScriptCommand_SETEVENTCREATOR.cpp
// FUNCTION: 0x00658310
int ScriptCommand::SETEVENTCREATOR(int, int)
{
    CScriptEvent *obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        obj->creator = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658390_ScriptCommand_GETEVENTTYPE.cpp
// FUNCTION: 0x00658390
int ScriptCommand::GETEVENTTYPE(int, int)
{
    CScriptEvent *s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&s) == 0)
        return Scripting::VMError::StackUnderflow;
    int v = 0;
    if (s != 0)
        v = s->type;
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return Scripting::VMError::StackOverflow;
    if (s != 0)
        delete s;
    return 0;
}

// From src/Scripting/0x006583F0_ScriptCommand_SETEVENTTYPE.cpp
// FUNCTION: 0x006583F0
int ScriptCommand::SETEVENTTYPE(int, int)
{
    CScriptEvent *obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int *)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        obj->type = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void *)(int)obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658470_ScriptCommand_GETEVENTLOCATION.cpp
// FUNCTION: 0x00658470
int ScriptCommand::GETEVENTLOCATION(int, int)
{
    CScriptEvent *arr;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Event - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    int idx;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    VectorStorage pos;

    GraphicsStructures::Array<Math::Vector4f> *vecs = arr->vectors;
    if (vecs != 0)
    {
        int count = vecs->size;
        if (count > idx)
            *(__m128 *)&pos = *(__m128 *)arr->GetVector(idx);
    }
    unsigned int id = arr->creator;
    unsigned int objVal = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        objVal = obj->areaId;
    CScriptLocation *loc = new CScriptLocation();
    *reinterpret_cast<VectorStorage *>(&loc->position) = pos;
    loc->area = objVal;
    *reinterpret_cast<VectorStorage *>(&loc->orientation) = VectorStorage();
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Location - ScriptType::EngineStructure, loc) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    delete loc;
    return 0;
}

// From src/Scripting/0x006585F0_ScriptCommand_SETEVENTLOCATION.cpp
// FUNCTION: 0x006585F0
int ScriptCommand::SETEVENTLOCATION(int, int)
{
    CScriptEvent *event;
    CScriptLocation *pos = 0;
    int idx;
    Math::Vector4f vec;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&event) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&pos) == 0)
        return Scripting::VMError::StackUnderflow;
    vec.x = pos->position.x;
    vec.y = pos->position.y;
    vec.z = pos->position.z;
    event->SetVector(idx, &vec);
    if (g_pVirtualMachine->StackPushEngineStructure(0, event) == 0)
        return Scripting::VMError::StackOverflow;
    if (event != 0)
        delete event;
    if (pos != 0)
    {
        CScriptLocation *location = pos;
        delete location;
    }
    return 0;
}

// From src/Scripting/0x006586D0_ScriptCommand_HANDLEEVENT.cpp
// FUNCTION: 0x006586D0
int ScriptCommand::HANDLEEVENT(int, int)
{
    ECBase::ECString name;
    int zero = 0;
    CScriptEvent *ev;
    ev = (CScriptEvent *)zero;
    if (g_pVirtualMachine->StackPopEngineStructure(zero, (void **)&ev) == zero)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&name) == zero)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString script(name);
    int pos = script.find(L'.', zero);
    script = script.Left(pos);
    CGameObject *obj = g_clientExoApp->GetGameObjectById(selfId);

    if (obj != (CGameObject *)zero)
    {
        if (obj->AsObject() != (CCObject *)zero)
        {
            CCObject *o = obj->AsObject();
            if (script.size() == zero)
                script = o->eventScriptName;
            o->DeliverEventScript(ev, &script);
            ev = 0;
        }
        else if (obj->typeId == 4)
        {
            CCArea *a = (CCArea *)obj->AsArea();
            if (script.size() == zero)
                script = a->eventScriptName;
            a->RunEventScript(ev, &script);
            ev = 0;
        }
        else if (obj->typeId == 3)
        {
            CCModule *m = (CCModule *)obj->AsModule();
            if (script.size() == zero)
                script = m->eventScriptName;
            m->RunEventScript(ev, &script, true);
            ev = 0;
        }
    }
    if (ev)
    {
        delete ev;
        ev = 0;
    }
    return 0;
}

// From src/Scripting/0x006588E0_ScriptCommand_HANDLEEVENT_STRING.cpp
// FUNCTION: 0x006588E0
int ScriptCommand::HANDLEEVENT_STRING(int, int)
{
    CGameObject *o = 0;
    ECBase::ECString s;
    CScriptEvent *ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int *)&ev) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    o = (CGameObject *)g_clientExoApp->GetGameObjectById(selfId);
    if (o != 0)
    {
        if (o->AsObject() != 0)
        {
            CCObject *obj = o->AsObject();
            if (s.size() == 0)
                s = obj->eventScriptName;
            obj->DeliverEventScript(ev, &s);
            ev = 0;
        }
        else if (o->objectType == 4)
        {
            CCArea *area = (CCArea *)o->AsArea();
            if (s.size() == 0)
                s = area->eventScriptName;
            area->RunEventScript(ev, &s);
            ev = 0;
        }
        else if (o->objectType == 3)
        {
            CCModule *module = (CCModule *)o->AsModule();
            if (s.size() == 0)
                s = module->eventScriptName;
            module->RunEventScript(ev, &s, true);
            ev = 0;
        }
        else
        {
            if (ev)
            {
                delete ev;
                ev = 0;
            }
        }
    }
    else
    {
        if (ev)
        {
            delete ev;
            ev = 0;
        }
    }
    return 0;
}

struct ScriptEventObjectId
{
    int value;
    __forceinline ScriptEventObjectId()
    {
    }
};

// From src/Scripting/0x00658AA0_ScriptCommand_SETEVENTSCRIPT.cpp
// FUNCTION: 0x00658AA0
int ScriptCommand::SETEVENTSCRIPT(int, int)
{
    ScriptEventObjectId id;
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopObject(&id.value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString script(resource);
    script = script.Left(script.find(L'.', 0));
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id.value);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *p = obj->AsObject();
            p->eventScriptName = script;
            p->eventScriptSet = 1;
        }
        else
        {
            if (obj->objectType == 4)
            {
                CCArea *p = (CCArea *)obj->AsArea();
                p->eventScriptName = script;
            }
            else if (obj->objectType == 3)
            {
                CCModule *p = (CCModule *)obj->AsModule();
                p->eventScriptName = script;
            }
        }
    }
    return 0;
}

// From src/Messaging/0x00658C50_TakeScreenshotMessage_Clone.cpp
// FUNCTION: 0x00658C50
void *TakeScreenshotMessage::Clone()
{
    return new TakeScreenshotMessage(*this);
}

// From src/Scripting/0x00658CC0_ScriptCommand_ENABLEEVENT.cpp
// FUNCTION: 0x00658CC0
int ScriptCommand::ENABLEEVENT(int, int)
{
    int objId;
    int enable;
    int event;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&enable) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&event) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *r = obj->AsObject();
            r->SetEventEnabled(event, enable);
            return 0;
        }
        if (obj->objectType == 4)
        {
            CCArea *area = (CCArea *)obj->AsArea();
            area->SetEventEnabled(event, enable);
            return 0;
        }
        if (obj->objectType == 3)
        {
            CCModule *m = (CCModule *)obj->AsModule();
            m->SetEventEnabled(event, enable);
        }
    }
    return 0;
}

// From src/Scripting/0x00658DB0_ScriptCommand_REGISTEREVENTLISTENER.cpp
// FUNCTION: 0x00658DB0
int ScriptCommand::REGISTEREVENTLISTENER(int, int)
{
    int objId;
    int listener;
    int eventType;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&listener) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&eventType) == 0)
        return Scripting::VMError::StackUnderflow;
    if (eventType == 0x15)
        return 0;
    if (eventType >= 0x69)
        return 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj == 0)
        return 0;
    if (obj->AsObject() != 0)
    {
        CCObject *o = obj->AsObject();
        o->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 4)
    {
        CCArea *a = reinterpret_cast<CCArea *>(obj->AsArea());
        a->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 3)
    {
        CCModule *m = reinterpret_cast<CCModule *>(obj->AsModule());
        m->RegisterEventListener(listener, eventType);
    }
    return 0;
}

// From src/Messaging/0x00658EB0_TakeScreenshotMessage_GetName.cpp
// FUNCTION: 0x00658EB0
void *TakeScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"TakeScreenshotMessage");
    return &s_name;
}

// From src/Scripting/0x00658F20_ScriptCommand_UNREGISTEREVENTLISTENER.cpp
// FUNCTION: 0x00658F20
int ScriptCommand::UNREGISTEREVENTLISTENER(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(a);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *o = obj->AsObject();
            o->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 4)
        {
            CCArea *ar = (CCArea *)obj->AsArea();
            ar->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 3)
        {
            CCModule *m = (CCModule *)obj->AsModule();
            m->UnregisterEventListener((void *)b, c);
        }
    }
    return 0;
}

// From src/Scripting/0x00659030_ScriptCommand_GETEVENTTARGET.cpp
// FUNCTION: 0x00659030
int ScriptCommand::GETEVENTTARGET(int, int)
{
    CScriptEvent *s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&s) == 0)
        return Scripting::VMError::StackUnderflow;
    int id = s->target;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return Scripting::VMError::StackOverflow;
    if (s != 0)
        delete s;
    return 0;
}

// From src/Scripting/0x00659090_ScriptCommand_GETEVENTRESOURCE.cpp
// FUNCTION: 0x00659090
int ScriptCommand::GETEVENTRESOURCE(int, int)
{
    CScriptEvent *ev;
    int idx;
    CScriptEvent::ResourceName s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&ev) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    s = *(ECBase::ECString *)ev->GetResource(idx);
    if (s.size() > 0)
    {
        if (!ECResMan::IsValidResourceName(s, false))
            s = g_emptyString;
    }
    if (g_pVirtualMachine->StackPushResource(&s) == 0)
        return Scripting::VMError::StackOverflow;
    if (ev != 0)
    {
        delete ev;
        ev = 0;
    }
    return 0;
}

// From src/Scripting/0x006591D0_ScriptCommand_SETEVENTRESOURCE.cpp
// FUNCTION: 0x006591D0
int ScriptCommand::SETEVENTRESOURCE(int, int)
{
    CScriptEvent *backend;
    int idx;
    CScriptEvent::ResourceName s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&backend) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    backend->ForScript_SetEventResource(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(0, backend) == 0)
        return Scripting::VMError::StackOverflow;
    if (backend != 0)
    {
        delete backend;
        backend = 0;
    }
    return 0;
}

// From src/Scripting/0x00659300_ScriptCommand_PLAYOVERLAYANIMATION.cpp
// FUNCTION: 0x00659300
int ScriptCommand::PLAYOVERLAYANIMATION(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int anim = 0;
    if (g_pVirtualMachine->StackPopInteger(&anim) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        int state = GdaTables::GetAnimState(o->GetPlayingAnimation());
        if (state != 1)
            o->PlayOverlayAnimation(anim, flag != 0, 5.0f);
    }
    return 0;
}

// From src/Scripting/0x006593C0_ScriptCommand_ISOBJECTVALID.cpp
// FUNCTION: 0x006593C0
int ScriptCommand::ISOBJECTVALID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
            value = obj->AsObject() != 0;
        else if (obj->objectType == 4)
            value = obj->AsArea() != 0;
        else if (obj->objectType == 3)
            value = obj->AsModule() != 0;
        else if (obj->objectType == 0x13)
            value = obj->AsMapObject() != 0;
        else if (obj->objectType == 0x11)
            value = obj->AsMapLocation() != 0;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659470_ScriptCommand_GETOBJECTTYPE.cpp
// FUNCTION: 0x00659470
int ScriptCommand::GETOBJECTTYPE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int t = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        unsigned char ty = obj->typeId;
        t = 1 << (ty - 1);
    }
    if (g_pVirtualMachine->StackPushInteger(t) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x006594E0
int ScriptCommand::GETRESREF(int, int)
{
    ECBase::ECString result;
    int objId;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            result = obj->AsObject()->wsA;
        }
        else
        {
            if (obj->objectType == 4)
            {
                char *p = reinterpret_cast<char *>(obj->AsArea()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            }
            else if (obj->objectType == 3)
            {
                char *p = reinterpret_cast<char *>(obj->AsModule()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006596A0_ScriptCommand_GETTAG.cpp
// FUNCTION: 0x006596A0
int ScriptCommand::GETTAG(int, int)
{
    int id;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        const ECBase::ECString *p;
        if (obj->AsObject() != 0)
        {
            p = &obj->AsObject()->tagText;
        }
        else if (obj->objectType == 4)
        {
            p = &((CCArea *)obj->AsArea())->tag;
        }
        else if (obj->objectType == 3)
        {
            p = &((CCModule *)obj->AsModule())->tag;
        }
        else if (obj->objectType == 0x11)
        {
            MapLocation *h = obj->AsMapLocation();
            p = h->tag.Get();
        }
        else
            goto push;
        s = *p;
    }
push:
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

struct CResRefPlace
{
};

__forceinline void *__cdecl operator new(size_t, void *p, CResRefPlace) throw()
{
    return p;
}

// From src/Scripting/0x006597E0_ScriptCommand_GETOBJECTBYTAG.cpp
// FUNCTION: 0x006597E0
int ScriptCommand::GETOBJECTBYTAG(int, int)
{
    int value = -1;
    ECBase::ECString tag;
    int id;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->ForScript_GetObjectByTag(&tag, id);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

struct CreatePoolLocals
{
    char pad[3];
    char name[0x41];
    ECBase::ECString s;
    __forceinline CreatePoolLocals()
    {
    }
    __forceinline ~CreatePoolLocals()
    {
    }
};

// From src/Scripting/0x006598D0_ScriptCommand_CREATEPOOL.cpp
// FUNCTION: 0x006598D0
int ScriptCommand::CREATEPOOL(int, int)
{
    CreatePoolLocals locals;
    bool created = false;
    if (g_pVirtualMachine->StackPopResource(&locals.s) == 0)
        return Scripting::VMError::StackUnderflow;
    int size = 0;
    if (g_pVirtualMachine->StackPopInteger(&size) == 0)
        return Scripting::VMError::StackUnderflow;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        new (locals.name, CResRefPlace()) CResRef(locals.s);
        created = area->CreatePool((ResRef *)locals.name, size);
    }
    if (g_pVirtualMachine->StackPushInteger(created) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006599E0_ScriptCommand_DESTROYOBJECT.cpp
// FUNCTION: 0x006599E0
int ScriptCommand::DESTROYOBJECT(int, int)
{
    int obj;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
        p->ForScript_DestroyObject(val);
    return 0;
}

// From src/Scripting/0x00659A50_ScriptCommand_ISDESTROYABLE.cpp
// FUNCTION: 0x00659A50
int ScriptCommand::ISDESTROYABLE(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned char flag = 0;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        flag = o->destroyable;
    return g_pVirtualMachine->StackPushInteger(flag) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659AB0_ScriptCommand_SETDESTROYABLE.cpp
// FUNCTION: 0x00659AB0
int ScriptCommand::SETDESTROYABLE(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->destroyable = flag != 0;
    return 0;
}

// From src/Scripting/0x00659B10_ScriptCommand_ISPLOT.cpp
// FUNCTION: 0x00659B10
int ScriptCommand::ISPLOT(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned char b = 0;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        b = o->plot;
    return g_pVirtualMachine->StackPushInteger((int)b) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659B70_ScriptCommand_SETPLOT.cpp
// FUNCTION: 0x00659B70
int ScriptCommand::SETPLOT(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        p->ForScript_SetPlot(flag != 0);
    }
    return 0;
}

// From src/Scripting/0x00659BE0_ScriptCommand_ISIMMORTAL.cpp
// FUNCTION: 0x00659BE0
int ScriptCommand::ISIMMORTAL(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        result = p->IsImmortal();
    }
    return (g_pVirtualMachine->StackPushInteger(result) != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659C50_ScriptCommand_SETIMMORTAL.cpp
// FUNCTION: 0x00659C50
int ScriptCommand::SETIMMORTAL(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p == 0)
        return 0;
    IsLogSuppressed();
    p->ForScript_Engine_SetImmortal(flag);
    return 0;
}

// From src/Scripting/0x00659CC0_ScriptCommand_ISCONJURING.cpp
// FUNCTION: 0x00659CC0
int ScriptCommand::ISCONJURING(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        if (creature->ForScript_IsConjuring() == 7)
            result = 1;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659D30_ScriptCommand_SetAttackOrAimLoopDuration.cpp
// FUNCTION: 0x00659D30
int ScriptCommand::SetAttackOrAimLoopDuration(int a, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    float fv = 65505.0f;
    if (g_pVirtualMachine->StackPopFloat(&fv) == 0)
        return Scripting::VMError::StackUnderflow;
    int v = (int)(fv * 1000.0);
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        switch (a)
        {
        case 0x161:
            c->combatData->attackDuration = v;
            break;
        case 0x18a:
            c->combatData->aimLoopDuration = v;
            break;
        }
    }
    return 0;
}

// From src/Scripting/0x00659DE0_ScriptCommand_GETAILEVEL.cpp
// FUNCTION: 0x00659DE0
int ScriptCommand::GETAILEVEL(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = -1;
    CCObject *obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
        value = obj->aiLevel;
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659E40_ScriptCommand_SETAILEVEL.cpp
// FUNCTION: 0x00659E40
int ScriptCommand::SETAILEVEL(int, int)
{
    int objId;
    int level;
    CCObject *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return Scripting::VMError::StackUnderflow;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        if (level == -1)
        {
            obj->aiLevelLock = 0;
            obj->UpdateAILevel();
            return 0;
        }
        g_clientExoApp->aiMaster->ForScript_SetAILevel(obj, level);
        obj->aiLevelLock = 1;
    }
    return 0;
}

// From src/Scripting/0x00659EE0_ScriptCommand_UPDATETHREATTABLE.cpp
// FUNCTION: 0x00659EE0
int ScriptCommand::UPDATETHREATTABLE(int, int)
{
    int a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int c = -1;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    float b = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *cr = g_clientExoApp->GetCreatureById(a);
    if (cr != 0)
    {
        cr->combatData->threatTable.ForScript_UpdateThreatTable(c, b);
    }
    return 0;
}

// From src/Scripting/0x00659F80_ScriptCommand_CLEARENEMYTHREAT.cpp
// FUNCTION: 0x00659F80
int ScriptCommand::CLEARENEMYTHREAT(int, int)
{
    int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(a);
    if (c != 0)
        c->combatData->threatTable.ForScript_ClearEnemyThreat(b);
    return 0;
}

// From src/Scripting/0x0065A000_ScriptCommand_GETTHREATENEMY.cpp
// FUNCTION: 0x0065A000
int ScriptCommand::GETTHREATENEMY(int, int)
{
    int obj = -1;
    unsigned int value = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int idx = 0;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        CCCombatData *o = c->combatData;
        value = ((ThreatTable *)((char *)o + 0xc))->ForScript_GetThreatEnemy(idx);
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A0A0_ScriptCommand_GETTHREATVALUEBYINDEX.cpp
// FUNCTION: 0x0065A0A0
int ScriptCommand::GETTHREATVALUEBYINDEX(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int idx = 0;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    float result = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        CCCombatData *t = c->combatData;
        result = ((ThreatTable *)((char *)t + 0xc))->ForScript_GetThreatValueByIndex(idx);
    }
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A140_ScriptCommand_GETTHREATVALUEBYOBJECTID.cpp
// FUNCTION: 0x0065A140
int ScriptCommand::GETTHREATVALUEBYOBJECTID(int, int)
{
    int a;
    int b;
    float f;
    a = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    b = -1;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    f = 0.0f;
    CCCreature *creature = g_clientExoApp->GetCreatureById(a);
    if (creature != 0)
    {
        CCCombatData *combat = creature->combatData;
        f = combat->threatTable.ForScript_GetThreatValueByObjectID(b);
    }
    int ok = g_pVirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A1E0_ScriptCommand_GETHEALTH.cpp
// FUNCTION: 0x0065A1E0
int ScriptCommand::GETHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int health = -1;
    CGameObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        health = static_cast<CCObject *>(obj)->GetHealth();
    return g_pVirtualMachine->StackPushInteger(health) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A250_ScriptCommand_SETHEALTH.cpp
// FUNCTION: 0x0065A250
int ScriptCommand::SETHEALTH(int, int)
{
    int id;
    int health;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&health) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        obj->SetCurrentHealth((short)health, 1);
    }
    return 0;
}

// From src/Scripting/0x0065A2C0_ScriptCommand_GETMAXHEALTH.cpp
// FUNCTION: 0x0065A2C0
int ScriptCommand::GETMAXHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        result = obj->GetMaxHealth();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A330_ScriptCommand_SETMAXHEALTH.cpp
// FUNCTION: 0x0065A330
int ScriptCommand::SETMAXHEALTH(int, int)
{
    struct
    {
        int obj;
        short value;
    } s;
    if (g_pVirtualMachine->StackPopObject(&s.obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&s.value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *target = g_clientExoApp->GetObjectById(s.obj);
    if (target != 0)
    {
        target->SetMaxHealth((int)s.value);
    }
    return 0;
}

// From src/Scripting/0x0065A3A0_ScriptCommand_ISDEAD.cpp
// FUNCTION: 0x0065A3A0
int ScriptCommand::ISDEAD(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        result = obj->ForScript_IsDead();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A400_ScriptCommand_GETCREATUREGENDER.cpp
// FUNCTION: 0x0065A400
int ScriptCommand::GETCREATUREGENDER(int, int)
{
    int obj;
    int gender = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        CCCreature *c = go->GetCreature();
        if (c != 0)
            gender = c->appearance->gender;
    }
    if (g_pVirtualMachine->StackPushInteger(gender) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A470_ScriptCommand_SETCREATUREGENDER.cpp
// FUNCTION: 0x0065A470
int ScriptCommand::SETCREATUREGENDER(int, int)
{
    int id;
    int gender;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&gender) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    CCCreature *creature = obj->GetCreature();
    if (creature == 0)
        return 0;
    if (gender == creature->GetGender())
        return 0;
    CAppearance *app = new CAppearance();
    app->CopyFrom(creature->appearance);
    app->SetGender((unsigned char)gender);
    creature->SetAppearance(app, 0, 0, 0);
    creature->SetGender(gender);
    return 0;
}

// From src/Scripting/0x0065A590_ScriptCommand_GETCREATURERACIALTYPE.cpp
// FUNCTION: 0x0065A590
int ScriptCommand::GETCREATURERACIALTYPE(int, int)
{
    int racial = -1;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        CCCreature *c = go->GetCreature();
        if (c != 0)
            racial = c->GetRacialType();
    }
    return g_pVirtualMachine->StackPushInteger(racial) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A600_ScriptCommand_SETCREATURERACIALTYPE.cpp
// FUNCTION: 0x0065A600
int ScriptCommand::SETCREATURERACIALTYPE(int, int)
{
    int obj;
    int race;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&race) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *o = g_clientExoApp->GetGameObjectById(obj);
    if (o != 0)
    {
        CCCreature *c = o->GetCreature();
        if (c != 0)
        {
            if (race != c->GetRacialType())
            {
                c->SetRacialType(race);
                c->SetAppearance(c->appearance, 0, 0, 0);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0065A690_ScriptCommand_ISABILITYAVAILABLE.cpp
// FUNCTION: 0x0065A690
int ScriptCommand::ISABILITYAVAILABLE(int, int)
{
    int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    int ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    CCCreatureStats *stats = 0;
    if (creature != 0)
        stats = creature->GetStats();
    if (stats != 0)
    {
        bool available = stats->IsAbilityAvailable(ability);
        g_pVirtualMachine->StackPushInteger(available);
    }
    else
    {
        if (g_pVirtualMachine->StackPushInteger(0) == 0)
            return Scripting::VMError::StackOverflow;
    }
    return 0;
}

// From src/Scripting/0x0065A740_ScriptCommand_SETTRAPDETECTED.cpp
// FUNCTION: 0x0065A740
int ScriptCommand::SETTRAPDETECTED(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetTrapDetected(value, false);
    return 0;
}

// From src/Scripting/0x0065A7B0_ScriptCommand_TRIGGERPERCEPTION.cpp
// FUNCTION: 0x0065A7B0
int ScriptCommand::TRIGGERPERCEPTION(int, int)
{
    int id1;
    bool active;
    int id2;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id1);
    int result = 0;
    if (creature != 0)
    {
        active = creature->IsActivePartyMember();
        CCArea *area = creature->Area();
        if (area != 0)
        {
            CRoom *room = (CRoom *)(area->GetRoomById(creature->roomId));
            if (room != 0)
                result = creature->TriggerPerception(id2, active, area, room, creature->position);
        }
    }
    result = g_pVirtualMachine->StackPushInteger(result);
    return result != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A870_ScriptCommand_CLEARPERCEPTIONLIST.cpp
// FUNCTION: 0x0065A870
int ScriptCommand::CLEARPERCEPTIONLIST(int, int)
{
    void *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        creature->ForScript_ClearPerceptionList();
    return 0;
}

// From src/Scripting/0x0065A8B0_ScriptCommand_OPENSTORE.cpp
// FUNCTION: 0x0065A8B0
int ScriptCommand::OPENSTORE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        Store *store = obj->AsStore();
        if (store != 0)
        {
            OpenStoreMessage msg;
            Messages::Send(&msg, store);
        }
    }
    return 0;
}

// From src/Scripting/0x0065A980_ScriptCommand_STOREGETMONEY_STORESETMONEY.cpp
// Exe quirk: registered for both COMMAND_STOREGETMONEY (0x1c0) and
// COMMAND_STORESETMONEY (0x1c1), so STORESETMONEY never pops a value to set
// and instead reads Store::money.
// FUNCTION: 0x0065A980
int ScriptCommand::STOREGETMONEY_STORESETMONEY(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int money = -1;
    CGameObject *o = (CGameObject *)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        Store *s = o->AsStore();
        if (s != 0)
            money = s->money;
    }
    return g_pVirtualMachine->StackPushInteger(money) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A9F0_ScriptCommand_STOREGETMAXBUYPRICE.cpp
// FUNCTION: 0x0065A9F0
int ScriptCommand::STOREGETMAXBUYPRICE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = -1;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        Store *info = obj->AsStore();
        if (info != 0)
            value = info->maxBuyPrice;
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065AA60_ScriptCommand_STORESETMAXBUYPRICE.cpp
// FUNCTION: 0x0065AA60
int ScriptCommand::STORESETMAXBUYPRICE(int, int)
{
    int value;
    int objId;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        Store *p = obj->AsStore();
        if (p != 0)
        {
            p->maxBuyPrice = value;
        }
    }
    return 0;
}

// From src/Scripting/0x0065AAD0_ScriptCommand_STORESETMARKUP.cpp
// FUNCTION: 0x0065AAD0
int ScriptCommand::STORESETMARKUP(int, int)
{
    int obj;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    val = 100;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *o = (CGameObject *)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        Store *h = o->AsStore();
        if (h != 0)
            h->markUp.Set(val);
    }
    return 0;
}

// From
// src/Scripting/0x0065AB50_ScriptCommand_STOREGETMARKUP_STOREGETMARKDOWN.cpp
// Exe quirk: registered for both COMMAND_STOREGETMARKUP (0x1c4) and
// COMMAND_STOREGETMARKDOWN (0x139), and reads Store::maxBuyPrice (+0x478)
// rather than markUp (+0x454) or markDown (+0x464).
// FUNCTION: 0x0065AB50
int ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = 100;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        Store *s = obj->AsStore();
        if (s != 0)
            value = s->maxBuyPrice;
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

static __forceinline Math::Vector4f LocPos(const CScriptLocation *l)
{
    return Math::Vector4f(l->position.x, l->position.y, l->position.z);
}

static __forceinline Math::Vector4f LocOri(const CScriptLocation *l)
{
    return Math::Vector4f(l->orientation.x, l->orientation.y, l->orientation.z);
}

static __forceinline void AssignVec16(Math::Vector4f &dst, const Math::Vector4f &src)
{
    *(__m128 *)&dst = *(const __m128 *)&src;
}

// From src/Scripting/0x0065ABC0_ScriptCommand_STORESETMARKDOWN.cpp
// FUNCTION: 0x0065ABC0
int ScriptCommand::STORESETMARKDOWN(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objId);
    if (obj == 0)
        return 0;
    Store *o = obj->AsStore();
    if (o == 0)
        return 0;
    o->markDown.Set(value);
    return 0;
}

// From src/Scripting/0x0065AC40_ScriptCommand_OPENITEMUPGRADEGUI.cpp
// FUNCTION: 0x0065AC40
int ScriptCommand::OPENITEMUPGRADEGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ItemUpgrade"), GuiSystemOf(g_clientExoApp));
    return 0;
}

// From src/Scripting/0x0065ACE0_ScriptCommand_LOCATION.cpp
// FUNCTION: 0x0065ACE0
int ScriptCommand::LOCATION(int, int)
{
    int objId;
    Math::Vector4f pos;
    float angle;
    Math::Vector4f dir;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptLocation *p = new CScriptLocation;
    p->area = objId;
    *(__m128 *)&p->position = *(__m128 *)&pos;
    Vector3::FromAngle(&dir.x, angle);
    dir.y = dir.y * -1.0;
    *(__m128 *)&p->orientation = *(__m128 *)&dir;
    if (g_pVirtualMachine->StackPushEngineStructure(1, p) == 0)
        return Scripting::VMError::StackOverflow;
    p->~CScriptLocation();
    operator delete(p);
    return 0;
}

// From src/Scripting/0x0065AE20_ScriptCommand_ISLOCATIONVALID.cpp
// FUNCTION: 0x0065AE20
int ScriptCommand::ISLOCATIONVALID(int, int)
{
    CScriptLocation *local = 0;
    unsigned result = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int *)&local) == 0)
        return Scripting::VMError::StackUnderflow;
    if (local != 0)
    {
        unsigned areaId = local->area;
        result = 1;
        if (g_clientExoApp->GetAreaById(areaId) == 0)
            result = 0;
        Math::Vector4f a;
        AssignVec16(a, LocPos(local));
        {
            Math::Vector4f b;
            AssignVec16(b, LocOri(local));
            float zero = 0.0f;
            if ((a.x == zero && a.y == zero && a.z == zero) && Vector3::Magnitude(*(const Vector3 *)&b) == 0.0f)
                result = 0;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(result) == 0)
        return Scripting::VMError::StackOverflow;
    if (local != 0)
    {
        delete local;
    }
    return 0;
}

class LocalMovementParameters
{
    void *storage[sizeof(MovementParameters) / sizeof(void *)];

  public:
    __forceinline MovementParameters *get()
    {
        return reinterpret_cast<MovementParameters *>(storage);
    }
    __forceinline LocalMovementParameters()
    {
        new (storage, CResRefPlace()) MovementParameters;
    }
    __forceinline ~LocalMovementParameters()
    {
        get()->MovementParameters::~MovementParameters();
    }
};

class LocalMovementPath
{
    void *storage[sizeof(MovementPath) / sizeof(void *)];

  public:
    __forceinline MovementPath *get()
    {
        return reinterpret_cast<MovementPath *>(storage);
    }
    __forceinline LocalMovementPath(Pathfinding::World *world, MovementParameters *params)
    {
        new (storage, CResRefPlace()) MovementPath(world, params);
    }
    __forceinline ~LocalMovementPath()
    {
        get()->Free();
    }
};

struct SafeLocationLocals
{
    Math::Vector4f out;
    Vector3 pos;
    __forceinline SafeLocationLocals()
    {
    }
};

// From src/Scripting/0x0065AF40_ScriptCommand_ISLOCATIONSAFE.cpp
// FUNCTION: 0x0065AF40
int ScriptCommand::ISLOCATIONSAFE(int, int)
{
    CScriptLocation *p = 0;
    int value = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&p) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned areaId = p->area;
    CCArea *area = g_clientExoApp->GetAreaById(areaId);
    if (area != 0)
    {
        Math::Vector4f pos;
        LocalMovementParameters params;
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        LocalMovementPath path(world, params.get());
        path.get()->SetRadius(0.5f, -1);
        pos.x = p->position.x;
        pos.y = p->position.y;
        pos.z = p->position.z;
        value = area->IsLocationSafe(&pos, path.get(), false);
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    if (p != 0)
    {
        delete p;
    }
    return 0;
}

// From src/Scripting/0x0065B0D0_ScriptCommand_GETSAFELOCATION.cpp
// FUNCTION: 0x0065B0D0
int ScriptCommand::GETSAFELOCATION(int, int)
{
    CScriptLocation *obj = 0;
    SafeLocationLocals locals;
    locals.out.x = 0.0f;
    locals.out.y = 0.0f;
    locals.out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned areaId = obj->area;
    CClientExoApp *app = g_clientExoApp;
    CCArea *area = app->GetAreaById(areaId);
    if (area != 0)
    {
        LocalMovementParameters params;
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        LocalMovementPath path(world, params.get());
        path.get()->SetRadius(0.5f, -1);
        locals.pos.x = obj->position.x;
        locals.pos.y = obj->position.y;
        locals.pos.z = obj->position.z;
        if (area->GetSafeLocation((const Math::Vector4f *)&locals.pos, 20.0f, path.get(), 1, &locals.out, true, 0,
                                  0.0f) == 0)
            _mm_store_ps((float *)obj, _mm_load_ps((float *)&locals.out));
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj)
        delete obj;
    return 0;
}

// From src/Scripting/0x0065B2A0_ScriptCommand_GETLOCATION.cpp
// FUNCTION: 0x0065B2A0
int ScriptCommand::GETLOCATION(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptLocation *loc = new CScriptLocation();
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        loc->area = obj->areaId;
        *(__m128 *)&loc->position = *(__m128 *)&obj->position;
        *(__m128 *)&loc->orientation = *(__m128 *)&obj->orientation;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return Scripting::VMError::StackOverflow;
    if (loc != 0)
    {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x0065B3B0_ScriptCommand_SETLOCATION.cpp
// FUNCTION: 0x0065B3B0
int ScriptCommand::SETLOCATION(int, int)
{
    int objId;
    CScriptLocation *p = 0;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int *)&p) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        Math::Vector4f v;
        if (obj->areaId != (unsigned int)p->area)
        {
            CCArea *area = g_clientExoApp->GetAreaById(p->area);
            if (area != 0)
            {
                v.x = p->position.x;
                v.y = p->position.y;
                v.z = p->position.z;
                obj->SetLocation(area, &v, 0);
            }
        }
        v.x = p->position.x;
        v.y = p->position.y;
        v.z = p->position.z;
        obj->SetPosition(&v, false);
        v.x = p->orientation.x;
        v.y = p->orientation.y;
        v.z = p->orientation.z;
        obj->SetOrientation((const __m128 *)&v);
    }
    if (p != 0)
    {
        delete p;
    }
    return 0;
}

// From src/Scripting/0x0065B4D0_ScriptCommand_GETPOSITIONFROMLOCATION.cpp
// FUNCTION: 0x0065B4D0
int ScriptCommand::GETPOSITIONFROMLOCATION(int, int)
{
    void *raw = 0;
    Math::Vector4f out;
    Math::Vector4f tmp;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &raw) == 0)
        return Scripting::VMError::StackUnderflow;
    tmp.x = static_cast<CScriptLocation *>(raw)->position.x;
    tmp.y = static_cast<CScriptLocation *>(raw)->position.y;
    tmp.z = static_cast<CScriptLocation *>(raw)->position.z;
    *(__m128 *)&out = *(__m128 *)&tmp;
    if (g_pVirtualMachine->StackPushVector((float *)&out) == 0)
        return Scripting::VMError::StackOverflow;
    if (raw != 0)
    {
        delete static_cast<CScriptLocation *>(raw);
    }
    return 0;
}

// From src/Scripting/0x0065B580_ScriptCommand_SETLOCATIONPOSITION.cpp
// FUNCTION: 0x0065B580
int ScriptCommand::SETLOCATIONPOSITION(int, int)
{
    Math::Vector4f v;
    void *raw = 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &raw) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector((float *)&v) == 0)
        return Scripting::VMError::StackUnderflow;
    static_cast<CScriptLocation *>(raw)->position.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, raw) == 0)
        return Scripting::VMError::StackOverflow;
    if (raw != 0)
    {
        delete static_cast<CScriptLocation *>(raw);
    }
    return 0;
}

// From src/Scripting/0x0065B630_ScriptCommand_GETFACINGFROMLOCATION.cpp
// FUNCTION: 0x0065B630
int ScriptCommand::GETFACINGFROMLOCATION(int, int)
{
    CScriptLocation *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                   (void **)(int *)&obj) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f tmp;
    tmp.x = obj->orientation.x;
    tmp.y = obj->orientation.y;
    tmp.z = obj->orientation.z;
    Math::Vector4f n;
    Vector3::Normalized(&n, &tmp);
    n.y = n.y * -1.0;
    float angle = Vector3::ToAngle(reinterpret_cast<const Vector3 &>(n));
    if (g_pVirtualMachine->StackPushFloat(angle) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
    {
        CScriptLocation *p = obj;
        p->~CScriptLocation();
        ::operator delete(p);
    }
    return 0;
}

// From src/Scripting/0x0065B6F0_ScriptCommand_SETLOCATIONFACING.cpp
// FUNCTION: 0x0065B6F0
int ScriptCommand::SETLOCATIONFACING(int, int)
{
    CScriptLocation *obj = 0;
    float angle;
    Math::Vector4f v;
    if (g_pVirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure, (void **)&obj) ==
        0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    Vector3::FromAngle(&v.x, angle);
    v.y = (float)((double)v.y * -1.0);
    obj->orientation.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(ScriptType::Location - ScriptType::EngineStructure, obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x0065B7B0_ScriptCommand_GETORIENTATIONFROMLOCATION.cpp
// FUNCTION: 0x0065B7B0
int ScriptCommand::GETORIENTATIONFROMLOCATION(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    CScriptLocation *p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&p) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f t;
    t.x = p->orientation.x;
    t.y = p->orientation.y;
    t.z = p->orientation.z;
    *(__m128 *)&v = *(__m128 *)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) == 0)
        return Scripting::VMError::StackOverflow;
    if (p)
        delete p;
    return 0;
}

// From src/Scripting/0x0065B860_ScriptCommand_SETLOCATIONORIENTATION.cpp
// FUNCTION: 0x0065B860
int ScriptCommand::SETLOCATIONORIENTATION(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    CScriptLocation *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return -639;
    Math::Vector4f n;
    v.v = Vector3::Normalized(&n, &v)->v;
    obj->orientation.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj != 0)
    {
        CScriptLocation *p = obj;
        p->~CScriptLocation();
        ::operator delete(p);
    }
    return 0;
}

// From src/Scripting/0x0065B920_ScriptCommand_GETGROUPHOSTILITY.cpp
// FUNCTION: 0x0065B920
int ScriptCommand::GETGROUPHOSTILITY(int, int)
{
    int value = 0;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    GroupHostility *gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_GetGroupHostility(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065B9A0_ScriptCommand_SETGROUPHOSTILITY.cpp
// FUNCTION: 0x0065B9A0
int ScriptCommand::SETGROUPHOSTILITY(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    GroupHostility *hostility = g_clientExoApp->groupHostility;
    if (hostility != 0)
        hostility->ForScript_SetGroupHostility(a, b, c);
    return 0;
}

// From src/Scripting/0x0065BA20_ScriptCommand_ISHOSTILE.cpp
// FUNCTION: 0x0065BA20
int ScriptCommand::ISHOSTILE(int, int)
{
    int a;
    int b;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    GroupHostility *gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_IsObjectHostile(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BAA0_ScriptCommand_GETGROUPID.cpp
// FUNCTION: 0x0065BAA0
int ScriptCommand::GETGROUPID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = -1;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        value = obj->groupId;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BB00_ScriptCommand_SETGROUPID.cpp
// FUNCTION: 0x0065BB00
int ScriptCommand::SETGROUPID(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        p->ForScript_SetGroupId(id);
    }
    return 0;
}

// From src/Scripting/0x0065BB70_ScriptCommand_SETREACTIONOVERRIDE.cpp
// FUNCTION: 0x0065BB70
int ScriptCommand::SETREACTIONOVERRIDE(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        p->reactionOverrideSet = 1;
        p->reactionOverrideValue = value;
    }
    return 0;
}

// From src/Scripting/0x0065BBE0_ScriptCommand_RESETREACTION.cpp
// FUNCTION: 0x0065BBE0
int ScriptCommand::RESETREACTION(int, int)
{
    int object;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(object);
    if (obj != 0)
    {
        obj->reactionOverrideSet = 0;
        obj->reactionOverrideValue = 0;
    }
    return 0;
}

// From src/Scripting/0x0065BC30_ScriptCommand_SETTEAMID.cpp
// FUNCTION: 0x0065BC30
int ScriptCommand::SETTEAMID(int, int)
{
    int id = 0xffffffff;
    int team;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        CCArea *area = object->GetArea();
        if (area != 0)
        {
            area->RemoveObjectFromTeam(object, object->teamId);
            area->AddObjectToTeam(object, team);
            object->teamId = team;
        }
    }
    return 0;
}

// From src/Scripting/0x0065BCD0_ScriptCommand_GETTEAMID.cpp
// FUNCTION: 0x0065BCD0
int ScriptCommand::GETTEAMID(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int team = g_invalidTeamId;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        team = obj->teamId;
    return g_pVirtualMachine->StackPushInteger(team) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BD40_ScriptCommand_SOUNDOBJECTPLAY.cpp
// FUNCTION: 0x0065BD40
int ScriptCommand::SOUNDOBJECTPLAY(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        CCSoundObject *snd = obj->AsSoundObject();
        if (snd != 0)
            snd->Play();
    }
    return 0;
}

// From src/Scripting/0x0065BD90_ScriptCommand_SOUNDOBJECTSTOP.cpp
// FUNCTION: 0x0065BD90
int ScriptCommand::SOUNDOBJECTSTOP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        CCSoundObject *s = o->AsSoundObject();
        if (s != 0)
        {
            s->Stop();
        }
    }
    return 0;
}

// From src/Scripting/0x0065BDE0_ScriptCommand_CLEARALLCOMMANDS.cpp
// FUNCTION: 0x0065BDE0
int ScriptCommand::CLEARALLCOMMANDS(int, int)
{
    int result = 0;
    int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        obj->ForScript_ClearAllCommands(flag == 1, false);
        result = 1;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BE80_ScriptCommand_GETPREVIOUSCOMMAND.cpp
// FUNCTION: 0x0065BE80
int ScriptCommand::GETPREVIOUSCOMMAND(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int prev = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        prev = (int)obj->GetPreviousCommand();
    int r = g_pVirtualMachine->StackPushEngineStructure(2, (void *)prev);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BEF0_ScriptCommand_GETCURRENTCOMMAND.cpp
// FUNCTION: 0x0065BEF0
int ScriptCommand::GETCURRENTCOMMAND(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = (CCObject *)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        esi = (int)o->GetCurrentCommand();
    return g_pVirtualMachine->StackPushEngineStructure(2, (void *)esi) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BF50_ScriptCommand_CLEARCURRENTCOMMAND.cpp
// FUNCTION: 0x0065BF50
int ScriptCommand::CLEARCURRENTCOMMAND(int, int)
{
    int id;
    CCObject *obj;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        obj->ClearCurrentCommand(-2, 0, 1, 0);
    return 0;
}

// From src/Scripting/0x0065BFA0_ScriptCommand_GETCOMMANDBYINDEX.cpp
// FUNCTION: 0x0065BFA0
int ScriptCommand::GETCOMMANDBYINDEX(int, int)
{
    int objId;
    int b = 0;
    int idx = 0;
    CCObject *obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    obj = g_clientExoApp->GetObjectById(objId);
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        b = obj->GetCommandByIndex((unsigned short)idx);
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)b) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065C040_ScriptCommand_REMOVECOMMANDBYINDEX.cpp
// Exe quirk: returns StackOverflow (-638) instead of StackUnderflow (-639)
// when popping the command index fails.
// FUNCTION: 0x0065C040
int ScriptCommand::REMOVECOMMANDBYINDEX(int, int)
{
    int index;
    int objectId;
    index = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackOverflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
        obj->ForScript_RemoveCommandByIndex((unsigned short)index);
    return 0;
}

// From src/Scripting/0x0065C0B0_ScriptCommand_SETCOMMANDRESULT.cpp
// FUNCTION: 0x0065C0B0
int ScriptCommand::SETCOMMANDRESULT(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        o->commandResult = value;
    return 0;
}

// From src/Scripting/0x0065C110_ScriptCommand_INTERACTWITHOBJECT.cpp
// FUNCTION: 0x0065C110
int ScriptCommand::INTERACTWITHOBJECT(int, int)
{
    int a;
    int b;
    int i1;
    int i2;
    int i3;
    int i4;
    int i5;
    CCCreature *c;

    a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    i1 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return Scripting::VMError::StackUnderflow;
    i2 = 1;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return Scripting::VMError::StackUnderflow;
    i3 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i3) == 0)
        return Scripting::VMError::StackUnderflow;
    i4 = 1;
    if (g_pVirtualMachine->StackPopInteger(&i4) == 0)
        return Scripting::VMError::StackUnderflow;
    i5 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i5) == 0)
        return Scripting::VMError::StackUnderflow;
    c = g_clientExoApp->GetCreatureById(a);
    if (c != 0)
    {
        c->ForScript_InteractWithObject(b, 1, i1, i2, i3, i4 != 0, i5 != 0);
        c = g_clientExoApp->GetCreatureById(b);
        if (c != 0)
            c->ForScript_InteractWithObject(a, 0, i1, i2, i3, i4 != 0, i5 != 0);
    }
    return 0;
}

// From src/Scripting/0x0065C270_ScriptCommand_GetEffectProperty.cpp
// FUNCTION: 0x0065C270
int ScriptCommand::GetEffectProperty(int prop, int)
{
    CGameEffect *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    if (obj != 0)
    {
        switch (prop)
        {
        case 0x25c:
            result = obj->effectType;
            break;
        case 0x260:
            result = obj->durationType;
            break;
        case 0x266:
            result = obj->id;
            break;
        case 0x26c:
            result = obj->abilityId;
            break;
        case 0x25d:
            result = obj->GetFlags();
            break;
        case 0x25f:
            result = obj->GetAnimation();
            break;
        case 0x264:
            result = obj->creatorId;
            break;
        }
    }
    if (prop != 0x264)
    {
        if (g_pVirtualMachine->StackPushInteger(result) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else
    {
        if (g_pVirtualMachine->StackPushObject(result) == 0)
            return Scripting::VMError::StackOverflow;
    }
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x0065C360_ScriptCommand_SetEffectProperty.cpp
// FUNCTION: 0x0065C360
int ScriptCommand::SetEffectProperty(int prop, int)
{
    CGameEffect *eff;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&eff) == 0)
        return Scripting::VMError::StackUnderflow;
    if (prop != 0x265)
    {
        if (g_pVirtualMachine->StackPopInteger(&value) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else
    {
        int obj;
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return Scripting::VMError::StackOverflow;
        value = obj;
    }
    if (eff != 0)
    {
        switch (prop)
        {
        case 0x261:
            eff->flags = value;
            break;
        case 0x263:
            eff->animation = value;
            break;
        case 0x26d:
            eff->abilityId = value;
            break;
        case 0x265:
            eff->SetCreator(value);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, eff) == 0)
        return Scripting::VMError::StackOverflow;
    if (eff != 0)
        delete eff;
    return 0;
}

// From src/Scripting/0x0065C460_ScriptCommand_EFFECT.cpp
// FUNCTION: 0x0065C460
int ScriptCommand::EFFECT(int, int)
{
    int type = 0;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameEffect *effect = new CGameEffect(type);
    int obj;
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    bool ok = arr->GetGameObject(selfId, &obj);
    if (ok == DAT_00B59409 && obj != 0) // DAT_00B59409 = 0 (success)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (g_pVirtualMachine->StackPushEngineStructure(3, effect) == 0)
        return Scripting::VMError::StackOverflow;
    if (effect != 0)
        delete effect;
    return 0;
}

// From src/Scripting/0x0065C580_ScriptCommand_SETINDIVIDUALIMPACTAOEEVENT.cpp
// FUNCTION: 0x0065C580
int ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT(int, int argc)
{
    CScriptLocation *location;
    int delay;
    int impact;
    int target;
    int source;
    delay = 0;
    if (g_pVirtualMachine->StackPopObject(&source) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&target) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&impact) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&location) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc >= 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&delay) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    __declspec(align(16)) CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x42a;
    ev->creator = this->selfId;
    CDataArrays *d = ev;
    d->SetInteger(0, impact);
    d->SetObject(1, target);
    d->SetObject(0, source);
    if (location != 0)
    {
        d->SetObject(2, location->area);
        d->SetFloat(2, location->position.z);
        d->SetFloat(1, location->position.y);
        d->SetFloat(0, location->position.x);
    }
    d->SetString(0, &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name);
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai != 0)
    {
        int t = this->selfId;
        ai->AddEventDeltaTime(0, rand() % 0x96 + delay, t, t, 0x1d, d);
    }
    return 0;
}

// FUNCTION: 0x0065C760
void ScriptCommand::Prepare(CGameEffect *self, int type, float f, unsigned int creatorId, int ability)
{
    if (type > ScriptConst::EFFECT_DURATION_TYPE_INVALID &&
        (type <= 4 || type == ScriptConst::EFFECT_DURATION_TYPE_DEATH))
        self->durationType = (unsigned char)type;
    else
        self->durationType = ScriptConst::EFFECT_DURATION_TYPE_PERMANENT;
    if (type == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
    {
        int r = (int)((double)f * 1000.0);
        if (r == 0)
            IsLogSuppressed();
        self->duration = r;
    }
    CGameEffect::SetCreatorFromObjectId(self, (int)creatorId);
    self->abilityId = ability;
}

// From src/World/0x0065C7D0_IsObjectInArea.cpp
// FUNCTION: 0x0065C7D0
bool ScriptCommand::IsObjectInArea(unsigned int objectId, CCArea *area)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    bool result = false;
    if (obj != 0)
    {
        CCObject *comp = obj->AsObject();
        if (comp != 0)
            result = comp->GetArea() == area;
        else
            result = reinterpret_cast<void *>(obj->AsArea()) == area;
    }
    return result;
}

// FUNCTION: 0x0065C830
int ScriptCommand::APPLYEFFECTATLOCATION(int, int argumentCount)
{
    int durationType;
    void *rawEffect;
    void *rawLocation;
    float duration;
    int creatorId = -1;
    int ability = 0;

    if (!g_pVirtualMachine->StackPopInteger(&durationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(3, &rawEffect) ||
        !g_pVirtualMachine->StackPopEngineStructure(1, &rawLocation) || !g_pVirtualMachine->StackPopFloat(&duration) ||
        !g_pVirtualMachine->StackPopObject(&creatorId) ||
        (argumentCount >= 6 && !g_pVirtualMachine->StackPopInteger(&ability)))
    {
        return Scripting::VMError::StackUnderflow;
    }

    if (!rawEffect)
        return 0;

    CCArea *area = 0;
    if (rawLocation)
    {
        int areaId = static_cast<CScriptLocation *>(rawLocation)->area;
        area = g_clientExoApp->GetAreaById(areaId);
    }
    bool canApply = false;
    if (area)
    {
        if (creatorId == -1)
        {
            creatorId = area->CGameObject_data.Get();
            canApply = true;
        }
        else
        {
            canApply = IsObjectInArea(creatorId, area);
        }
    }

    if (canApply)
    {
        Prepare(static_cast<CGameEffect *>(rawEffect), durationType, duration, creatorId, ability);
        Math::Vector4f vector;
        vector.x = static_cast<CScriptLocation *>(rawLocation)->position.x;
        vector.y = static_cast<CScriptLocation *>(rawLocation)->position.y;
        vector.z = static_cast<CScriptLocation *>(rawLocation)->position.z;
        static_cast<CGameEffect *>(rawEffect)->SetVector(0, &vector);
        vector.x = static_cast<CScriptLocation *>(rawLocation)->orientation.x;
        vector.y = static_cast<CScriptLocation *>(rawLocation)->orientation.y;
        vector.z = static_cast<CScriptLocation *>(rawLocation)->orientation.z;
        static_cast<CGameEffect *>(rawEffect)->SetVector(1, &vector);
        area->AddEffect(static_cast<CGameEffect *>(rawEffect));
    }
    else if (rawEffect)
    {
        delete static_cast<CGameEffect *>(rawEffect);
        rawEffect = 0;
    }
    if (rawLocation)
        delete static_cast<CScriptLocation *>(rawLocation);
    return 0;
}

// From src/Scripting/0x0065CA20_ScriptCommand_APPLYEFFECTONOBJECT.cpp
// FUNCTION: 0x0065CA20
int ScriptCommand::APPLYEFFECTONOBJECT(int, int argumentCount)
{
    int durationType;
    CGameEffect *effect;
    unsigned int targetId;
    float duration;
    unsigned int creatorId = 0xFFFFFFFF;
    int ability = 0;

    if (!g_pVirtualMachine->StackPopInteger(&durationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(3, (void **)&effect) ||
        !g_pVirtualMachine->StackPopObject((int *)&targetId) || !g_pVirtualMachine->StackPopFloat(&duration) ||
        !g_pVirtualMachine->StackPopObject((int *)&creatorId) ||
        (argumentCount >= 6 && !g_pVirtualMachine->StackPopInteger(&ability)))
    {
        return Scripting::VMError::StackUnderflow;
    }

    if (effect == 0)
    {
        return 0;
    }

    CCObject *obj = g_clientExoApp->GetObjectById(targetId);
    if (obj != 0 && (obj->objectType == 6 || obj->objectType == 10 || obj->objectType == 12 || obj->objectType == 4))
    {
        Prepare(effect, durationType, duration, creatorId, ability);
        if (effect->effectType == 7)
        {
            if (obj->IsImmortal() != 0)
            {
                obj->ForScript_Engine_SetImmortal(0);
            }
        }
        obj->AddEffect(effect);
    }
    else
    {
        if (effect != 0)
        {
            delete effect;
        }
    }
    return 0;
}

// From src/Scripting/0x0065CBA0_ScriptCommand_GETITEMPOSSESSEDBY.cpp
// FUNCTION: 0x0065CBA0
int ScriptCommand::GETITEMPOSSESSEDBY(int, int)
{
    int id = -1;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    if (selfValid == 1)
    {
        ItemPossessor *p = (ItemPossessor *)g_clientExoApp->GetItemPossessorById(id);
        if (p != 0)
        {
            void *r = p->FindItemByTag(&s);
            if (r != 0)
            {
                SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification> *a =
                    (SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                          SmartData::ObserverNotification> *)((char *)r + 4);
                result = (int)a->Get();
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065CCC0_ScriptCommand_SWITCHWEAPONSET.cpp
// FUNCTION: 0x0065CCC0
int ScriptCommand::SWITCHWEAPONSET(int, int)
{
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SwitchWeaponSet(idx);
    return 0;
}

// From src/Scripting/0x0065CD20_ScriptCommand_GETACTIVEWEAPONSET.cpp
// FUNCTION: 0x0065CD20
int ScriptCommand::GETACTIVEWEAPONSET(int, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        if (c->equipment.Get() != 0)
        {
            Equipment *e = c->equipment.Get();
            value = e->GetActiveWeaponSet();
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065CDA0_ScriptCommand_EquipOrUnequipItem.cpp
// FUNCTION: 0x0065CDA0
int ScriptCommand::EquipOrUnequipItem(int param_2, int param_1)
{
    int local_70;
    int local_6c;
    int local_68;
    int local_64;
    unsigned int uVar5 = 0;
    local_6c = 0;
    local_70 = -1;
    if (g_pVirtualMachine->StackPopObject(&local_68) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&local_64) == 0)
        return Scripting::VMError::StackUnderflow;
    if (param_2 == 0x188)
    {
        if (!PopEquipSlotAndWeaponSet(&local_6c, &local_70))
            return Scripting::VMError::StackUnderflow;
    }
    CCCreature *self = g_clientExoApp->GetCreatureById(local_68);
    if (self != 0)
    {
        CCItem *item = g_clientExoApp->GetItemById(local_64);
        if (item != 0)
        {
            if (param_2 == 0x188)
            {
                uVar5 = self->Equip(item, local_6c, local_70) & 0xff;
            }
            else
            {
                uVar5 = self->Unequip(item).success;
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(uVar5);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065CEB0_ScriptCommand_PLAYSOUND.cpp
// FUNCTION: 0x0065CEB0
int ScriptCommand::PLAYSOUND(int, int)
{
    ECBase::ECString name;
    int id;
    Math::Vector4f pos;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        pos.x = obj->position.x;
        pos.y = obj->position.y;
        pos.z = obj->position.z;
        ((SoundManager *)SoundManager::Get())->PlayOneShot(&name, &pos, false, 0);
    }
    return 0;
}

// From src/Scripting/0x0065CFD0_ScriptCommand_PlayOrStopMusic.cpp
// FUNCTION: 0x0065CFD0
int ScriptCommand::PlayOrStopMusic(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    SoundManager::Get();
    return 0;
}

// From src/Scripting/0x0065D070_ScriptCommand_MUSIC_SETINTENSITY.cpp
// FUNCTION: 0x0065D070
int ScriptCommand::MUSIC_SETINTENSITY(int, int)
{
    int state;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return Scripting::VMError::StackUnderflow;
    SoundManager *sm = SoundManager::Get();
    MusicController *mc = sm->music;
    if (mc != 0)
        mc->SetIntensity((float)state, 0.0f);
    return 0;
}

// From src/Scripting/0x0065D0C0_ScriptCommand_ACTIVATE_SOUND_BY_TAG.cpp
// FUNCTION: 0x0065D0C0
int ScriptCommand::ACTIVATE_SOUND_BY_TAG(int, int)
{
    ECBase::ECString tag;
    int flag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *obj = g_clientExoApp->GetControlledCreature();
    if (obj != 0)
    {
        CCArea *area = obj->GetArea();
        if (area != 0)
            area->ActivateSoundByTag(tag, flag != 0);
    }
    return 0;
}

// From src/Scripting/0x0065D1B0_ScriptCommand_SET_MUSIC_VOLUME_STATE_BY_TAG.cpp
// FUNCTION: 0x0065D1B0
int ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG(int, int)
{
    int state;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetControlledCreature();
    if (c != 0)
    {
        CCArea *area = c->GetArea();
        if (area != 0)
            area->SetMusicVolumeStateByTag(tag, state);
    }
    return 0;
}

// From src/Scripting/0x0065D290_ScriptCommand_GETEFFECTVALID.cpp
// FUNCTION: 0x0065D290
int ScriptCommand::GETEFFECTVALID(int, int)
{
    CGameEffect *p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)(int *)&p) == 0)
        return -639;
    int r = 1;
    if (p == 0 || p->effectType == 0 || p->invalid == 1)
        r = 0;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    if (p != 0)
        delete p;
    return 0;
}

// From src/Scripting/0x0065D300_ScriptCommand_EFFECTVISUALEFFECT.cpp
// FUNCTION: 0x0065D300
int ScriptCommand::EFFECTVISUALEFFECT(int, int)
{
    unsigned char durBytes[4];
    int value;
    float f;
    int abilityId;
    int creator;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)durBytes) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameEffect *e = new CGameEffect(4);
    if (e != 0)
    {
        e->durationType = durBytes[0];
        e->SetInteger(0, value);
        unsigned int dur;
        dur = (unsigned int)(f * 1000.0);
        e->duration = (int)dur;
        CGameEffect::SetCreatorFromObjectId(e, creator);
        e->abilityId = abilityId;
        CCObject *obj = g_clientExoApp->GetObjectById(objId);
        if (obj != 0)
        {
            obj->AddEffect(e);
            return 0;
        }
        delete e;
    }
    return 0;
}

// From src/Scripting/0x0065D4A0_ScriptCommand_ADDITEMVFX.cpp
// FUNCTION: 0x0065D4A0
int ScriptCommand::ADDITEMVFX(int, int)
{
    int objectId;
    int duration;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopInteger(&duration) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    CGameEffect *effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 3;
        effect->SetInteger(0, duration);
        CGameEffect::SetCreatorFromObjectId(effect, objectId);
        CCObject *obj = g_clientExoApp->GetObjectById(objectId);
        if (obj != 0)
        {
            CCItem *item = (CCItem *)obj->AsItem();
            if (item != 0)
            {
                if (item->wearerId != -1)
                {
                    ((SEffectsHolder *)((char *)obj + 0x70))->AddEffect(effect);
                }
                else
                {
                    EffectList *list = item->effectList;
                    list->AddEffect(effect);
                }
                return 0;
            }
        }
        delete effect;
    }
    return 0;
}

// From src/Scripting/0x0065D5D0_ScriptCommand_GETCREATUREGORELEVEL.cpp
// FUNCTION: 0x0065D5D0
int ScriptCommand::GETCREATUREGORELEVEL(int, int)
{
    int id;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    gore = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->appearance != 0)
        gore = c->appearance->ForScript_GetCreatureGoreLevel();
    return g_pVirtualMachine->StackPushFloat(gore) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065D650_ScriptCommand_SETCREATUREGORELEVEL.cpp
// FUNCTION: 0x0065D650
int ScriptCommand::SETCREATUREGORELEVEL(int, int)
{
    int obj;
    float gore;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&gore) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0 && c->appearance != 0)
    {
        c->appearance->SetGore(gore);
        c->ApplyGoreLevel(c->appearance);
    }
    return 0;
}

// From src/Scripting/0x0065D6D0_ScriptCommand_GETAPPEARANCETYPE.cpp
// FUNCTION: 0x0065D6D0
int ScriptCommand::GETAPPEARANCETYPE(int, int)
{
    int obj;
    unsigned int value = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0)
    {
        unsigned int t = p->objectType;
        if (t != 6)
        {
            if (t == 0xa)
            {
                CCPlaceable *y = p->AsPlaceable();
                if (y != 0)
                    value = y->appearance;
            }
        }
        else
        {
            CCCreature *a = p->GetCreature();
            if (a != 0 && a->appearance != 0)
                value = a->appearance->appearanceType;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065D770_ScriptCommand_GETITEMHERALDRY.cpp
// FUNCTION: 0x0065D770
int ScriptCommand::GETITEMHERALDRY(int, int)
{
    int id;
    int ok = g_pVirtualMachine->StackPopObject(&id);
    if (ok == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned int value = 0;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = item->heraldry;
    ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065D7D0_ScriptCommand_SETITEMHERALDRY.cpp
// FUNCTION: 0x0065D7D0
int ScriptCommand::SETITEMHERALDRY(int, int)
{
    int value;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    item->heraldry = (unsigned char)value;
    unsigned int cid = item->ownerId;
    CClientExoApp *app = g_clientExoApp;
    _ReadWriteBarrier();
    CCCreature *creature = app->GetCreatureById(cid);
    if (creature == 0 || creature->appearance == 0)
        return 0;
    unsigned int slot = CAppearance::SlotOfInventorySlot(Items::MaskToSlot(item->GetEquippableSlots()));
    creature->appearance->SetSlotHeraldry((unsigned char)slot, value);
    creature->SetAppearance(creature->appearance, 0, 1, 0);
    return 0;
}

// From src/Scripting/0x0065D8A0_ScriptCommand_LOADITEMSFROMTEMPLATE.cpp
// FUNCTION: 0x0065D8A0
int ScriptCommand::LOADITEMSFROMTEMPLATE(int, int)
{
    int flag;
    int obj;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_LoadItemsFromTemplate(&s, flag != 0);
    return 0;
}

// From src/Scripting/0x0065D9A0_ScriptCommand_BEGINCONVERSATION.cpp
// FUNCTION: 0x0065D9A0
int ScriptCommand::BEGINCONVERSATION(int, int argc)
{
    void *objs[2];
    objs[1] = (void *)-1;
    objs[0] = (void *)-1;
    int value = 0;
    ECBase::ECString resource;
    if (argc > 0)
    {
        if (g_pVirtualMachine->StackPopObject((int *)&objs[0]) == 0)
            return Scripting::VMError::StackUnderflow;
        if (g_pVirtualMachine->StackPopObject((int *)&objs[1]) == 0)
            return Scripting::VMError::StackUnderflow;
        if (g_pVirtualMachine->StackPopResource(&resource) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    ECBase::ECString name(resource);
    name = name.Left(name.find(0x2e, 0));
    if (objs[0] == objs[1])
        objs[0] = (void *)g_clientExoApp->GetControlledCreatureId();
    CCObject *obj = g_clientExoApp->GetObjectById((unsigned)objs[1]);
    if (obj != 0)
    {
        if ((unsigned char)obj->IsActive())
        {
            if (obj->ForScript_IsDead() == 0)
                value = obj->BeginConversation((int)objs[0], &name);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065DB60_ScriptCommand_HASCONVERSATION.cpp
// FUNCTION: 0x0065DB60
int ScriptCommand::HASCONVERSATION(int, int)
{
    int result = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *go = g_clientExoApp->GetObjectById(obj);
    if (go != 0)
    {
        result = (reinterpret_cast<CResRef *>(&go->resRef)->IsNotEmpty() != 0);
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DBD0_ScriptCommand_GETCONVERSATIONENTRYPARAMETER.cpp
// FUNCTION: 0x0065DBD0
int ScriptCommand::GETCONVERSATIONENTRYPARAMETER(int, int)
{
    int v = g_clientExoApp->conversationParameter;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DC00_ScriptCommand_DIALOGISAMBIENT.cpp
// FUNCTION: 0x0065DC00
int ScriptCommand::DIALOGISAMBIENT(int, int)
{
    unsigned char b = g_clientExoApp->conversationAmbient;
    int r = g_pVirtualMachine->StackPushInteger(b != 0);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DC30_ScriptCommand_BEGINSLIDESHOW.cpp
// FUNCTION: 0x0065DC30
int ScriptCommand::BEGINSLIDESHOW(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name(s);
    name = ((ECBase::ECString *)&name)->Left(name.find(0x2e, 0));
    void *dlg = GameModeDialogData::Create(0xffffffff, 0xffffffff, &name, 1);
    if (dlg != 0)
        g_clientExoApp->gameModeController->SetGameMode(4, 1, (GameModeData *)dlg);
    return 0;
}

// From src/Scripting/0x0065DD60_ScriptCommand_SETCOMBATSTATE.cpp
// FUNCTION: 0x0065DD60
int ScriptCommand::SETCOMBATSTATE(int, int)
{
    int state = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state);
    return 0;
}

// From src/Scripting/0x0065DDD0_ScriptCommand_GETCOMBATSTATE.cpp
// FUNCTION: 0x0065DDD0
int ScriptCommand::GETCOMBATSTATE(int, int)
{
    int state = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        state = c->combatData->combatState;
    if (g_pVirtualMachine->StackPushInteger(state) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DE40_ScriptCommand_SETATTACKRESULT.cpp
// FUNCTION: 0x0065DE40
int ScriptCommand::SETATTACKRESULT(int, int)
{
    int creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return -639;
    int resultMain = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultMain) == 0)
        return -639;
    CGameEffect *effectMain = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&effectMain) == 0)
        return -639;
    int resultOff = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultOff) == 0)
        return -639;
    CGameEffect *effectOff = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&effectOff) == 0)
        return -639;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        Command *cmd = creature->GetCurrentCommand();
        int obj = 0;
        CDataArrays *array = 0;
        if (cmd != 0 && (array = cmd->data, (obj = array->GetObject(0)) != -1))
        {
            int *rec = (int *)creature->GetMainHandAttackRecord();
            rec[1] = obj;
            rec[0] = resultMain;
            if (resultMain != 3 && effectMain != 0 && effectMain->effectType != 0)
            {
                int id = effectMain->id;
                rec[2] = id;
                CGameEffect *e = new CGameEffect(*effectMain);
                creature->combatData->StoreImpactEffect(e);
            }
            rec = (int *)creature->GetOffHandAttackRecord();
            rec[1] = obj;
            rec[0] = resultOff;
            if (resultOff != 3 && effectOff != 0 && effectOff->effectType != 0)
            {
                int id = effectOff->id;
                rec[2] = id;
                CGameEffect *e = new CGameEffect(*effectOff);
                creature->combatData->StoreImpactEffect(e);
            }
        }
    }
    if (effectMain != 0)
        delete effectMain;
    if (effectOff != 0)
        delete effectOff;
    return 0;
}

// From src/Scripting/0x0065E050_ScriptCommand_SETABILITYRESULT.cpp
// FUNCTION: 0x0065E050
int ScriptCommand::SETABILITYRESULT(int, int argc)
{
    int objId = -1;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int a = -1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCObject *obj = (CCObject *)g_clientExoApp->GetCreatureById(objId);
    if (obj == 0)
        return 1;
    CCommandRec *cmd = (CCommandRec *)obj->GetCurrentCommand();
    if (cmd == 0)
        return 1;
    {
        {
            int v0 = cmd->data->GetInteger(0);
            int o1 = cmd->data->GetObject(1);
            int o0 = cmd->data->GetObject(0);
            float *vec = (float *)cmd->data->GetVector(0);
            Vec4Out tmp;
            tmp.x = vec[0];
            tmp.y = vec[1];
            tmp.z = vec[2];
            int *p = (int *)((CCCreature *)obj)->GetCastRecord();
            if (p != 0)
            {
                p[1] = o0;
                p[0] = v0;
                p[2] = a;
                *(__m128 *)(p + 4) = *(__m128 *)&tmp;
                p[0xf] = o1;
                p[0x10] = b;
            }
            return 0;
        }
    }
}

// From
// src/Scripting/0x0065E180_ScriptCommand_RETRIEVEATTACKIMPACTDAMAGEEFFECT.cpp
// FUNCTION: 0x0065E180
int ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int)
{
    int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameEffect *b = 0;
    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0)
    {
        CCCombatData *cd = c->combatData;
        b = static_cast<CGameEffect *>(cd->ForScript_GetAttackImpactDamageEffect((void *)id));
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, b) == 0)
        return Scripting::VMError::StackOverflow;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x0065E230_ScriptCommand_GETITEMATTACKRATING.cpp
// FUNCTION: 0x0065E230
int ScriptCommand::GETITEMATTACKRATING(int, int)
{
    int id = 0xffffffff;
    float value = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        g_rules->GetFloat(6, item->baseItemRow, 0xa2ce7725, &value);
    int r = g_pVirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E2C0_ScriptCommand_GETBASEITEMTYPE.cpp
// FUNCTION: 0x0065E2C0
int ScriptCommand::GETBASEITEMTYPE(int, int)
{
    int id = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        result = item->baseItemRow;
    int ok = g_pVirtualMachine->StackPushInteger(result);
    return ok ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E330_ScriptCommand_SETITEMABILITYID.cpp
// FUNCTION: 0x0065E330
int ScriptCommand::SETITEMABILITYID(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->SetAbilityId(value);
    return 0;
}

// From src/Scripting/0x0065E3A0_ScriptCommand_SPAWNBODYBAG.cpp
// FUNCTION: 0x0065E3A0
int ScriptCommand::SPAWNBODYBAG(int, int argc)
{
    int obj = -1;
    int v = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SpawnBodyBag(v != 0);
    return 0;
}

// From src/Scripting/0x0065E420_ScriptCommand_ENABLEWEAPONTRAIL.cpp
// FUNCTION: 0x0065E420
int ScriptCommand::ENABLEWEAPONTRAIL(int, int)
{
    int obj = 0xffffffff;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_EnableWeaponTrail(flag != 0);
    return 0;
}

// From src/Scripting/0x0065E490_ScriptCommand_GETGAMEMODE.cpp
// FUNCTION: 0x0065E490
int ScriptCommand::GETGAMEMODE(int, int)
{
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 6)
        mode = g_clientExoApp->gameModeController->previousMode;
    int r = g_pVirtualMachine->StackPushInteger(mode);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E4E0_ScriptCommand_SETGAMEMODE.cpp
// FUNCTION: 0x0065E4E0
int ScriptCommand::SETGAMEMODE(int, int)
{
    int mode;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->gameModeController->SetGameMode(mode, 0, 0);
    return 0;
}

// From src/Scripting/0x0065E520_ScriptCommand_GETAUTOPAUSECOMBATSTATUS.cpp
// FUNCTION: 0x0065E520
int ScriptCommand::GETAUTOPAUSECOMBATSTATUS(int, int)
{
    unsigned char v = g_ClientOptions->attrB8.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E560_ScriptCommand_ADDTOPARTY.cpp
// FUNCTION: 0x0065E560
int ScriptCommand::ADDTOPARTY(int, int)
{
    int id;
    int other;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&other) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0)
    {
        CCParty *party = p->party;
        if (party != 0)
            party->SetFollowerState(id, 1);
    }
    return 0;
}

// From src/Scripting/0x0065E5C0_ScriptCommand_REMOVEFROMPARTY.cpp
// FUNCTION: 0x0065E5C0
int ScriptCommand::REMOVEFROMPARTY(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0)
    {
        CCParty *party = p->party;
        if (party != 0)
            party->SetFollowerState(obj, 0);
    }
    return 0;
}

// From src/Scripting/0x0065E610_ScriptCommand_GETPARTYSIZE.cpp
// FUNCTION: 0x0065E610
int ScriptCommand::GETPARTYSIZE(int, int)
{
    int count = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        count = p->party->GetActiveCount();
    int r = g_pVirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E670_ScriptCommand_GETFOLLOWERSTATE.cpp
// FUNCTION: 0x0065E670
int ScriptCommand::GETFOLLOWERSTATE(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0)
        result = pl->party->ForScript_GetFollowerState(obj);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E6E0_ScriptCommand_SETFOLLOWERSTATE.cpp
// FUNCTION: 0x0065E6E0
int ScriptCommand::SETFOLLOWERSTATE(int, int)
{
    int object = -1;
    int state = 0;
    if (!g_pVirtualMachine->StackPopObject(&object))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&state))
        return Scripting::VMError::StackUnderflow;
    CCPlayer *player = g_clientExoApp->player;
    if (player && player->party)
    {
        CCParty *party = player->party;
        if (EclipseGame::Get())
        {
            int event = 0x4e554c4c;
            if (!state)
            {
                if (party->IsInPartyPool(object))
                    event = 0x464c4556;
            }
            else
            {
                if (!party->IsInPartyPool(object))
                    event = 0x464a4f4e;
            }
            ECBase::ECString picker(g_partyPickerName);
            if (g_clientExoApp->GetModule())
                picker = g_clientExoApp->GetModule()->GetPartyPicker();
            GdaStore *store = g_rules->gdaStore;
            C2DASource *table = store->FindTableByName(&picker);
            CCCreature *creature = g_clientExoApp->GetCreatureById(object);
            if (event != 0x4e554c4c && creature && creature->tagText.size() &&
                creature->tagText.operator!=(const_cast<ECBase::ECString *>(&NamedCreatureTag("player"))) && table)
            {
                int count = table->vf14();
                for (int i = 0; i < count; ++i)
                {
                    ECBase::ECString name;
                    if (table->GetStringByRowId(i, 0x88578372, &name) && creature->tagText == name)
                    {
                        ECBase::ECString part = name.CheckedSubstring(8u, ~0u);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, event, &part, 0);
                        break;
                    }
                }
            }
        }
        party->SetFollowerState(object, state);
    }
    return 0;
}

// From src/Scripting/0x0065E9E0_ScriptCommand_GETFOLLOWERSUBSTATE.cpp
// FUNCTION: 0x0065E9E0
int ScriptCommand::GETFOLLOWERSUBSTATE(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        result = p->party->ForScript_GetFollowerSubState(obj);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EA50_ScriptCommand_SETFOLLOWERSUBSTATE.cpp
// FUNCTION: 0x0065EA50
int ScriptCommand::SETFOLLOWERSUBSTATE(int, int)
{
    int obj = -1;
    int n = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0)
    {
        CCParty *s = p->party;
        if (s != 0)
            s->ForScript_SetFollowerSubState(obj, n);
    }
    return 0;
}

// From src/Scripting/0x0065EAD0_ScriptCommand_ISFOLLOWERLOCKED.cpp
// FUNCTION: 0x0065EAD0
int ScriptCommand::ISFOLLOWERLOCKED(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
    {
        result = p->party->ForScript_IsFollowerLocked(obj);
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EB40_ScriptCommand_SETFOLLOWERLOCKED.cpp
// FUNCTION: 0x0065EB40
int ScriptCommand::SETFOLLOWERLOCKED(int, int)
{
    int obj;
    int n;
    obj = -1;
    n = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *pl = g_clientExoApp->player;
    if (pl != 0)
    {
        CCParty *party = pl->party;
        if (party != 0)
            party->ForScript_SetFollowerLocked(obj, n != 0);
    }
    return 0;
}

// From src/Scripting/0x0065EBC0_ScriptCommand_GETFOLLOWPARTYLEADER.cpp
// FUNCTION: 0x0065EBC0
int ScriptCommand::GETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0 && player->party != 0)
    {
        result = player->party->ForScript_GetFollowPartyLeader(obj) & 0xff;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EC30_ScriptCommand_SETFOLLOWPARTYLEADER.cpp
// FUNCTION: 0x0065EC30
int ScriptCommand::SETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0)
    {
        CCParty *b = p->party;
        if (b != 0)
            b->ForScript_SetFollowPartyLeader(obj, flag != 0);
    }
    return 0;
}

// From src/Scripting/0x0065ECB0_ScriptCommand_PLAYMOVIE.cpp
// FUNCTION: 0x0065ECB0
int ScriptCommand::PLAYMOVIE(int, int)
{
    CScriptEvent::ResourceName name;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    GameModeController *ctl = g_clientExoApp->gameModeController;
    GameModeMovie *movie = static_cast<GameModeMovie *>(ctl->modes[10]);
    movie->PlayMovie(&ECBase::ECString(name));
    return 0;
}

// From src/Scripting/0x0065ED90_ScriptCommand_SETMAPPINSTATE.cpp
// FUNCTION: 0x0065ED90
int ScriptCommand::SETMAPPINSTATE(int, int)
{
    int obj;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCWayPoint *wp = (CCWayPoint *)g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        wp->ForScript_SetMapPinState(flag != 0);
    return 0;
}

// From src/Scripting/0x0065EE00_ScriptCommand_GETMAPPINSTATE.cpp
// FUNCTION: 0x0065EE00
int ScriptCommand::GETMAPPINSTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCWayPoint *wp = (CCWayPoint *)g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        state = wp->mapNoteEnabled;
    return g_pVirtualMachine->StackPushInteger(state) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EE60_ScriptCommand_SETPLACEABLESTATE.cpp
// FUNCTION: 0x0065EE60
int ScriptCommand::SETPLACEABLESTATE(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(value, 0);
    return 0;
}

// From src/Scripting/0x0065EEC0_ScriptCommand_SETPLACEABLEACTIONRESULT.cpp
// FUNCTION: 0x0065EEC0
int ScriptCommand::SETPLACEABLEACTIONRESULT(int, int)
{
    int obj;
    int args[3];
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableActionResult(args[2], args[1] != 0, args[0] != 0);
    return 0;
}

// From src/Scripting/0x0065EF60_ScriptCommand_GETPLACEABLEACTION.cpp
// FUNCTION: 0x0065EF60
int ScriptCommand::GETPLACEABLEACTION(int, int)
{
    int obj;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->action;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EFC0_ScriptCommand_GETPLACEABLEBASETYPE.cpp
// FUNCTION: 0x0065EFC0
int ScriptCommand::GETPLACEABLEBASETYPE(int, int)
{
    int obj;
    int base = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        base = p->baseType;
    return g_pVirtualMachine->StackPushInteger(base) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F020_ScriptCommand_GETPLACEABLEAUTOREMOVEKEY.cpp
// FUNCTION: 0x0065F020
int ScriptCommand::GETPLACEABLEAUTOREMOVEKEY(int, int)
{
    int id;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        result = p->autoRemoveKey;
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F080_ScriptCommand_GETPLACEABLEKEYREQUIRED.cpp
// FUNCTION: 0x0065F080
int ScriptCommand::GETPLACEABLEKEYREQUIRED(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        result = p->keyRequired;
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F0E0_ScriptCommand_GETPLACEABLEKEYTAG.cpp
// FUNCTION: 0x0065F0E0
int ScriptCommand::GETPLACEABLEKEYTAG(int, int)
{
    ECBase::ECString s;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(id);
    if (p != 0)
        s = p->keyName;
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065F1C0_ScriptCommand_GETPLACEABLEPICKLOCKLEVEL.cpp
// FUNCTION: 0x0065F1C0
int ScriptCommand::GETPLACEABLEPICKLOCKLEVEL(int, int)
{
    int obj;
    int level = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        level = p->pickLock;
    return g_pVirtualMachine->StackPushInteger(level) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F220_ScriptCommand_GETPLACEABLETREASURERANK.cpp
// FUNCTION: 0x0065F220
int ScriptCommand::GETPLACEABLETREASURERANK(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        value = p->treasureRank;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F280_ScriptCommand_GETPLACEABLETREASURECATEGORY.cpp
// FUNCTION: 0x0065F280
int ScriptCommand::GETPLACEABLETREASURECATEGORY(int, int)
{
    int obj;
    int category = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        category = p->treasureCategory;
    return g_pVirtualMachine->StackPushInteger(category) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F2E0_ScriptCommand_GETPLACEABLEPOPUPTEXT.cpp
// FUNCTION: 0x0065F2E0
int ScriptCommand::GETPLACEABLEPOPUPTEXT(int, int)
{
    ECBase::ECString text;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0)
        text = *(const ECBase::ECString *)placeable->locPopupText.GetText();
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065F3D0_ScriptCommand_GETCREATUREBODYBAG.cpp
// FUNCTION: 0x0065F3D0
int ScriptCommand::GETCREATUREBODYBAG(int, int)
{
    int objectId;
    int body = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
        body = creature->bodyBagId;
    if (g_pVirtualMachine->StackPushObject(body) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F430_ScriptCommand_GETCREATURETREASURECATEGORY.cpp
// FUNCTION: 0x0065F430
int ScriptCommand::GETCREATURETREASURECATEGORY(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = c->treasureCategory;
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F490_ScriptCommand_SETCLASSRANK.cpp
// Exe quirk: returns StackOverflow (-638) on failed stack pops instead of
// StackUnderflow (-639).
// FUNCTION: 0x0065F490
int ScriptCommand::SETCLASSRANK(int, int)
{
    int obj;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackOverflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackOverflow;
    CCCreature *c = (CCCreature *)g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetClassRank(b, a);
    return 0;
}

// From src/Scripting/0x0065F510_ScriptCommand_GETCLASSRANK.cpp
// Exe quirk: swapped VM error codes — returns StackOverflow (-638) on failed
// pops and StackUnderflow (-639) on a failed push.
// FUNCTION: 0x0065F510
int ScriptCommand::GETCLASSRANK(int, int)
{
    int obj;
    int rank;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return Scripting::VMError::StackOverflow;
    int result = 0;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        result = c->ForScript_GetClassRank(rank);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackUnderflow;
}

// From src/Scripting/0x0065F590_ScriptCommand_GETPLACEABLESTATE.cpp
// FUNCTION: 0x0065F590
int ScriptCommand::GETPLACEABLESTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        state = p->state;
    if (g_pVirtualMachine->StackPushInteger(state) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065F5F0_ScriptCommand_DOAREATRANSITION.cpp
// FUNCTION: 0x0065F5F0
int ScriptCommand::DOAREATRANSITION(int, int)
{
    ECBase::ECString s1;
    ECBase::ECString s2;
    int r = 0;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return Scripting::VMError::StackUnderflow;
    ArrivalPoint ap;

    ap.areaTag = s1;
    ap.waypointTag = s2;
    ap.flags7C = selfId;
    if (g_clientExoApp->GetModule() != 0)
        r = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&ap);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065F7C0_ScriptCommand_LINKAREAMINIMAPS.cpp
// FUNCTION: 0x0065F7C0
int ScriptCommand::LINKAREAMINIMAPS(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    bool r = g_clientExoApp->GetModule()->ForScript_LinkAreaMiniMaps(a, b);
    int v = r;
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065F8F0_ScriptCommand_SETSHAREDCHARAREANAME.cpp
// FUNCTION: 0x0065F8F0
int ScriptCommand::SETSHAREDCHARAREANAME(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_clientExoApp->GetModule() != 0)
    {
        g_clientExoApp->GetModule()->SetSharedCharAreaName(a);
        g_clientExoApp->GetModule()->SetSharedChar2DAName(b);
    }
    return 0;
}

// From src/Scripting/0x0065FA40_ScriptCommand_OPENINVENTORY.cpp
// FUNCTION: 0x0065FA40
int ScriptCommand::OPENINVENTORY(int, int argc)
{
    int creature;
    int container;
    int canAdd = 0;
    if (g_pVirtualMachine->StackPopObject(&container) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&creature) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2 && !g_pVirtualMachine->StackPopInteger(&canAdd))
        return Scripting::VMError::StackUnderflow;

    CCObject *obj = g_clientExoApp->GetObjectById(container);
    if (!obj || !g_clientExoApp->GetCreatureById(creature) || !g_clientExoApp->player || !obj->GetItemContainer())
        return 0;

    CCPlaceable *placeable = obj->AsPlaceable();
    if (placeable != 0)
        placeable->cannotAddItems = (canAdd == 0);

    Messages::Send(&GUI::ShowContainerGUIMessage(ReadObjectId(container), canAdd || false),
                   (Messages::MessageReceiver *)g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x0065FB90_ScriptCommand_SetPartyPlotFlag.cpp
// FUNCTION: 0x0065FB90
int ScriptCommand::SetPartyPlotFlag(int argc, int argc2)
{
    int flag = 0;
    int value = 0;
    int callScript = 0;
    ECBase::ECString name;
    int guid;
    if (g_pVirtualMachine->StackPopObject(&guid) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc == 0x295)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc == 0x295 && argc2 >= 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&callScript) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(guid);
        if (creature != 0)
            party = creature->GetParty();
    }
    if (party != 0 && party->plotManager != 0 && argc == 0x295)
        party->plotManager->SetPlotFlag(&name, flag, value != 0, callScript != 0, selfId);
    return 0;
}

// From src/Scripting/0x0065FD30_ScriptCommand_GETPLOTRESREF.cpp
// FUNCTION: 0x0065FD30
int ScriptCommand::GETPLOTRESREF(int, int)
{
    ECBase::ECString key;
    if (g_pVirtualMachine->StackPopString(&key) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString result;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
    {
        result = party->plotManager->GetPlotResRef(&key);
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065FE60_ScriptCommand_GETPLOTGUID.cpp
// FUNCTION: 0x0065FE60
int ScriptCommand::GETPLOTGUID(int, int)
{
    ECBase::ECString resRef;
    if (g_pVirtualMachine->StackPopString(&resRef) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString guid;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
    {
        if (!party->plotManager->GetPlotGuidByResRef(&resRef, &guid))
        {
            guid = "";
        }
    }
    if (g_pVirtualMachine->StackPushString(&guid) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065FFB0_ScriptCommand_GETPLOTFLAGNAME.cpp
// FUNCTION: 0x0065FFB0
int ScriptCommand::GETPLOTFLAGNAME(int, int)
{
    ECBase::ECString name;
    int flag;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString out;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        out = party->plotManager->GetFlagName(&name, flag);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00660100_ScriptCommand_GETPLOTREWARDID.cpp
// FUNCTION: 0x00660100
int ScriptCommand::GETPLOTREWARDID(int, int)
{
    ECBase::ECString s;
    int v;
    int value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        value = party->plotManager->GetFlagRewardId(&s, v);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00660200_ScriptCommand_GetPartyPlotFlag.cpp
// FUNCTION: 0x00660200
int ScriptCommand::GetPartyPlotFlag(int param_1, int param_2)
{
    unsigned int value = 0;
    int a = 0;
    int b = 0;
    int obj;
    ECBase::ECString name;
    CCParty *party;
    CCCreature *creature;

    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (param_1 == 0x294)
    {
        if (g_pVirtualMachine->StackPopInteger(&a) == 0)
            return Scripting::VMError::StackUnderflow;
        if (param_2 > 3)
        {
            if (g_pVirtualMachine->StackPopInteger(&b) == 0)
                return Scripting::VMError::StackUnderflow;
        }
    }
    party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        creature = (CCCreature *)g_clientExoApp->GetCreatureById(obj);
        if (creature != 0)
        {
            party = creature->GetParty();
            if (party != 0)
                goto have;
        }
    }
    else
    {
    have:
        if (party->plotManager != 0 && param_1 == 0x294)
        {
            value = party->plotManager->GetPlotFlag(&name, a, b != 0, this->selfId);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00660390_ScriptCommand_GETPLOTNAME.cpp
// FUNCTION: 0x00660390
int ScriptCommand::GETPLOTNAME(int, int)
{
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    LocString result;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        result = party->plotManager->GetPlotName(&name);
    if (g_pVirtualMachine->StackPushInteger(result.stringId) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006604D0_ScriptCommand_GETCURRENTEFFECT.cpp
// FUNCTION: 0x006604D0
int ScriptCommand::GETCURRENTEFFECT(int, int)
{
    CGameEffect *b = 0;
    CScriptEvent *ev = 0;
    CGameObject *o = g_clientExoApp->GetGameObjectById(selfId);
    if (o == 0)
        goto done;
    if (o->AsObject() != 0)
    {
        CCObject *p = o->AsObject();
        if (p == 0)
            goto done;
        ev = p->currentScriptEvent;
    }
    else
    {
        if (o->objectType == 4)
        {
            CCArea *p = (CCArea *)o->AsArea();
            if (p == 0)
                goto done;
            ev = p->currentEvent;
        }
        else
        {
            if (o->objectType != 3)
                goto done;
            CCModule *p = (CCModule *)o->AsModule();
            if (p == 0)
                goto done;
            ev = p->currentEvent;
        }
    }
    if (ev != 0)
    {
        int t = ev->type;
        if (t == 0x21 || t == 0x22)
            b = ev->GetIntegerAt(0);
    }
done:
    int r = g_pVirtualMachine->StackPushEngineStructure(3, b);
    return r ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660580_ScriptCommand_SETISCURRENTEFFECTVALID.cpp
// FUNCTION: 0x00660580
int ScriptCommand::SETISCURRENTEFFECTVALID(int, int)
{
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(selfId);
    if (obj == 0)
        return 0;
    CScriptEvent *ev;
    if (obj->AsObject() != 0)
    {
        CCObject *r = obj->AsObject();
        if (r == 0)
            return 0;
        ev = r->currentScriptEvent;
    }
    else
    {
        if (obj->objectType == 4)
        {
            CCArea *r = (CCArea *)obj->AsArea();
            if (r == 0)
                return 0;
            ev = r->currentEvent;
        }
        else
        {
            if (obj->objectType != 3)
                return 0;
            CCModule *r = (CCModule *)obj->AsModule();
            if (r == 0)
                return 0;
            ev = r->currentEvent;
        }
    }
    if (ev != 0 && (ev->type == 0x21 || ev->type == 0x22))
    {
        CGameEffect *e = ev->GetIntegerAt(0);
        if (e != 0)
            e->SetInvalidWord(flag == 0);
    }
    return 0;
}

// From src/Scripting/0x00660650_ScriptCommand_SetEffectEngineValue.cpp
// FUNCTION: 0x00660650
int ScriptCommand::SetEffectEngineValue(int param_1, int)
{
    CGameEffect *eng = 0;
    int index;
    int value;
    float f;
    int obj;
    Math::Vector4f vec;

    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&eng) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    f = 0.0f;
    vec.x = 0.0f;
    vec.y = 0.0f;
    value = 0;
    vec.z = 0.0f;
    obj = -1;
    switch (param_1)
    {
    case 0x28f:
        if (g_pVirtualMachine->StackPopInteger((int *)(unsigned int *)&value) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    case 0x2f9:
        if (g_pVirtualMachine->StackPopFloat(&f) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    case 0x2fa:
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    case 0x2d7:
        if (g_pVirtualMachine->StackPopVector((float *)&vec) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    }
    if (eng != 0)
    {
        CDataArrays *d = &eng->engineParams;
        switch (param_1)
        {
        case 0x28f:
            d->SetInteger(index, value);
            break;
        case 0x2f9:
            d->SetFloat(index, f);
            break;
        case 0x2fa:
            d->SetObject(index, obj);
            break;
        case 0x2d7:
            d->SetVector(index, &vec);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(3, eng) == 0)
        return Scripting::VMError::StackOverflow;
    if (eng != 0)
        delete eng;
    return 0;
}

// From src/Scripting/0x006608F0_ScriptCommand_GETARRAYSIZE.cpp
// FUNCTION: 0x006608F0
int ScriptCommand::GETARRAYSIZE(int, int)
{
    int value = 0;
    ScriptStackValue local;
    if (g_pVirtualMachine->StackPopValue(&local) == 0)
        return Scripting::VMError::StackUnderflow;
    if ((local.tag == 0x40 || local.tag == 0x41 || local.tag == 0x42 || local.tag == 0x43 || local.tag == 0x44 ||
         local.tag == 0x50 || local.tag == 0x51 || local.tag == 0x52 || local.tag == 0x53 || local.tag == 0x54 ||
         local.tag == 0x55 || local.tag == 0x56 || local.tag == 0x57 || local.tag == 0x58 || local.tag == 0x59) &&
        local.value != 0)
    {
        value = ((ScriptArray *)local.value)->Size();
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00660A20_ScriptCommand_ISHERO.cpp
// FUNCTION: 0x00660A20
int ScriptCommand::ISHERO(int, int)
{
    int objId;
    CCObject *obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int r = 0;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        if (obj->GetCreature() != 0)
        {
            if (obj->GetCreature()->charType == 1)
                r = 1;
        }
    }
    return g_pVirtualMachine->StackPushInteger(r) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660AA0_ScriptCommand_GETHERO.cpp
// FUNCTION: 0x00660AA0
int ScriptCommand::GETHERO(int, int)
{
    DWORD id = 0xffffffff;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        id = party->GetHero();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660AE0_ScriptCommand_GETCONTROLLED.cpp
// FUNCTION: 0x00660AE0
int ScriptCommand::GETCONTROLLED(int, int)
{
    int id = -1;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        id = g_clientExoApp->GetControlledCreatureId();
    if (g_pVirtualMachine->StackPushObject(id) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660B20_ScriptCommand_AUTOSAVE.cpp
// FUNCTION: 0x00660B20
int ScriptCommand::AUTOSAVE(int, int)
{
    if (g_ClientOptions->attrC8.Get())
    {
        SaveGameMessage msg;
        msg.slot = -1;
        msg.kind = 1;
        msg.name.Assign(L"");
        Messages::MessageReceiver *proxy = (Messages::MessageReceiver *)g_clientExoApp->saveLoadProxy;
        Messages::Send(&msg, proxy);
    }
    return 0;
}

// From src/Scripting/0x00660BE0_ScriptCommand_SAVEGAMEPOSTCAMPAIGN.cpp
// FUNCTION: 0x00660BE0
int ScriptCommand::SAVEGAMEPOSTCAMPAIGN(int, int)
{
    SaveGameMessage msg;
    msg.slot = -1;
    msg.kind = 3;
    msg.name.Assign(L"");
    Messages::MessageReceiver *proxy = (Messages::MessageReceiver *)g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    return 0;
}

// From src/Scripting/0x00660C90_ScriptCommand_ISCONTROLLED.cpp
// FUNCTION: 0x00660C90
int ScriptCommand::ISCONTROLLED(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned int sel = g_clientExoApp->GetParty()->IsSelected(id);
    int r = g_pVirtualMachine->StackPushInteger(sel);
    if (r != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660CF0_ScriptCommand_ISFOLLOWER.cpp
// FUNCTION: 0x00660CF0
int ScriptCommand::ISFOLLOWER(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        result = p->party->IsInParty(obj);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660D60_ScriptCommand_SHOWDEATHSCREEN.cpp
// FUNCTION: 0x00660D60
int ScriptCommand::SHOWDEATHSCREEN(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->GetParty()->ForScript_ShowDeathScreen(a == 1);
    g_clientExoApp->gameModeController->SetGameMode(2, 0, 0);
    return 0;
}

// From src/Scripting/0x00660DC0_ScriptCommand_SETDEATHHINT.cpp
// FUNCTION: 0x00660DC0
int ScriptCommand::SETDEATHHINT(int, int argc)
{
    int rowId = 0;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return Scripting::VMError::StackUnderflow;
    int tableId = 0xcd;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::GUIDeath *death = static_cast<GUI::GUIDeath *>(g_clientExoApp->guiSystem->Scene(0x13));
    if (death != 0)
    {
        GdaStore *store = g_rules->gdaStore;
        C2DASource *table = store->FindTable(tableId);
        if (table != 0)
        {
            if (table->GetIntByRowId(rowId, 0x406341be, &argc))
                death->deathHint.Set(LocString(argc));
        }
    }
    return 0;
}

// From src/Scripting/0x00660EE0_ScriptCommand_SETLOADHINT.cpp
// FUNCTION: 0x00660EE0
int ScriptCommand::SETLOADHINT(int, int argc)
{
    int tableId;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    tableId = 0xce;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::GUILoading *backend = static_cast<GUI::GUILoading *>(g_clientExoApp->guiSystem->Scene(0xe));
    if (backend == 0)
        return 0;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *t = store->FindTable(tableId);
    if (t == 0)
        return 0;
    if (t->GetIntByRowId(a, 0x406341be, &argc))
    {
        backend->ForScript_SetLoadHint(&LocString(argc));
    }
    return 0;
}

// From src/Scripting/0x00660FF0_ScriptCommand_SETCONTROLLABLE.cpp
// FUNCTION: 0x00660FF0
int ScriptCommand::SETCONTROLLABLE(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetControllable(flag != 0);
    return 0;
}

// From src/Scripting/0x00661050_ScriptCommand_SETPRIMARYCONTROLLED.cpp
// FUNCTION: 0x00661050
int ScriptCommand::SETPRIMARYCONTROLLED(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(id);
        c->ForScript_SetControllable(true);
        if (c != 0 && c->controllable != 0)
        {
            int dead = c->IsDead();
            if (dead == 0)
                party->SetSelection(id, dead, 1);
        }
    }
    return 0;
}

// From src/Scripting/0x006610D0_ScriptCommand_ADJUSTFOLLOWERAPPROVAL.cpp
// FUNCTION: 0x006610D0
int ScriptCommand::ADJUSTFOLLOWERAPPROVAL(int, int argc)
{
    int optional = 0;
    int value;
    int amount;
    CCParty *party;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&optional) == 0)
        return Scripting::VMError::StackUnderflow;
    party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party->ModifyFollowerApproval(value, amount);
        if (optional != 0)
        {
            if (g_clientExoApp->GetParty()->IsInPartyPool(value) != 0)
            {
                party = g_clientExoApp->GetParty();
                party->notifications.AddApprovalChange(value, amount);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00661190_ScriptCommand_GETFOLLOWERAPPROVAL.cpp
// FUNCTION: 0x00661190
int ScriptCommand::GETFOLLOWERAPPROVAL(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    int result = 0;
    if (party != 0)
        result = party->ForScript_GetFollowerApproval(obj);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006611F0_ScriptCommand_SETFOLLOWERAPPROVALENABLED.cpp
// FUNCTION: 0x006611F0
int ScriptCommand::SETFOLLOWERAPPROVALENABLED(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetApprovalEnabled(obj, flag != 0);
    return 0;
}

// From
// src/Scripting/0x00661250_ScriptCommand_SETFOLLOWERAPPROVALDESCRIPTION.cpp
// FUNCTION: 0x00661250
int ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->ForScript_SetFollowerApprovalDescription(obj, id);
    return 0;
}

// From src/Scripting/0x00661320_ScriptCommand_SETPARTYLEADER.cpp
// FUNCTION: 0x00661320
int ScriptCommand::SETPARTYLEADER(int, int)
{
    int uStack_4 = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&uStack_4) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetLeader(uStack_4);
    return 0;
}

// From src/Scripting/0x00661370_ScriptCommand_ADDNONPARTYFOLLOWER.cpp
// FUNCTION: 0x00661370
int ScriptCommand::ADDNONPARTYFOLLOWER(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        result = party->ForScript_AddNonPartyFollower(obj);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006613E0_ScriptCommand_REMOVENONPARTYFOLLOWER.cpp
// FUNCTION: 0x006613E0
int ScriptCommand::REMOVENONPARTYFOLLOWER(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->ForScript_RemoveNonPartyFollower(obj);
    return 0;
}

// From src/Scripting/0x00661430_ScriptCommand_GETPACKAGE.cpp
// FUNCTION: 0x00661430
int ScriptCommand::GETPACKAGE(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        value = creature->package;
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00661490_ScriptCommand_GETPACKAGEAI.cpp
// FUNCTION: 0x00661490
int ScriptCommand::GETPACKAGEAI(int, int)
{
    int handle;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&handle) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(handle);
    if (c != 0)
        value = c->packageAI;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006614F0_ScriptCommand_GETTACTICCOMMANDITEM.cpp
// FUNCTION: 0x006614F0
int ScriptCommand::GETTACTICCOMMANDITEM(int, int)
{
    int row;
    int obj;
    ECBase::ECString s(L"");
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return Scripting::VMError::StackUnderflow;
    row = row - 1;
    PartyTacticEntry *e = (PartyTacticEntry *)PartyTactics::EntryOf(obj, row);
    if (e != 0)
        s = e->itemTag;
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006615F0_ScriptCommand_SETTACTICENTRY.cpp
// FUNCTION: 0x006615F0
int ScriptCommand::SETTACTICENTRY(int, int)
{
    struct
    {
        int a0, idx, v08, v0c, v10, a14, a18, a1c, a20, obj, v28;
        C2DASource *t8d;
        int v30;
    } x;
    if (g_pVirtualMachine->StackPopObject(&x.obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&x.idx) == 0)
        return Scripting::VMError::StackUnderflow;
    x.idx = x.idx - 1;
    if (g_pVirtualMachine->StackPopInteger(&x.v30) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&x.v08) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&x.v0c) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&x.v10) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&x.v28) == 0)
        return Scripting::VMError::StackUnderflow;
    x.a18 = 0;
    x.a1c = 0;
    x.a20 = 0;
    x.a0 = 0;
    x.a14 = 0;
    C2DASource *t89 = g_rules->gdaStore->FindTable(0x89);
    C2DASource *t8b = g_rules->gdaStore->FindTable(0x8b);
    C2DASource *t8c = g_rules->gdaStore->FindTable(0x8c);
    x.t8d = g_rules->gdaStore->FindTable(0x8d);
    if (t89 != 0)
    {
        t89->GetIntByRowId(x.v0c, 0x2a1af533, &x.a18);
        t89->GetIntByRowId(x.v0c, 0x56bb2ec7, &x.a14);
        if (t8b != 0 && x.a14 >= 0)
            t8b->GetIntByRowId(x.a14, 0x2a1af533, &x.a0);
    }
    if (t8c != 0)
        t8c->GetIntByRowId(x.v08, 0x2a1af533, &x.a1c);
    if (x.t8d != 0)
        x.t8d->GetIntByRowId(x.v10, 0x2a1af533, &x.a20);
    bool ok = PartyTactics::IsCommandValid(x.obj, x.v08, x.a0, x.v10, x.v28, -1);
    if (x.a18 != 0 && x.a1c != 0 && x.a20 != 0 && x.a0 != 0 && ok)
    {
        PartyTacticEntry *p = (PartyTacticEntry *)PartyTactics::EntryOf(x.obj, x.idx);
        if (p != 0)
        {
            p->enabled.Set(x.v30 != 0);
            p->target.Set(x.v08);
            p->condition.Set(x.v0c);
            p->command.Set(x.v10);
            p->commandParam.Set(x.v28);
        }
    }
    return 0;
}

// From src/Scripting/0x00661870_ScriptCommand_GETPCSPEAKER.cpp
// FUNCTION: 0x00661870
int ScriptCommand::GETPCSPEAKER(int, int)
{
    DWORD id = 0xffffffff;
    if (selfValid == 1)
        id = g_clientExoApp->GetControlledCreatureId();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006618B0_ScriptCommand_SETACTIVE.cpp
// FUNCTION: 0x006618B0
int ScriptCommand::SETACTIVE(int, int argc)
{
    int mode = 0;
    unsigned int objectId;
    if (g_pVirtualMachine->StackPopObject((int *)&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    int a = 0;
    if (argc >= 3)
    {
        if (g_pVirtualMachine->StackPopInteger(&a) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int b = 0;
    if (argc >= 4)
    {
        if (g_pVirtualMachine->StackPopInteger(&b) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    bool modeSet = mode != 0;
    int pri = obj->GetTopEffectAnimationPriority();
    if (modeSet)
    {
        if ((unsigned char)obj->IsActive())
            return 0;
        if (obj->deactivationPending != 0)
            obj->ForScript_ClearAllCommands(1, 1);
        obj->SetActive(1);
        if (a != 0 && pri <= 0)
        {
            obj->Play(a, 1.0f, -1.0f, 1);
            AIMaster *aiMaster = g_clientExoApp->aiMaster;
            CSCommandHandler *pool = aiMaster->commandHandler;
            Command *cmd = pool->NewCommand();
            int len = obj->AnimationLength(a);
            int blend = len - obj->BlendLength(len, -2.0f);
            CDataArrays *d = new CDataArrays();
            d->SetInteger(0, blend);
            cmd->SetType(0xd);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
        }
    }
    if (!modeSet)
    {
        if (!(unsigned char)obj->IsActive())
            return 0;
        if (a != 0 && pri <= 0)
        {
            AIMaster *aiMaster = g_clientExoApp->aiMaster;
            CSCommandHandler *pool = aiMaster->commandHandler;
            Command *cmd = pool->NewCommand();
            CDataArrays *d = new CDataArrays();
            d->SetInteger(0, a);
            cmd->SetType(0xe);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
            obj->deactivationPending = 1;
            obj->SetObjectInteractive(0);
        }
        else
        {
            obj->SetActive(0);
        }
    }
    if (b != 0 && a != 0 && pri <= 0)
    {
        CGameEffect *eff = new CGameEffect(4);
        if (eff != 0)
        {
            int duration = 0;
            int type;
            if (a != 0)
            {
                duration = obj->AnimationLength(a);
                type = 2;
            }
            else
            {
                type = 1;
            }
            eff->durationType = type;
            eff->SetInteger(0, b);
            eff->duration = duration;
            CGameEffect::SetCreatorFromObjectId(eff, objectId);
            obj->AddEffect(eff);
        }
    }
    return 0;
}

// From src/Scripting/0x00661C00_ScriptCommand_SETFORCEVISIBLE.cpp
// FUNCTION: 0x00661C00
int ScriptCommand::SETFORCEVISIBLE(int, int)
{
    int flag = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->alwaysVisible = flag != 0;
    return 0;
}

// From src/Scripting/0x00661C70_ScriptCommand_FireProjectile.cpp
// FUNCTION: 0x00661C70
int ScriptCommand::FireProjectile(int cmd, int argc)
{
    int nType = 0;
    if (g_pVirtualMachine->StackPopInteger(&nType) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f src;
    src.x = 0.0f;
    src.y = 0.0f;
    src.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&src.x) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f tgt;
    tgt.x = 0.0f;
    tgt.y = 0.0f;
    tgt.z = 0.0f;
    if (cmd == 0xc1)
    {
        if (g_pVirtualMachine->StackPopVector(&tgt.x) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int obj = -1;
    if (cmd == 0x172)
    {
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int crust = 0;
    if (g_pVirtualMachine->StackPopInteger(&crust) == 0)
        return Scripting::VMError::StackUnderflow;
    int wide = 0;
    if (cmd == 0xc1)
    {
        if (g_pVirtualMachine->StackPopInteger(&wide) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int event = -1;
    if (g_pVirtualMachine->StackPopObject(&event) == 0)
        return Scripting::VMError::StackUnderflow;

    int ret = -1;
    if (nType != 0)
    {
        CProjectileManager *mgr = g_clientExoApp->projectileManager;
        CProjectile *p = mgr->NewProjectile();
        ret = p->CGameObject_data.Get();
        p->projectileRow = nType;
        *(__m128 *)&p->sourcePosition = *(__m128 *)&src;
        *(__m128 *)&p->destination = *(__m128 *)&tgt;
        p->targetId = obj;
        p->attachedVfxRow = crust;
        p->wideAngle = wide != 0;
        p->eventTargetId = event;
        CCItem *item = g_clientExoApp->GetItemById((unsigned int)obj);
        if (item == 0 || item->GetArea() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_pVirtualMachine->StackPushObject(ret) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00661E50_ScriptCommand_SETPROJECTILEIMPACTEVENT.cpp
// FUNCTION: 0x00661E50
int ScriptCommand::SETPROJECTILEIMPACTEVENT(int, int)
{
    int id = 0xffffffff;
    CScriptEvent *ev;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&ev) == 0)
        return Scripting::VMError::StackUnderflow;
    CProjectile *p = g_clientExoApp->GetProjectileById(id);
    if (p != 0)
    {
        if (ev == 0)
            goto done;
        CScriptEvent *copy = new CScriptEvent(*ev);
        p->impactEvent = copy;
    }
done:
    if (ev != 0)
        delete ev;
    return 0;
}

// From src/Scripting/0x00661F40_ScriptCommand_DISPLAYPORTRAITMESSAGE.cpp
// FUNCTION: 0x00661F40
int ScriptCommand::DISPLAYPORTRAITMESSAGE(int, int)
{
    void *obj = (void *)-1;
    ECBase::ECString s;
    int n = 0xffffff;
    if (g_pVirtualMachine->StackPopObject((int *)(void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return Scripting::VMError::StackUnderflow;
    void *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        ECBase::ECString text;
        text.reserve(10);
        text.append((unsigned long)obj);
        text.append(L" ");
        text.append((long)n);
        text.append(L" ");
        text.append(s);
        Messages::Send(
            &GUI::InvokeCallbackMessage(L"Portraits", L"SharedLibrary.Portrait.DisplayPortraitMessage", text),
            (Messages::MessageReceiver *)gui);
    }
    return 0;
}

// From src/Scripting/0x00662180_ScriptCommand_DISPLAYFLOATYMESSAGE.cpp
// FUNCTION: 0x00662180
int ScriptCommand::DISPLAYFLOATYMESSAGE(int, int argc)
{
    int objectId = 0xffffffff;
    ECBase::ECString text;
    float duration = 0.0f;
    int style = 0;
    int colour = 0xffffff;
    CCObject *obj;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&style) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&colour) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 4)
    {
        if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        if (IsObjectNearCameraFocus(obj))
        {
            Messages::Send(&DisplayFloatyMessage(objectId, text, style, colour, duration),
                           (Messages::MessageReceiver *)((char *)obj + 0x18));
        }
    }
    return 0;
}

// From src/Scripting/0x00662310_ScriptCommand_SIGNALDAMAGE.cpp
// FUNCTION: 0x00662310
int ScriptCommand::SIGNALDAMAGE(int, int)
{
    int a = -1;
    int b = -1;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *object = g_clientExoApp->GetCreatureById(a);
    CCCreature *object_00 = g_clientExoApp->GetCreatureById(b);
    if (object != 0 && object_00 != 0)
    {
        if (object_00->isInParty.Get())
        {
            if (object->isHostile.Get())
            {
                if (IsObjectOnScreen(object_00, 0, 0, 0))
                {
                    if (!IsObjectOnScreen(object, 0, 0, 0))
                    {
                        FloatyLayer::Get()->SignalDamage(object);
                    }
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x006623E0_ScriptCommand_DISPLAYSTATUSMESSAGE.cpp
// FUNCTION: 0x006623E0
int ScriptCommand::DISPLAYSTATUSMESSAGE(int, int)
{
    ECBase::ECString s;
    int v = 0xffffff;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->guiSystem->DisplayStatusMessage(&s, v);
    return 0;
}

// From src/Scripting/0x006624C0_ScriptCommand_PLAYSOUNDSET.cpp
// FUNCTION: 0x006624C0
int ScriptCommand::PLAYSOUNDSET(int, int argc)
{
    int soundSet = 0;
    ECBase::ECString s;
    float volume = 0.0;
    int objId;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&soundSet) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopFloat(&volume) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(objId);
    if (creature != 0)
    {
        GUI::GUIInventory *h = (GUI::GUIInventory *)g_clientExoApp->guiSystem->Scene(8);
        if (h != 0 && h->shown != 0)
        {
            GUI::GUIPaperdoll *in = h->paperdoll;
            if (in != 0)
            {
                CCCreature *p = in->paperCreature.Get();
                if (p != 0 && creature == in->sourceCreature)
                    creature = p;
            }
        }
        creature->PlaySoundSet(soundSet, volume, false);
    }
    return 0;
}

// From src/Scripting/0x00662610_ScriptCommand_EFFECTAREAOFEFFECT.cpp
// FUNCTION: 0x00662610
int ScriptCommand::EFFECTAREAOFEFFECT(int, int argc)
{
    int extra = 0;
    int id;
    CGameEffect *effect;
    ECBase::ECString res;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&extra) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    effect = new CGameEffect(5);
    ECBase::ECString lower = res.ToLowerAscii();
    ReplaceEffectResourceSuffix(lower, L".ncs", L"");
    effect->SetInteger(0, id);
    effect->SetString(0, &lower);
    if (g_clientExoApp->GetGameObjectById(selfId) != 0)
        effect->SetCreator(selfId);
    if (extra > 0)
        effect->engineParams.SetInteger(2, extra);
    if (g_pVirtualMachine->StackPushEngineStructure(3, effect) == 0)
        return Scripting::VMError::StackOverflow;
    delete effect;
    return 0;
}

// From src/Scripting/0x00662870_ScriptCommand_EFFECTDAMAGE.cpp
// FUNCTION: 0x00662870
int ScriptCommand::EFFECTDAMAGE(int, int)
{
    int a;
    int b;
    int c;
    float damage;
    int obj;
    a = 0;
    b = 0;
    c = 0;
    if (g_pVirtualMachine->StackPopFloat(&damage) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameEffect *effect = new CGameEffect(0x3f5);
    effect->SetFloat(0, damage);
    effect->SetInteger(0, a);
    effect->SetInteger(1, b);
    effect->SetInteger(2, c);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    bool found = objects->GetGameObject(selfId, &obj);
    if ((found == DAT_00B59409) && obj != 0) // DAT_00B59409 = 0 (success)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (g_pVirtualMachine->StackPushEngineStructure(3, (void *)(int)effect) == 0)
        return Scripting::VMError::StackOverflow;
    if (effect != 0)
        delete effect;
    return 0;
}

// From src/Scripting/0x00662A00_ScriptCommand_EFFECTIMPACT.cpp
// FUNCTION: 0x00662A00
int ScriptCommand::EFFECTIMPACT(int, int)
{
    float f;
    int obj;
    int i0;
    int i1;
    int i2;
    int found;
    if (!g_pVirtualMachine->StackPopFloat(&f))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopObject(&obj))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&i0))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&i1))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&i2))
        return Scripting::VMError::StackUnderflow;
    CGameEffect *effect = new CGameEffect(0x400);
    effect->SetFloat(0, f);
    effect->SetObject(0, obj);
    effect->SetInteger(0, i0);
    effect->SetInteger(1, i1);
    effect->SetInteger(2, i2);
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    bool bVar = objects->GetGameObject(selfId, &found);
    if (bVar == DAT_00B59409 && found != 0) // DAT_00B59409 = 0 (success)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (!g_pVirtualMachine->StackPushEngineStructure(3, (void *)(int)effect))
        return Scripting::VMError::StackOverflow;
    if (effect)
        delete effect;
    return 0;
}

// From src/Scripting/0x00662BB0_ScriptCommand_EffectModifyProperty.cpp
// FUNCTION: 0x00662BB0
int ScriptCommand::EffectModifyProperty(int kind, int unused)
{
    int i0;
    float f0;
    int i1;
    float f1;
    int i2;
    float f2;
    int obj;
    CGameEffect *e;

    if (g_pVirtualMachine->StackPopInteger(&i0) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f0) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f1) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f2) == 0)
        return Scripting::VMError::StackUnderflow;

    if (kind == 0x34f)
        e = new CGameEffect(0x422);
    else
        e = new CGameEffect(0x3f4);

    e->SetInteger(0, i0);
    e->SetFloat(0, f0);
    if (i1 > 0)
    {
        e->SetInteger(1, i1);
        e->SetFloat(1, f1);
        if (i2 > 0)
        {
            e->SetInteger(2, i2);
            e->SetFloat(2, f2);
        }
    }

    CGameObjectArray *arr = g_clientExoApp->objectArray;
    if (arr->GetGameObject(selfId, &obj) == DAT_00B59409 && obj != 0) // DAT_00B59409 = 0 (success)
        CGameEffect::SetCreatorFromObjectId(e, selfId);

    if (g_pVirtualMachine->StackPushEngineStructure(3, (void *)(int)e) == 0)
        return Scripting::VMError::StackOverflow;
    delete e;
    return 0;
}

// From src/Scripting/0x00662DB0_ScriptCommand_SHOWFLOATYICON.cpp
// FUNCTION: 0x00662DB0
int ScriptCommand::SHOWFLOATYICON(int, int)
{
    int object = -1;
    ECBase::ECString icon;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&icon) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *creature = (CCObject *)g_clientExoApp->GetCreatureById(object);
    if (creature != 0)
        FloatyLayer::Get()->ShowFloatyIcon(creature, &icon);
    return 0;
}

// From src/Scripting/0x00662EA0_ScriptCommand_SETCANLEVELUP.cpp
// FUNCTION: 0x00662EA0
int ScriptCommand::SETCANLEVELUP(int, int count)
{
    void *obj = (void *)-1;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (count >= 2 && g_pVirtualMachine->StackPopInteger(&count) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->UpdateCanLevelUp();
    return 0;
}

// From src/Scripting/0x00662F00_ScriptCommand_GETMAXLEVEL.cpp
// FUNCTION: 0x00662F00
int ScriptCommand::GETMAXLEVEL(int, int)
{
    int level = 0;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        level = party->maxLevel;
    int r = g_pVirtualMachine->StackPushInteger(level);
    return (r != 0) ? 0 : -639;
}

// From src/Scripting/0x00662F40_ScriptCommand_OPENCHANTERSGUI.cpp
// FUNCTION: 0x00662F40
int ScriptCommand::OPENCHANTERSGUI(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->GetJournal()->BuildChanterBoard(id);
    {
        SetFullScreenGUIMessage msg(L"Chanters");
        void *gs = g_clientExoApp->guiSystem;
        Messages::Send(&msg, (Messages::MessageReceiver *)gs);
    }
    return 0;
}

// From src/Scripting/0x00663030_ScriptCommand_SHOWGENERALSCOREBOARDGUI.cpp
// FUNCTION: 0x00663030
int ScriptCommand::SHOWGENERALSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"GeneralScoreboard"),
                   (Messages::MessageReceiver *)g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x006630D0_ScriptCommand_SHOWCHAMPIONSHIPSCOREBOARDGUI.cpp
// FUNCTION: 0x006630D0
int ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ChampionshipScoreboard"),
                   (Messages::MessageReceiver *)g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x00663170_ScriptCommand_SHOWTOURNAMENTSCOREBOARDGUI.cpp
// FUNCTION: 0x00663170
int ScriptCommand::SHOWTOURNAMENTSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"TournamentScoreboard"),
                   (Messages::MessageReceiver *)g_clientExoApp->GetGUISystem());
    return 0;
}

// FUNCTION: 0x00663210
int ScriptCommand::ADDGENERALSCOREBOARDENTRY(int, int)
{
    ECBase::ECString name;
    int v[5];
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    v[3] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[3]) == 0)
        return Scripting::VMError::StackUnderflow;
    v[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[1]) == 0)
        return Scripting::VMError::StackUnderflow;
    v[0] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[0]) == 0)
        return Scripting::VMError::StackUnderflow;
    v[2] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[2]) == 0)
        return Scripting::VMError::StackUnderflow;
    v[4] = 0;
    if (g_pVirtualMachine->StackPopInteger(&v[4]) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gs = g_clientExoApp->guiSystem;
    if (gs != 0)
    {
        GUI::GUIGeneralScoreboard *sb = static_cast<GUI::GUIGeneralScoreboard *>(gs->Scene(0x18));
        if (sb != 0)
            sb->ForScript_AddGeneralScoreboardEntry(name, v[3], v[1], v[0], v[2] != 0, v[4] != 0);
    }
    return 0;
}

// FUNCTION: 0x00663380
int ScriptCommand::SETCHAMPIONSHIPSCOREBOARDENTRY(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUIChampionshipScoreboard *sb = static_cast<GUI::GUIChampionshipScoreboard *>(gui->Scene(0x19));
        if (sb != 0)
        {
            sb->ForScript_SetChampionshipScoreboardEntry(id, s, a != 0, b != 0);
        }
    }
    return 0;
}

// FUNCTION: 0x006634B0
int ScriptCommand::SETTOURNAMENTSCOREBOARDENTRY(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUITournamentScoreboard *sb = static_cast<GUI::GUITournamentScoreboard *>(gui->Scene(0x1a));
        if (sb != 0)
        {
            sb->ForScript_SetTournamentScoreboardEntry(id, s, a != 0, b != 0);
        }
    }
    return 0;
}

// From src/Scripting/0x006635E0_ScriptCommand_SHOWPARTYPICKERGUI.cpp
// FUNCTION: 0x006635E0
int ScriptCommand::SHOWPARTYPICKERGUI(int, int)
{
    ShowPartyPickerMessage msg;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    void *v = *gmc->modes;
    Messages::Send(&msg, (Messages::MessageReceiver *)v);
    return 0;
}

// From src/Scripting/0x00663660_ScriptCommand_SETPARTYPICKERGUISTATUS.cpp
// FUNCTION: 0x00663660
int ScriptCommand::SETPARTYPICKERGUISTATUS(int, int)
{
    int status = 0;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return -639;
    CCParty *party = g_clientExoApp->GetParty();
    party->partyPickerGuiStatus.Set(status);
    return 0;
}

// From src/Scripting/0x006636B0_ScriptCommand_GETPARTYPICKERGUISTATUS.cpp
// FUNCTION: 0x006636B0
int ScriptCommand::GETPARTYPICKERGUISTATUS(int, int)
{
    unsigned int v = g_clientExoApp->GetParty()->partyPickerGuiStatus.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006636F0_ScriptCommand_SETTRAININGMODE.cpp
// FUNCTION: 0x006636F0
int ScriptCommand::SETTRAININGMODE(int, int)
{
    int mode = 0;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetModule() != 0)
        {
            if (g_clientExoApp->GetModule()->field_0x498 != 0)
            {
                CCModule *m = g_clientExoApp->GetModule();
                m->field_0x498->ForScript_SetTrainingMode(mode);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00663760_ScriptCommand_BEGINTRAININGSTEP.cpp
// FUNCTION: 0x00663760
int ScriptCommand::BEGINTRAININGSTEP(int, int argc)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    c = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&c) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->field_0x498 != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        m->field_0x498->ForScript_BeginTrainingStep(a, b, c);
    }
    return 0;
}

// From src/Scripting/0x00663810_ScriptCommand_SHOWPOPUP.cpp
// FUNCTION: 0x00663810
int ScriptCommand::SHOWPOPUP(int, int argc)
{
    int args[5];
    if (g_pVirtualMachine->StackPopInteger(&args[4]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&args[3]) == 0)
        return Scripting::VMError::StackUnderflow;
    args[2] = 0;
    if (argc >= 4 && g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return Scripting::VMError::StackUnderflow;
    args[1] = 0;
    if (argc >= 5 && g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (args[0] != 0)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0xcf);
        if (table != 0)
        {
            PopupData popup;
            popup.first.SetStringId(args[4]);
            *(bool *)&popup.showInputBox = args[2] != 0;
            popup.tail13c.SetStringId(args[1]);
            int out = 0;
            bool ok = table->GetIntByRowId(args[0], 0x335f4422, &out);
            popup.locs28[0].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x187217e1, &out);
            popup.locs28[1].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x16926a0, &out);
            popup.locs28[2].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x4e28b067, &out);
            popup.locs28[3].SetStringId(out);
            if (ok)
            {
                ECBase::ECString s;
                int i = 0;
                ECBase::ECString *p = popup.slots;
                do
                {
                    ECBase::ECString::Format(&s, L"GUIPopupLayer.ScriptDialogResult %d %d %d", args[0], i + 1, args[3]);
                    *p = s;
                    p = p + 1;
                    ++i;
                } while (i < 4);
            }
            GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
            if (gui != 0)
                gui->ShowPopup(&popup);
        }
    }
    return 0;
}

// From src/Scripting/0x00663AB0_ScriptCommand_SHOWCRAFTINGGUI.cpp
// FUNCTION: 0x00663AB0
int ScriptCommand::SHOWCRAFTINGGUI(int param_1, int)
{
    if (param_1 == 0x163)
    {
        param_1 = 0;
        int ok = g_pVirtualMachine->StackPopInteger(&param_1);
        if (ok == 0)
            return Scripting::VMError::StackUnderflow;
        int value = param_1;
        if (value != 0)
        {
            CraftingMessageScope msg(value);
            IGUISystem *gui = g_clientExoApp->guiSystem;
            Messages::Send(msg.get(), gui);
        }
    }
    return 0;
}

// From src/Scripting/0x00663B80_ScriptCommand_SHOWSPECUNLOCKEDNOTIFICATION.cpp
// FUNCTION: 0x00663B80
int ScriptCommand::SHOWSPECUNLOCKEDNOTIFICATION(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    party->notifications.ForScript_ShowSpecUnlockedNotification(id);
    return 0;
}

// From src/Scripting/0x00663BD0_ScriptCommand_SHOWAREAUNLOCKEDNOTIFICATION.cpp
// FUNCTION: 0x00663BD0
int ScriptCommand::SHOWAREAUNLOCKEDNOTIFICATION(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopString(&b) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCParty *party = g_clientExoApp->GetParty();
    party->notifications.ForScript_ShowAreaUnlockedNotification((int)&a, (int)&b);
    return 0;
}

// From src/Scripting/0x00663CD0_ScriptCommand_SETGAMECOMPLETIONPERCENTAGE.cpp
// FUNCTION: 0x00663CD0
int ScriptCommand::SETGAMECOMPLETIONPERCENTAGE(int, int)
{
    float v = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharacterRecord *rec = (GUI::GUICharacterRecord *)gui->Scene(0);
        if (rec != 0)
            rec->ForScript_SetGameCompletionPercentage(v);
    }
    return 0;
}

// From src/Scripting/0x00663D30_ScriptCommand_HIGHLIGHTGUIELEMENT.cpp
// FUNCTION: 0x00663D30
int ScriptCommand::HIGHLIGHTGUIELEMENT(int param_1, int param_2)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    b = 0;
    if (param_2 > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&b) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (gui != 0)
        gui->SetGuiHighlight((unsigned int)a, true, b);
    return 0;
}

// From src/Scripting/0x00663DA0_ScriptCommand_SETSTORYPLOT.cpp
// FUNCTION: 0x00663DA0
int ScriptCommand::SETSTORYPLOT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        PlotManager *pm = party->plotManager;
        Journal *j = g_clientExoApp->GetJournal();
        if (j != 0 && pm != 0)
        {
            j->SetStoryPlot(pm->GetPlotResRef(&s));
        }
    }
    return 0;
}

// From src/Scripting/0x00663E90_ScriptCommand_SETPLOTGIVER.cpp
// FUNCTION: 0x00663E90
int ScriptCommand::SETPLOTGIVER(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        o->SetPlotGiver(value != 0);
    }
    return 0;
}

// From src/Scripting/0x00663F00_ScriptCommand_CLOSEQUESTGROUP.cpp
// FUNCTION: 0x00663F00
int ScriptCommand::CLOSEQUESTGROUP(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    Journal *j = g_clientExoApp->GetJournal();
    if (j != 0)
    {
        if (j->IsInPlotGroups(&s))
            j->CompletePlotGroup(s, false);
        else
            j->CompletePlot(s, false);
    }
    return 0;
}

// From src/Scripting/0x00663FE0_ScriptCommand_REMOVEQUEST.cpp
// FUNCTION: 0x00663FE0
int ScriptCommand::REMOVEQUEST(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    Journal *j = g_clientExoApp->GetJournal();
    if (j != 0)
    {
        if (!j->IsInPlotGroups(&s))
            j->RemovePlot(s);
    }
    return 0;
}

// From src/Scripting/0x006640B0_ScriptCommand_GETPLOTSUMMARY.cpp
// FUNCTION: 0x006640B0
int ScriptCommand::GETPLOTSUMMARY(int commandId, int argumentCount)
{
    ECBase::ECString plotGuid;
    int flagId;
    if (!g_pVirtualMachine->StackPopString(&plotGuid))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&flagId))
        return Scripting::VMError::StackUnderflow;

    ECBase::ECString result;
    CCParty *party = g_clientExoApp->GetParty();
    if (party && party->plotManager)
    {
        result = *party->plotManager->GetFlagJournalText(&plotGuid, flagId).GetText();
    }

    static ECBase::ECString g_plotSummaryOpenTag(L"<summary>");
    static ECBase::ECString g_plotSummaryCloseTag(L"</summary>");

    unsigned int open = result.find(g_plotSummaryOpenTag, 0);
    unsigned int close = result.find(g_plotSummaryCloseTag, 0);
    if (open == (unsigned int)-1 || close == (unsigned int)-1)
    {
        if (!StackPushString(L""))
            return Scripting::VMError::StackOverflow;
        return 0;
    }
    else
    {
        open += g_plotSummaryOpenTag.size();
        result = result.CheckedSubstring(open, close - open);
        if (!StackPushString(result))
            return Scripting::VMError::StackOverflow;
        return 0;
    }
}

// From src/Scripting/0x00664350_ScriptCommand_SETSOUNDSET.cpp
// FUNCTION: 0x00664350
int ScriptCommand::SETSOUNDSET(int, int)
{
    int obj = -1;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetSoundSet(&s, 1);
    return 0;
}

// From src/Scripting/0x00664440_ScriptCommand_SETLOCNAME.cpp
// FUNCTION: 0x00664440
int ScriptCommand::SETLOCNAME(int, int)
{
    int objectId = 0xffffffff;
    int stringId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&stringId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    LocString s(stringId);
    obj->ForScript_SetLocName(s);
    return 0;
}

// From src/Scripting/0x00664520_ScriptCommand_SETCREATURERANK.cpp
// FUNCTION: 0x00664520
int ScriptCommand::SETCREATURERANK(int, int)
{
    int obj = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->rank.Set(rank);
    return 0;
}

// From src/Scripting/0x006645A0_ScriptCommand_GETCANDIEPERMANENTLY.cpp
// FUNCTION: 0x006645A0
int ScriptCommand::GETCANDIEPERMANENTLY(int, int)
{
    int id = 0xffffffff;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        value = (c->noPermanentDeath == 0);
        if (value == 1)
        {
            CCPlayer *p = g_clientExoApp->player;
            if (p != 0)
            {
                CCParty *party = p->party;
                if (party != 0)
                    value = (party->IsInPartyPool(id) == 0);
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00664640_ScriptCommand_GETCOMBATANTTYPE.cpp
// FUNCTION: 0x00664640
int ScriptCommand::GETCOMBATANTTYPE(int, int)
{
    int obj = 0xffffffff;
    int type = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        type = c->combatantType;
    return g_pVirtualMachine->StackPushInteger(type) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006646B0_ScriptCommand_GETVISUALEFFECTLOCATION.cpp
// FUNCTION: 0x006646B0
int ScriptCommand::GETVISUALEFFECTLOCATION(int, int)
{
    CScriptLocation *loc = new CScriptLocation();
    CGameEffect *arr;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&arr) == 0)
        return Scripting::VMError::StackUnderflow;
    if (arr != 0 && arr->effectType == 4)
    {
        unsigned id = arr->GetObject(0);
        __m128 pos;
        __m128 dir;
        if (g_clientExoApp->GetAreaById(id) != 0)
        {
            pos = *(__m128 *)arr->GetVector(0);
            dir = *(__m128 *)arr->GetVector(1);
        }
        else
        {
            CGameObject *o = g_clientExoApp->GetGameObjectById(id);
            if (o == 0)
                goto push;
            CCObject *d = o->AsObject();
            if (d == 0)
                goto push;
            pos = *(__m128 *)&d->position;
            dir = *(__m128 *)&d->orientation;
            id = d->areaId;
        }
        if (id != 0)
        {
            loc->area = id;
            *(__m128 *)&loc->orientation = dir;
            *(__m128 *)&loc->position = pos;
        }
    }
push:
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return Scripting::VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    if (loc != 0)
    {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x00664840_ScriptCommand_REQUESTTARGET.cpp
// FUNCTION: 0x00664840
int ScriptCommand::REQUESTTARGET(int, int argc)
{
    int a0;
    float a1;
    float a2;
    int a3;
    int a5;
    if (g_pVirtualMachine->StackPopInteger(&a0) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&a1) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&a2) == 0)
        return VMError::StackUnderflow;
    a3 = 0;
    if (g_pVirtualMachine->StackPopInteger(&a3) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&a5) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s;
    if (argc >= 5)
    {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return VMError::StackUnderflow;
    }
    int gm = g_clientExoApp->gameModeController->GetGameMode();
    if (gm == ScriptConst::GM_EXPLORE)
    {
        GameModeController *controller = g_clientExoApp->gameModeController;
        GameModeExplore *ex = static_cast<GameModeExplore *>(controller->modes[ScriptConst::GM_EXPLORE]);
        ex->BeginScriptTargeting(a0, a1, a2, a3, selfId, a5, s);
    }
    else if (gm == ScriptConst::GM_COMBAT)
    {
        GameMode **modes = g_clientExoApp->gameModeController->modes;
        GameModeExplore *ex = static_cast<GameModeExplore *>(modes[ScriptConst::GM_COMBAT]);
        ex->BeginScriptTargeting(a0, a1, a2, a3, selfId, a5, s);
    }
    return 0;
}

// From src/Scripting/0x00664A10_ScriptCommand_SETATMOSPHERE.cpp
// FUNCTION: 0x00664A10
int ScriptCommand::SETATMOSPHERE(int, int)
{
    int mode;
    float value;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *sb = g_clientExoApp->GetParty();
    CCArea *area = sb->GetControlledArea();
    if (area != 0)
    {
        AtmosphereConstants *atmosphere = &area->chunkManager_658->liveAtmosphere;
        switch (mode)
        {
        case 0:
            atmosphere->m28 = value;
            atmosphere->dirty = 1;
            return 0;
        case 1:
            atmosphere->m2c = value;
            atmosphere->dirty = 1;
            return 0;
        case 2:
            atmosphere->m30 = value;
            atmosphere->dirty = 1;
            return 0;
        case 3:
            atmosphere->m34 = value;
            atmosphere->dirty = 1;
            return 0;
        case 4:
            atmosphere->m38 = value;
            atmosphere->dirty = 1;
            return 0;
        case 5:
            atmosphere->m3c = value;
            atmosphere->dirty = 1;
            return 0;
        case 6:
            atmosphere->m40 = value;
            atmosphere->dirty = 1;
            return 0;
        case 7:
            atmosphere->m44 = value;
            atmosphere->dirty = 1;
            return 0;
        case 9:
            atmosphere->m48 = value;
            atmosphere->dirty = 1;
            return 0;
        case 10:
            atmosphere->m50 = value;
            atmosphere->dirty = 1;
            return 0;
        case 11:
            atmosphere->m68 = value;
            atmosphere->dirty = 1;
            return 0;
        case 12:
            atmosphere->m6c = value;
            atmosphere->dirty = 1;
            return 0;
        case 13:
            atmosphere->m70 = value;
            atmosphere->dirty = 1;
            return 0;
        case 14:
            atmosphere->m54 = value;
            atmosphere->dirty = 1;
            return 0;
        case 15:
            atmosphere->m58 = value;
            atmosphere->dirty = 1;
            return 0;
        case 16:
            atmosphere->m5c = value;
            atmosphere->dirty = 1;
            return 0;
        case 17:
            atmosphere->m60 = value;
            atmosphere->dirty = 1;
            return 0;
        case 18:
            atmosphere->m64 = value;
            atmosphere->dirty = 1;
            return 0;
        case 22:
            atmosphere->m4c = value;
            atmosphere->dirty = 1;
            return 0;
        case 24:
            atmosphere->m0c = value;
            atmosphere->dirty = 1;
            return 0;
        case 25:
            atmosphere->m10 = value;
            atmosphere->dirty = 1;
            return 0;
        case 26:
            atmosphere->m14 = value;
            atmosphere->dirty = 1;
            return 0;
        case 27:
            atmosphere->m74 = value;
            atmosphere->dirty = 1;
            return 0;
        case 28:
            atmosphere->m78 = value;
            atmosphere->dirty = 1;
            return 0;
        case 29:
            atmosphere->m7c = value;
            atmosphere->dirty = 1;
            _ReadWriteBarrier();
            return 0;
        default:
            return Scripting::VMError::InvalidOpCode;
        }
    }
    _ReadWriteBarrier();
    return 0;
}

// From src/Scripting/0x00664D60_ScriptCommand_SETATMOSPHERE_RGB.cpp
// FUNCTION: 0x00664D60
int ScriptCommand::SETATMOSPHERE_RGB(int, int)
{
    int type;
    Vector3 color;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&color.x) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&color.y) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&color.z) == 0)
        return Scripting::VMError::StackUnderflow;
    CCArea *area = g_clientExoApp->GetParty()->GetControlledArea();
    if (area != 0)
    {
        AtmosphereConstants *atmo = &area->chunkManager_658->liveAtmosphere;
        switch (type)
        {
        case 0x14:
            atmo->m28 = color.x;
            atmo->m2c = color.y;
            atmo->m30 = color.z;
            break;
        case 0x15:
            atmo->m68 = color.x;
            atmo->m6c = color.y;
            atmo->m70 = color.z;
            break;
        case 0x17:
            atmo->m00 = color.x;
            atmo->m04 = color.y;
            atmo->m08 = color.z;
            break;
        default:
            return Scripting::VMError::InvalidOpCode;
        }
        *(volatile int *)&atmo->dirty = 1;
    }
    return 0;
}

// From src/Scripting/0x00664E80_ScriptCommand_RESETATMOSPHERE.cpp
// FUNCTION: 0x00664E80
int ScriptCommand::RESETATMOSPHERE(int, int)
{
    CCParty *party = g_clientExoApp->GetParty();
    CCArea *area = party->GetControlledArea();
    if (area != 0)
    {
        area->chunkManager_658->ResetAtmosphere();
    }
    return 0;
}

// From src/Scripting/0x00664EB0_ScriptCommand_SETWORLDMAPGUISTATUS.cpp
// FUNCTION: 0x00664EB0
int ScriptCommand::SETWORLDMAPGUISTATUS(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    WorldMap *wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapGuiStatus(value);
    return 0;
}

// From src/Scripting/0x00664EF0_ScriptCommand_SETWORLDMAPPLAYERLOCATION.cpp
// FUNCTION: 0x00664EF0
int ScriptCommand::SETWORLDMAPPLAYERLOCATION(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject((int *)(unsigned int *)&b) == 0)
        return Scripting::VMError::StackUnderflow;
    MapObject *m = (MapObject *)g_clientExoApp->GetMapObjectById(a);
    if (m != 0)
        m->SetPlayerLocationByPinId(b);
    return 0;
}

// From src/Scripting/0x00664F50_ScriptCommand_SETWORLDMAPPRIMARY.cpp
// FUNCTION: 0x00664F50
int ScriptCommand::SETWORLDMAPPRIMARY(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    WorldMap *wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
        wm->ForScript_SetWorldMapPrimary(obj);
    return 0;
}

// From src/Scripting/0x00664F90_ScriptCommand_SETWORLDMAPSECONDARY.cpp
// FUNCTION: 0x00664F90
int ScriptCommand::SETWORLDMAPSECONDARY(int, int)
{
    void *obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    WorldMap *worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap != 0)
    {
        worldMap->ForScript_SetWorldMapSecondary((int)obj);
    }
    return 0;
}

// From src/Scripting/0x00664FD0_ScriptCommand_OPENPRIMARYWORLDMAP.cpp
// FUNCTION: 0x00664FD0
int ScriptCommand::OPENPRIMARYWORLDMAP(int, int)
{
    WorldMap *w = g_clientExoApp->GetWorldMap();
    if (w != 0)
    {
        w->ForScript_OpenPrimaryWorldMap();
    }
    return 0;
}

// From src/Scripting/0x00664FF0_ScriptCommand_CLOSEPRIMARYWORLDMAP.cpp
// FUNCTION: 0x00664FF0
int ScriptCommand::CLOSEPRIMARYWORLDMAP(int, int)
{
    WorldMap *wm = g_clientExoApp->GetWorldMap();
    if (wm != 0)
    {
        wm->ForScript_ClosePrimaryWorldMap();
    }
    return 0;
}

// From src/Scripting/0x00665010_ScriptCommand_OPENFADEMAP.cpp
// FUNCTION: 0x00665010
int ScriptCommand::OPENFADEMAP(int, int)
{
    WorldMap *map = g_clientExoApp->GetWorldMap();
    if (map != 0)
    {
        map->ForScript_OpenFadeMap();
    }
    return 0;
}

// From src/Scripting/0x00665030_ScriptCommand_REVEALCURRENTMAP.cpp
// FUNCTION: 0x00665030
int ScriptCommand::REVEALCURRENTMAP(int, int)
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        ExploredAreaMap *map = area->exploredMap;
        if (map != 0)
            map->SetAllExplored(1);
    }
    return 0;
}

// From src/Scripting/0x00665060_ScriptCommand_WORLDMAPSTARTTRAVELLING.cpp
// FUNCTION: 0x00665060
int ScriptCommand::WORLDMAPSTARTTRAVELLING(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int obj;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    obj = -1;
    if (argc > 2 && g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    void *startPin = g_clientExoApp->GetMapLocationById(obj);
    WorldMap *map = g_clientExoApp->GetWorldMap();
    if (map != 0)
        map->StartTravelling(a, b, startPin);
    return 0;
}

// From
// src/Scripting/0x006651A0_ScriptCommand_WORLDMAPCOMPLETERANDOMENCOUNTER.cpp
// FUNCTION: 0x006651A0
int ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER(int, int)
{
    WorldMap *map = g_clientExoApp->GetWorldMap();
    if (map != 0)
    {
        map->ForScript_WorldMapCompleteRandomEncounter();
    }
    return 0;
}

// From src/Scripting/0x006651C0_ScriptCommand_SETWORLDMAPLOCATIONLOCNAME.cpp
// FUNCTION: 0x006651C0
int ScriptCommand::SETWORLDMAPLOCATIONLOCNAME(int, int)
{
    int objId;
    unsigned int locId;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&locId) == 0)
        return Scripting::VMError::StackUnderflow;
    MapLocation *loc = (MapLocation *)g_clientExoApp->GetMapLocationById(objId);
    if (loc != 0)
    {
        LocString name(locId);
        loc->SetLocName(&name);
    }
    return 0;
}

// From src/Scripting/0x00665290_ScriptCommand_ADDITEMPROPERTY.cpp
// FUNCTION: 0x00665290
int ScriptCommand::ADDITEMPROPERTY(int, int)
{
    int obj = -1;
    int b = 0;
    int c = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = (CCItem *)g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0 && b > 0 && c > 0)
    {
        unsigned int wearer = item->wearerId;
        CCCreature *cr = (CCCreature *)g_clientExoApp->GetCreatureById(wearer);
        if (cr != 0)
        {
            cr->ForScript_AddItemProperty(item, b, c);
            return 0;
        }
        item->AddProperty(b, c, -1, -1);
    }
    return 0;
}

// From src/Scripting/0x00665370_ScriptCommand_REMOVEITEMPROPERTY.cpp
// FUNCTION: 0x00665370
int ScriptCommand::REMOVEITEMPROPERTY(int, int)
{
    int objectId = 0xffffffff;
    int propertyId = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&propertyId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(objectId);
    if (item != 0)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0)
        {
            creature->ForScript_RemoveItemProperty(item, propertyId);
            return 0;
        }
        item->RemoveProperty(propertyId);
    }
    return 0;
}

// From src/Scripting/0x00665410_ScriptCommand_GETITEMEQUIPSLOT.cpp
// FUNCTION: 0x00665410
int ScriptCommand::GETITEMEQUIPSLOT(int, int)
{
    int slot = 0xff;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0 && item->wearerId != 0xffffffff)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0)
        {
            slot = ((ItemLocation *)creature->equipment.Get())->FindItemLocationOrInvalid(item).slot;
        }
    }
    return g_pVirtualMachine->StackPushInteger(slot) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006654B0_ScriptCommand_SETITEMIRREMOVABLE.cpp
// FUNCTION: 0x006654B0
int ScriptCommand::SETITEMIRREMOVABLE(int, int)
{
    int objectId;
    int value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = (CCItem *)g_clientExoApp->GetItemById(objectId);
    if (item != 0)
        item->SetIrremovable(value != 0);
    return 0;
}

// From src/Scripting/0x00665510_ScriptCommand_SETITEMINDESTRUCTIBLE.cpp
// FUNCTION: 0x00665510
int ScriptCommand::SETITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    int flag;
    // flag is an int slot read back as bool at the call
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    CCItem *item = (CCItem *)g_clientExoApp->GetItemById(obj);
    if (item != 0)
        item->SetIndestructible(flag);
    return 0;
}

// From src/Scripting/0x00665570_ScriptCommand_GETITEMPROPERTYPOWER.cpp
// FUNCTION: 0x00665570
int ScriptCommand::GETITEMPROPERTYPOWER(int, int)
{
    int local_10 = 0;
    int local_c = -1;
    int local_4;
    int local_8;
    CCItem *item;

    if (g_pVirtualMachine->StackPopObject(&local_4) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_c) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
        return Scripting::VMError::StackUnderflow;
    local_8 = 0;
    item = g_clientExoApp->GetItemById(local_4);
    if (item != 0)
        item->SumPropertyPower(local_c, &local_8, local_10 != 0);
    if (g_pVirtualMachine->StackPushInteger(local_8) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From
// src/Scripting/0x00665630_ScriptCommand_SETCREATURES_TIME_BEFORE_DECAY.cpp
// FUNCTION: 0x00665630
int ScriptCommand::SETCREATURES_TIME_BEFORE_DECAY(int param, int)
{
    int value = 0;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (param == 0x2be)
        g_timeBeforeDecay = value;
    return 0;
}

// From src/Scripting/0x00665670_ScriptCommand_GETITEMSTAT.cpp
// FUNCTION: 0x00665670
int ScriptCommand::GETITEMSTAT(int, int)
{
    int id = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int stat = 0;
    if (g_pVirtualMachine->StackPopInteger(&stat) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    float result = 0.0f;
    if (item != 0)
        result = item->GetStat(stat);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00665710_ScriptCommand_CANUSEITEM.cpp
// FUNCTION: 0x00665710
int ScriptCommand::CANUSEITEM(int, int)
{
    int a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(a);
    CCItem *item = g_clientExoApp->GetItemById(b);
    int value = 0;
    if (creature != 0 && item != 0)
        value = creature->ForScript_CanUseItem(item) != 0;
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006657B0_ScriptCommand_ISPACKAGELOADED.cpp
// FUNCTION: 0x006657B0
int ScriptCommand::ISPACKAGELOADED(int, int)
{
    ECBase::ECString name;
    int loaded = 0;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CClientExoApp *app = g_clientExoApp;
    if (app != 0)
    {
        ModuleResourceManager *mgr = app->moduleResourceManager;
        if (mgr != 0)
            loaded = mgr->IsPackageLoaded(&name);
    }
    if (g_pVirtualMachine->StackPushInteger(loaded) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00665890_ScriptCommand_SETCHEATUSEDFLAG.cpp
// FUNCTION: 0x00665890
int ScriptCommand::SETCHEATUSEDFLAG(int, int)
{
    SaveGame *s = g_clientExoApp->saveGame;
    if (s != 0)
    {
        SaveGame::ForScript_SetCheatUsedFlag(s);
    }
    return 0;
}

// From src/Scripting/0x006658B0_ScriptCommand_SHOWALLCODEXENTRIES.cpp
// FUNCTION: 0x006658B0
int ScriptCommand::SHOWALLCODEXENTRIES(int, int)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
    {
        party->plotManager->ShowAllCodexEntries();
    }
    return 0;
}

// From src/Scripting/0x006658E0_ScriptCommand_SETPLOTACTIONSET.cpp
// FUNCTION: 0x006658E0
int ScriptCommand::SETPLOTACTIONSET(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        module->armyControl->ForScript_SetPlotActionSet(value);
    return 0;
}

// From src/Scripting/0x00665930_ScriptCommand_SETPLOTACTIONSENABLED.cpp
// FUNCTION: 0x00665930
int ScriptCommand::SETPLOTACTIONSENABLED(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        module->armyControl->ForScript_SetPlotActionsEnabled(value != 0);
    return 0;
}

// From src/Scripting/0x00665980_ScriptCommand_SETPLOTACTIONSTATE.cpp
// FUNCTION: 0x00665980
int ScriptCommand::SETPLOTACTIONSTATE(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCModule *m = g_clientExoApp->GetModule();
    if (m->armyControl != 0)
        m->armyControl->ForScript_SetPlotActionState(a, b);
    return 0;
}

// From src/Scripting/0x006659E0_ScriptCommand_GETPLOTACTIONSTATE.cpp
// FUNCTION: 0x006659E0
int ScriptCommand::GETPLOTACTIONSTATE(int, int)
{
    unsigned int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger((int *)&id) == 0)
        return -639;
    CCModule *module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        result = module->armyControl->ForScript_GetPlotActionState(id);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}

// From src/Scripting/0x00665A50_ScriptCommand_SETPLOTACTIONCOUNT.cpp
// FUNCTION: 0x00665A50
int ScriptCommand::SETPLOTACTIONCOUNT(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCModule *m = g_clientExoApp->GetModule();
    if (m->armyControl != 0)
    {
        m->armyControl->ForScript_SetPlotActionCount(a, b);
    }
    return 0;
}

// FUNCTION: 0x00665AB0
int ScriptCommand::GETPLOTACTIONCOUNT(int, int)
{
    int value = 0;
    unsigned int id;
    if (g_pVirtualMachine->StackPopInteger((int *)&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    ArmyControl *army = module->armyControl;
    if (army != 0)
        value = army->ForScript_GetPlotActionCount(id);
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x00665B20
int ScriptCommand::SETPLOTACTIONCOOLDOWN(int, int argc)
{
    int id;
    float cooldown;
    int a;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    cooldown = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&cooldown) == 0)
        return Scripting::VMError::StackUnderflow;
    a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString s;
    if (argc >= 5)
    {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    ArmyControl *backend = g_clientExoApp->GetModule()->armyControl;
    if (backend != 0)
    {
        backend->ForScript_SetPlotActionCooldown(id, cooldown, a, selfId, c, s);
    }
    return 0;
}

// From src/Scripting/0x00665C80_ScriptCommand_SETCANCHANGEEQUIPMENT.cpp
// FUNCTION: 0x00665C80
int ScriptCommand::SETCANCHANGEEQUIPMENT(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->canChangeEquipment.Set(flag != 0);
    return 0;
}

// From src/Scripting/0x00665CF0_ScriptCommand_STOREPARTYINVENTORY.cpp
// FUNCTION: 0x00665CF0
int ScriptCommand::STOREPARTYINVENTORY(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(obj);
    if (party != 0 && placeable != 0)
        party->ForScript_StorePartyInventory(placeable);
    return 0;
}

// From src/Scripting/0x00665D50_ScriptCommand_STOREFOLLOWERINVENTORY.cpp
// FUNCTION: 0x00665D50
int ScriptCommand::STOREFOLLOWERINVENTORY(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *creature = g_clientExoApp->GetCreatureById(a);
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(b);
    if (party != 0 && creature != 0 && placeable != 0)
    {
        party->ForScript_StoreFollowerInventory(creature, placeable);
    }
    return 0;
}

// From src/Scripting/0x00665DF0_ScriptCommand_RESTOREPARTYINVENTORY.cpp
// FUNCTION: 0x00665DF0
int ScriptCommand::RESTOREPARTYINVENTORY(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(obj);
    if (party != 0 && placeable != 0)
        party->ForScript_RestorePartyInventory(placeable);
    return 0;
}

// From src/Scripting/0x00665E50_ScriptCommand_RESTOREFOLLOWERINVENTORY.cpp
// FUNCTION: 0x00665E50
int ScriptCommand::RESTOREFOLLOWERINVENTORY(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *creature = g_clientExoApp->GetCreatureById(a);
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(b);
    if (party != 0 && creature != 0 && placeable != 0)
    {
        party->ForScript_RestoreFollowerInventory(creature, placeable);
    }
    return 0;
}

// From src/Scripting/0x00665EF0_ScriptCommand_MOVEITEM.cpp
// FUNCTION: 0x00665EF0
int ScriptCommand::MOVEITEM(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    int c = 0;
    if (g_pVirtualMachine->StackPopObject(&c) == 0)
        return Scripting::VMError::StackUnderflow;
    void *p1 = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor *p2 = (ItemPossessor *)g_clientExoApp->GetItemPossessorById(b);
    void *item = g_clientExoApp->GetItemById(c);
    if (item != 0 && p1 != 0 && p2 != 0)
    {
        InventoryFlagsGuard flags(0x10);
        p2->MoveItemIn(item);
    }
    return 0;
}

// From src/Scripting/0x00666020_ScriptCommand_MOVEALLITEMS.cpp
// FUNCTION: 0x00666020
int ScriptCommand::MOVEALLITEMS(int, int)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    ItemPossessor *p = g_clientExoApp->GetItemPossessorById(a);
    ItemPossessor *q = g_clientExoApp->GetItemPossessorById(b);
    if (p != 0 && q != 0)
    {
        q->MoveAllItemsIn(a);
    }
    return 0;
}

// From src/Scripting/0x006660C0_ScriptCommand_REMOVEITEMSBYTAG.cpp
// FUNCTION: 0x006660C0
int ScriptCommand::REMOVEITEMSBYTAG(int, int argc)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int count;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    count = -1;
    if (argc >= 3)
    {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    ItemPossessor *p = (ItemPossessor *)g_clientExoApp->GetItemPossessorById(objId);
    if (p != 0)
    {
        ItemMove move = p->TakeItemsByTag(&tag, count);
        move.DestroyDisplacedItems();
    }
    return 0;
}

// From src/Scripting/0x00666210_ScriptCommand_COUNTITEMSBYTAG.cpp
// FUNCTION: 0x00666210
int ScriptCommand::COUNTITEMSBYTAG(int, int)
{
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString tag;
    value = 0;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    ItemPossessor *p = g_clientExoApp->GetItemPossessorById(id);
    if (p != 0)
        value = p->CountItemsByTag(&tag);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00666300_ScriptCommand_GETAUTOLEVELFOLLOWERS.cpp
// FUNCTION: 0x00666300
int ScriptCommand::GETAUTOLEVELFOLLOWERS(int, int)
{
    unsigned char b = g_clientExoApp->GetParty()->autoLevelDefault.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666340_ScriptCommand_GETSHOWSPECIALMOVEFLOATIES.cpp
// FUNCTION: 0x00666340
int ScriptCommand::GETSHOWSPECIALMOVEFLOATIES(int, int)
{
    unsigned char b = g_ClientOptions->attrF8.Get();
    int r = g_pVirtualMachine->StackPushInteger((int)b);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666380_ScriptCommand_INITHEARTBEAT.cpp
// FUNCTION: 0x00666380
int ScriptCommand::INITHEARTBEAT(int, int)
{
    int obj;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
    float interval = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&interval) == 0)
        return Scripting::VMError::StackUnderflow;
    if (creature != 0)
        creature->ForScript_InitHeartbeat(interval);
    return 0;
}

// From src/Scripting/0x00666400_ScriptCommand_ENDHEARTBEAT.cpp
// FUNCTION: 0x00666400
int ScriptCommand::ENDHEARTBEAT(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_EndHeartbeat();
    return 0;
}

// From src/Scripting/0x00666450_ScriptCommand_GETISHUMANOID.cpp
// FUNCTION: 0x00666450
int ScriptCommand::GETISHUMANOID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    bool bl = false;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj)
    {
        if (obj->GetCreature())
        {
            CCCreature *sb = obj->GetCreature();
            if (sb->ForScript_IsHumanoid())
                bl = true;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(bl);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006664D0_ScriptCommand_SCALEEQUIPPEDITEMS.cpp
// FUNCTION: 0x006664D0
int ScriptCommand::SCALEEQUIPPEDITEMS(int, int)
{
    int level = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (obj->GetCreature() != 0)
            obj->GetCreature()->ForScript_ScaleEquippedItems(level);
    }
    return 0;
}

// From src/Scripting/0x00666550_ScriptCommand_ISMOVING.cpp
// FUNCTION: 0x00666550
int ScriptCommand::ISMOVING(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int moving = 0;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        moving = c->movementController.state != 0;
    return g_pVirtualMachine->StackPushInteger(moving) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006665C0_ScriptCommand_SHOWASALLYONMAP.cpp
// FUNCTION: 0x006665C0
int ScriptCommand::SHOWASALLYONMAP(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (c != 0)
        c->showAsAllyOnMap.Set(flag != 0);
    return 0;
}

// From src/Scripting/0x00666650_ScriptCommand_GETFOLLOWERWOULDBELOCATION.cpp

// FUNCTION: 0x00666650
int ScriptCommand::GETFOLLOWERWOULDBELOCATION(int, int)
{
    int followerId = -1;
    if (g_pVirtualMachine->StackPopObject(&followerId) == 0)
        return Scripting::VMError::StackUnderflow;

    Math::Vector4f position(0.0f, 0.0f, 0.0f);
    bool found = g_clientExoApp->GetParty()->GetFollowerFormationPositionForControlled(followerId, &position.x);
    CScriptLocation *location = new CScriptLocation;
    if (found)
    {
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        location->area = creature->areaId;
        location->position.simd = position.v;
        location->orientation.simd = creature->orientation.v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, location) == 0)
        return Scripting::VMError::StackOverflow;

    delete location;
    return 0;
}

// From src/Scripting/0x00666790_ScriptCommand_SETCAMERAZOOM.cpp
// FUNCTION: 0x00666790
int ScriptCommand::SETCAMERAZOOM(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    CameraControllerExplore *cam = g_clientExoApp->gameModeController->cameraController;
    if (cam != 0)
    {
        if (v > 0.0f)
        {
            if (v < 1.0f)
            {
                cam->scriptZoomTarget = (volatile float &)v * 2.0 - 1.0;
                return 0;
            }
            v = 1.0f;
        }
        else
        {
            v = 0.0f;
        }
        cam->scriptZoomTarget = (v + v) - 1.0;
    }
    return 0;
}

// From src/Scripting/0x00666810_ScriptCommand_GETACHIEVEMENTCOUNT.cpp
// FUNCTION: 0x00666810
int ScriptCommand::GETACHIEVEMENTCOUNT(int, int)
{
    int index;
    int result = -1;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures::Achievement achievement = EclipseGame::Get()->GetOnlineFeatures()->GetAchievement(index);
        result = achievement.currentCount;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006668D0_ScriptCommand_GETROAMLOCATION.cpp
// FUNCTION: 0x006668D0
int ScriptCommand::GETROAMLOCATION(int, int)
{
    int id;
    CScriptLocation *loc = new CScriptLocation();
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = (g_clientExoApp->GetCreatureById(id));
    if (c != 0)
    {
        Math::Vector4f v;
        loc->area = c->areaId;
        v.x = c->roamCenter.x;
        v.y = c->roamCenter.y;
        v.z = c->roamCenter.z;
        *(__m128 *)&loc->position = *(__m128 *)&v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        *(__m128 *)&loc->orientation = *(__m128 *)&v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (void *)(int)loc) == 0)
        return Scripting::VMError::StackOverflow;
    if (loc != 0)
    {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x00666A10_ScriptCommand_SETROAMLOCATION.cpp
// FUNCTION: 0x00666A10
int ScriptCommand::SETROAMLOCATION(int, int)
{
    int objectId;
    CScriptLocation *data;
    Math::Vector4f v;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&data) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
    {
        v.x = data->position.x;
        v.y = data->position.y;
        v.z = data->position.z;
        *(__m128 *)&creature->roamCenter = *(__m128 *)&v;
    }
    if (data != 0)
    {
        delete data;
    }
    return 0;
}

// From src/Scripting/0x00666AB0_ScriptCommand_SETROAMRADIUS.cpp
// FUNCTION: 0x00666AB0
int ScriptCommand::SETROAMRADIUS(int, int)
{
    int id;
    float radius;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&radius) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->roamDistance = radius;
    return 0;
}

// From src/Scripting/0x00666B10_ScriptCommand_GETGAMEPLOTASSIST.cpp
// FUNCTION: 0x00666B10
int ScriptCommand::GETGAMEPLOTASSIST(int, int)
{
    int v = g_ClientOptions->attrA8.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666B40_ScriptCommand_GETTIMEPLAYEDSECOND.cpp
// FUNCTION: 0x00666B40
int ScriptCommand::GETTIMEPLAYEDSECOND(int, int)
{
    int t = -1;
    if (g_clientExoApp != 0)
    {
        CCPlayer *p = g_clientExoApp->player;
        if (p != 0)
            t = p->ForScript_GetPlayTime();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666B80_ScriptCommand_BUYDOWNLOAD.cpp
// FUNCTION: 0x00666B80
int ScriptCommand::BUYDOWNLOAD(int, int)
{
    ECBase::ECString s;
    unsigned value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (s.size() != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *g = EclipseGame::Get();
            OnlineFeatures *f = g->GetOnlineFeatures();
            PRCGUIShared *target = f->prcGuiShared;
            if (target)
            {
                BuyDownloadMessage m;
                m.name = s;
                Messages::Send(&m, target);
                value = 1;
            }
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00666CB0_ScriptCommand_OPENJOURNALPRCTAB.cpp
// FUNCTION: 0x00666CB0
int ScriptCommand::OPENJOURNALPRCTAB(int, int count)
{
    ECBase::ECString text;
    if (0 < count)
    {
        if (g_pVirtualMachine->StackPopString(&text) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::GoToJournalPRCTabMessage msg;
    msg.name = text;
    void *gui = g_clientExoApp->guiSystem;
    Messages::Send(&msg, (Messages::MessageReceiver *)gui);
    return 0;
}

// From src/Scripting/0x00666DA0_ScriptCommand_LOGSTORYEVENT.cpp
// FUNCTION: 0x00666DA0
int ScriptCommand::LOGSTORYEVENT(int, int)
{
    int v = 0;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    if (v > 0)
    {
        if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0)
        {
            ECBase::ECString s(L"");
            SaveGame *sg = g_clientExoApp->saveGame;
            sg->ForScript_LogStoryEvent(v, &s);
        }
    }
    return 0;
}

// FUNCTION: 0x00666E70
void ByteArray::Resize(unsigned int size)
{
    unsigned char *dst;
    if (size > 0)
    {
        dst = new unsigned char[size]();
        unsigned int i;
        unsigned int n = count;
        if (size < n)
        {
            n = size;
        }
        i = 0;
        while (i < n)
        {
            dst[i] = static_cast<unsigned char *>(data)[i];
            ++i;
        }
        ::operator delete(data);
        data = dst;
        count = size;
    }
    else
    {
        Core::PointerArray::Free();
    }
}

// FUNCTION: 0x00666EE0 ECBase::ECDynArray<Command *>::At

using ECBase::ECString;

static __forceinline void DescribeName(ECString *out, CGameObject *object)
{
    if (object->AsObject())
    {
        *out = object->AsObject()->tagText;
    }
    else if (object->objectType == 4)
    {
        *out = reinterpret_cast<CCArea *>(object->AsArea())->tag;
    }
    else if (object->objectType == 3)
    {
        *out = reinterpret_cast<CCModule *>(object->AsModule())->tag;
    }
}

static __forceinline Vector3f GetPosition(const CScriptLocation &location)
{
    return location.position;
}

static __forceinline const float &Component(const Vector3f &position, unsigned index)
{
    return position.simd.m128_f32[index];
}

static __forceinline int EventType(const CScriptEvent &source)
{
    return source.type;
}

static __forceinline unsigned Creator(const CScriptEvent &source)
{
    return source.creator;
}

static __forceinline int AreaId(const CScriptLocation &source)
{
    return source.area;
}

static __forceinline CDataArrays *Parameters(const Command &source)
{
    return source.data;
}

static __forceinline int EffectType(const CGameEffect &source)
{
    return source.effectType;
}

static __forceinline int Duration(const CGameEffect &source)
{
    return source.duration;
}

struct IntArrayView : ECBase::ECDynArray<int>
{
    __forceinline int &AtChecked(unsigned int n)
    {
        if (n < InlineSize())
        {
            if (!(n < InlineSize()))
                _invalid_parameter_noinfo();
            return *(this->_Myfirst + n);
        }
        return ECBase::ECDynArray<int>::s_default;
    }
};

struct FloatArrayView : ECBase::ECDynArray<float>
{
    __forceinline float &AtChecked(unsigned int n)
    {
        if (n < InlineSize())
        {
            if (!(n < InlineSize()))
                _invalid_parameter_noinfo();
            return *(this->_Myfirst + n);
        }
        return ECBase::ECDynArray<float>::s_default;
    }
};

struct StringArrayView : ECBase::ECDynArray<ECString>
{
    __forceinline ECString &AtChecked(unsigned int n)
    {
        if (n < InlineSize())
        {
            if (!(n < InlineSize()))
                _invalid_parameter_noinfo();
            return *(this->_Myfirst + n);
        }
        return ECBase::ECDynArray<ECString>::s_default;
    }
};

struct UintArrayView : ECBase::ECDynArray<unsigned>
{
    __forceinline unsigned &AtChecked(unsigned int n)
    {
        if (n < InlineSize())
        {
            if (!(n < InlineSize()))
                _invalid_parameter_noinfo();
            return *(this->_Myfirst + n);
        }
        return ECBase::ECDynArray<unsigned>::s_default;
    }
    __forceinline const unsigned &AtEffect(unsigned int n)
    {
        if (n < InlineSize())
        {
            if (!(n < InlineSize()))
                _invalid_parameter_noinfo();
            return *(this->_Myfirst + n);
        }
        if (n < InlineSize())
            _invalid_parameter_noinfo();
        return ECBase::ECDynArray<unsigned>::s_default;
    }
};

static __forceinline int &DescribeIntElem(ECBase::ECDynArray<int> &a, unsigned int n)
{
    return static_cast<IntArrayView &>(a).AtChecked(n);
}

static __forceinline float &DescribeFloatElem(ECBase::ECDynArray<float> &a, unsigned int n)
{
    return static_cast<FloatArrayView &>(a).AtChecked(n);
}

static __forceinline ECString &DescribeStringElem(ECBase::ECDynArray<ECString> &a, unsigned int n)
{
    return static_cast<StringArrayView &>(a).AtChecked(n);
}

static __forceinline unsigned &DescribeUintElem(ECBase::ECDynArray<unsigned> &a, unsigned int n)
{
    return static_cast<UintArrayView &>(a).AtChecked(n);
}

static __forceinline const unsigned &EffectObjectId(ECBase::ECDynArray<unsigned> &objects, unsigned index)
{
    return static_cast<UintArrayView &>(objects).AtEffect(index);
}

static __forceinline void DescribeNumericFields(ECBase::ECDynArray<int> *fields, const wchar_t *labelFormat,
                                                const wchar_t *valueFormat, int *count, void **labels, void **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, labelFormat, index);
        ECString::Format(value, valueFormat, DescribeIntElem(*fields, index));
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}

static __forceinline void DescribeNumericFields(ECBase::ECDynArray<float> *fields, const wchar_t *labelFormat,
                                                const wchar_t *valueFormat, int *count, void **labels, void **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, labelFormat, index);
        ECString::Format(value, valueFormat, DescribeFloatElem(*fields, index));
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}

static __forceinline void DescribeStringFields(ECBase::ECDynArray<ECString> *fields, int *count, void **labels,
                                               void **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, L"String %d", index);
        *value = DescribeStringElem(*fields, index);
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}

// FUNCTION: 0x00666F10
void CVirtualMachineCommands::DescribeGameDefinedStructure(int type, void *structure, int *status, void **outLabel,
                                                           void **outValue)
{
    ECString *label;
    ECString *value;
    unsigned i;
    if (!structure)
    {
        *status = 0;
        return;
    }
    if (type == 0)
    {
        CScriptEvent *data = static_cast<CScriptEvent *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Event Type");
        ECString::Format(value, L"%d", EventType(*data));
        *outLabel = label;
        *outValue = value;
        label = new ECString;
        value = new ECString;
        CGameObject *creator = g_clientExoApp->GetGameObjectById(Creator(*data));
        if (creator)
            DescribeName(value, creator);
        else
            value->Assign(L"OBJECT_INVALID");
        ECString::Format(label, L"Creator");
        outLabel[1] = label;
        outValue[1] = value;
        *status = 2;
        for (i = 0; i < data->integers->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"Integer %d", i);
            ECString::Format(value, L"%d", data->GetInteger(i));
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
        for (i = 0; i < data->floats->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"Float %d", i);
            ECString::Format(value, L"%f", (double)data->GetFloat(i));
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
        for (i = 0; i < data->strings->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"String %d", i);
            *value = *data->GetString(i);
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
        for (i = 0; i < data->objects->size(); ++i)
        {
            label = new ECString;
            value = new ECString;
            ECString::Format(label, L"Object %d", i);
            CClientExoApp *app = g_clientExoApp;
            unsigned objectId = data->GetObject(i);
            CGameObject *object = app->GetGameObjectById(objectId);
            if (object)
                DescribeName(value, object);
            else
                *value = "OBJECT_INVALID";
            outLabel[*status] = label;
            outValue[*status] = value;
            ++*status;
        }
    }
    else if (type == 1)
    {
        CScriptLocation *location = static_cast<CScriptLocation *>(structure);
        *status = 2;
        value = new ECString;
        label = new ECString;
        ECString::Format(label, L"Area");
        CCArea *area = g_clientExoApp->GetAreaById(AreaId(*location));
        if (area)
            *value = *area->areaName.GetText();
        else
            ECString::Format(value, L"OBJECT_INVALID");
        *outLabel = label;
        *outValue = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Position");
        ECString::Format(value, L"{%f,%f,%f}", Component(GetPosition(*location), 0),
                         Component(GetPosition(*location), 1), Component(GetPosition(*location), 2));
        outLabel[1] = label;
        outValue[1] = value;
    }
    else if (type == 2)
    {
        Command *command = static_cast<Command *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Command Id");
        ECString::Format(value, L"%d", static_cast<unsigned>(command->type));
        *outLabel = label;
        *outValue = value;
        *status = 1;
        if (Parameters(*command) && Parameters(*command)->integers)
            DescribeNumericFields(Parameters(*command)->integers, L"Integer %d", L"%d", status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->floats)
            DescribeNumericFields(Parameters(*command)->floats, L"Float %d", L"%f", status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->flags)
            DescribeNumericFields(Parameters(*command)->flags, L"Bool %d", L"%d", status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->strings)
            DescribeStringFields(Parameters(*command)->strings, status, outLabel, outValue);
        if (Parameters(*command) && Parameters(*command)->objects)
        {
            ECBase::ECDynArray<unsigned> *array = Parameters(*command)->objects;
            for (i = 0; i < array->size(); ++i)
            {
                label = new ECString;
                value = new ECString;
                ECString::Format(label, L"Object %d", i);
                CGameObject *object = g_clientExoApp->GetGameObjectById(DescribeUintElem(*array, i));
                if (object)
                    DescribeName(value, object);
                else
                    *value = "OBJECT_INVALID";
                outLabel[*status] = label;
                outValue[*status] = value;
                ++*status;
            }
        }
    }
    else if (type == 3)
    {
        CGameEffect *data = static_cast<CGameEffect *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Type");
        ECString::Format(value, L"%d", EffectType(*data));
        *outLabel = label;
        *outValue = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Duration Type");
        int durationType = data->durationType;
        switch (durationType)
        {
        case 1:
            ECString::Format(value, L"DURATION_TYPE_INSTANT");
            break;
        case 2:
            ECString::Format(value, L"DURATION_TYPE_TEMPORARY");
            break;
        case 3:
            ECString::Format(value, L"DURATION_TYPE_PERMANENT");
            break;
        case 4:
            ECString::Format(value, L"DURATION_TYPE_EQUIPPED");
            break;
        case 5:
            ECString::Format(value, L"DURATION_TYPE_INNATE");
            break;
        default:
            ECString::Format(value, L"%d", durationType);
            break;
        }
        outLabel[1] = label;
        outValue[1] = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Subtype");
        ECString::Format(value, L"SUBTYPE_INVALID");
        outLabel[2] = label;
        outValue[2] = value;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Duration Time");
        ECString::Format(value, L"%d", Duration(*data));
        outLabel[3] = label;
        outValue[3] = value;
        *status = 4;
        if (data->integers)
            DescribeNumericFields(data->integers, L"Integer %d", L"%d", status, outLabel, outValue);
        if (data->floats)
            DescribeNumericFields(data->floats, L"Float %d", L"%f", status, outLabel, outValue);
        if (data->CDataArrays::flags)
            DescribeNumericFields(data->CDataArrays::flags, L"Bool %d", L"%d", status, outLabel, outValue);
        if (data->strings)
            DescribeStringFields(data->strings, status, outLabel, outValue);
        if (data->objects)
        {
            ECBase::ECDynArray<unsigned> *array = data->objects;
            for (i = 0; i < array->size(); ++i)
            {
                label = new ECString;
                value = new ECString;
                ECString::Format(label, L"Object %d", i);
                CGameObject *object = g_clientExoApp->GetGameObjectById(EffectObjectId(*array, i));
                if (object)
                    DescribeName(value, object);
                else
                    *value = "OBJECT_INVALID";
                outLabel[*status] = label;
                outValue[*status] = value;
                ++*status;
            }
        }
    }
    else if (type == 4)
    {
        *status = 1;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Item Property!");
        ECString::Format(value, L"To Be Defined");
        *outLabel = label;
        *outValue = value;
    }
    else if (type == 5)
    {
        *status = 1;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Player Number");
        ECString::Format(value, L"%d", reinterpret_cast<int>(structure));
        *outLabel = label;
        *outValue = value;
    }
}

// From src/Scripting/0x00668820_ScriptCommand_PRINTTOLOG.cpp
// FUNCTION: 0x00668820
int ScriptCommand::PRINTTOLOG(int, int)
{
    void *s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return Scripting::VMError::StackUnderflow;
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x1025, 0x14, L"%ls",
                              static_cast<ECBase::ECString *>(s)->c_str());
        }
    }
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x006688A0_ScriptCommand_LOGTRACE.cpp
// FUNCTION: 0x006688A0
int ScriptCommand::LOGTRACE(int, int)
{
    ECBase::ECString msg;
    int args[2];
    args[1] = 0;
    args[0] = -1;

    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return Scripting::VMError::StackUnderflow;

    if (g_pVirtualMachine->StackPopObject(&args[0]) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString a;
    ECBase::ECString b;
    CGameObject *go = g_clientExoApp->GetGameObjectById(args[0]);
    if (go)
        go->AsObject();
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get())
        {
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x10e6, 0x14, L"%ls", msg.c_str());
        }
    }
    return 0;
}

// From src/Scripting/0x00668A20_ScriptCommand_GetObjectProperty.cpp
// FUNCTION: 0x00668A20
int ScriptCommand::GetObjectProperty(int propertyId, int argc)
{
    int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    int first = -1;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&first) == 0)
        return Scripting::VMError::StackUnderflow;
    int second = -1;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&second) == 0)
        return Scripting::VMError::StackUnderflow;

    int result = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    CCCreature *creature = 0;
    void *p = 0;
    if (obj == 0)
        goto push;
    if (TryGetObjectProperty(obj, propertyId, result))
        goto push;
    if (TryGetCreatureProperty(obj->GetCreature(), propertyId, first, second, result))
        goto push;

slot14:
    p = (CCItem *)obj->AsItem();
    if (p != 0)
    {
        switch (propertyId)
        {
        case 0xbe:
            result = static_cast<CCItem *>(p)->abilityId.Get();
            goto push;
        case 0x127:
            result = static_cast<CCItem *>(p)->droppable != 0;
            goto push;
        case 0x170:
            result = static_cast<CCItem *>(p)->unique.Get();
            goto push;
        case 0x281:
            result = static_cast<CCItem *>(p)->stealable != 0;
            goto push;
        case 0x286:
            result = static_cast<CCItem *>(p)->damaged.Get();
            goto push;
        }
    }

    p = obj->AsPlaceable();
    if (p != 0)
    {
        switch (propertyId)
        {
        case 0x19b:
            result = static_cast<CCPlaceable *>(p)->trapDetection;
            goto push;
        case 0x19d:
            result = static_cast<CCPlaceable *>(p)->trapDisarm;
            goto push;
        }
    }
    p = (void *)obj->AsAreaOfEffectObject();
    if (p != 0 && propertyId == 0x14e)
        result = ((CCAreaOfEffectObject *)p)->flags;
push:
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00668DB0_ScriptCommand_CHECKLINEOFSIGHTOBJECT.cpp
// FUNCTION: 0x00668DB0
int ScriptCommand::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
{
    int idA;
    int idB;
    Math::Vector4f vB;
    Math::Vector4f vA;
    vA.x = 0;
    vA.y = 0;
    vA.z = 0;
    vB.x = 0;
    vB.y = 0;
    vB.z = 0;
    int los = 0;
    if (g_pVirtualMachine->StackPopObject(&idA) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&idB) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *a, *b;
    a = g_clientExoApp->GetGameObjectById(idA);
    b = g_clientExoApp->GetGameObjectById(idB);
    if (a != 0 && a->AsObject() != 0 && b != 0 && b->AsObject() != 0)
    {
        CCArea *area = a->AsObject()->Area();
        *(__m128 *)&vA = *(__m128 *)&a->AsObject()->position;
        if (area != 0 && area->CGameObject_data.Get() != b->AsObject()->areaId)
            return g_pVirtualMachine->StackPushInteger(0) != 0 ? 0 : Scripting::VMError::StackOverflow;
        {
            *(__m128 *)&vB = *(__m128 *)&b->AsObject()->position;
            if (area != 0)
            {
                vA.z = vA.z + g_lineOfSightEyeHeight;
                vB.z = vB.z + g_lineOfSightEyeHeight;
                los = area->LineOfSight(&vA, &vB, 0, -1, 0x24) ? 1 : 0;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(los) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00668F30_ScriptCommand_TOSTRING.cpp
// FUNCTION: 0x00668F30
int ScriptCommand::TOSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECString t;
    ScriptStackValue v;
    if (!g_pVirtualMachine->StackPopValue(&v))
        return Scripting::VMError::StackUnderflow;
    if (v.tag == 3)
        s.IntToWide((int)v.value);
    else if (v.tag == 4)
        s.FloatToWide(*(float *)&v.value);
    else if (v.tag == 6)
    {
        CGameObject *o = g_clientExoApp->GetGameObjectById((int)v.value);
        if (o)
        {
            const wchar_t *p;
            if (o->AsObject())
            {
                CCObject *info = o->AsObject();
                p = info->tagText.c_str();
            }
            else
            {
                s.Assign(L"OBJECT_INVALID");
                goto push;
            }
            s.Assign(p);
        }
    }
    else
        s.Assign(L"(can not cast variable to string)");
push:
    if (!g_pVirtualMachine->StackPushString(&s))
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00669100_ScriptCommand_FLOATTOSTRING.cpp
// FUNCTION: 0x00669100
int ScriptCommand::FLOATTOSTRING(int, int)
{
    ECBase::ECString fmt;
    ECBase::ECString out;
    float f;
    int width;
    int prec;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&width) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&prec) == 0)
        return Scripting::VMError::StackUnderflow;
    if (width <= 0x12)
    {
        if (width < 0)
            width = 0;
    }
    else
    {
        width = 0x12;
    }
    if (prec <= 9)
    {
        if (prec < 0)
            prec = 0;
    }
    else
    {
        prec = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, prec);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, prec);
    ECBase::ECString::Format(&out, fmt.c_str(), (double)f);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006692A0_ScriptCommand_CHARTOINT.cpp
// FUNCTION: 0x006692A0
int ScriptCommand::CHARTOINT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    int c = (unsigned short)*s.c_str();
    if (g_pVirtualMachine->StackPushInteger(c) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00669370_ScriptCommand_GETNAMESTRREF.cpp
// FUNCTION: 0x00669370
int ScriptCommand::GETNAMESTRREF(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        value = o->nameAttribute.GetValueAddress()->stringId;
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006693E0_ScriptCommand_SETTAG.cpp
// FUNCTION: 0x006693E0
int ScriptCommand::SETTAG(int, int)
{
    int objId;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopObject((int *)&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (tag.size() > 0 && obj != 0 && module != 0)
    {
        if (obj->AsObject() != 0)
        {
            int attr = obj->CGameObject_data.Get();
            CCObject *slot = obj->AsObject();
            module->RemoveNamedSlot(&slot->tagText, attr);
            obj->AsObject()->SetTag(&tag);
            attr = obj->CGameObject_data.Get();
            slot = obj->AsObject();
            module->SetNamedSlot(&slot->tagText, attr);
        }
    }
    return 0;
}

// Creates an object of the template at a script location. Inline in
// CREATEOBJECT 0x00669550: the caller's CResRef is made first, then the
// position is filled in between the pushes.
static inline void *CreateObjectAt(CCArea *area, int type, const CResRef &templateRef, const CScriptLocation *location)
{
    Math::Vector4f pos;
    pos.x = location->position.x;
    pos.y = location->position.y;
    pos.z = location->position.z;
    return area->CreateObject(type, (ResRef *)&templateRef, &pos);
}

// From src/Scripting/0x00669550_ScriptCommand_CREATEOBJECT.cpp
// FUNCTION: 0x00669550
int ScriptCommand::CREATEOBJECT(int, int argc)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptLocation *p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&p) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    int active = 1;
    if (g_pVirtualMachine->StackPopInteger(&active) == 0)
        return Scripting::VMError::StackUnderflow;
    int c4 = 0;
    if (argc > 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&c4) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    unsigned int result = (unsigned int)-1;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area)
    {
        a = (int)(log((double)a) / log(2.0)) + 1;
        CCObject *obj = (CCObject *)CreateObjectAt(area, a, resource, p);
        if (obj)
        {
            Math::Vector4f ori;
            ori.x = p->orientation.x;
            ori.y = p->orientation.y;
            ori.z = p->orientation.z;
            obj->SetOrientation((const __m128 *)&ori);
            obj->SetActive(active != 0);
            if (name.size() != 0)
                obj->SetEventScript(&name);
            CCCreature *c = obj->GetCreature();
            if (c && c->creaturePoolRef.ptr != 0)
            {
                c->ResetPooledCreature();
                if (c4 != 0)
                    c->noPermanentDeath = c4;
            }
            result = obj->CGameObject_data.Get();
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    {
        if (p)
        {
            delete p;
            p = 0;
        }
        return 0;
    }
}

// From src/Scripting/0x00669850_ScriptCommand_GETMODULE.cpp
// FUNCTION: 0x00669850
int ScriptCommand::GETMODULE(int, int)
{
    int value = -1;
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->CGameObject_data.Get();
    int r = g_pVirtualMachine->StackPushObject(value);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00669890_ScriptCommand_SETCREATUREPROPERTY.cpp
// FUNCTION: 0x00669890
int ScriptCommand::SETCREATUREPROPERTY(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    char *creature = (char *)g_clientExoApp->GetCreatureById(objId);
    if (creature == 0)
        return 0;
    SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        *attr = (SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                      SmartData::ObserverNotification> *)(creature + 0x7c4);
    if (attr->Get() == 0)
        return 0;
    switch (flag)
    {
    case ScriptConst::PROPERTY_VALUE_TOTAL:
    case ScriptConst::PROPERTY_VALUE_BASE:
        ((CCCreatureStats *)attr->Get())->SetBase(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_CURRENT:
        ((CCCreatureStats *)attr->Get())->SetCurrent(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_MODIFIER:
        ((CCCreatureStats *)attr->Get())->SetModifier(value, f, 1);
        return 0;
    }
    return 0;
}

// From src/Scripting/0x006699C0_ScriptCommand_UPDATECREATUREPROPERTY.cpp
// FUNCTION: 0x006699C0
int ScriptCommand::UPDATECREATUREPROPERTY(int, int)
{
    int obj;
    int prop;
    float val;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&val) == 0)
        return Scripting::VMError::StackUnderflow;
    mode = 1;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    switch (mode)
    {
    case ScriptConst::PROPERTY_VALUE_MODIFIER:
        ((CCCreatureStats *)c->stats.Get())->AddModifier(prop, val, 1);
        break;
    case ScriptConst::PROPERTY_VALUE_CURRENT:
        ((CCCreatureStats *)c->stats.Get())->AddToCurrent(prop, val, 1);
        break;
    }
    return 0;
}

// FUNCTION: 0x00669AB0
int ScriptCommand::HasAddOrRemoveAbility(int param_1, int param_2)
{
    int objectId = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return 0xfffffd81;
    int abilityId = 0;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return 0xfffffd81;
    int notify = 0;
    if (param_2 > 2 && g_pVirtualMachine->StackPopInteger(&notify) == 0)
        return 0xfffffd81;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    int abilityType = 0;
    bool ok = g_rules->GetInt(1, abilityId, 0xe1a8f4ea, &abilityType);
    if (abilityId > 0 && creature != 0 && ok)
    {
        switch (param_1)
        {
        case 0xfc: {
            CCCreatureStats *stats = creature->stats.Get();
            bool has = stats->HasAbility(abilityId, abilityType);
            if (g_pVirtualMachine->StackPushInteger(has) == 0)
                return 0xfffffd82;
            break;
        }
        case 0xfd: {
            if (abilityType == 4)
                break;
            creature->stats.Get()->AddAbility(abilityId, abilityType, -1);
            if (notify == 0)
                break;
            if (g_clientExoApp->GetParty()->IsInPartyPool(objectId) == 0)
                break;
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddUberAbilityAlert(objectId, abilityType, abilityId);
            break;
        }
        case 0xfe:
            if (abilityType == 4)
                break;
            creature->stats.Get()->RemoveAbility(abilityId, abilityType, 0, 3);
            break;
        default:
            break;
        }
    }
    else if (param_1 == 0xfc)
    {
        if (g_pVirtualMachine->StackPushInteger(0) == 0)
            return 0xfffffd82;
    }
    return 0;
}

// From src/Scripting/0x00669C70_ScriptCommand_GETITEMINEQUIPSLOT.cpp
// FUNCTION: 0x00669C70
int ScriptCommand::GETITEMINEQUIPSLOT(int, int argc)
{
    struct
    {
        CGameObject *gameObj;
        int type;
        int slot;
        unsigned objId;
        int pair[2];
    } v;
    v.gameObj = 0;
    if (g_pVirtualMachine->StackPopInteger(&v.type) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject((int *)&v.objId) == 0)
        return VMError::StackUnderflow;
    int defaultSlot = static_cast<int>(ScriptConst::INVALID_WEAPON_SET);
    v.slot = defaultSlot;
    if (argc >= 3)
    {
        if (g_pVirtualMachine->StackPopInteger(&v.slot) == 0)
            return VMError::StackUnderflow;
    }
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    int result = DAT_00B5940C; // OBJECT_INVALID (-1)
    bool ok = objects->GetGameObject(v.objId, (int *)&v.gameObj);
    if (ok != DAT_00B59409) // DAT_00B59409 = 0 (success)
        goto end;
    {
        CCCreature *body = v.gameObj->GetCreature();
        if (body == 0)
            goto end;
        if (body->equipment.Get() == 0)
            goto end;
        CCItem *item = 0;
        if (v.type == ScriptConst::INVENTORY_SLOT_MAIN)
        {
            v.pair[0] = ScriptConst::INVENTORY_SLOT_BITE;
            v.pair[1] = defaultSlot;
            EquipSlotKey key1(v.pair);
            item = body->equipment.Get()->GetItemAt(reinterpret_cast<const ItemLocationKey &>(key1));
        }
        if (item == 0)
        {
            v.pair[0] = v.type;
            v.pair[1] = v.slot;
            EquipSlotKey key2(v.pair);
            item = body->equipment.Get()->GetItemAt(reinterpret_cast<const ItemLocationKey &>(key2));
            if (item == 0)
                goto end;
        }
        if (item->defaultAmmo.Get() != 0)
            goto end;
        result = item->CGameObject_data.Get();
    }
end:
    return g_pVirtualMachine->StackPushObject(result) ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)
// FUNCTION: 0x00669E60
ClusterEntry::~ClusterEntry()
{
}
#pragma inline_depth()

// FUNCTION: 0x00669DE0
ClusterEntry::ClusterEntry()
{
    friendlyCount = 0;
    memberCount = 0;
}

// From src/Scripting/0x00669E80_ScriptCommand_SETMODALABILITY.cpp
// FUNCTION: 0x00669E80
int ScriptCommand::SETMODALABILITY(int, int)
{
    int a = 0x80000000;
    int b = 0x80000000;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        c->stats.Get()->ForScript_Engine_SetModalAbilityGUI(a, b, 0);
    }
    return 0;
}

// From src/Scripting/0x00669F20_ScriptCommand_GETITEMMATERIALTYPE.cpp
// FUNCTION: 0x00669F20
int ScriptCommand::GETITEMMATERIALTYPE(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    void *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification> *)((char *)item + 0x4fc))
                    ->Get();
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00669F90_ScriptCommand_SETITEMMATERIALTYPE.cpp
// FUNCTION: 0x00669F90
int ScriptCommand::SETITEMMATERIALTYPE(int, int)
{
    unsigned int i = 0;
    int obj = -1;
    int mat = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mat) == 0)
        return -639;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    ECBase::ECDynArray<unsigned int> *a = item->runeSlots.GetValueAddress();
    if (ContainsRune(a, a->size(), i))
        return 0;
    item->SetMaterialType(mat);
    return 0;
}

// From src/Scripting/0x0066A060_ScriptCommand_GETITEMMATERIALPROGRESSION.cpp
// FUNCTION: 0x0066A060
int ScriptCommand::GETITEMMATERIALPROGRESSION(int, int)
{
    int id = 0xffffffff;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    void *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> *attr =
            (SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification> *)((char *)item + 0x50c);
        result = attr->Get();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066A0D0_ScriptCommand_CLEARABILITYLIST.cpp
// FUNCTION: 0x0066A0D0
int ScriptCommand::CLEARABILITYLIST(int, int b)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int n = 0;
    if (b > 1 && g_pVirtualMachine->StackPopInteger(&n) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *a = &c->stats;
        a->Get()->ForScript_CharGen_ClearAbilityList(n);
    }
    return 0;
}

// From src/Scripting/0x0066A150_ScriptCommand_SETCOOLDOWN.cpp
// FUNCTION: 0x0066A150
int ScriptCommand::SETCOOLDOWN(int, int argc)
{
    int obj;
    int ability;
    float duration;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return Scripting::VMError::StackUnderflow;
    duration = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString tag;
    if (argc >= 4)
    {
        if (g_pVirtualMachine->StackPopString(&tag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        stats->SetCooldown(ability, duration, &tag);
    }
    return 0;
}

// From src/Scripting/0x0066A280_ScriptCommand_GETREMAININGCOOLDOWN.cpp
// FUNCTION: 0x0066A280
int ScriptCommand::GETREMAININGCOOLDOWN(int, int argc)
{
    int objId = -1;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString s;
    float cooldown = 0.0f;
    if (argc >= 3)
    {
        if (g_pVirtualMachine->StackPopString(&s) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    cooldown = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
    if (c)
    {
        CCCreatureStats *sb = c->stats.Get();
        cooldown = sb->ForScript_GetRemainingCooldown(id, (unsigned int)&s);
    }
    if (g_pVirtualMachine->StackPushFloat(cooldown) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x0066A3B0
int ScriptCommand::GetWeaponCombatStat(int which, int)
{
    float local_c = -0.1f;
    int value = -1;
    int local_8 = -1;
    int local_4 = -1;
    int local_10 = 1;
    int pushed;
    if (g_pVirtualMachine->StackPopObject(&local_8) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *self = g_clientExoApp->GetCreatureById(local_8);
    switch (which)
    {
    case 0x2b5:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return Scripting::VMError::StackUnderflow;
        if (self != 0)
            local_c = self->GetWeaponCombatRating(local_10);
        break;
    case 699:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return Scripting::VMError::StackUnderflow;
        if (self != 0)
            value = self->GetWeaponBaseDamage(local_10);
        pushed = g_pVirtualMachine->StackPushInteger(value);
        goto check;
    case 700:
        if (self != 0 && self->stats.Get() != 0)
            value = 0;
        pushed = g_pVirtualMachine->StackPushInteger(value);
        goto check;
    case 0x2bd: {
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return Scripting::VMError::StackUnderflow;
        // Exe quirk: looks up 0xffffffff (OBJECT_INVALID), so target is always
        // null and the command always returns the initial -0.1f.
        CCCreature *target = g_clientExoApp->GetCreatureById(0xffffffff);
        if (self != 0 && target != 0)
            local_c = self->GetHandWeaponStrengthModifier(local_10);
        break;
    }
    case 0x2bf:
        if (g_pVirtualMachine->StackPopObject(&local_4) == 0)
            return Scripting::VMError::StackUnderflow;
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return Scripting::VMError::StackUnderflow;
        {
            void *target = (void *)g_clientExoApp->GetCreatureById(local_4);
            if (self != 0 && target != 0)
                local_c = self->GetHandWeaponArmourPenetration(target, local_10);
        }
        break;
    default:
        goto end;
    }
    pushed = g_pVirtualMachine->StackPushFloat(local_c);
check:
    if (pushed == 0)
        return Scripting::VMError::StackOverflow;
end:
    return 0;
}

static __forceinline SmartData::Attribute<Money *, SmartData::PointerMemberLookup> &GetMoneyAttribute(CCCreature *c)
{
    return c->inventory.Get()->money;
}

static __forceinline int GetMoneyTotal(Money *m)
{
    return m->total.Get();
}

static __forceinline void SetShowCredits(MusicController *mc, bool enabled)
{
    mc->endOfGameCredits = enabled;
}

// From src/Scripting/0x0066A5A0_ScriptCommand_SHOWSTARTMENU.cpp
// FUNCTION: 0x0066A5A0
int ScriptCommand::SHOWSTARTMENU(int, int argc)
{
    int flag = 0;
    if (argc > 0)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    if (SoundManager::Get()->music != 0)
    {
        MusicController *controller = SoundManager::Get()->music;
        SetShowCredits(controller, flag != 0);
    }
    g_clientExoApp->ReturnToStartMenu(flag != 0);
    if (flag != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            ECBase::ECString s;
            CCCreature *c = g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
            if (c != 0)
            {
                if (c->inventory.Get() != 0)
                {
                    if (GetMoneyAttribute(c).Get() != 0)
                    {
                        ECBase::ECString::Format(&s, L"%d", GetMoneyTotal(GetMoneyAttribute(c).Get()));
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474d4e59, &s, 0);
                    }
                }
            }
            IGUISystem *gs = g_clientExoApp->guiSystem;
            if (gs != 0)
            {
                GUI::GUICharacterRecord *o = (GUI::GUICharacterRecord *)gs->Scene(0);
                if (o != 0)
                {
                    double f = o->attr.Get();
                    ECBase::ECString::Format(&s, L"%.2f", f);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x51534143, &s, 0);
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066A7A0_ScriptCommand_TOGGLEGAMEPAUSE.cpp
// FUNCTION: 0x0066A7A0
int ScriptCommand::TOGGLEGAMEPAUSE(int, int)
{
    int flag;
    int r = g_pVirtualMachine->StackPopInteger(&flag);
    if (r == 0)
    {
        CClientExoApp *app = g_clientExoApp;
        app->SetPaused(app->pausedFlag.Get() == 0, r);
        return 0;
    }
    if (flag != 0)
    {
        g_clientExoApp->SetPaused(true, 0);
        return 0;
    }
    g_clientExoApp->SetPaused(false, 0);
    return 0;
}

// From src/Scripting/0x0066A810_ScriptCommand_GetItemStackSizes.cpp
// FUNCTION: 0x0066A810
int ScriptCommand::GetItemStackSizes(int command, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        if (item->IsStackable())
        {
            if (command == 299)
                value = item->GetMaxStackSize();
            else
                value = item->stackSize.Get();
        }
        else
        {
            value = 1;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}

// From src/Scripting/0x0066A8A0_ScriptCommand_SETITEMSTACKSIZE.cpp
// FUNCTION: 0x0066A8A0
int ScriptCommand::SETITEMSTACKSIZE(int, int)
{
    int n = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0 && item->IsStackable())
    {
        int m = item->GetMaxStackSize();
        int v;
        if (n < m)
            v = n;
        else
            v = item->GetMaxStackSize();
        int r;
        if (v < 0)
        {
            n = 0;
        }
        else
        {
            if (n >= item->GetMaxStackSize())
                n = item->GetMaxStackSize();
        }
        r = n;
        int cur = item->stackSize.Get();
        if (r != cur)
        {
            item->SetStackSize(r);
            if (n <= 0)
                item->ForScript_DestroyObject(0);
        }
    }
    return 0;
}

// From src/Scripting/0x0066A980_ScriptCommand_GETGOLD.cpp
// FUNCTION: 0x0066A980
int ScriptCommand::GETGOLD(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        value = c->inventory.Get()->money.Get()->total.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}

// FUNCTION: 0x0066AA00
int ScriptCommand::SETGOLD(int, int)
{
    int amount = 0;
    int flag = 1;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> &inv = c->inventory;
        int old = inv.Get()->money.Get()->total.Get();
        (*inv.Get()->money.GetValueAddress())->Subtract(old);
        (*inv.Get()->money.GetValueAddress())->Add(amount);
        if (g_clientExoApp->GetParty()->IsInParty(c->CGameObject_data.Get()) != 0 && flag != 0 && amount != old)
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddMoney(amount - old);
        }
    }
    return 0;
}

// FUNCTION: 0x0066AB30
int ScriptCommand::ADDGOLD(int, int)
{
    int amount = 0;
    int flag = 1;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        (*c->inventory.Get()->money.GetValueAddress())->Add(amount);
        if (g_clientExoApp->GetParty()->IsInParty(c->CGameObject_data.Get()) != 0 && flag != 0 && amount != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddMoney(amount);
        }
    }
    return 0;
}

// From src/Scripting/0x0066AC20_ScriptCommand_GETPARTYLEADER.cpp
// FUNCTION: 0x0066AC20
int ScriptCommand::GETPARTYLEADER(int, int)
{
    int obj = -1;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        obj = party->leader.Get();
    int r = g_pVirtualMachine->StackPushObject(obj);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AC60_ScriptCommand_ISPARTYAIENABLED.cpp
// FUNCTION: 0x0066AC60
int ScriptCommand::ISPARTYAIENABLED(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    PartyTactics *tactics = PartyTactics::Of(obj);
    if (tactics != 0)
    {
        esi = tactics->enabled.Get();
    }
    return g_pVirtualMachine->StackPushInteger(esi) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066ACC0_ScriptCommand_ISTACTICENABLED.cpp
// FUNCTION: 0x0066ACC0
int ScriptCommand::ISTACTICENABLED(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *entry = static_cast<PartyTacticEntry *>(PartyTactics::EntryOf(obj, idx));
    if (entry != 0)
    {
        value = entry->command.Get() != 0;
        value &= entry->condition.Get() != 0;
        value &= entry->target.Get() != 0;
        value &= static_cast<int>(entry->enabled.Get());
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AD80_ScriptCommand_GETTACTICTARGETTYPE.cpp
// FUNCTION: 0x0066AD80
int ScriptCommand::GETTACTICTARGETTYPE(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    void *e = PartyTactics::EntryOf(obj, idx);
    if (e != 0)
    {
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification> *)((char *)e + 0x68))
                    ->Get();
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AE10_ScriptCommand_GETTACTICTARGETOBJECT.cpp
// FUNCTION: 0x0066AE10
int ScriptCommand::GETTACTICTARGETOBJECT(int, int)
{
    int obj;
    int idx;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    void *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        value = (int)((SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> *)((char *)entry + 0x78))
                    ->Get();
    }
    return g_pVirtualMachine->StackPushObject(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AEA0_ScriptCommand_GETTACTICCONDITION.cpp
// FUNCTION: 0x0066AEA0
int ScriptCommand::GETTACTICCONDITION(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    void *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification> *)((char *)entry + 0x88))
                    ->Get();
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AF30_ScriptCommand_GETTACTICCONDITIONOBJECT.cpp
// FUNCTION: 0x0066AF30
int ScriptCommand::GETTACTICCONDITIONOBJECT(int, int)
{
    int value = -1;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    void *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification> *attr =
            (SmartData::Attribute<void *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification> *)((char *)entry + 0x98);
        value = (int)attr->Get();
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AFC0_ScriptCommand_GETTACTICCOMMAND.cpp
// FUNCTION: 0x0066AFC0
int ScriptCommand::GETTACTICCOMMAND(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    void *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification> *)((char *)entry + 0xa8))
                    ->Get();
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066B050_ScriptCommand_GETTACTICCOMMANDPARAM.cpp
// FUNCTION: 0x0066B050
int ScriptCommand::GETTACTICCOMMANDPARAM(int, int)
{
    int value = 0;
    int obj;
    int index;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    index = index - 1;
    PartyTacticEntry *entry = static_cast<PartyTacticEntry *>(PartyTactics::EntryOf(obj, index));
    if (entry != 0)
    {
        value = entry->commandParam.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x0066B0E0
int ScriptCommand::STARTCHARGEN(int, int)
{
    int obj = -1;
    int mode = 0;
    int show = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&show) == 0)
        return Scripting::VMError::StackUnderflow;
    if (mode != 0 || (EclipseGame::Get()->f250 == 0 && !g_ClientOptions->debugOptions.skipCharGen.Get() &&
                      EclipseGame::Get()->f251 == 0))
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
        if (creature != 0)
        {
            CCCreatureStats *stats = creature->stats.Get();
            if (stats != 0 && mode == 1)
            {
                if (stats->GetAutoLevelUp() != 0)
                {
                    AutoLevelUpMessage msg(obj);
                    {
                        ECBase::ECString name("GUILevelUp");
                        Messages::Send(&msg,
                                       (Messages::MessageReceiver *)SmartData::TokenManager::Get()->GetObjectByName(
                                           (unsigned int)&name));
                    }
                    if (obj == g_clientExoApp->GetParty()->GetHero())
                    {
                        ECBase::ECString value("1");
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4c415554, &value, 0);
                        SaveGame *saveGame = g_clientExoApp->saveGame;
                        if (saveGame != 0)
                            saveGame->RecordStorySoFarLevelUp();
                    }
                    return 0;
                }
            }
            {
                ECBase::ECString name(L"CharGenCreature");
                SmartData::TokenManager::Get()->RegisterToken(name, creature);
            }
            IGUISystem *gui = g_clientExoApp->guiSystem;
            if (gui != 0)
            {
                GUI::GUICharGenBase *scene = 0;
                if (mode == 0)
                    scene = static_cast<GUI::GUICharGen *>(gui->Scene(1));
                else if (mode == 1)
                    scene = static_cast<GUI::GUILevelUp *>(gui->Scene(0x2e));
                if (scene != 0)
                {
                    scene->field0xC0 = obj;
                    if (mode == 0)
                        static_cast<GUI::GUICharGen *>(scene)->attrC8.Set(show != 0);
                }
            }
            GameModeCharGen *charGen = static_cast<GameModeCharGen *>(g_clientExoApp->gameModeController->modes[11]);
            if (charGen != 0)
                charGen->levelUp = mode == 1;
            g_clientExoApp->gameModeController->SetGameMode(0xb, 0, 0);
        }
    }
    return 0;
}

// From
// src/Scripting/0x0066B3C0_ScriptCommand_ApplyOrRemoveEffectModifyProperty.cpp
// FUNCTION: 0x0066B3C0
int ScriptCommand::ApplyOrRemoveEffectModifyProperty(int flag, int)
{
    CGameEffect *arr;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)(int *)&arr) == 0)
        return Scripting::VMError::StackUnderflow;
    if (arr != 0 && (arr->effectType == 0x3f4 || arr->effectType == 0x422))
    {
        CGameObject *obj = 0;
        CGameObjectArray *objs = g_clientExoApp->objectArray;
        bool ok = objs->GetGameObject(selfId, reinterpret_cast<int *>(&obj));
        if (ok == DAT_00B59409 && obj != 0) // DAT_00B59409 = 0 (success)
        {
            CCCreature *o = obj->GetCreature();
            if (o != 0)
            {
                CCCreatureStats *cs = (CCCreatureStats *)o->stats.Get();
                if (cs != 0)
                {
                    int id = arr->GetInteger(0);
                    int id1 = arr->GetInteger(1);
                    int id2 = arr->GetInteger(2);
                    float f0 = arr->GetFloat(0);
                    float f1 = arr->GetFloat(1);
                    float f2 = arr->GetFloat(2);
                    if (flag == 0x357)
                    {
                        f0 = -f0;
                        f1 = -f1;
                        f2 = -f2;
                    }
                    if (id == -1000)
                    {
                        cs->AddModifier(1, f0, 1);
                        cs->AddModifier(2, f0, 1);
                        cs->AddModifier(3, f0, 1);
                        cs->AddModifier(4, f0, 1);
                        cs->AddModifier(5, f0, 1);
                        cs->AddModifier(6, f0, 1);
                    }
                    else
                    {
                        cs->AddModifier(id, f0, 1);
                    }
                    if (id1 != 0)
                    {
                        if (id1 == -1000)
                        {
                            cs->AddModifier(1, f1, 1);
                            cs->AddModifier(2, f1, 1);
                            cs->AddModifier(3, f1, 1);
                            cs->AddModifier(4, f1, 1);
                            cs->AddModifier(5, f1, 1);
                            cs->AddModifier(6, f1, 1);
                        }
                        else
                        {
                            cs->AddModifier(id1, f1, 1);
                        }
                        if (id2 != 0)
                        {
                            if (id2 == -1000)
                            {
                                cs->AddModifier(1, f2, 1);
                                cs->AddModifier(2, f2, 1);
                                cs->AddModifier(3, f2, 1);
                                cs->AddModifier(4, f2, 1);
                                cs->AddModifier(5, f2, 1);
                                cs->AddModifier(6, f2, 1);
                            }
                            else
                            {
                                cs->AddModifier(id2, f2, 1);
                            }
                        }
                    }
                    delete arr;
                }
            }
        }
    }
    return 0;
}

static __forceinline CCCreatureStats *GetQuickslotStats(CCCreature *creature)
{
    return creature->stats.Get();
}

// FUNCTION: 0x0066B690
int ScriptCommand::SETQUICKSLOT(int, int argc)
{
    int obj = -1;
    int slot = -1;
    int ability = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&slot) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString tag;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopString(&tag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        ResRef r;
        GetQuickslotStats(creature)->SetQuickslot(slot, ability, tag, *reinterpret_cast<CResRef *>(&r));
    }
    return 0;
}

// From src/Scripting/0x0066B800_ScriptCommand_GETQUICKSLOT.cpp
// FUNCTION: 0x0066B800
int ScriptCommand::GETQUICKSLOT(int, int)
{
    int obj = -1;
    int key = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&key) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (c != 0)
    {
        CCCreatureStats *sb = c->stats.Get();
        value = sb->ForScript_GetQuickslot(key);
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066B8A0_ScriptCommand_GETCANLEVELUP.cpp
// FUNCTION: 0x0066B8A0
int ScriptCommand::GETCANLEVELUP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackOverflow;
    int value = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        unsigned char b = creature->canLevelUp.Get();
        value = b;
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackUnderflow;
}

// From src/Scripting/0x0066B900_ScriptCommand_SETAUTOLEVELUP.cpp
// FUNCTION: 0x0066B900
int ScriptCommand::SETAUTOLEVELUP(int, int)
{
    int obj = -1;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        CCCreatureStats *stats =
            ((SmartData::Attribute<CCCreatureStats *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification> *)((char *)creature + 0x7c4))
                ->Get();
        if (stats != 0)
            stats->ForScript_SetAutoLevelUp(value);
    }
    return 0;
}

// From src/Scripting/0x0066B980_ScriptCommand_GETAUTOLEVELUP.cpp
// FUNCTION: 0x0066B980
int ScriptCommand::GETAUTOLEVELUP(int, int)
{
    int id = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
            value = stats->GetAutoLevelUp();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackUnderflow;
}

// From src/Scripting/0x0066BA00_ScriptCommand_SETNAME.cpp
// FUNCTION: 0x0066BA00
int ScriptCommand::SETNAME(int, int)
{
    int id = -1;
    ECBase::ECString text;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (obj->tagText.operator==(L"gen00fl_dog"))
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (party != 0)
                party->dogName = text;
        }
        obj->nameAttribute.GetValueAddress()->SetText(text);
        obj->nameAttribute.NotifyObservers();
    }
    return 0;
}

// From src/Scripting/0x0066BB30_ScriptCommand_GETCREATURERANK.cpp
// FUNCTION: 0x0066BB30
int ScriptCommand::GETCREATURERANK(int, int)
{
    int id = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        rank = creature->rank.Get();
    }
    return g_pVirtualMachine->StackPushInteger(rank) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BBA0_ScriptCommand_GETNAME.cpp
// FUNCTION: 0x0066BBA0
int ScriptCommand::GETNAME(int, int)
{
    int id = -1;
    ECBase::ECString result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        result = *obj->nameAttribute.GetValueAddress()->GetText();
    }
    else
    {
        CCArea *area = g_clientExoApp->GetAreaById(id);
        if (area != 0)
        {
            result = *area->areaName.GetText();
        }
        else
        {
            CCModule *mod = g_clientExoApp->GetModuleById(id);
            if (mod != 0)
            {
                result = mod->ForScript_GetName();
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0066BD00_ScriptCommand_GETITEMVALUE.cpp
// FUNCTION: 0x0066BD00
int ScriptCommand::GETITEMVALUE(int, int)
{
    int id;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    void *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                       SmartData::ObserverNotification> *)((char *)item + 0x5a8))
                    ->Get();
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BD70_ScriptCommand_ISITEMIRREMOVABLE.cpp
// FUNCTION: 0x0066BD70
int ScriptCommand::ISITEMIRREMOVABLE(int, int)
{
    int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    void *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        result = static_cast<CCItem *>(item)->irremovable.Get();
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BDE0_ScriptCommand_ISITEMINDESTRUCTIBLE.cpp
// FUNCTION: 0x0066BDE0
int ScriptCommand::ISITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    void *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
    {
        result = static_cast<CCItem *>(item)->indestructible.Get();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BE50_ScriptCommand_SetObjectProperty.cpp
// FUNCTION: 0x0066BE50
int ScriptCommand::SetObjectProperty(int param_1, int param_2)
{
    int local_10 = 0;
    unsigned int local_c[3];
    if (g_pVirtualMachine->StackPopObject((int *)&local_c[0]) == 0)
        return Scripting::VMError::StackUnderflow;
    if (param_2 > 1 && g_pVirtualMachine->StackPopInteger(&local_10) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(local_c[0]);
    if (obj == 0)
        return 0;
    {
        CCCreature *creature = obj->GetCreature();
        if (creature != 0)
        {
            switch (param_1)
            {
            case 0x148:
                creature->stats.Get()->SetQuickslotBar(local_10);
                return 0;
            case 0x149:
                creature->stats.Get()->SetQuickbarLocked(0 < local_10);
                return 0;
            case 0x14d:
                creature->stats.Get()->properties.ResetToDefaults();
                return 0;
            case 0x282:
                creature->SetIsStatue(local_10 != 0);
                return 0;
            case 0x283:
                creature->SetGhost(local_10);
                return 0;
            case 0x2f6:
                creature->SetStealthEnabled(local_10);
                return 0;
            case 0x325:
                creature->SetLookAtEnabled(local_10 != 0);
                return 0;
            case 0x2fc:
                creature->trackable = local_10;
                return 0;
            case 0x32d:
                creature->itemConditionResult = local_10;
                return 0;
            case 0x347:
                local_c[1] = 0;
                local_c[2] = 0xb;
                ((ScriptVariableTable *)((char *)creature + 0x2e0))
                    ->ForScript_SetLocalInt((const ScriptVariableKey *)&local_c[1], local_10 == 0, 0, true);
                if (local_10 != 0)
                {
                    if (creature->physicsController == 0)
                        creature->CreatePhysicsController(-1.0f, -1.0f);
                    creature->SetControllerInteractionCount(1);
                    return 0;
                }
                creature->DestroyPhysicsController();
                creature->SetControllerInteractionCount(0);
                return 0;
            }
        }
        CCItem *item = (CCItem *)obj->AsItem();
        if (item != 0)
        {
            switch (param_1)
            {
            case 0x128:
                item->droppable = local_10 != 0;
                return 0;
            case 0x285:
                item->SetDamaged(local_10);
                return 0;
            }
        }
        void *p = (void *)obj->AsAreaOfEffectObject();
        if (p != 0 && param_1 == 0x14f)
        {
            ((CCAreaOfEffectObject *)p)->flags = local_10;
            return 0;
        }
        p = obj->AsPlaceable();
        if (p == 0 || param_1 != 0x2ba)
        {
            if (param_1 == 0x2a4)
            {
                obj->SetObjectInteractive(local_10 != 0);
            }
        }
        else if (static_cast<CCPlaceable *>(p)->isBodyBag != 0)
        {
            unsigned int cid = static_cast<CCPlaceable *>(p)->lootableObjectId;
            CCCreature *c2 = g_clientExoApp->GetCreatureById(cid);
            if (c2 != 0)
            {
                c2->SetDecayDelay(local_10);
                return 0;
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066C1F0_ScriptCommand_CANUSECONDITIONEDABILITY.cpp
// FUNCTION: 0x0066C1F0
int ScriptCommand::CANUSECONDITIONEDABILITY(int, int)
{
    int obj;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (creature != 0)
    {
        CCCreatureStats *stats =
            ((SmartData::Attribute<CCCreatureStats *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification> *)((char *)creature + 0x7c4))
                ->Get();
        value = (stats->ForScript_CanUseConditionedAbility(a, b, 0) == 1);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066C2A0_ScriptCommand_GETMAXINVENTORYSIZE.cpp
// FUNCTION: 0x0066C2A0
int ScriptCommand::GETMAXINVENTORYSIZE(int, int)
{
    int id = -1;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (id == -1)
        id = g_clientExoApp->GetControlledCreatureId();
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        Backpack *backpack = *(*creature->inventory.GetValueAddress())->backpack.GetValueAddress();
        if (backpack != 0)
            value = backpack->maxItems.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x0066C340
int ScriptCommand::SETMAXINVENTORYSIZE(int, int)
{
    int size = 0;
    if (!g_pVirtualMachine->StackPopInteger(&size))
        return Scripting::VMError::StackUnderflow;
    int creature = -1;
    if (!g_pVirtualMachine->StackPopObject(&creature))
        return Scripting::VMError::StackUnderflow;
    if (creature == -1)
        creature = g_clientExoApp->GetControlledCreatureId();
    size = (size < 125 ? size : 125) > 1 ? (size < 125 ? size : 125) : 1;
    CCCreature *obj = g_clientExoApp->GetCreatureById(creature);
    if (obj)
    {
        Backpack *backpack = *(*obj->inventory.GetValueAddress())->backpack.GetValueAddress();
        if (!backpack)
            return 0;
        backpack->SetMaxInventorySize(size);
    }
    return 0;
}

// From src/Scripting/0x0066C400_ScriptCommand_REMOVEITEMFROMINVENTORY.cpp
// FUNCTION: 0x0066C400
int ScriptCommand::REMOVEITEMFROMINVENTORY(int, int argc)
{
    int objId;
    int count;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    count = -1;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&count) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCItem *item = g_clientExoApp->GetItemById(objId);
    if (item != 0)
    {
        if (item->defaultAmmo.Get() == 0)
        {
            ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, count);
            if (move.success && move.item != 0)
            {
                move.item->ForScript_DestroyObject(0);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066C500_ScriptCommand_BACKGROUNDDEFAULTSINDEX.cpp
// FUNCTION: 0x0066C500
int ScriptCommand::BACKGROUNDDEFAULTSINDEX(int, int)
{
    int value = -1;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
            value = stats->ForScript_GetBackgroundDefaultsIndex();
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0066C580_ScriptCommand_UPLOADSCREENSHOT.cpp
// FUNCTION: 0x0066C580
int ScriptCommand::UPLOADSCREENSHOT(int, int)
{
    int tmp = 0;
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&c) == 0)
        return -639;
    if (EclipseGame::Get() != 0)
    {
        LockerUploadRequest req;
        req.fileName = a;
        req.category = 0;
        req.description = c;
        req.overwrite = true;
        req.silent = true;
        EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
    }
    return 0;
}

inline CreatureProperty **PropOrDefault(ECBase::ECDynArray<CreatureProperty *> &a, unsigned int n)
{
    if (a.RawFirst() != 0 && n < a.size())
    {
        if (n >= a.size())
            _invalid_parameter_noinfo();
        return a.RawFirst() + n;
    }
    return &a.s_default;
}

inline CreatureProperty *&PropSlot(ECBase::ECDynArray<CreatureProperty *> &a, unsigned int n)
{
    if (n < a.InlineSize())
    {
        if (!(n < a.InlineSize()))
            _invalid_parameter_noinfo();
        return *(a.RawFirst() + n);
    }
    return a.s_default;
}

// From
// src/Scripting/0x0066C770_CreatureProperties_ForScript_GetCreaturePropertyType.cpp
// FUNCTION: 0x0066C770
int CreatureProperties::ForScript_GetCreaturePropertyType(unsigned int id)
{
    if (id < 1000 && id < size() && *PropOrDefault(*this, id))
    {
        return (*GetProperty(id))->vf00();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() &&
             *((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))->vf00();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *PropOrDefault(s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&s_partyProperties)->GetProperty(id - 2000))->vf00();
    }
    return 0;
}

// FUNCTION: 0x0066C870
void CreatureProperties::SetBase(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && PropSlot(*this, id))
    {
        PropertyAt(*this, id)->SetBase(value);
        return;
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->SetBase(value);
        return;
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && PropSlot(s_partyProperties, id - 2000))
    {
        PropertyAt(s_partyProperties, id - 2000)->SetBase(value);
        return;
    }
    dirty = true;
}

// FUNCTION: 0x0066C960
void CreatureProperties::SetCurrent(unsigned int id, float value)
{
    if (id < 1000)
    {
        if (id < InlineSize() && PropSlot(*this, id))
        {
            PropertyAt(*this, id)->SetCurrent(value);
            goto done;
        }
    }
    else if (id < 2000)
    {
        unsigned int n = heroicProperties.InlineSize();
        unsigned int idx = id - 1000;
        if (idx < n && PropertyAt(heroicProperties, idx))
        {
            PropertyAt(heroicProperties, idx)->SetCurrent(value);
            goto done;
        }
    }
    if (id >= 2000)
    {
        unsigned int n = s_partyProperties.InlineSize();
        unsigned int idx = id - 2000;
        if (idx < n && PropSlot(s_partyProperties, idx))
        {
            PropertyAt(s_partyProperties, idx)->SetCurrent(value);
        }
    }
done:
    dirty = true;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From src/Scripting/0x0066CAC0_ScriptCommand_GETMELEERINGPOSITION.cpp
// FUNCTION: 0x0066CAC0
int ScriptCommand::GETMELEERINGPOSITION(int, int)
{
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject((int *)&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned int index = 0;
    if (g_pVirtualMachine->StackPopInteger((int *)&index) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(objectId);
    if (c != 0)
    {
        MeleeRings *r = &c->meleeRings;
        if (index <
            (c->meleeRings.rings.RawFirst() ? (unsigned)(r->rings.RawLast() - c->meleeRings.rings.RawFirst()) : 0))
        {
            MeleeRing *p = r->At(index);
            Math::Vector4f tmp;
            tmp.x = p->centre.x;
            tmp.y = p->centre.y;
            tmp.z = p->centre.z;
            *(__m128 *)&pos = *(__m128 *)&tmp;
        }
    }
    return g_pVirtualMachine->StackPushVector((float *)&pos) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CBA0_ScriptCommand_GETTHREATTABLESIZE.cpp
// FUNCTION: 0x0066CBA0
int ScriptCommand::GETTHREATTABLESIZE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int count = 0;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        std::vector<ThreatEntry> *v = &c->combatData->threatTable.entries;
        int size = (int)v->size();
        count = size;
    }
    return g_pVirtualMachine->StackPushInteger(count) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CC30_ScriptCommand_GetCreatureManaOrStamina.cpp
// FUNCTION: 0x0066CC30
int ScriptCommand::GetCreatureManaOrStamina(int, int)
{
    CCCreatureStats *d;
    CreatureProperties *p;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        if (c->stats.Get() != 0)
        {
            d = c->stats.Get();
            float f = ReadManaOrStaminaCurrent(d->properties);
            result = (int)f;
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CD00_ScriptCommand_SetCreatureManaOrStamina.cpp
// FUNCTION: 0x0066CD00
int ScriptCommand::SetCreatureManaOrStamina(int, int)
{
    int id;
    int amount;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    float f = (float)amount;
    CCCreatureStats *r = c->stats.Get();
    CreatureProperties *p = &r->properties;
    if (p->InlineSize() > 8)
    {
        CreatureProperty **slot;
        if (8 < p->InlineSize())
        {
            if (p->InlineSize() <= 8)
                _invalid_parameter_noinfo();
            slot = p->RawFirst() + 8;
        }
        else
        {
            slot = &ECBase::ECDynArray<CreatureProperty *>::s_default;
        }
        if (*slot != 0)
        {
            CreatureProperty **q = p->GetProperty(8);
            (*q)->SetCurrent(f);
        }
    }
    p->dirty = 1;
    return 0;
}

// From src/Scripting/0x0066CDC0_ScriptCommand_GetCreatureMaxManaOrStamina.cpp
// FUNCTION: 0x0066CDC0
int ScriptCommand::GetCreatureMaxManaOrStamina(int, int)
{
    CCCreatureStats *d;
    CreatureProperties *p;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        if (c->stats.Get() != 0)
        {
            d = c->stats.Get();
            float f = ReadManaOrStaminaTotal(d->properties);
            result = (int)f;
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CE90_ScriptCommand_SetCreatureMaxManaOrStamina.cpp
// FUNCTION: 0x0066CE90
int ScriptCommand::SetCreatureMaxManaOrStamina(int, int)
{
    int id;
    int amount;
    if (!g_pVirtualMachine->StackPopObject(&id))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&amount))
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (!c)
        return 0;
    if (!c->stats.Get())
        return 0;
    float f = (float)amount;
    CCCreatureStats *r = c->stats.Get();
    CreatureProperties *p = &r->properties;
    if (p->InlineSize() > 8)
    {
        CreatureProperty **slot;
        if (8 < p->InlineSize())
        {
            if (p->InlineSize() <= 8)
                _invalid_parameter_noinfo();
            slot = p->RawFirst() + 8;
        }
        else
        {
            slot = &ECBase::ECDynArray<CreatureProperty *>::s_default;
        }
        if (*slot != 0)
        {
            CreatureProperty **q = p->GetProperty(8);
            (*q)->SetBase(f);
            return 0;
        }
    }
    p->dirty = 1;
    return 0;
}

// FUNCTION: 0x0066CF60
int __stdcall GetCreatureProperty(float *out)
{
    int c;
    int mode;
    int obj;
    if (!g_pVirtualMachine->StackPopObject(&obj))
        return 0xfffffd81;
    if (!g_pVirtualMachine->StackPopInteger(&c))
        return 0xfffffd81;
    mode = 1;
    if (!g_pVirtualMachine->StackPopInteger(&mode))
        return 0xfffffd81;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (!creature)
        return 0;
    {
        SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *a = &creature->stats;
        if (a->Get())
        {
            switch (mode)
            {
            case 1: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetTotal(c);
                return 0;
            }
            case 2: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetBase(c);
                return 0;
            }
            case 3: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetCurrent(c);
                return 0;
            }
            case 4: {
                CCCreatureStats *d = a->Get();
                *out = d->properties.GetModifier(c);
                return 0;
            }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066D0A0_ScriptCommand_GETCREATUREATTRIBUTE.cpp
// FUNCTION: 0x0066D0A0
int ScriptCommand::GETCREATUREATTRIBUTE(int, int)
{
    float value = -1.0f;
    int status = GetCreatureProperty(&value);
    if (status == 0)
    {
        int v = (int)value;
        int r = g_pVirtualMachine->StackPushInteger(v);
        return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
    }
    return status;
}

// From src/Scripting/0x0066D0E0_ScriptCommand_GETCREATUREPROPERTY.cpp
// FUNCTION: 0x0066D0E0
int ScriptCommand::GETCREATUREPROPERTY(int, int)
{
    float value = -1.0f;
    int r = GetCreatureProperty(&value);
    if (r == 0)
    {
        r = g_pVirtualMachine->StackPushFloat(value);
        r = (r != 0) ? 0 : Scripting::VMError::StackOverflow;
    }
    return r;
}

// From src/Scripting/0x0066D120_ScriptCommand_GETCREATUREPROPERTYTYPE.cpp
// FUNCTION: 0x0066D120
int ScriptCommand::GETCREATUREPROPERTYTYPE(int, int)
{
    int id;
    int prop;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return Scripting::VMError::StackUnderflow;
    int value;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    value = 0;
    if (creature != 0 && creature->stats.Get() != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        value = stats->properties.ForScript_GetCreaturePropertyType(prop);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066D1C0_ScriptCommand_GETCOMMANDQUEUESIZE.cpp
// FUNCTION: 0x0066D1C0
int ScriptCommand::GETCOMMANDQUEUESIZE(int, int)
{
    unsigned int size = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    void *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        size = static_cast<CCObject *>(o)->commandQueue.GetSize();
    }
    return g_pVirtualMachine->StackPushInteger(size) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066D230_ScriptCommand_LOADCUTSCENE.cpp
// FUNCTION: 0x0066D230
int ScriptCommand::LOADCUTSCENE(int, int)
{
    ECBase::ECString name;
    int args[3];
    args[2] = -1;
    args[1] = 1;
    ScriptArray *arrays[2];
    arrays[0] = 0;
    arrays[1] = 0;
    args[0] = 0;
    int buf[6];
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    ECBase::ECString copy(name);
    if (g_pVirtualMachine->StackPopObject(&args[2]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopArray(&arrays[0]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopArray(&arrays[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;

    Resources res = Resources::Find(copy, DAT_00AF046C);
    if (res.resource == 0)
        return 0;
    {
        int size = res.Size();
        Gff4::StructReader *reader = (Gff4::StructReader *)buf;
        reader->image = (Gff4::ImageHeader *)res.Data();
        reader->imageSize = size;
        if ((unsigned char)reader->HasGff4Header())
        {
            if (EclipseGame::Get()->f208 != 0)
            {
                Gff4::ImageView *view = (Gff4::ImageView *)buf;
                Gff4::StructReader *root = (Gff4::StructReader *)((char *)buf + 8);
                view->GetRootStructReader(root);
                void *dflt = 0;
                const wchar_t *s = (const wchar_t *)root->ReadStringById(0x1389, &dflt);
                ECBase::ECString text(s);
                if (!text.empty())
                    g_pVirtualMachine->RunScript(&text, -1, 0, -1);
            }
            else
            {
                GameModeCutsceneData *cd = (GameModeCutsceneData *)GameModeCutsceneData::Create(&copy);
                if (cd != 0)
                {
                    g_clientExoApp->gameModeController->SetGameMode(5, 1, cd);
                    unsigned int n = arrays[0]->Size();
                    ScriptArray::StringArray *strs = arrays[0]->GetStringVector();
                    ScriptArray::ObjectArray *objs = arrays[1]->GetObjectVector();
                    for (unsigned int i = 0; i < n; ++i)
                    {
                        ECBase::ECString s(**(ECBase::ECString **)strs->At(i));
                        int id = *(int *)objs->At(i);
                        CutscenePlayer *player = cd->player4;
                        player->BindObjectIdToActorByTag(s, id, true);
                    }
                }
            }
            delete arrays[0];
            delete arrays[1];
        }
    }

    return 0;
}

// From src/Scripting/0x0066D580_ScriptCommand_GETNUMTACTICS.cpp
// FUNCTION: 0x0066D580
int ScriptCommand::GETNUMTACTICS(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0 && t->enabled.Get() != 0)
    {
        ECBase::ECDynArray<PartyTacticEntry *> *entries = t->tacticsList.GetValueAddress();
        int n = entries->size();
        value = n;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066D600_ScriptCommand_SETNUMTACTICS.cpp
// FUNCTION: 0x0066D600
int ScriptCommand::SETNUMTACTICS(int, int argc)
{
    int obj;
    unsigned count;
    int extra;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger((int *)&count) == 0)
        return Scripting::VMError::StackUnderflow;
    extra = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&extra) == 0)
        return Scripting::VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
    {
        ECBase::ECDynArray<PartyTacticEntry *> *v = t->tacticsList.GetValueAddress();
        int old;
        if (v->RawFirst() == 0)
            old = 0;
        else
            old = v->RawLast() - v->RawFirst();
        int diff = (int)count - old;
        t->SetNumTactics(count);
        if (diff > 0 && extra != 0)
        {
            CCParty *p = g_clientExoApp->GetParty();
            p->notifications.AddTacticsSlotAlert(obj, diff);
        }
    }
    return 0;
}

struct AddInArrayView : AddInsManager
{
    __forceinline AddInRecord &AtChecked(unsigned int n)
    {
        if (n < InlineSize())
        {
            if (!(n < InlineSize()))
                _invalid_parameter_noinfo();
            return *(this->_Myfirst + n);
        }
        return ECBase::ECDynArray<AddInRecord>::s_default;
    }
};

static __forceinline AddInRecord &PrcElem(AddInsManager &m, unsigned int n)
{
    return static_cast<AddInArrayView &>(m).AtChecked(n);
}

// FUNCTION: 0x0066D6D0
int ScriptCommand::GETPRCENABLED(int, int)
{
    unsigned int value = 0;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
    unsigned int i = 0;
    if (i < mgr->GetCount())
    {
        do
        {
            AddInRecord *rec = &PrcElem(*mgr, i);
            if (rec->w1c == name)
            {
                value = PrcElem(*mgr, i).enabled;
                if (PrcElem(*mgr, i).b15e != 0)
                {
                    if (PrcElem(*mgr, i).b15f == 0)
                        value = 0;
                }
                if (PrcElem(*mgr, i).b175 != 0)
                {
                    if (PrcElem(*mgr, i).b176 != 0)
                        break;
                }
                value = 0;
                break;
            }
            ++i;
        } while (i < mgr->GetCount());
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0066D930_ScriptCommand_ISPRCAVAILABLE.cpp
// FUNCTION: 0x0066D930
int ScriptCommand::ISPRCAVAILABLE(int, int)
{
    int available = 0;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *g = EclipseGame::Get();
            AddInsManager *mgr = g->GetAddInManager();
            int addCount = mgr->InlineSize();
            bool hasAddIns = addCount > 0;
            bool hasOffers = false;
            OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
            OfferManager *offers = f->offerMgr;
            if (offers != 0)
            {
                int n = offers->addIns0.InlineSize();
                hasOffers = n > 0;
            }
            if (hasAddIns || hasOffers)
                available = 1;
            else
                available = 0;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(available);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x0066DA00
void MapLocation::SetStatus(int status, bool flag)
{
    if (!activatedOnce && state.Get() != 2 && status == 2)
    {
        activatedOnce = 1;
        if (!flag)
            recentlyActivated.Set(true);
    }

    SmartData::Attribute<int> *current = &state;
    if (status != current->Get())
    {
        lastState = *current;
        current->Set(status);
    }
}

// From src/Scripting/0x0066DA90_ScriptCommand_INTRIGGER.cpp
// FUNCTION: 0x0066DA90
int ScriptCommand::INTRIGGER(int, int)
{
    int id;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        ECBase::ECDynArray<unsigned int> *v = &creature->triggerSet;
        if (v != 0)
            value = v->VectorContains((unsigned int &)id);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066DB20_ScriptCommand_GETSINGLENEARESTOBJECTBYTAG.cpp
// FUNCTION: 0x0066DB20
int ScriptCommand::GETSINGLENEARESTOBJECTBYTAG(int, int)
{
    int result = -1;
    ECBase::ECString tag;
    int objId;
    int type;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        CCArea *area = obj->Area();
        if (area != 0)
        {
            ECBase::ECDynArray<unsigned int> objs = area->GetNearestObjects(obj, -1, 1, &tag, -1, 0, 0, 0, type);
            if (objs.InlineSize() != 0)
                result = FirstObjectId(objs);
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0066DC90_ScriptCommand_SETWORLDMAPLOCATIONSTATUS.cpp
// FUNCTION: 0x0066DC90
int ScriptCommand::SETWORLDMAPLOCATIONSTATUS(int argc, int argCount)
{
    int obj;
    int status;
    int flagInt;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return Scripting::VMError::StackUnderflow;
    flagInt = 0;
    if (argCount > 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&flagInt) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    bool flag = flagInt != 0;
    MapLocation *loc = (MapLocation *)g_clientExoApp->GetMapLocationById(obj);
    if (loc != 0)
        loc->SetStatus(status, flag);
    return 0;
}

// FUNCTION: 0x0066DD20 ECBase::ECDynArray<CreatureTreeEntry>::DataOrNull

// FUNCTION: 0x0066DD60
bool CCCreatureStats::HasActiveModalAbility(unsigned int ability)
{
    return activeModalAbilities.VectorContains(*(int *)&ability);
}

// From src/Scripting/0x0066DD80_ScriptCommand_ISMODALABILITYACTIVE.cpp
// FUNCTION: 0x0066DD80
int ScriptCommand::ISMODALABILITYACTIVE(int, int)
{
    int flags = 0x80000000;
    int obj = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flags) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        CCCreatureStats *s = creature->stats.Get();
        int ability = flags;
        bool b = s->activeModalAbilities.VectorContains(ability);
        value = (b == true);
    }
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return (pushed != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x0066DE30
template <> void ChunkPool<Command>::Release(Command **param_1)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*param_1);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*param_1)->FreeData();
    usedCount = usedCount - 1;
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = *param_1;
    *param_1 = 0;
}

// FUNCTION: 0x0066DF50 ECBase::ECDynArray<CCItem*>::Back

// From
// src/Scripting/0x0066DFB0_CVirtualMachineCommands_DestroyGameDefinedStructure.cpp
// FUNCTION: 0x0066DFB0
void CVirtualMachineCommands::DestroyGameDefinedStructure(int type, void *obj)
{
    if (type == 0)
    {
        if (obj != 0)
        {
            delete static_cast<CScriptEvent *>(obj);
            return;
        }
        return;
    }
    else if (type == 1)
    {
        delete static_cast<CScriptLocation *>(obj);
        return;
    }
    else if (type == 2)
    {
        CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
        if (h != 0)
        {
            Command *local = static_cast<Command *>(obj);
            h->pool.Release(&local);
            return;
        }
        return;
    }
    else if (type == 3 || type == 4)
    {
        if (obj != 0)
        {
            delete static_cast<CGameEffect *>(obj);
            return;
        }
        return;
    }
}

// From src/Scripting/0x0066E040_ScriptCommand_IsPerceivingOrInAOE.cpp
// FUNCTION: 0x0066E040
int ScriptCommand::IsPerceivingOrInAOE(int param_1, int)
{
    unsigned int creatureId;
    unsigned int targetId;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject((int *)&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject((int *)&targetId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(creatureId);
    if (c != 0)
    {
        bool r;
        if (param_1 == 0xaa)
        {
            unsigned long k = targetId;
            r = c->perceivedIds.Contains(&k);
        }
        else
        {
            r = c->IsInsideTriggerOrAOE(targetId);
        }
        value = (unsigned int)r;
    }
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066E0E0_ScriptCommand_ADDCOMMAND.cpp
// FUNCTION: 0x0066E0E0
int ScriptCommand::ADDCOMMAND(int, int paramCount)
{
    int value = 0;
    Command *local_14 = 0;
    int local_10 = -1;
    CSCommandHandler *pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    int local_c;
    int local_8;
    int local_4;

    if (g_pVirtualMachine->StackPopObject(&local_c) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&local_14) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return Scripting::VMError::StackUnderflow;
    if (paramCount > 4)
    {
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0)
    {
        if (pCVar1 != 0 && local_14 != 0)
        {
            pCVar1->pool.Release(&local_14);
        }
    }
    else
    {
        local_14->isStatic = local_8;
        value = obj->AddCommand(local_14, local_4, local_10);
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066E1F0_ScriptCommand_COMMANDSTARTCONVERSATION.cpp
// FUNCTION: 0x0066E1F0
int ScriptCommand::COMMANDSTARTCONVERSATION(int, int argc)
{
    ECBase::ECString name;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopResource(&name) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    ECBase::ECString s(name);
    AIMaster *master = g_clientExoApp->aiMaster;
    Command *cmd = master->commandHandler->NewCommand();
    Command *held = cmd;
    if (selfValid == 1)
    {
        CDataArrays *arr = new CDataArrays;
        arr->SetObject(0, obj);
        arr->SetString(0, &s);
        cmd->SetType(0x12);
        cmd->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)cmd) == 0)
        return Scripting::VMError::StackOverflow;
    AIMaster *master2 = g_clientExoApp->aiMaster;
    CSCommandHandler *p2 = master2->commandHandler;
    p2->pool.Release(&held);
    return 0;
}

// From src/Game/0x0066E3A0_CommandPool_ReleaseCommand.cpp
// FUNCTION: 0x0066E3A0
void CommandPool::ReleaseCommand(void *command)
{
    if (*(Command **)command != 0)
    {
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        handler->pool.Release(static_cast<Command **>(command));
    }
}

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

// Inline helper keeping GetOrDefault inline even when std::vector<unsigned
// int>::size is specialized out-of-line.
template <class T> static __forceinline T *InlineGetOrDefault(ECBase::ECDynArray<T> &arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.InlineSize())
    {
        return &arr.CheckedAt(n);
    }
    return &ECBase::ECDynArray<T>::s_default;
}

#pragma pack(push, 1)

struct LocalRes
{
    char a;
    char b;
    char c;
    struct
    {
        int w[16];
        char tail;
    } ref; // Unconstructed ResRef representation.
};

#pragma pack(pop)

struct StoreAllocation
{
    void *memory;
    __forceinline StoreAllocation() : memory(::operator new(sizeof(Store)))
    {
    }
    __forceinline ~StoreAllocation()
    {
        ::operator delete(memory);
    }
};

__forceinline void *operator new(unsigned int, StoreAllocation &allocation) throw()
{
    return allocation.memory;
}

struct StoreConstruction
{
    StoreAllocation allocation;
    __forceinline StoreConstruction(Store *&store)
    {
        store = new (allocation) Store();
    }
};

static __forceinline Renderer::FrameBufferEffect *FindEffect(Renderer::FrameBufferEffects *effects,
                                                             const ECBase::ECString &name)
{
    return effects->Find(const_cast<ECBase::ECString *>(&name));
}

// pooledVfx's element, or the area's empty element past the end (inline in the
// exe)
static __forceinline unsigned int PooledVfxCount(ECBase::ECDynArray<PooledVfx> &vfx)
{
    return vfx.InlineSize();
}

static __forceinline PooledVfx *PooledVfxAt(ECBase::ECDynArray<PooledVfx> &vfx, unsigned int i)
{
    if (i < vfx.InlineSize())
    {
        _ReadWriteBarrier();
        return vfx.RawFirst() + i;
    }
    return &ECBase::ECDynArray<PooledVfx>::s_default;
}

class __declspec(align(16)) SegPoint : public Vector3
{
  public:
    float w;
    __forceinline SegPoint()
    {
    }
    __forceinline SegPoint(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

static __forceinline unsigned int GetDword(Gff4::BlockRef *b, unsigned int id, unsigned int def)
{
    return b->GetRawDword(id, &def);
}

static __forceinline Gff4::RefOut GetGenericElem(Gff4::BlockRef &b, unsigned int i)
{
    unsigned int out[2];
    return *static_cast<Gff4::RefOut *>(b.GetGenericListElement(out, i));
}

static __forceinline Gff4::StructReader &GetRootReader(Gff4::ImageView &img, unsigned int (&buf)[4])
{
    return *static_cast<Gff4::StructReader *>(img.GetRootStructReader(buf));
}

static __forceinline CCSoundObject *NewSound(int id)
{
    return new CCSoundObject(id);
}

static __forceinline CCWayPoint *NewWayPoint(unsigned int id)
{
    return new CCWayPoint(id);
}

static __forceinline CCAreaOfEffectObject *NewAreaEffect(unsigned int id)
{
    return new CCAreaOfEffectObject(id);
}

static __forceinline void CopyIterator(CCArea::DoorMap::Iterator &to, const CCArea::DoorMap::Iterator &from)
{
    to.it = from.it;
    to.valid = from.valid;
}

namespace RaycastWalk
{
__declspec(align(16)) struct Vector3 : ::Vector3
{
    float w;
};

} // namespace RaycastWalk

typedef RaycastWalk::Vector3 SegmentVector;

struct Pos3
{
    float x, y, z;
};

struct HitInfo
{
    int pad0;
    unsigned flags; // +4
    Pos3 pos;       // +8
    Pos3 normal;    // +0x14
    int collisionMask;
    Physics::ISimulatable *ownerSimulatable; // +0x24
    int pad28[6];
    int hitFlag;
    int surfaceFlag;
};

__forceinline Math::CollisionOutputParameter *GetHit(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                     unsigned i)
{
    return hits.RawFirst() && i < hits.Count() ? hits.RawFirst() + i
                                               : &ECBase::ECDynArray<Math::CollisionOutputParameter>::s_default;
}

struct Frame
{
    ECBase::ECDynArray<Math::CollisionOutputParameter> hits;
    SegmentVector vv;
    __forceinline Frame() : hits(0)
    {
    }
};

static __forceinline ECBase::ECDynArray<unsigned int> *NewPool()
{
    return new ECBase::ECDynArray<unsigned int>(0);
}

static __forceinline void InsertPool(CCArea::CreaturePoolMap &pools, const ECBase::ECString &key,
                                     ECBase::ECDynArray<unsigned int> *ids)
{
    pools.Insert(key, ids);
}

static __forceinline void PutPool(CCArea::CreaturePoolMap &pools, const ECBase::ECString &key,
                                  ECBase::ECDynArray<unsigned int> *value)
{
    ECBase::ECDynArray<unsigned int> *pool = value;
    for (unsigned int i = 0; i < pool->size(); ++i)
        (*pool)[i] = 0xffffffffu;
    pools.Insert(key, value);
}

template <class T> __forceinline void RegisterAreaAttribute(CCArea *area, const wchar_t *text, T *attr)
{
    ECBase::ECString name(text);
    unsigned key = Crc32Wide(name.c_str(), name.size());
    area->AddMember(key, attr);
    area->SetMemberName(&name, key);
}

__declspec(align(16)) struct LosVec4
{
    float x, y, z, w;
    __forceinline LosVec4 operator-(const LosVec4 &o) const
    {
        LosVec4 r;
        *(__m128 *)&r.x = _mm_sub_ps(*(__m128 *)&x, *(__m128 *)&o.x);
        return r;
    }
};

class EventListenerEntry : public EventListener
{
};

static __forceinline bool LoadPathfindGrid(CCArea *self, Pathfinding::World *world, Gff4::StructReader &reader,
                                           void *field, const ECBase::ECString &name)
{
    unsigned int nameId = (unsigned int)name.c_str();
    unsigned int a = self->CGameObject_data.Get();
    unsigned int b = self->CGameObject_data.Get();
    const Gff4::StructReader *s = &reader.GetStructField(static_cast<Gff4::Field *>(field));
    return world->AddAreaGrid(b, a, *reinterpret_cast<const Pathfinding::AreaGridBounds *>(s), nameId);
}

template <class T> static __forceinline T *InlineData(ECBase::ECDynArray<T> &arr)
{
    if (arr.RawFirst() == 0 || arr.InlineSize() == 0)
        return 0;
    T *p = arr.RawFirst();
    if (p > arr.RawLast())
        _invalid_parameter_noinfo();
    if (p >= arr.RawLast())
        _invalid_parameter_noinfo();
    return p;
}

static __forceinline void WaitForTemplateRimStr(const ECBase::ECString &name)
{
    SpellRimSlots::WaitForTemplateRim(const_cast<ECBase::ECString *>(&name));
}

static __forceinline void PushBackInline(std::vector<unsigned int> *vec, unsigned int *v)
{
    ECBase::ECDynArray<unsigned int> *arr = static_cast<ECBase::ECDynArray<unsigned int> *>(vec);
    unsigned int s = arr->InlineSize();
    if (s < arr->capacity())
    {
        unsigned int *l = arr->RawLast();
        *l = *v;
        arr->RawLastRef() = l + 1;
    }
    else
    {
        vec->insert(vec->end(), *v);
    }
}

static __forceinline void CopyLocString(LocString &dst, const LocString &src)
{
    dst.resolved = src.resolved;
    dst.stringId = src.stringId;
    dst.text = src.text;
    dst.tlkFlag = src.tlkFlag;
    dst.hasText = src.hasText;
    dst.isLiteral = src.isLiteral;
}

struct ExpansionEntry
{
    LocString name;
    int id;
};

static __forceinline bool Within(float target, double hit)
{
    return target - (double)1e-6f <= hit && hit <= target + (double)1e-6f;
}

namespace SaveSchema
{
unsigned int __cdecl MakeCRE1Template(void *a);

unsigned int __cdecl MakeAOE1Template(void *a);

void *__cdecl MakeWPT1Template(void *a);

unsigned int __cdecl MakeSTO1Template(void *a);

} // namespace SaveSchema

static __forceinline const Math::Vector4f &CreatureNodePosition(const IKDNode *node)
{
    return static_cast<const CCCreature *>(static_cast<const KDCreatureNode *>(node)->creature)->position;
}

struct CompareByX
{
    bool operator()(const IKDNode *a, const IKDNode *b) const
    {
        return CreatureNodePosition(a).x < CreatureNodePosition(b).x;
    }
};

struct CompareByY
{
    bool operator()(const IKDNode *a, const IKDNode *b) const
    {
        return CreatureNodePosition(a).y < CreatureNodePosition(b).y;
    }
};

template <class P> static __forceinline void SortRange(IKDNode **first, IKDNode **last, P pred)
{
    std::_Sort(first, last, last - first, pred);
}

static __forceinline IKDNode **InlineCheckedBegin(ECBase::ECDynArray<IKDNode *> &v)
{
    IKDNode **p = v.RawFirst();
    if (p > v.RawLast())
        _invalid_parameter_noinfo();
    return p;
}

static __forceinline IKDNode **InlineCheckedEnd(ECBase::ECDynArray<IKDNode *> &v)
{
    IKDNode **p = v.RawLast();
    if (v.RawFirst() > p)
        _invalid_parameter_noinfo();
    return p;
}

template <class P> static __forceinline void SortCreatureNodes(ECBase::ECDynArray<IKDNode *> &v, P pred)
{
    SortRange(InlineCheckedBegin(v), InlineCheckedEnd(v), pred);
}

// FUNCTION: 0x0066E3D0
void *CCArea::GetTeam(int teamId, int teamType)
{
    return GetTeamMapForType(teamType)->FindValue(teamId);
}

// From src/Scripting/0x0066E3F0_ScriptCommand_SETLOCALCOMMAND.cpp
// FUNCTION: 0x0066E3F0
int ScriptCommand::SETLOCALCOMMAND(int, int)
{
    Command *cmd;
    int objectId;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)(int *)&cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = (CGameObject *)g_clientExoApp->GetGameObjectById(objectId);
    if (obj)
    {
        ScriptVariableTable *table;
        if (obj->objectType == 4)
        {
            int sub = obj->AsArea();
            table = (ScriptVariableTable *)(sub + 0x260);
        }
        else if (obj->objectType == 3)
        {
            int sub = obj->AsModule();
            table = (ScriptVariableTable *)(sub + 0x394);
        }
        else
        {
            table = 0;
            if (obj->AsObject() != 0)
            {
                table = GetVariables(obj->AsObject(), &CCObject::scriptVariables);
            }
        }
        if (table)
        {
            // This header has no default constructor; the original key is
            // uninitialized storage.
            RawScriptVariableKey keyStorage;
            ScriptVariableKey &key = keyStorage.ref();
            key.ScriptVariableKey_wstring(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            table->ForScript_SetLocalCommand(&key, cmd, 0, true);
        }
    }
    ((CommandPool *)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066E570_ScriptCommand_GETTEAM.cpp
// FUNCTION: 0x0066E570
int ScriptCommand::GETTEAM(int, int argc)
{
    int team = g_invalidTeamId;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return VMError::StackUnderflow;
    int teamType = 6;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&teamType) == 0)
            return VMError::StackUnderflow;
        double l = log((double)teamType);
        teamType = (int)(l / log(2.0)) + 1;
    }
    ScriptArray *param = 0;
    if (team != g_invalidTeamId)
    {
        CCModule *m = g_clientExoApp->GetModule();
        if (m)
        {
            CCArea *area = m->CurrentArea();
            if (area)
            {
                ScriptArray::ObjectArray *members =
                    static_cast<ScriptArray::ObjectArray *>(area->GetTeam(team, teamType));
                if (members)
                    param = new ScriptArray(members);
            }
        }
    }
    if (!param)
        param = new ScriptArray(ScriptArray::kObject);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return VMError::StackOverflow;
    if (param)
        delete param;
    return 0;
}

// FUNCTION: 0x0066E710
int ScriptCommand::COMMANDATTACK(int, int argc)
{
    int ival;
    Command *made = 0;
    Command *cmd = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    ival = 0;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&ival) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    if (handler != 0)
    {
        made = handler->NewCommand();
        cmd = made;
        if (made != 0)
        {
            CDataArrays *arr = new CDataArrays();
            arr->SetObject(0, obj);
            arr->SetInteger(2, ival);
            made->SetType(1);
            made->data = arr;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, made) == 0)
        return Scripting::VMError::StackOverflow;
    ((CommandPool *)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066E860_ScriptCommand_COMMANDDEATHBLOW.cpp
// FUNCTION: 0x0066E860
int ScriptCommand::COMMANDDEATHBLOW(int, int argc)
{
    CommandPool *self = (CommandPool *)this;
    int value = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *pool = master->commandHandler;
    Command *cmd = 0;
    argc = (int)cmd;
    if (pool != 0)
    {
        cmd = pool->NewCommand();
        argc = (int)cmd;
        if (cmd != 0)
        {
            CDataArrays *arr = new CDataArrays();
            arr->SetInteger(0, value);
            arr->SetObject(0, (unsigned int)obj);
            cmd->data = arr;
            cmd->SetType('&');
            cmd->isStatic = 1;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    self->ReleaseCommand(&argc);
    return 0;
}

// CommandPool::ReleaseCommand (0x0066E3A0) is a __thiscall that ignores ECX
// and releases through g_clientExoApp->aiMaster->commandHandler->pool.
static __forceinline void ReleaseCommandSlot(ScriptCommand *self, void *cmd)
{
    reinterpret_cast<CommandPool *>(self)->ReleaseCommand(cmd);
}

// From src/Scripting/0x0066E9D0_ScriptCommand_COMMANDTURN.cpp
// FUNCTION: 0x0066E9D0
int ScriptCommand::COMMANDTURN(int, int)
{
    float angle = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return Scripting::VMError::StackUnderflow;
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *pool = ai->commandHandler;
    Command *cmd = 0;
    Command *held = 0;
    if (pool != 0)
    {
        cmd = pool->NewCommand();
        held = cmd;
        if (cmd != 0)
        {
            CDataArrays *d = new CDataArrays();
            Math::Vector4f v;
            Vector3::FromAngle(&v.x, angle);
            v.y = v.y * -1.0;
            d->SetVector(0, &v);
            cmd->data = d;
            cmd->SetType(0x29);
            cmd->isStatic = 0;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &held);
    return 0;
}

// From src/Scripting/0x0066EB20_ScriptCommand_REMOVECOMMAND.cpp
// FUNCTION: 0x0066EB20
int ScriptCommand::REMOVECOMMAND(int, int)
{
    int obj;
    unsigned short *cmd;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->ForScript_RemoveCommand(*cmd);
    ReleaseCommandSlot(this, &cmd);
    return 0;
}

// From src/Scripting/0x0066EBA0_ScriptCommand_GETCOMMANDTYPE.cpp
// FUNCTION: 0x0066EBA0
int ScriptCommand::GETCOMMANDTYPE(int, int)
{
    int cmd = 0;
    unsigned char type = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    if (cmd != 0)
        type = *(unsigned char *)(cmd + 2);
    if (g_pVirtualMachine->StackPushInteger(type) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &cmd);
    return 0;
}

// From src/Scripting/0x0066EC10_ScriptCommand_GETCOMMANDPRIORITY.cpp
// FUNCTION: 0x0066EC10
int ScriptCommand::GETCOMMANDPRIORITY(int, int)
{
    int cmd = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &cmd);
    return 0;
}

// From src/Scripting/0x0066EC70_ScriptCommand_GETCOMMANDINT.cpp
// FUNCTION: 0x0066EC70
int ScriptCommand::GETCOMMANDINT(int, int)
{
    int value = 0;
    int cmd = 0;
    int idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (cmd != 0)
        value = ((CDataArrays *)*(int *)(cmd + 4))->GetInteger(idx);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &cmd);
    return 0;
}

// From src/Scripting/0x0066ED10_ScriptCommand_SETCOMMANDINT.cpp
// FUNCTION: 0x0066ED10
int ScriptCommand::SETCOMMANDINT(int, int)
{
    int local_c = 0;
    int local_4 = 0;
    int local_8 = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&local_c) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_8) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return Scripting::VMError::StackUnderflow;
    if (local_c != 0)
        (*(CDataArrays **)(local_c + 4))->SetInteger(local_4, local_8);
    ((CommandPool *)this)->ReleaseCommand(&local_c);
    return 0;
}

// From src/Scripting/0x0066EDB0_ScriptCommand_GETCOMMANDFLOAT.cpp
// FUNCTION: 0x0066EDB0
int ScriptCommand::GETCOMMANDFLOAT(int, int)
{
    float result = 0.0f;
    Command *obj = 0;
    int index = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)(int *)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    if (obj != 0)
        result = obj->data->GetFloat(index);
    if (g_pVirtualMachine->StackPushFloat(result) == 0)
        return -638;
    ((CommandPool *)(this))->ReleaseCommand(&obj);
    return 0;
}

// From src/Scripting/0x0066EE60_ScriptCommand_SETCOMMANDFLOAT.cpp
// FUNCTION: 0x0066EE60
int ScriptCommand::SETCOMMANDFLOAT(int, int)
{
    Command *cs;
    float f;
    int idx;
    f = 0.0f;
    cs = 0;
    idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cs) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cs != 0)
        cs->data->SetFloat(idx, f);
    if (g_pVirtualMachine->StackPushEngineStructure(2, cs) == 0)
        return -638;
    reinterpret_cast<CommandPool *>(this)->ReleaseCommand(&cs);
    return 0;
}

// From src/Scripting/0x0066EF20_ScriptCommand_GETCOMMANDOBJECT.cpp
// FUNCTION: 0x0066EF20
int ScriptCommand::GETCOMMANDOBJECT(int, int)
{
    Command *local8 = 0;
    int local4 = 0;
    int value = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)(int *)&local8) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local4) == 0)
        return Scripting::VMError::StackUnderflow;
    if (local8 != 0)
        value = local8->data->GetObject(local4);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &local8);
    return 0;
}

// From src/Scripting/0x0066EFC0_ScriptCommand_SETCOMMANDOBJECT.cpp
// FUNCTION: 0x0066EFC0
int ScriptCommand::SETCOMMANDOBJECT(int, int)
{
    int local_c = 0;
    int local_4 = 0;
    int local_8 = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&local_c) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&local_8) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return Scripting::VMError::StackUnderflow;
    if (local_c != 0)
    {
        CDataArrays *arr = *(CDataArrays **)(local_c + 4);
        arr->SetObject(local_4, local_8);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)local_c) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &local_c);
    return 0;
}

// From src/Scripting/0x0066F080_ScriptCommand_COMMANDMOVETOLOCATION.cpp
// FUNCTION: 0x0066F080
int ScriptCommand::COMMANDMOVETOLOCATION(int, int argc)
{
    struct Defaults
    {
        Command *command;
        int flag;
    };
    Defaults defaults = Defaults();
    Command *cmd = defaults.command;
    Command *held = cmd;
    int mode = 1;
    int flag = defaults.flag;
    CScriptLocation *args;
    CommandPool *self = (CommandPool *)this;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&args) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *pool = master->commandHandler;
    if (pool != 0)
    {
        cmd = pool->NewCommand();
        held = cmd;
        CDataArrays *arr = new CDataArrays();
        arr->SetFlag(1, mode);
        arr->SetFlag(10, flag);
        Math::Vector4f v1;
        v1.x = args->position.x;
        v1.y = args->position.y;
        v1.z = args->position.z;
        arr->SetVector(0, &v1);
        Math::Vector4f v2;
        v2.x = args->orientation.x;
        v2.y = args->orientation.y;
        v2.z = args->orientation.z;
        arr->SetVector(1, &v2);
        cmd->SetType(0x14);
        cmd->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    if (args != 0)
    {
        delete args;
        args = 0;
    }
    self->ReleaseCommand(&held);
    return 0;
}

// FUNCTION: 0x0066F260
int ScriptCommand::COMMANDMOVETOOBJECT(int, int)
{
    Command *command = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag1;
    if (g_pVirtualMachine->StackPopInteger(&flag1) == 0)
        return Scripting::VMError::StackUnderflow;
    float minDist;
    if (g_pVirtualMachine->StackPopFloat(&minDist) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag5;
    if (g_pVirtualMachine->StackPopInteger(&flag5) == 0)
        return Scripting::VMError::StackUnderflow;
    float maxDist = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&maxDist) == 0)
        return Scripting::VMError::StackUnderflow;
    if (maxDist < minDist)
        maxDist = minDist;

    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    if (handler != 0)
    {
        command = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        data->SetObject(0, obj);
        data->SetFlag(1, flag1);
        data->SetFloat(0, maxDist);
        data->SetFloat(1, minDist);
        data->SetFlag(5, flag5);
        command->SetType(0x15);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &command);
    return 0;
}

// FUNCTION: 0x0066F430
int ScriptCommand::COMMANDMOVEAWAYFROMOBJECT(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    float dist = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&dist) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;

    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    Command *command = 0;
    if (handler != 0)
    {
        command = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        data->SetObject(0, obj);
        data->SetFlag(1, flag);
        data->SetFloat(0, 0.5f);
        data->SetFloat(1, 0.0f);
        data->SetFloat(4, dist);
        data->SetFlag(5, 1);
        command->SetType(0x15);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &command);
    return 0;
}

// FUNCTION: 0x0066F5C0
int ScriptCommand::COMMANDFLY(int, int argc)
{
    CScriptLocation *loc = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&loc) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag = 0;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *command = handler->NewCommand();
    command->SetType(0x2a);
    command->isStatic = 1;
    CDataArrays *data = new CDataArrays();
    Math::Vector4f v1;
    v1.x = loc->position.x;
    v1.y = loc->position.y;
    v1.z = loc->position.z;
    data->SetVector(0, &v1);
    Math::Vector4f v2;
    v2.x = loc->orientation.x;
    v2.y = loc->orientation.y;
    v2.z = loc->orientation.z;
    data->SetVector(1, &v2);
    data->SetFlag(0, flag != 0);
    command->data = data;
    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return Scripting::VMError::StackOverflow;
    if (loc != 0)
    {
        delete loc;
        loc = 0;
    }
    ReleaseCommandSlot(this, &command);
    return 0;
}

// FUNCTION: 0x0066F770
int ScriptCommand::COMMANDUSEOBJECT(int, int)
{
    int objectId;
    int useOption;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&useOption) == 0)
        return Scripting::VMError::StackUnderflow;

    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    CDataArrays *data = 0;
    Command *command = 0;
    if (handler != 0)
    {
        command = handler->NewCommand();
        data = new CDataArrays();
        data->SetObject(0, objectId);
        data->SetInteger(0, useOption);
        command->SetType(0x1f);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &command);
    return 0;
}

// From src/Scripting/0x0066F8B0_ScriptCommand_CommandEquipOrUnequipItem.cpp
// FUNCTION: 0x0066F8B0
int ScriptCommand::CommandEquipOrUnequipItem(int argc, int unused)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *pool = master->commandHandler;
    CDataArrays *data = 0;
    Command *made = 0;
    Command *cmd = 0;
    if (pool)
    {
        Command *active = pool->NewCommand();
        cmd = active;
        data = new CDataArrays();
        data->SetObject(0, obj);
        if (argc == 0x232)
        {
            argc = 0;
            int slot = -1;
            if (!this->PopEquipSlotAndWeaponSet(&argc, &slot))
                return Scripting::VMError::StackUnderflow;
            data->SetInteger(0, argc);
            data->SetInteger(1, slot);
            active->SetType(0x1d);
        }
        else
        {
            active->SetType(0x1e);
        }
        active->data = data;
        made = active;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)made) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &cmd);
    return 0;
}

// From src/Scripting/0x0066FA20_ScriptCommand_COMMANDSWITCHWEAPONSET.cpp
// FUNCTION: 0x0066FA20
int ScriptCommand::COMMANDSWITCHWEAPONSET(int, int)
{
    CommandPool *pool = (CommandPool *)this;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    AIMaster *master = g_clientExoApp->aiMaster;
    Command *cmd = master->commandHandler->NewCommand();
    Command *ref = cmd;
    CDataArrays *arr = new CDataArrays();
    arr->SetInteger(0, value);
    cmd->SetType('(');
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)cmd) == 0)
        return Scripting::VMError::StackOverflow;
    pool->ReleaseCommand(&ref);
    return 0;
}

// From
// src/Scripting/0x0066FB30_ScriptCommand_CommandSheatheOrUnsheatheWeapons.cpp
// FUNCTION: 0x0066FB30
int ScriptCommand::CommandSheatheOrUnsheatheWeapons(int param_1, int argc)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    Command *cmd = master->commandHandler->NewCommand();
    Command *held = cmd;
    CDataArrays *arr = new CDataArrays();
    if (argc == 0)
    {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    }
    else
    {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    }
    cmd->SetType(0x27);
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ((CommandPool *)this)->ReleaseCommand(&held);
    return 0;
}

struct CmdHolder
{
    Command *value;
};

static __forceinline CmdHolder EmptyCmdHolder()
{
    return CmdHolder();
}

// From src/Scripting/0x0066FC20_ScriptCommand_COMMANDPLAYANIMATION.cpp
// FUNCTION: 0x0066FC20
int ScriptCommand::COMMANDPLAYANIMATION(int, int argc)
{
    int useDefault;
    int animation = 0;
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *holder;
    CmdHolder command = EmptyCmdHolder();
    holder = command.value;
    if (g_pVirtualMachine->StackPopInteger(&animation) == 0)
        return Scripting::VMError::StackUnderflow;
    int animationOption = 0;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&animationOption) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int animationFlag = 0;
    if (argc > 2)
    {
        CVirtualMachine *vm = g_pVirtualMachine;
        if (vm->StackPopInteger(&animationFlag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    useDefault = 1;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopInteger(&useDefault) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    if (handler != 0)
    {
        command.value = handler->NewCommand();
        holder = command.value;
        CDataArrays *data = new CDataArrays();
        int flag = 0;
        if (useDefault == 0)
            flag = 2;
        data->SetInteger(0, animation);
        data->SetInteger(2, animationOption);
        data->SetInteger(7, flag);
        data->SetFlag(4, animationFlag);
        command.value->SetType(0x0e);
        command.value->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, command.value) == 0)
        return Scripting::VMError::StackOverflow;
    ((CommandPool *)this)->ReleaseCommand(&holder);
    return 0;
}

// From src/Scripting/0x0066FDB0_ScriptCommand_COMMANDWAIT.cpp
// FUNCTION: 0x0066FDB0
int ScriptCommand::COMMANDWAIT(int, int)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    CmdHolder current = EmptyCmdHolder();
    Command *saved = current.value;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (handler != 0)
    {
        current.value = handler->NewCommand();
        saved = current.value;
        CDataArrays *data = new CDataArrays();
        if (f <= 0.0f)
            f = 0.0f;
        int ms = (int)(f * 1000.0);
        data->SetInteger(0, ms);
        current.value->SetType(13);
        current.value->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)current.value) == 0)
        return Scripting::VMError::StackOverflow;
    ((CommandPool *)this)->ReleaseCommand(&saved);
    return 0;
}

// From src/Scripting/0x0066FEF0_ScriptCommand_COMMANDJUMPTOOBJECT.cpp
// FUNCTION: 0x0066FEF0
int ScriptCommand::COMMANDJUMPTOOBJECT(int, int)
{
    CSCommandHandler *pool;
    {
        AIMaster *master = g_clientExoApp->aiMaster;
        pool = master->commandHandler;
    }
    int obj;
    CmdHolder current = EmptyCmdHolder();
    Command *rel[1];
    ScriptCommand *self = this;
    rel[0] = current.value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (pool != 0)
    {
        current.value = pool->NewCommand();
        rel[0] = current.value;
        CDataArrays *arr = new CDataArrays();
        arr->SetObject(0, obj);
        current.value->SetType(9);
        current.value->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)current.value) == 0)
        return Scripting::VMError::StackOverflow;
    ((CommandPool *)self)->ReleaseCommand(rel);
    return 0;
}

// From src/Scripting/0x00670010_ScriptCommand_COMMANDJUMPTOLOCATION.cpp
// FUNCTION: 0x00670010
int ScriptCommand::COMMANDJUMPTOLOCATION(int, int)
{
    CSCommandHandler *handler;
    {
        AIMaster *master = g_clientExoApp->aiMaster;
        handler = master->commandHandler;
    }
    CScriptLocation *params;
    Command *cmd = 0;
    Command *cmds[1];
    ScriptCommand *self = this;
    cmds[0] = cmd;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&params) == 0)
        return Scripting::VMError::StackUnderflow;
    if (handler != 0)
    {
        cmd = handler->NewCommand();
        cmds[0] = cmd;
        CDataArrays *arrays = new CDataArrays();
        Math::Vector4f v1;
        v1.x = params->position.x;
        v1.y = params->position.y;
        v1.z = params->position.z;
        arrays->SetVector(0, &v1);
        Math::Vector4f v2;
        v2.x = params->orientation.x;
        v2.y = params->orientation.y;
        v2.z = params->orientation.z;
        arrays->SetVector(1, &v2);
        arrays->SetFlag(0, 1);
        arrays->SetObject(0, params->area);
        cmd->SetType(10);
        cmd->data = arrays;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    if (params != 0)
    {
        delete params;
        params = 0;
    }
    ReleaseCommandSlot(self, cmds);
    return 0;
}

// FUNCTION: 0x006701B0
int ScriptCommand::COMMANDUSEABILITY(int, int)
{
    Math::Vector4f pos(0.0f, 0.0f, 0.0f);
    int abilityId = 0;
    int targetId = -1;
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *cmd = 0;

    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return Scripting::VMError::StackUnderflow;

    float range = -1.0f;
    if (g_pVirtualMachine->StackPopFloat(&range) == 0)
        return Scripting::VMError::StackUnderflow;

    ECBase::ECString argument;
    if (g_pVirtualMachine->StackPopString(&argument) == 0)
        return Scripting::VMError::StackUnderflow;

    if (handler != 0)
    {
        cmd = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        data->SetInteger(0, abilityId);
        data->SetObject(0, targetId);
        data->SetVector(0, &pos);
        data->SetFloat(0, range);
        data->SetObject(1, -1);
        data->SetString(0, &argument);
        cmd->SetType(ScriptConst::COMMAND_TYPE_USE_ABILITY);
        cmd->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &cmd);
    return Scripting::VMError::Success;
}

// FUNCTION: 0x006703C0
int ScriptCommand::COMMANDDOFUNCTION(int, int)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *command = 0;
    CVirtualMachineScript *script;
    if (!g_pVirtualMachine->StackPopCommand(&script))
        return Scripting::VMError::StackUnderflow;

    if (handler)
    {
        command = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        command->SetType(6);
        command->data = data;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(2, command))
        return Scripting::VMError::StackOverflow;
    if (command)
        ReleaseCommandSlot(this, &command);
    return 0;
}

// From src/Scripting/0x006704D0_ScriptCommand_COMMANDDOEVENT.cpp
// FUNCTION: 0x006704D0
int ScriptCommand::COMMANDDOEVENT(int, int)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    Command *command = 0;
    CScriptEvent *ev;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&ev) == 0)
        return Scripting::VMError::StackUnderflow;
    if (ev != 0)
    {
        delete ev;
        ev = 0;
    }
    if (handler != 0)
    {
        command = handler->NewCommand();
        new CDataArrays();
        command->SetType(0x24);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommandSlot(this, &command);
    return 0;
}

// From src/AI/0x006705F0_AIMaster_AppendCommaText.cpp
// FUNCTION: 0x006705F0
void AIMaster::AppendCommaText(const ECBase::ECString &text)
{
    if (recordScriptNames != 0)
    {
        scriptNames = (scriptNames + text) + L',';
    }
}

namespace
{
struct CreatureIdIterator
{
    const void *container;
    unsigned int *ptr;
    __forceinline CreatureIdIterator(unsigned int *p, const void *v) : ptr(p), container(v)
    {
    }
    __forceinline CreatureIdIterator &operator+=(int n)
    {
        ptr += n;
        return *this;
    }
    __forceinline CreatureIdIterator operator+(int n) const
    {
        CreatureIdIterator t = *this;
        return t += n;
    }
};

} // namespace

static __forceinline unsigned int &CreatureIdAt(ECBase::ECDynArray<unsigned int> *v, unsigned int i)
{
    if (i < v->InlineSize())
    {
        if (!(i < v->InlineSize()))
            _invalid_parameter_noinfo();
        return *(CreatureIdIterator(v->RawFirst(), v) + i).ptr;
    }
    return ECBase::ECDynArray<unsigned int>::s_default;
}

namespace World_Update
{
extern const int s_phaseBudgetsMicroseconds[5];

}

static __forceinline bool DiffersFrom(ECBase::ECString *a, const ECBase::ECString &b)
{
    return a->operator!=(const_cast<ECBase::ECString *>(&b));
}

// FUNCTION: 0x00670940
void CVirtualMachineCommands::ReportMessage(void *text)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    bool differs = DiffersFrom((ECBase::ECString *)text, "");
    if (differs)
    {
        master->AppendCommaText(*(ECBase::ECString *)text);
    }
}

// FUNCTION: 0x006709D0 std::vector<EffectMatcher>::insert
// FUNCTION: 0x00670A80 std::vector<EffectMatcher>::push_back

template <> inline ECBase::ECDynArray<EffectMatcher>::ECDynArray(const EffectMatcher *, unsigned int)
{
}

// FUNCTION: 0x00670B20 EffectMatcherVector::EffectMatcherVector
EffectMatcherVector::EffectMatcherVector(unsigned int count)
    : ECBase::ECDynArray<EffectMatcher>(static_cast<const EffectMatcher *>(0), 0)
{
    if (count > 0)
    {
        this->resize(count, EffectMatcher());
    }
}

// FUNCTION: 0x00670BA0
void ThreatTable::Resize(int n)
{
    entries.resize(n, MakeDefaultThreatEntry());
}

// From src/Scripting/0x00670BE0_ScriptCommand_GETITEMSUBITEMS.cpp
// FUNCTION: 0x00670BE0 ScriptCommand::GETITEMSUBITEMS
int ScriptCommand::GETITEMSUBITEMS(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        ECBase::ECDynArray<unsigned int> *items = item->runeSlots.GetValueAddress();
        ScriptArray *arr = new ScriptArray(items);
        if (g_pVirtualMachine->StackPushArray(arr) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else
    {
        ECBase::ECDynArray<unsigned int> list;
        ScriptArray *arr2 = new ScriptArray(&list);
        if (g_pVirtualMachine->StackPushArray(arr2) == 0)
            return Scripting::VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x00670D40 ScriptCommand::GETPERCEIVEDCREATURELIST
int ScriptCommand::GETPERCEIVEDCREATURELIST(int, int)
{
    int objectId;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> list;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        if (obj->GetCreature() != 0)
        {
            list = obj->GetCreature()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray *arr = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(arr) == 0)
        return Scripting::VMError::StackOverflow;
    delete arr;
    return 0;
}

// From src/Scripting/0x00670EB0_ScriptCommand_FilterOrGetObjectsInShape.cpp
// FUNCTION: 0x00670EB0 ScriptCommand::FilterOrGetObjectsInShape
int ScriptCommand::FilterOrGetObjectsInShape(int command, int argc)
{
    ScriptArray *input = 0;
    if (command == 0xc5 && !g_pVirtualMachine->StackPopArray(&input))
        return Scripting::VMError::StackUnderflow;
    int mask = 0x80000000;
    if (!g_pVirtualMachine->StackPopInteger(&mask))
        return Scripting::VMError::StackUnderflow;
    int shape = 0x80000000;
    if (!g_pVirtualMachine->StackPopInteger(&shape))
        return Scripting::VMError::StackUnderflow;
    CScriptLocation *loc = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(1, (void **)&loc))
        return Scripting::VMError::StackUnderflow;
    float unusedParamC = 65505.0f, reach, coneAngleOrRadius;
    if (!g_pVirtualMachine->StackPopFloat(&coneAngleOrRadius))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopFloat(&reach))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopFloat(&unusedParamC))
        return Scripting::VMError::StackUnderflow;
    int alive = 0;
    if ((command == 0x2a1 && argc > 6) || (command == 0xc5 && argc > 7))
    {
        if (!g_pVirtualMachine->StackPopInteger(&alive))
            return Scripting::VMError::StackUnderflow;
    }
    ECBase::ECDynArray<unsigned int> *objects = 0;
    if (input)
        objects = new ECBase::ECDynArray<unsigned int>(*input->GetObjectVector());
    else if (loc)
    {
        unsigned int areaId = loc->area;
        CCArea *area = g_clientExoApp->GetAreaById(areaId);
        if (area)
            objects = new ECBase::ECDynArray<unsigned int>(area->objectIds);
    }
    if (objects)
    {
        unsigned int index = 0;
        if (objects->size() > index)
        {
            do
            {
                CClientExoApp *app = g_clientExoApp;
                CCObject *obj = app->GetObjectById(*(unsigned int *)objects->At(index));
                char keep = 0;
                if (obj && (unsigned char)obj->IsActive() && obj->IsOfTypeMask(mask) &&
                    (!alive || !obj->ForScript_IsDead()))
                {
                    switch (shape)
                    {
                    case ScriptConst::SHAPE_CONE: {
                        Math::Vector4f d, p;
                        d.x = loc->orientation.x;
                        d.y = loc->orientation.y;
                        d.z = loc->orientation.z;
                        p.x = loc->position.x;
                        p.y = loc->position.y;
                        p.z = loc->position.z;
                        keep =
                            Geometry::InCone2D(&obj->position, obj->PersonalSpace(), &p, &d, coneAngleOrRadius, reach);
                        break;
                    }
                    case ScriptConst::SHAPE_SPHERE: {
                        Math::Vector4f p;
                        p.x = loc->position.x;
                        p.y = loc->position.y;
                        p.z = loc->position.z;
                        keep =
                            (char)Geometry::WithinRadius2D(&obj->position, obj->PersonalSpace(), &p, coneAngleOrRadius);
                        break;
                    }
                    }
                }
                if (keep)
                    ++index;
                else
                    objects->RemoveAt(index);
            } while (index < objects->size());
        }
    }
    else
        objects = new ECBase::ECDynArray<unsigned int>();
    ScriptArray result(objects);
    if (!g_pVirtualMachine->StackPushArray(&result))
        return Scripting::VMError::StackOverflow;
    if (input)
    {
        delete input;
        input = 0;
    }
    if (loc)
    {
        delete loc;
        loc = 0;
    }
    delete objects;
    return 0;
}

static __forceinline int GetLocationArea(const CScriptLocation *loc)
{
    return loc->area;
}

// From src/Scripting/0x006712F0_ScriptCommand_GETCREATURESINMELEERING.cpp
// FUNCTION: 0x006712F0 ScriptCommand::GETCREATURESINMELEERING
int ScriptCommand::GETCREATURESINMELEERING(int, int argc)
{
    int objectId = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    float start = 0.0f;
    float end = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&start) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&end) == 0)
        return Scripting::VMError::StackUnderflow;
    int hostileOnly = 0;
    if (g_pVirtualMachine->StackPopInteger(&hostileOnly) == 0)
        return Scripting::VMError::StackUnderflow;
    int ringIndex = 0;
    if (argc > 4)
    {
        if (g_pVirtualMachine->StackPopInteger(&ringIndex) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    ECBase::ECDynArray<unsigned int> bodies(0);
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
    {
        float angle = Vector3::SignedAngleBetween(&creature->orientation, Vector3::UnitY());
        start = angle + start;
        end = angle + end;
        MeleeRings *rings = &creature->meleeRings;
        rings->GetBodiesInArc(&bodies, start, end, ringIndex);
        if (hostileOnly == 1)
        {
            unsigned int index = 0;
            while (index < bodies.InlineSize())
            {
                GroupHostility *hostility = g_clientExoApp->groupHostility;
                if (hostility->ForScript_IsObjectHostile(objectId, *static_cast<unsigned int *>(bodies.At(index))) == 0)
                    bodies.RemoveAt(index);
                else
                    ++index;
            }
        }
    }
    ScriptArray result(&bodies);
    if (g_pVirtualMachine->StackPushArray(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00671510_ScriptCommand_GetNearestObjects.cpp
// FUNCTION: 0x00671510 ScriptCommand::GetNearestObjects
int ScriptCommand::GetNearestObjects(int command, int argc)
{
    int object = -1;
    ECBase::ECString text;
    int filter = -1;
    int type = 0;
    CScriptLocation *location;
    ECBase::ECDynArray<unsigned int> found;
    ECBase::ECDynArray<unsigned int> result;
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    location = 0;

    if (command == 0x1b1 || command == 0x1b3 || command == 0x1b4 || command == 0x7f)
    {
        if (!g_pVirtualMachine->StackPopObject(&object))
            return Scripting::VMError::StackUnderflow;
    }
    else if (command == 0x1b2)
    {
        if (!g_pVirtualMachine->StackPopEngineStructure(1, (void **)&location))
            return Scripting::VMError::StackUnderflow;
    }
    if (command == 0x1b3)
    {
        if (!g_pVirtualMachine->StackPopString(&text))
            return Scripting::VMError::StackUnderflow;
    }
    else if (command == 0x1b4)
    {
        if (!g_pVirtualMachine->StackPopInteger(&filter))
            return Scripting::VMError::StackUnderflow;
    }
    else if (command == 0x7f)
    {
        if (!g_pVirtualMachine->StackPopInteger(&type))
            return Scripting::VMError::StackUnderflow;
    }

    int flags, count;
    if (!g_pVirtualMachine->StackPopInteger(&flags))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&count))
        return Scripting::VMError::StackUnderflow;
    if (count <= 0)
        count = 1;

    if (command == 0x1b1 || command == 0x1b3 || command == 0x1b4 || command == 0x7f)
    {
        int a = 0;
        if (!g_pVirtualMachine->StackPopInteger(&a))
            return Scripting::VMError::StackUnderflow;
        int b = 0;
        if (!g_pVirtualMachine->StackPopInteger(&b))
            return Scripting::VMError::StackUnderflow;
        int c = 0;
        if ((command == 0x1b1 && argc > 5) || argc > 6)
        {
            if (!g_pVirtualMachine->StackPopInteger(&c))
                return Scripting::VMError::StackUnderflow;
        }
        CCObject *obj = g_clientExoApp->GetObjectById(object);
        if (obj)
        {
            CCArea *area = obj->Area();
            if (area)
                found = area->GetNearestObjects(obj, flags, count, &text, filter, type, a, b, c);
        }
    }
    else if (command == 0x1b2)
    {
        CClientExoApp *app = g_clientExoApp;
        Math::Vector4f temp;
        temp.x = location->position.x;
        temp.y = location->position.y;
        temp.z = location->position.z;
        *(__m128 *)&position = *(__m128 *)&temp;
        CCArea *area = (CCArea *)app->GetGameObjectById(GetLocationArea(location));
        if (area)
            found = area->GetNearestObjectsToLocation((Vector3 *)&position, flags, count);
    }

    int size = found.InlineSize();
    int n;
    if (size < count)
    {
        size = found.InlineSize();
        n = size;
    }
    else
    {
        n = count;
    }
    result.resize(n);
    for (int i = 0; i < n; ++i)
        *(unsigned int *)result.At(i) = *(unsigned int *)found.At(i);

    ScriptArray *array = new ScriptArray(&result);
    if (!g_pVirtualMachine->StackPushArray(array))
        return Scripting::VMError::StackOverflow;
    delete array;
    if (location)
    {
        delete location;
        location = 0;
    }
    return 0;
}

template __declspec(noinline) CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

static __forceinline float PerceptionRange(CCCreature &creature)
{
    return creature.stats.Get()->perceptionRange;
}

static __forceinline float ClusterDistance(const Math::Vector4f &center, const CCCreature &other)
{
    Math::Vector4f point;
    point.x = other.position.x;
    point.y = other.position.y;
    point.z = other.position.z;
    Vector3f difference(_mm_sub_ps(center.v, point.v));
    return Vector3::Magnitude(*reinterpret_cast<const Vector3 *>(&difference));
}

template <class T> static __forceinline T *CheckedElement(FixedArray<T> &array, unsigned int index)
{
    return index >= array.count ? &FixedArray<T>::s_default : static_cast<T *>(array.data) + index;
}

// FUNCTION: 0x00671980
int ScriptCommand::GETCLUSTERCENTER(int, int)
{
    int object = -1;
    int row = 0, minimum = 0, friendlyPenalty = 0, extra = 0;
    CScriptLocation result;
    result.area = -1;
    if (!g_pVirtualMachine->StackPopObject(&object) || !g_pVirtualMachine->StackPopInteger(&row) ||
        !g_pVirtualMachine->StackPopInteger(&minimum) || !g_pVirtualMachine->StackPopInteger(&friendlyPenalty) ||
        !g_pVirtualMachine->StackPopInteger(&extra))
        return Scripting::VMError::StackUnderflow;

    GroupHostility *hostility = g_clientExoApp->groupHostility;
    CCCreature *source = g_clientExoApp->GetCreatureById(object);
    CCArea *area;
    if (hostility && source && (area = source->Area()) != 0)
    {
        float tableValue = 0.0f, radius = 0.0f;
        int tableRow = 0, alternateRow = 0, doubleRadius = 0;
        g_rules->GetInt(1, row, 0x81F2A384, &tableRow);
        g_rules->GetInt(1, row, 0x2EB7565C, &doubleRadius);
        g_rules->GetInt(1, row, 0x5D3E0787, &alternateRow);
        if (alternateRow == 0)
            g_rules->GetFloat(1, row, 0x5E269FD0, &radius);
        else
            g_rules->GetFloat(0x60, alternateRow, 0xAE283C02, &radius);
        C2DASource *table = g_rules->gdaStore->FindTable(0x86);
        if (table)
            table->GetFloatByRowId(tableRow, 0x45BD822C, &tableValue);
        if (doubleRadius == 1)
            radius += radius;

        Math::Sphere sphere(&source->position, &static_cast<const float &>(PerceptionRange(*source)));
        int roomId = source->roomId;
        IRoomLayout *room = static_cast<IRoomLayout *>(source->Area()->GetRoomById(roomId));
        RoomMask *roomMask = &room->masks;
        std::vector<CreatureTreeEntry> *hits =
            source->Area()->SpatialQuerySphere(reinterpret_cast<int>(roomMask), &sphere);
        unsigned int hitCount = hits->size();
        const CreatureTreeEntry *hit = static_cast<ECBase::ECDynArray<CreatureTreeEntry> *>(hits)->DataOrNull();
        ECBase::ECDynArray<CCCreature *> creatures(0);
        for (unsigned int hitIndex = 0; hitIndex < hitCount; ++hitIndex)
        {
            CCCreature *candidate = hit[hitIndex].creature;
            if (candidate->stealthMode)
            {
                float range = candidate->stealthRadius;
                if (Math::Vector4f::Distance(source->position, candidate->position) > range)
                    continue;
            }
            int flags = hit[hitIndex].flags;
            if (!(flags & 1) && (flags & 4))
                creatures.push_back(candidate);
        }

        unsigned int count = creatures.InlineSize();
        // Each seed owns its member list, friendly flags and cached distances.
        ClusterEntry *clusters = new ClusterEntry[count];
        int bestIndex = -1;
        int bestScore = -1;
        for (unsigned int i = 0; i < count; ++i)
        {
            ClusterEntry &cluster = clusters[i];
            FixedArray<unsigned int> &members = cluster.arr8;
            GraphicsStructures::ByteBuffer &flags = cluster.buf10;
            FixedArray<float> &distances = cluster.arr18;
            members.Resize(count);
            flags.Resize(count);
            distances.Resize(count);
            CCCreature *seed = creatures[i];
            if (!hostility->IsCreatureHostile(source->GetCreature(), seed) || seed->IsDead() == 1)
                continue;
            Math::Vector4f center;
            center.x = seed->position.x;
            center.y = seed->position.y;
            center.z = seed->position.z;
            for (unsigned int j = 0; j < count; ++j)
            {
                float distance;
                if (j == i)
                {
                    distance = 0.0f;
                    *CheckedElement(distances, j) = distance;
                }
                else
                {
                    CCCreature *other = creatures[j];
                    if (other->IsDead() == 1)
                        continue;
                    distance = 0.0f;
                    // An earlier seed may already have measured this pair.
                    if (j < i)
                        distance = *clusters[j].arr18.At(i);
                    if (distance == 0.0f)
                    {
                        distance = ClusterDistance(center, *other);
                        *distances.At(j) = distance;
                    }
                }
                if (!(distance <= radius))
                    continue;
                if (distance > 0.0f)
                {
                    bool fits = true;
                    for (unsigned int k = 0; k < cluster.memberCount; ++k)
                    {
                        unsigned int member = *CheckedElement(members, k);
                        float separation;
                        if (member <= i)
                            separation = *CheckedElement(clusters[member].arr18, j);
                        else
                            separation = ClusterDistance(center, *creatures[member]);
                        if (separation > radius)
                        {
                            fits = false;
                            break;
                        }
                    }
                    if (!fits)
                        continue;
                }
                *CheckedElement(members, cluster.memberCount++) = j;
                CCCreature *target = creatures[j];
                if (!hostility->IsCreatureHostile(source->GetCreature(), target))
                {
                    ++cluster.friendlyCount;
                    *flags.At(j) = 1;
                }
            }
            int friendly = cluster.friendlyCount;
            int enemies = cluster.memberCount - friendly;
            if (enemies < minimum)
                continue;
            if (enemies - friendly >= bestScore)
            {
                RandomGenerator *random = static_cast<RandomGenerator *>(EngineServices::GetRandomGenerator());
                if (static_cast<int>(random->Next() % 100) >= friendly * friendlyPenalty)
                {
                    bestScore = enemies - friendly;
                    bestIndex = i;
                }
            }
        }
        // The script returns an invalid location when the winning seed is at index zero.
        if (bestIndex > 0)
        {
            ClusterEntry &cluster = clusters[bestIndex];
            Vector3f center;
            unsigned int enemyCount = cluster.memberCount - cluster.friendlyCount;
            for (unsigned int i = 0; i < cluster.memberCount; ++i)
            {
                if (!*cluster.buf10.At(i))
                {
                    CCCreature *member = creatures[*CheckedElement(cluster.arr8, i)];
                    center.simd = _mm_add_ps(member->position.v, center.simd);
                }
            }
            float enemies = static_cast<float>(enemyCount);
            center.x /= enemies;
            center.y /= enemies;
            center.z /= enemies;
            result.area = area->CGameObject_data.Get();
            result.position = center;
        }
        delete[] clusters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(1, &result))
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00672200_ScriptCommand_APPLYEFFECTONPARTY.cpp
// FUNCTION: 0x00672200 ScriptCommand::APPLYEFFECTONPARTY
int ScriptCommand::APPLYEFFECTONPARTY(int, int)
{
    int abilityId = 0;
    int excludeCreator = 0;
    int creatorId = -1;
    int durationType;
    CGameEffect *effect;
    float duration;
    if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&effect) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&creatorId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&excludeCreator) == 0)
        return Scripting::VMError::StackUnderflow;
    if (effect != 0)
    {
        CCPlayer *player = g_clientExoApp->player;
        if (player != 0 && player->party != 0)
        {
            CCParty *party = player->party;
            Prepare(effect, durationType, duration, (unsigned int)creatorId, abilityId);
            ECBase::ECDynArray<unsigned int> ids(0);
            ids = party->activePartyIds;
            for (unsigned int i = 0; i < ids.InlineSize(); ++i)
            {
                CClientExoApp *app = g_clientExoApp;
                CCObject *obj = app->GetObjectById(*(unsigned int *)ids.At(i));
                if (obj != 0)
                {
                    IsLogSuppressed();
                    if ((unsigned int)creatorId != *(unsigned int *)ids.At(i) || excludeCreator == 0)
                    {
                        CGameEffect *copy = new CGameEffect(*effect);
                        obj->AddEffect(copy);
                    }
                }
            }
        }
        if (effect != 0)
            delete effect;
    }
    return 0;
}

// From src/Scripting/0x00672410_ScriptCommand_GETITEMSININVENTORY.cpp
// FUNCTION: 0x00672410 ScriptCommand::GETITEMSININVENTORY
int ScriptCommand::GETITEMSININVENTORY(int commandId, int argumentCount)
{
    ECBase::ECDynArray<unsigned int> items;
    int filter = 0;
    int mode = 1;
    ECBase::ECString tag;
    int extra = 0;
    int object = -1;
    if (!g_pVirtualMachine->StackPopObject(&object))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&mode))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&filter))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopString(&tag))
        return Scripting::VMError::StackUnderflow;
    if (argumentCount > 4 && !g_pVirtualMachine->StackPopInteger(&extra))
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(object);
    if (obj)
    {
        if (obj->objectType == DAT_00B593FC) // 6 (creature)
        {
            CCCreature *creature = obj->GetCreature();
            if (creature && creature->equipment.Get())
            {
                if (mode > 0)
                {
                    ItemIteratorHandle it((ItemLocation *)creature->equipment.Get());
                    for (;;)
                    {
                        if (!(it.handle ? ((ItemIteratorImpl *)it.handle)->IsValidBool() : false))
                            break;
                        if (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)
                        {
                            if ((!filter || ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))
                                                    ->baseItemRow == filter) &&
                                (!tag.size() ||
                                 ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))->tagText ==
                                     tag))
                            {
                                unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                                items.push_back(id);
                            }
                        }
                        if (it.handle)
                            ((ItemIteratorImpl *)it.handle)->Next();
                    }
                }
                if (mode != 2)
                {
                    ItemLocation *equipment = (ItemLocation *)creature->inventory.Get();
                    if (extra)
                    {
                        equipment = (ItemLocation *)((char *)equipment + 8);
                        ItemIteratorHandle it(
                            ((SmartData::Attribute<ItemLocation *, SmartData::NoMemberLookup,
                                                   SmartData::InternalStorage, SmartData::ObserverNotification> *)
                                 equipment)
                                ->Get());
                        for (;;)
                        {
                            if (!(it.handle ? ((ItemIteratorImpl *)it.handle)->IsValidBool() : false))
                                break;
                            if (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)
                            {
                                if ((!filter || ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))
                                                        ->baseItemRow == filter) &&
                                    (!tag.size() ||
                                     ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))
                                             ->tagText == tag))
                                {
                                    unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                                    items.push_back(id);
                                }
                            }
                            if (it.handle)
                                ((ItemIteratorImpl *)it.handle)->Next();
                        }
                    }
                    else
                    {
                        ItemIteratorHandle it(equipment);
                        for (;;)
                        {
                            if (!(it.handle ? ((ItemIteratorImpl *)it.handle)->IsValidBool() : false))
                                break;
                            if (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)
                            {
                                if ((!filter || ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))
                                                        ->baseItemRow == filter) &&
                                    (!tag.size() ||
                                     ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))
                                             ->tagText == tag))
                                {
                                    unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                                    items.push_back(id);
                                }
                            }
                            if (it.handle)
                                ((ItemIteratorImpl *)it.handle)->Next();
                        }
                    }
                }
            }
        }
        else if (obj->objectType == DAT_00B59400) // 10 (placeable)
        {
            CCPlaceable *placeable = obj->AsPlaceable();
            if (placeable && placeable->inventory.Get())
            {
                ItemIteratorHandle it((ItemLocation *)placeable->inventory.Get());
                for (;;)
                {
                    if (!(it.handle ? ((ItemIteratorImpl *)it.handle)->IsValidBool() : false))
                        break;
                    if ((it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0) &&
                        (!tag.size() ||
                         ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))->tagText == tag))
                    {
                        unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                        items.push_back(id);
                    }
                    if (it.handle)
                        ((ItemIteratorImpl *)it.handle)->Next();
                }
            }
        }
        else if (obj->objectType == DAT_00B59403) // 5 (store)
        {
            Store *placeable = obj->AsStore();
            if (placeable && placeable->inventory.Get())
            {
                ItemIteratorHandle it((ItemLocation *)placeable->inventory.Get());
                for (;;)
                {
                    if (!(it.handle ? ((ItemIteratorImpl *)it.handle)->IsValidBool() : false))
                        break;
                    if ((it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0) &&
                        (!tag.size() ||
                         ((CCItem *)(it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0))->tagText == tag))
                    {
                        unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                        items.push_back(id);
                    }
                    if (it.handle)
                        ((ItemIteratorImpl *)it.handle)->Next();
                }
            }
        }
    }
    ScriptArray *arr = new ScriptArray(&items);
    if (!g_pVirtualMachine->StackPushArray(arr))
        return Scripting::VMError::StackOverflow;
    delete arr;
    return 0;
}

// From src/Scripting/0x00672AC0_ScriptCommand_GETPARTYPOOLLIST.cpp
// FUNCTION: 0x00672AC0 ScriptCommand::GETPARTYPOOLLIST
int ScriptCommand::GETPARTYPOOLLIST(int, int)
{
    ECBase::ECDynArray<unsigned int> list;
    CCPlayer *pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0)
        list = *pl->party->poolMembers.GetValueAddress();
    ScriptArray arr(&list);
    if (g_pVirtualMachine->StackPushArray(&arr) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x00672BA0 ScriptCommand::GETPARTYLIST
int ScriptCommand::GETPARTYLIST(int, int)
{
    int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> ids;
    CCPlayer *pl = g_clientExoApp->player;
    if (pl != 0)
    {
        CCParty *party = pl->party;
        if (party != 0)
            ids = party->activePartyIds;
    }
    ScriptArray *p = new ScriptArray(&ids);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// From src/Scripting/0x00672CC0_ScriptCommand_GetObjectsInAreaOrAOE.cpp
// FUNCTION: 0x00672CC0 ScriptCommand::GetObjectsInAreaOrAOE
int ScriptCommand::GetObjectsInAreaOrAOE(int id, int argc)
{
    int objectId;
    if (!g_pVirtualMachine->StackPopObject(&objectId))
        return Scripting::VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> *objectVector = 0;
    ECBase::ECDynArray<unsigned int> objects;
    if (id == 0x2c3)
    {
        ECBase::ECString tag;
        if (argc > 1 && !g_pVirtualMachine->StackPopString(&tag))
            return Scripting::VMError::StackUnderflow;
        CCArea *area = g_clientExoApp->GetAreaById(objectId);
        if (area)
        {
            if (tag.empty())
                objectVector = &area->objectIds;
            else
                g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, area, &objects);
        }
    }
    else
    {
        CCAreaOfEffectObject *aoe = (CCAreaOfEffectObject *)g_clientExoApp->GetAreaOfEffectObjectById(objectId);
        if (aoe)
            aoe->GetCreaturesInside(&objects);
    }
    if (!objectVector)
        objectVector = &objects;
    ScriptArray *param = new ScriptArray(objectVector);
    if (!g_pVirtualMachine->StackPushArray(param))
        return Scripting::VMError::StackOverflow;
    delete param;
    return 0;
}

// FUNCTION: 0x00672E70
void EffectMatcherVector::PushBackMatcher(void *testFunction, int value, bool flag)
{
    EffectMatcher rule;
    rule.fn = testFunction;
    rule.arg = value;
    rule.flag = flag;
    push_back(rule);
}

// FUNCTION: 0x00672EA0 ScriptCommand::SPLITSTRING
int ScriptCommand::SPLITSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECDynArray<ECBase::ECString> parts;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    s.Split((void *)L",", &parts);
    // the parts are not passed on: the result is a new empty string list (copied
    // by ScriptArray and never freed)
    ScriptArray *p = new ScriptArray(new ScriptArray::StringArray());
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// From src/Scripting/0x00673030_ScriptCommand_CLEARTHREATTABLE.cpp
// FUNCTION: 0x00673030 ScriptCommand::CLEARTHREATTABLE
int ScriptCommand::CLEARTHREATTABLE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
        c->combatData->threatTable.Resize(0);
    return 0;
}

// From src/Scripting/0x00673080_ScriptCommand_GETABILITYLIST.cpp
// FUNCTION: 0x00673080 ScriptCommand::GETABILITYLIST
int ScriptCommand::GETABILITYLIST(int, int)
{
    int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objId);
    ECBase::ECDynArray<unsigned int> abilities;
    if (creature)
    {
        CCCreatureStats *stats = creature->GetStats();
        if (stats)
            stats->GetAbilityList(&abilities, a, b);
    }
    ECBase::ECDynArray<int> scriptValues;
    scriptValues.resize(abilities.InlineSize());
    for (unsigned int i = 0; i < abilities.InlineSize(); ++i)
        scriptValues[i] = abilities[i];
    ScriptArray *param = new ScriptArray(&scriptValues);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return Scripting::VMError::StackOverflow;
    delete param;
    return 0;
}

// Explicit specialization defined in src/Core/ECDynArrayInstantiations.cpp (where std::vector<void *>::~vector is
// inlined, matching 0x006352C0 byte-for-byte).
template <> void ECBase::ECDynArray<void *>::DeleteAll(bool);

// From src/Scripting/0x00673280_ScriptCommand_COMMANDMOVETOMULTILOCATIONS.cpp
// FUNCTION: 0x00673280 ScriptCommand::COMMANDMOVETOMULTILOCATIONS
int ScriptCommand::COMMANDMOVETOMULTILOCATIONS(int, int)
{
    CDataArrays *data = 0;
    ScriptArray *arr = 0;
    if (g_pVirtualMachine->StackPopArray(&arr) == 0)
        return Scripting::VMError::StackUnderflow;
    int b;
    ECBase::ECDynArray<void *> *elems;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    int c = 0;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return Scripting::VMError::StackUnderflow;

    int count = arr->Size();
    elems = (ECBase::ECDynArray<void *> *)arr->GetStructureVector();
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *cmd = 0;
    if (handler != 0)
    {
        Command *current = handler->NewCommand();
        cmd = current;
        data = new CDataArrays();
        current->SetType(0x16);
        current->data = data;
        for (int i = 0; i < count; ++i)
        {
            float *p = *static_cast<float **>(elems->At(i));
            if (p != 0)
            {
                Math::Vector4f v;
                v.x = p[0];
                v.y = p[1];
                v.z = p[2];
                data->SetVector(i + 5, &v);
            }
        }
        data->SetInteger(4, count);
        if (b >= count)
            b = count - 1;
        data->SetInteger(5, b);
        data->SetInteger(6, b);
        data->SetFlag(1, a);
        data->SetFlag(0xf, c);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)cmd) == 0)
        return Scripting::VMError::StackOverflow;
    if (elems != 0)
        elems->DeleteAll(false);
    if (arr != 0)
    {
        ScriptArray *old = arr;
        old->~ScriptArray();
        ::operator delete(old);
        arr = 0;
    }
    ((CommandPool *)this)->ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x006734B0_ScriptCommand_GETABILITIESDUETOAOES.cpp
// FUNCTION: 0x006734B0 ScriptCommand::GETABILITIESDUETOAOES
int ScriptCommand::GETABILITIESDUETOAOES(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    ECBase::ECDynArray<int> list;
    if (creature != 0)
    {
        ECBase::ECDynArray<unsigned int> *triggers = &creature->triggerSet;
        if (triggers != 0)
        {
            for (unsigned int i = 0; i < triggers->size(); ++i)
            {
                CCAreaOfEffectObject *aoe =
                    (CCAreaOfEffectObject *)g_clientExoApp->GetAreaOfEffectObjectById((*triggers)[i]);
                int ability;
                if (aoe != 0 && (ability = aoe->abilityId) != 0)
                    list.push_back(ability);
            }
        }
    }
    ScriptArray *param = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return Scripting::VMError::StackOverflow;
    delete param;
    return 0;
}

// FUNCTION: 0x00673630 ScriptCommand::CREATEITEMONOBJECT
int ScriptCommand::CREATEITEMONOBJECT(int, int argc)
{
    int args[4];
    int result;
    ECBase::ECString resName;
    if (g_pVirtualMachine->StackPopResource(&resName) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&args[2]) == 0)
        return Scripting::VMError::StackUnderflow;
    args[0] = 1;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return Scripting::VMError::StackUnderflow;
    args[1] = 0;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return Scripting::VMError::StackUnderflow;
    args[3] = 1;
    if (argc >= 6 && g_pVirtualMachine->StackPopInteger(&args[3]) == 0)
        return Scripting::VMError::StackUnderflow;
    result = DAT_00B5940C; // OBJECT_INVALID (-1)
    if (selfValid == 1 && args[0] > 0)
    {
        ItemPossessor *p = g_clientExoApp->GetItemPossessorById(args[2]);
        if (p != 0)
        {
            ECBase::ECDynArray<CCItem *> bc(0);
            if (CCItem::CreateItemsFromTemplate((void *)&static_cast<const CResRef &>(resName), &tag, args[0], &bc))
            {
                for (unsigned int i = 0; i < bc.size(); ++i)
                {
                    bool interactive = args[3] != 0;
                    CCItem **e = static_cast<CCItem **>(bc.At(i));
                    (*e)->droppable = interactive;
                }
                unsigned int bits = 0x10;
                if (args[1] != 0)
                    bits = 0x14;
                InventoryFlagsGuard flags(bits);
                p->MoveItemListIn(&bc);
                CCItem *last = bc.Back();
                result = last->CGameObject_data.Get();
                CCObject *obj = g_clientExoApp->GetObjectById(args[2]);
                if (obj != 0 && obj->AsPlaceable() != 0)
                    obj->SetObjectInteractive(1);
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x00673940 ScriptCommand::REMOVEEFFECTSBYPARAMETERS
int ScriptCommand::REMOVEEFFECTSBYPARAMETERS(int, int)
{
    int objectId;
    int typeValue;
    int abilityValue;
    int creatorValue;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&typeValue) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&abilityValue) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&creatorValue) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj == 0)
        return 0;
    EffectsHolder *holder = static_cast<EffectsHolder *>(obj->AsEffectsHolder());
    if (holder == 0)
        return 0;
    EffectMatcherVector matchers(0);
    if (typeValue != 0)
    {
        EffectMatcher e;
        e.fn = (void *)&EffectMatcher::TypeIs;
        e.arg = typeValue;
        e.flag = false;
        matchers.push_back(e);
    }
    if (abilityValue > 0)
    {
        EffectMatcher e;
        e.fn = (void *)&EffectMatcher::AbilityIs;
        e.arg = abilityValue;
        e.flag = false;
        matchers.push_back(e);
    }
    if (creatorValue != -1)
    {
        EffectMatcher e;
        e.fn = (void *)&EffectMatcher::CreatorIs;
        e.arg = creatorValue;
        e.flag = false;
        matchers.push_back(e);
    }
    holder->RemoveMatchingEffects(&matchers, false);
    return 0;
}

// FUNCTION: 0x00673AB0 ScriptCommand::REMOVEALLEFFECTS
int ScriptCommand::REMOVEALLEFFECTS(int, int)
{
    EffectMatcher e;
    int ignoreDeath;
    int injury;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    injury = 1;
    if (g_pVirtualMachine->StackPopInteger(&injury) == 0)
        return Scripting::VMError::StackUnderflow;
    ignoreDeath = 0;
    if (g_pVirtualMachine->StackPopInteger(&ignoreDeath) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        EffectsHolder *holder = static_cast<EffectsHolder *>(obj->AsEffectsHolder());
        if (holder != 0)
        {
            EffectMatcherVector matchers(0);
            if (ignoreDeath != 0)
                matchers.PushBackMatcher((void *)EffectMatcher::IgnoreDeathIs, 0, false);
            if (injury != 0)
            {
                EffectMatcher e;
                e.fn = (void *)EffectMatcher::AbilityIsInjury;
                e.arg = 0;
                e.flag = true;
                matchers.push_back(e);
            }
            holder->RemoveMatchingEffects(&matchers, false);
        }
    }
    return 0;
}

// FUNCTION: 0x00673BE0
int ScriptCommand::GETITEMVFXS(int, int)
{
    ECBase::ECDynArray<int> vfxIds;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0 && item->effectList != 0)
    {
        ECBase::ECDynArray<CGameEffect *> effects(item->effectList->GetEffects());
        for (unsigned int i = 0; i < effects.InlineSize(); ++i)
        {
            CGameEffect *effect = effects[i];
            if (effect && effect->effectType == 4)
            {
                int value = effect->id;
                vfxIds.push_back(value);
            }
        }
    }
    ScriptArray *param = new ScriptArray(&vfxIds);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return Scripting::VMError::StackOverflow;
    delete param;
    return 0;
}

// From src/Scripting/0x00673D70_ScriptCommand_GetEffectsOrHasEffects.cpp
// FUNCTION: 0x00673D70 ScriptCommand::GetEffectsOrHasEffects
int ScriptCommand::GetEffectsOrHasEffects(int effectType, int argc)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int type;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    int flag;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3)
    {
        if (g_pVirtualMachine->StackPopObject(&creator) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int durationType = 0;
    if (argc > 4)
    {
        if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    int effectId = -1;
    if (argc > 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&effectId) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder *holder = 0;
    if (go != 0)
        holder = (EffectsHolder *)go->AsEffectsHolder();
    ScriptArray::StructureArray *vec = new ScriptArray::StructureArray();
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == 0x2c8)
    {
        ScriptArray *arr = new ScriptArray(3, vec);
        if (g_pVirtualMachine->StackPushArray(arr) == 0)
            return Scripting::VMError::StackOverflow;
        delete arr;
    }
    else if (effectType == 0xb1)
    {
        unsigned int n = vec->size();
        int r = 0u < n;
        if (g_pVirtualMachine->StackPushInteger(r) == 0)
            return Scripting::VMError::StackOverflow;
    }
    delete vec;
    return 0;
}

// FUNCTION: 0x00673FB0
int ScriptCommand::GETEFFECTSBYCREATOR(int, int argumentCount)
{
    int abilityId = 0;
    int creatorId;
    ScriptArray::StructureArray *effects = new ScriptArray::StructureArray(0);
    if (!g_pVirtualMachine->StackPopObject(&creatorId))
        return Scripting::VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&abilityId))
        return Scripting::VMError::StackUnderflow;
    int effectType = 0;
    if (argumentCount > 2 && !g_pVirtualMachine->StackPopInteger(&effectType))
        return Scripting::VMError::StackUnderflow;

    CGameObject *object = g_clientExoApp->GetGameObjectById(creatorId);
    CCArea *area = 0;
    if (object->AsArea())
    {
        area = reinterpret_cast<CCArea *>(object->AsArea());
    }
    else
    {
        CCObject *owner = object->AsObject();
        if (owner)
        {
            unsigned areaId = owner->areaId;
            area = g_clientExoApp->GetAreaById(areaId);
        }
    }
    if (area)
    {
        ECBase::ECDynArray<unsigned> &ids = area->objectIds;
        for (unsigned i = 0; i < ids.size(); ++i)
        {
            const unsigned &id = ids[i];
            CGameObject *member = g_clientExoApp->GetGameObjectById(id);
            EffectsHolder *holder = static_cast<EffectsHolder *>(member->AsEffectsHolder());
            if (holder)
                holder->CollectMatchingEffects(effects, effectType, creatorId, abilityId, -1, 0);
        }
        area->CollectMatchingEffects(effects, effectType, creatorId, abilityId, -1, 0);
    }
    ScriptArray *array = new ScriptArray(3, effects);
    if (!g_pVirtualMachine->StackPushArray(array))
        return Scripting::VMError::StackOverflow;
    effects->Clear(true);
    delete effects;
    delete array;
    return 0;
}

// From src/Scripting/0x006741E0_ScriptBackend_MakeEffectFilter.cpp
// FUNCTION: 0x006741E0
EffectMatcherVector::EffectMatcherVector(EffectMatcher::Predicate testFunction, int value, bool flag)
    : ECBase::ECDynArray<EffectMatcher>(0)
{
    EffectMatcher rec;
    rec.fn = (void *)testFunction;
    rec.arg = value;
    rec.flag = flag;
    push_back(rec);
}

// From src/Scripting/0x00674260_ScriptCommand_GETITEMPROPERTIES.cpp
// FUNCTION: 0x00674260 ScriptCommand::GETITEMPROPERTIES
int ScriptCommand::GETITEMPROPERTIES(int, int)
{
    int flag = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECDynArray<int> v;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->CollectProperties(&v, flag != 0);
    ScriptArray *p = new ScriptArray(&v);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// FUNCTION: 0x006743A0 ScriptCommand::GETCONDITIONEDABILITIES
int ScriptCommand::GETCONDITIONEDABILITIES(int, int)
{
    int creatureId;
    int conditions;
    ScriptArray *p;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&conditions) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    ECBase::ECDynArray<int> abilities;
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        stats->ForScript_GetConditionedAbilities(reinterpret_cast<std::vector<unsigned int> *>(&abilities), conditions);
    }
    p = new ScriptArray(&abilities);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// FUNCTION: 0x006744E0
template <> bool ChunkPool<Command>::Grow(unsigned int count)
{
    unsigned int n = count;
    if (n <= 1)
    {
        n = 1;
    }
    Command *block = static_cast<Command *>(::operator new(n * sizeof(Command)));
    if (block == 0)
    {
        return false;
    }
    chunks.push_back(static_cast<void *>(block));
    ECBase::ECDynArray<Command *> *list = &records;
    int used = list->size();
    list->resize(used + n);
    for (unsigned int i = 0; i < n; ++i)
    {
        *list->GetOrDefault(used + i) = block + i;
    }
    return true;
}

// From src/Scripting/0x00674590_ScriptCommand_REMOVEEFFECT.cpp
// FUNCTION: 0x00674590 ScriptCommand::REMOVEEFFECT
int ScriptCommand::REMOVEEFFECT(int, int)
{
    int objId;
    CGameEffect *obj = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(objId);
    EffectsHolder *h = (EffectsHolder *)go->AsEffectsHolder();
    if (h != 0)
    {
        if (obj != 0)
        {
            if (obj->durationType != 6 && obj->durationType != 5)
            {
                h->RemoveMatchingEffects(&EffectMatcherVector(&EffectMatcher::IdIs, obj->id, false), false);
            }
        }
    }
    if (obj != 0)
    {
        delete obj;
    }
    return 0;
}

static __forceinline unsigned int *ElementOrDefault(ECBase::ECDynArray<unsigned int> *objects, unsigned int index)
{
    if (index < objects->InlineSize())
    {
        if (!(index < objects->InlineSize()))
            _invalid_parameter_noinfo();
        return &objects->RawFirst()[index];
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

#pragma inline_depth(2)
static inline unsigned int OutOfLineUIntSize1(const ECBase::ECDynArray<unsigned int> *v)
{
    return v->size();
}
static __forceinline unsigned int OutOfLineUIntSize(const ECBase::ECDynArray<unsigned int> *v)
{
    return OutOfLineUIntSize1(v);
}

// FUNCTION: 0x00674690 ScriptCommand::REMOVEEFFECTSBYCREATOR
int ScriptCommand::REMOVEEFFECTSBYCREATOR(int, int)
{
    int creator;
    int ability;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return Scripting::VMError::StackUnderflow;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(creator);
    if (obj != 0)
    {
        ECBase::ECDynArray<unsigned int> *areaVec = 0;
        CCArea *area = g_clientExoApp->GetAreaById(obj->areaId);
        if (area)
            areaVec = &area->objectIds;
        unsigned i = 0;
        if (OutOfLineUIntSize(areaVec) > i)
        {
            do
            {
                unsigned int *elem = ElementOrDefault(areaVec, i);
                CCObject *o2 = g_clientExoApp->GetObjectById(*elem);
                if (o2 != 0)
                {
                    EffectMatcherVector matchers(EffectMatcher::CreatorIs, creator, false);

                    if (ability != 0)
                    {
                        EffectMatcher arg;
                        arg.fn = (void *)EffectMatcher::AbilityIs;
                        arg.arg = ability;
                        arg.flag = false;
                        matchers.push_back(arg);
                    }
                    o2->RemoveMatchingEffects(&matchers, false);
                }
                ++i;
            } while (i < OutOfLineUIntSize(areaVec));
        }
    }
    return 0;
}
#pragma inline_depth()

// From src/Scripting/0x006747F0_ScriptCommand_REMOVEITEMVFX.cpp
// FUNCTION: 0x006747F0 ScriptCommand::REMOVEITEMVFX
int ScriptCommand::REMOVEITEMVFX(int, int)
{
    int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
    {
        EffectMatcher entry;
        EffectMatcherVector filter(EffectMatcher::TypeIs, 4, false);
        entry.fn = (void *)EffectMatcher::IdIs;
        entry.arg = id;
        entry.flag = false;
        filter.push_back(entry);
        item->immediate = true;
        item->RemoveMatchingEffects(&filter, false);
        item->immediate = false;
    }
    return 0;
}

static __forceinline unsigned short GetOriginalType(const CAppearance *a)
{
    return a->originalAppearanceType;
}

static __forceinline CAppearance *GetCreatureAppearance(const CCCreature *c)
{
    return c->appearance;
}

// FUNCTION: 0x006748E0 ScriptCommand::REMOVEALLITEMVFXS
int ScriptCommand::REMOVEALLITEMVFXS(int, int)
{
    int id;
    if (!g_pVirtualMachine->StackPopObject(&id))
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item)
    {
        item->immediate = true;
        item->RemoveMatchingEffects(&EffectMatcherVector(&EffectMatcher::TypeIs, 4, false), false);
        item->immediate = false;
    }
    return 0;
}

// FUNCTION: 0x006749A0
template <> Command *ChunkPool<Command>::Acquire()
{
    Command *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = *records.GetOrDefault(idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(Command **)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Game/0x00674A90_CommandPool_AllocateCommand.cpp
// FUNCTION: 0x00674A90
Command *CommandPool::AllocateCommand()
{
    Command *c = Acquire();
    if (c != 0)
    {
        new (c) Command();
    }
    return c;
}

// FUNCTION: 0x00674AF0
void *CVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void *source)
{
    if (structureType == 0)
    {
        if (source != 0)
        {
            return new CScriptEvent(*(CScriptEvent *)source);
        }
    }
    else if (structureType == 1)
    {
        if (source != 0)
        {
            CScriptLocation *loc = static_cast<CScriptLocation *>(operator new(sizeof(CScriptLocation)));
            if (loc != 0)
                return &(*loc = *static_cast<const CScriptLocation *>(source));
            return 0;
        }
    }
    else if (structureType == 2)
    {
        if (source != 0)
        {
            CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0)
            {
                Command *c = static_cast<CommandPool *>(&h->pool)->AllocateCommand();
                c->CopyFrom((const Command *)source);
                return c;
            }
        }
    }
    else
    {
        if (structureType != 3 && structureType != 4)
        {
            return (void *)((structureType != 5) - 1 & (unsigned)source);
        }
        if (source != 0)
        {
            return new CGameEffect(*(CGameEffect *)source);
        }
    }
    return 0;
}

// From src/Scripting/0x00674C80_ScriptCommand_SETAPPEARANCETYPE.cpp
// FUNCTION: 0x00674C80 ScriptCommand::SETAPPEARANCETYPE
int ScriptCommand::SETAPPEARANCETYPE(int, int argc)
{
    int none = -1;
    int zero = 0;
    int objectId = none;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    CAppearance *newApp = 0;
    int type = zero;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    int subType;
    subType = 0;
    if (argc >= 3 && g_pVirtualMachine->StackPopInteger(&subType) == 0)
        return Scripting::VMError::StackUnderflow;
    if (type != none && type <= zero)
        return 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    CAppearance *app = creature->appearance;
    if (app == 0)
        return 0;
    if (subType != zero && type > zero)
        app->SetOriginalType((unsigned short)type);
    if ((unsigned short)type != app->GetAppearanceType())
    {
        newApp = new CAppearance();
        newApp->CopyFrom(app);
        if (type == none)
        {
            newApp->SizeFromAprBase(GetOriginalType(app));
        }
        else
        {
            newApp->SizeFromAprBase((unsigned short)type);
            Multithreading::SynchSafePointer<int> ref(0);
            newApp->morphRef = *(Multithreading::SynchSafePointer<void> *)&ref;
        }
        if (creature->GetAnimation())
        {
            unsigned char flags = creature->GetAnimation()->flags;
            if (!(flags & (unsigned char)newApp->GetModelKind(0)))
                goto cleanup;
        }
        {
            if (creature->modelBuildAllowed)
            {
                creature->SetAppearance(newApp, false, false, false);
            }
            else
            {
                creature->appearance->SizeFromAprBase(newApp->GetAppearanceType());
                Multithreading::SynchSafePointer<int> ref2(0);
                GetCreatureAppearance(creature)->morphRef = *(Multithreading::SynchSafePointer<void> *)&ref2;
            }
        }
    cleanup:
        if (newApp != 0)
            delete newApp;
    }
    return 0;
}

// From src/Scripting/0x00674E90_ScriptCommand_READINIENTRY.cpp
// FUNCTION: 0x00674E90 ScriptCommand::READINIENTRY
int ScriptCommand::READINIENTRY(int, int)
{
    IniFile ini;
    ECBase::ECString value;
    ECBase::ECString section;
    ECBase::ECString key;
    if (g_pVirtualMachine->StackPopString(&section) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopString(&key) == 0)
    {
        return Scripting::VMError::StackUnderflow;
    }
    if (section != &ECBase::ECString("OnlineOptions"))
    {
        ECBase::ECString path = g_ClientOptions->str550 + L"DragonAge.ini";
        if (!ini.ReadIniString(value, path, section, key))
        {
            value = "";
        }
        static ECBase::ECString g_debugOptionsKey(L"DebugOptions");
        static ECBase::ECString g_skipCharGenKey(L"SkipCharGen");
        if (EclipseGame::Get()->f251 != 0 && section.EqualsNoCase(g_debugOptionsKey) &&
            key.EqualsNoCase(g_skipCharGenKey))
        {
            value.Assign(L"1");
        }
    }
    else
    {
        ECBase::ECString denied("Access Denied");
        value = denied;
    }
    if (g_pVirtualMachine->StackPushString(&value) == 0)
    {
        return Scripting::VMError::StackOverflow;
    }
    return 0;
}

template <class Handler>
static __forceinline CVirtualMachineCommands::CommandHandler FoldedCommandHandler(Handler handler)
{
    typedef char SameSize[sizeof(Handler) == sizeof(CVirtualMachineCommands::CommandHandler) ? 1 : -1];
    CVirtualMachineCommands::CommandHandler result;
    memcpy(&result, &handler, sizeof(result));
    return result;
}

// FUNCTION: 0x00675210
void CVirtualMachineCommands::InitializeCommands()
{
    commandTable = (CommandHandler *)::operator new(0xd7c);
    for (int i = 0; i < 0x35f; ++i)
    {
        commandTable[i] = 0;
    }
    Register(0, static_cast<CommandHandler>(&ScriptCommand::PRINTINTEGER), "COMMAND_PRINTINTEGER");
    Register(1, static_cast<CommandHandler>(&ScriptCommand::PRINTFLOAT), "COMMAND_PRINTFLOAT");
    Register(2, static_cast<CommandHandler>(&ScriptCommand::PRINTSTRING), "COMMAND_PRINTSTRING");
    Register(3, static_cast<CommandHandler>(&ScriptCommand::PRINTOBJECT), "COMMAND_PRINTOBJECT");
    Register(4, static_cast<CommandHandler>(&ScriptCommand::PRINTVECTOR), "COMMAND_PRINTVECTOR");
    Register(5, static_cast<CommandHandler>(&ScriptCommand::PRINTTOLOG), "COMMAND_PRINTTOLOG");
    Register(0x8f, static_cast<CommandHandler>(&ScriptCommand::LOGTRACE), "COMMAND_LOGTRACE");
    Register(0x82, static_cast<CommandHandler>(&ScriptCommand::PRINTTOLOGANDFLUSH), "COMMAND_PRINTTOLOGANDFLUSH");
    Register(0x2a2, static_cast<CommandHandler>(&ScriptCommand::IgnoreString), "COMMAND_WARNING");
    Register(0x2a8, static_cast<CommandHandler>(&ScriptCommand::PROBE), "COMMAND_PROBE");
    Register(0x2c1, static_cast<CommandHandler>(&ScriptCommand::GETTIME), "COMMAND_GETTIME");
    Register(0xb0, static_cast<CommandHandler>(&ScriptCommand::GETLOWRESTIMER), "COMMAND_GETLOWRESTIMER");
    Register(0x51, static_cast<CommandHandler>(&ScriptCommand::PRINTTOSCREEN), "COMMAND_PRINTTOSCREEN");
    Register(0x52, static_cast<CommandHandler>(&ScriptCommand::PRINTTOLOGWINDOW), "COMMAND_PRINTTOLOGWINDOW");
    Register(0x2dd, static_cast<CommandHandler>(&ScriptCommand::PRINTRESOURCE), "COMMAND_PRINTRESOURCE");
    Register(0xae, static_cast<CommandHandler>(&ScriptCommand::IgnoreString), "COMMAND_SENDTORUNDB");
    Register(0xaf, static_cast<CommandHandler>(&ScriptCommand::SENDGAMEEVENTTORUNDB), "COMMAND_SENDGAMEEVENTTORUNDB");
    Register(599, static_cast<CommandHandler>(&ScriptCommand::TAKESCREENSHOT), "COMMAND_TAKESCREENSHOT");
    Register(0x334, static_cast<CommandHandler>(&ScriptCommand::SCREENSHOT), "COMMAND_SCREENSHOT");
    Register(0x14b, static_cast<CommandHandler>(&ScriptCommand::GETDEBUGHELPERSENABLED),
             "COMMAND_GETDEBUGHELPERSENABLED");
    Register(6, static_cast<CommandHandler>(&ScriptCommand::ASSIGNFUNCTION), "COMMAND_ASSIGNFUNCTION");
    Register(7, static_cast<CommandHandler>(&ScriptCommand::DELAYFUNCTION), "COMMAND_DELAYFUNCTION");
    Register(8, static_cast<CommandHandler>(&ScriptCommand::EXECUTESCRIPT), "COMMAND_EXECUTESCRIPT");
    Register(9, static_cast<CommandHandler>(&ScriptCommand::GETM2DASTRING), "COMMAND_GETM2DASTRING");
    Register(0xd, static_cast<CommandHandler>(&ScriptCommand::GETM2DARESOURCE), "COMMAND_GETM2DARESOURCE");
    Register(0x29b, static_cast<CommandHandler>(&ScriptCommand::GETM2DAINT), "COMMAND_GETM2DAINT");
    Register(0x8a, static_cast<CommandHandler>(&ScriptCommand::GETM2DAFLOAT), "COMMAND_GETM2DAFLOAT");
    Register(0xb, static_cast<CommandHandler>(&ScriptCommand::GETM2DAROWS), "COMMAND_GETM2DAROWS");
    Register(0xc, static_cast<CommandHandler>(&ScriptCommand::GETM2DACOLUMNS), "COMMAND_GETM2DACOLUMNS");
    Register(0xe, static_cast<CommandHandler>(&ScriptCommand::GETTLKTABLESTRING), "COMMAND_GETTLKTABLESTRING");
    Register(0xf, static_cast<CommandHandler>(&ScriptCommand::GETGAMEDIFFICULTY), "COMMAND_GETGAMEDIFFICULTY");
    Register(0x353, static_cast<CommandHandler>(&ScriptCommand::GETGRAPHICSDETAILLEVEL),
             "COMMAND_GETGRAPHICSDETAILLEVEL");
    Register(0x10, static_cast<CommandHandler>(&ScriptCommand::DEBUGSPAWNDEBUGGER), "COMMAND_DEBUGSPAWNDEBUGGER");
    Register(0x2c0, static_cast<CommandHandler>(&ScriptCommand::CONSOLECOMMAND), "COMMAND_CONSOLECOMMAND");
    Register(0x91, static_cast<CommandHandler>(&ScriptCommand::GETCURRENTSCRIPTNAME), "COMMAND_GETCURRENTSCRIPTNAME");
    Register(0x134, static_cast<CommandHandler>(&ScriptCommand::GETCURRENTSCRIPTRESOURCE),
             "COMMAND_GETCURRENTSCRIPTRESOURCE");
    Register(0x25a, static_cast<CommandHandler>(&ScriptCommand::GETGAMEPLOTASSIST), "COMMAND_GETGAMEPLOTASSIST");
    Register(0x349, static_cast<CommandHandler>(&ScriptCommand::GETHASHEDM2DAINT), "COMMAND_GETHASHEDM2DAINT");
    Register(0x358, static_cast<CommandHandler>(&ScriptCommand::GETM2DAROWIDFROMROWINDEX),
             "COMMAND_GETM2DAROWIDFROMROWINDEX");
    Register(0x11, static_cast<CommandHandler>(&ScriptCommand::GETFACING), "COMMAND_GETFACING");
    Register(0x12, static_cast<CommandHandler>(&ScriptCommand::SETFACING), "COMMAND_SETFACING");
    Register(0x290, static_cast<CommandHandler>(&ScriptCommand::GETORIENTATION), "COMMAND_GETORIENTATION");
    Register(0x291, static_cast<CommandHandler>(&ScriptCommand::SETORIENTATION), "COMMAND_SETORIENTATION");
    Register(0x15, static_cast<CommandHandler>(&ScriptCommand::GETPOSITION), "COMMAND_GETPOSITION");
    Register(0x16, static_cast<CommandHandler>(&ScriptCommand::SETPOSITION), "COMMAND_SETPOSITION");
    Register(0x17, static_cast<CommandHandler>(&ScriptCommand::SETFACINGPOSITION), "COMMAND_SETFACINGPOSITION");
    Register(0x18, static_cast<CommandHandler>(&ScriptCommand::SETFACINGOBJECT), "COMMAND_SETFACINGOBJECT");
    Register(0xa1, static_cast<CommandHandler>(&ScriptCommand::GETANGLEBETWEENOBJECTS),
             "COMMAND_GETANGLEBETWEENOBJECTS");
    Register(0x19, static_cast<CommandHandler>(&ScriptCommand::RANDOM), "COMMAND_RANDOM");
    Register(0x2ff, static_cast<CommandHandler>(&ScriptCommand::RANDOMFLOAT), "COMMAND_RANDOMFLOAT");
    Register(0x1a, static_cast<CommandHandler>(&ScriptCommand::ABS), "COMMAND_ABS");
    Register(0x1b, static_cast<CommandHandler>(&ScriptCommand::FABS), "COMMAND_FABS");
    Register(0x1c, static_cast<CommandHandler>(&ScriptCommand::COS), "COMMAND_COS");
    Register(0x1d, static_cast<CommandHandler>(&ScriptCommand::SIN), "COMMAND_SIN");
    Register(0x1e, static_cast<CommandHandler>(&ScriptCommand::TAN), "COMMAND_TAN");
    Register(0x1f, static_cast<CommandHandler>(&ScriptCommand::ACOS), "COMMAND_ACOS");
    Register(0x20, static_cast<CommandHandler>(&ScriptCommand::ASIN), "COMMAND_ASIN");
    Register(0x21, static_cast<CommandHandler>(&ScriptCommand::ATAN), "COMMAND_ATAN");
    Register(0x22, static_cast<CommandHandler>(&ScriptCommand::LOG), "COMMAND_LOG");
    Register(0x23, static_cast<CommandHandler>(&ScriptCommand::POW), "COMMAND_POW");
    Register(0x24, static_cast<CommandHandler>(&ScriptCommand::SQRT), "COMMAND_SQRT");
    Register(0x25, static_cast<CommandHandler>(&ScriptCommand::GETDISTANCEBETWEENOBJECTS),
             "COMMAND_GETDISTANCEBETWEENOBJECTS");
    Register(0x26, static_cast<CommandHandler>(&ScriptCommand::GETDISTANCEBETWEENLOCATIONS),
             "COMMAND_GETDISTANCEBETWEENLOCATIONS");
    Register(0x27, static_cast<CommandHandler>(&ScriptCommand::INTRIGGER), "COMMAND_INTRIGGER");
    Register(0x28, static_cast<CommandHandler>(&ScriptCommand::ISVECTOREMPTY), "COMMAND_ISVECTOREMPTY");
    Register(0x29, static_cast<CommandHandler>(&ScriptCommand::VECTOR), "COMMAND_VECTOR");
    Register(0x2a, static_cast<CommandHandler>(&ScriptCommand::GETVECTORMAGNITUDE), "COMMAND_GETVECTORMAGNITUDE");
    Register(0x2b, static_cast<CommandHandler>(&ScriptCommand::GETVECTORNORMALIZE), "COMMAND_GETVECTORNORMALIZE");
    Register(0x2c, static_cast<CommandHandler>(&ScriptCommand::ANGLETOVECTOR), "COMMAND_ANGLETOVECTOR");
    Register(0x2d, static_cast<CommandHandler>(&ScriptCommand::VECTORTOANGLE), "COMMAND_VECTORTOANGLE");
    Register(0x2e, static_cast<CommandHandler>(&ScriptCommand::CHECKLINEOFSIGHTOBJECT),
             "COMMAND_CHECKLINEOFSIGHTOBJECT");
    Register(0x2f, static_cast<CommandHandler>(&ScriptCommand::CHECKLINEOFSIGHTPOSITION),
             "COMMAND_CHECKLINEOFSIGHTPOSITION");
    Register(0x30, static_cast<CommandHandler>(&ScriptCommand::INTTOFLOAT), "COMMAND_INTTOFLOAT");
    Register(0x31, static_cast<CommandHandler>(&ScriptCommand::FLOATTOINT), "COMMAND_FLOATTOINT");
    Register(0x32, static_cast<CommandHandler>(&ScriptCommand::INTTOSTRING), "COMMAND_INTTOSTRING");
    Register(0x95, static_cast<CommandHandler>(&ScriptCommand::TOSTRING), "COMMAND_TOSTRING");
    Register(0x33, static_cast<CommandHandler>(&ScriptCommand::StringToInt), "COMMAND_STRINGTOINT");
    Register(0x34, static_cast<CommandHandler>(&ScriptCommand::FLOATTOSTRING), "COMMAND_FLOATTOSTRING");
    Register(0x35, static_cast<CommandHandler>(&ScriptCommand::STRINGTOFLOAT), "COMMAND_STRINGTOFLOAT");
    Register(0x36, static_cast<CommandHandler>(&ScriptCommand::OBJECTTOSTRING), "COMMAND_OBJECTTOSTRING");
    Register(0x37, static_cast<CommandHandler>(&ScriptCommand::VECTORTOSTRING), "COMMAND_VECTORTOSTRING");
    Register(0x38, static_cast<CommandHandler>(&ScriptCommand::STRINGTOVECTOR), "COMMAND_STRINGTOVECTOR");
    Register(0x39, static_cast<CommandHandler>(&ScriptCommand::INTTOHEXSTRING), "COMMAND_INTTOHEXSTRING");
    Register(0x3a, static_cast<CommandHandler>(&ScriptCommand::StringToInt), "COMMAND_HEXSTRINGTOINT");
    Register(0x3b, static_cast<CommandHandler>(&ScriptCommand::CHARTOINT), "COMMAND_CHARTOINT");
    Register(0x3c, static_cast<CommandHandler>(&ScriptCommand::INTTOCHAR), "COMMAND_INTTOCHAR");
    Register(0x3d, static_cast<CommandHandler>(&ScriptCommand::FEETTOMETERS), "COMMAND_FEETTOMETERS");
    Register(0x3e, static_cast<CommandHandler>(&ScriptCommand::YARDSTOMETERS), "COMMAND_YARDSTOMETERS");
    Register(0x2dc, static_cast<CommandHandler>(&ScriptCommand::RESOURCETOSTRING), "COMMAND_RESOURCETOSTRING");
    Register(0x17f, static_cast<CommandHandler>(&ScriptCommand::SPLITSTRING), "COMMAND_SPLITSTRING");
    Register(0x3f, static_cast<CommandHandler>(&ScriptCommand::GETLOCALINT), "COMMAND_GETLOCALINT");
    Register(0x40, static_cast<CommandHandler>(&ScriptCommand::SETLOCALINT), "COMMAND_SETLOCALINT");
    Register(0x42, static_cast<CommandHandler>(&ScriptCommand::GETLOCALFLOAT), "COMMAND_GETLOCALFLOAT");
    Register(0x43, static_cast<CommandHandler>(&ScriptCommand::SETLOCALFLOAT), "COMMAND_SETLOCALFLOAT");
    Register(0x45, static_cast<CommandHandler>(&ScriptCommand::GETLOCALSTRING), "COMMAND_GETLOCALSTRING");
    Register(0x46, static_cast<CommandHandler>(&ScriptCommand::SETLOCALSTRING), "COMMAND_SETLOCALSTRING");
    Register(0x48, static_cast<CommandHandler>(&ScriptCommand::GETLOCALOBJECT), "COMMAND_GETLOCALOBJECT");
    Register(0x49, static_cast<CommandHandler>(&ScriptCommand::SETLOCALOBJECT), "COMMAND_SETLOCALOBJECT");
    Register(0x4b, static_cast<CommandHandler>(&ScriptCommand::GETLOCALLOCATION), "COMMAND_GETLOCALLOCATION");
    Register(0x4c, static_cast<CommandHandler>(&ScriptCommand::SETLOCALLOCATION), "COMMAND_SETLOCALLOCATION");
    Register(0x4e, static_cast<CommandHandler>(&ScriptCommand::GETLOCALPLAYER), "COMMAND_GETLOCALPLAYER");
    Register(0x4f, static_cast<CommandHandler>(&ScriptCommand::SETLOCALPLAYER), "COMMAND_SETLOCALPLAYER");
    Register(0x54, static_cast<CommandHandler>(&ScriptCommand::GETLOCALEVENT), "COMMAND_GETLOCALEVENT");
    Register(0x55, static_cast<CommandHandler>(&ScriptCommand::SETLOCALEVENT), "COMMAND_SETLOCALEVENT");
    Register(0x57, static_cast<CommandHandler>(&ScriptCommand::GETLOCALCOMMAND), "COMMAND_GETLOCALCOMMAND");
    Register(0x58, static_cast<CommandHandler>(&ScriptCommand::SETLOCALCOMMAND), "COMMAND_SETLOCALCOMMAND");
    Register(0x5a, static_cast<CommandHandler>(&ScriptCommand::GETLOCALEFFECT), "COMMAND_GETLOCALEFFECT");
    Register(0x5b, static_cast<CommandHandler>(&ScriptCommand::SETLOCALEFFECT), "COMMAND_SETLOCALEFFECT");
    Register(0x5d, 0, "COMMAND_GETLOCALITEMPROPERTY");
    Register(0x5e, 0, "COMMAND_SETLOCALITEMPROPERTY");
    Register(0x2e0, static_cast<CommandHandler>(&ScriptCommand::GETLOCALRESOURCE), "COMMAND_GETLOCALRESOURCE");
    Register(0x2e1, static_cast<CommandHandler>(&ScriptCommand::SETLOCALRESOURCE), "COMMAND_SETLOCALRESOURCE");
    Register(0x60, static_cast<CommandHandler>(&ScriptCommand::GETSTRINGLENGTH), "COMMAND_GETSTRINGLENGTH");
    Register(0x61, static_cast<CommandHandler>(&ScriptCommand::STRINGUPPERCASE), "COMMAND_STRINGUPPERCASE");
    Register(0x62, static_cast<CommandHandler>(&ScriptCommand::STRINGLOWERCASE), "COMMAND_STRINGLOWERCASE");
    Register(99, static_cast<CommandHandler>(&ScriptCommand::STRINGRIGHT), "COMMAND_STRINGRIGHT");
    Register(100, static_cast<CommandHandler>(&ScriptCommand::STRINGLEFT), "COMMAND_STRINGLEFT");
    Register(0x65, static_cast<CommandHandler>(&ScriptCommand::INSERTSTRING), "COMMAND_INSERTSTRING");
    Register(0x66, static_cast<CommandHandler>(&ScriptCommand::SUBSTRING), "COMMAND_SUBSTRING");
    Register(0x67, static_cast<CommandHandler>(&ScriptCommand::FINDSUBSTRING), "COMMAND_FINDSUBSTRING");
    Register(0x68, static_cast<CommandHandler>(&ScriptCommand::ISSTRINGEMPTY), "COMMAND_ISSTRINGEMPTY");
    Register(0xb3, static_cast<CommandHandler>(&ScriptCommand::GETSTRINGBYSTRID), "COMMAND_GETSTRINGBYSTRID");
    Register(0x69, static_cast<CommandHandler>(&ScriptCommand::SIGNALEVENT), "COMMAND_SIGNALEVENT");
    Register(0x6a, static_cast<CommandHandler>(&ScriptCommand::EVENT), "COMMAND_EVENT");
    Register(0x6b, static_cast<CommandHandler>(&ScriptCommand::ISEVENTVALID), "COMMAND_ISEVENTVALID");
    Register(0x6c, static_cast<CommandHandler>(&ScriptCommand::GETCURRENTEVENT), "COMMAND_GETCURRENTEVENT");
    Register(0x6d, static_cast<CommandHandler>(&ScriptCommand::GETEVENTCREATOR), "COMMAND_GETEVENTCREATOR");
    Register(0x6e, static_cast<CommandHandler>(&ScriptCommand::SETEVENTCREATOR), "COMMAND_SETEVENTCREATOR");
    Register(0x6f, static_cast<CommandHandler>(&ScriptCommand::GETEVENTTYPE), "COMMAND_GETEVENTTYPE");
    Register(0x70, static_cast<CommandHandler>(&ScriptCommand::SETEVENTTYPE), "COMMAND_SETEVENTTYPE");
    Register(0x71, static_cast<CommandHandler>(&ScriptCommand::GETEVENTINTEGER), "COMMAND_GETEVENTINTEGER");
    Register(0x72, static_cast<CommandHandler>(&ScriptCommand::SETEVENTINTEGER), "COMMAND_SETEVENTINTEGER");
    Register(0x73, static_cast<CommandHandler>(&ScriptCommand::GETEVENTFLOAT), "COMMAND_GETEVENTFLOAT");
    Register(0x74, static_cast<CommandHandler>(&ScriptCommand::SETEVENTFLOAT), "COMMAND_SETEVENTFLOAT");
    Register(0x75, static_cast<CommandHandler>(&ScriptCommand::GETEVENTOBJECT), "COMMAND_GETEVENTOBJECT");
    Register(0x76, static_cast<CommandHandler>(&ScriptCommand::SETEVENTOBJECT), "COMMAND_SETEVENTOBJECT");
    Register(0x77, static_cast<CommandHandler>(&ScriptCommand::GETEVENTSTRING), "COMMAND_GETEVENTSTRING");
    Register(0x78, static_cast<CommandHandler>(&ScriptCommand::SETEVENTSTRING), "COMMAND_SETEVENTSTRING");
    Register(0x83, static_cast<CommandHandler>(&ScriptCommand::GETEVENTLOCATION), "COMMAND_GETEVENTLOCATION");
    Register(0x84, static_cast<CommandHandler>(&ScriptCommand::SETEVENTLOCATION), "COMMAND_SETEVENTLOCATION");
    Register(0x2df, static_cast<CommandHandler>(&ScriptCommand::GETEVENTRESOURCE), "COMMAND_GETEVENTRESOURCE");
    Register(0x2de, static_cast<CommandHandler>(&ScriptCommand::SETEVENTRESOURCE), "COMMAND_SETEVENTRESOURCE");
    Register(0x79, static_cast<CommandHandler>(&ScriptCommand::HANDLEEVENT), "COMMAND_HANDLEEVENT");
    Register(0x7a, static_cast<CommandHandler>(&ScriptCommand::SETEVENTSCRIPT), "COMMAND_SETEVENTSCRIPT");
    Register(0x7b, static_cast<CommandHandler>(&ScriptCommand::ENABLEEVENT), "COMMAND_ENABLEEVENT");
    Register(0x7c, static_cast<CommandHandler>(&ScriptCommand::REGISTEREVENTLISTENER), "COMMAND_REGISTEREVENTLISTENER");
    Register(0x7d, static_cast<CommandHandler>(&ScriptCommand::UNREGISTEREVENTLISTENER),
             "COMMAND_UNREGISTEREVENTLISTENER");
    Register(0x7e, static_cast<CommandHandler>(&ScriptCommand::GETEVENTTARGET), "COMMAND_GETEVENTTARGET");
    Register(0x80, static_cast<CommandHandler>(&ScriptCommand::DELAYEVENT), "COMMAND_DELAYEVENT");
    Register(0x85, static_cast<CommandHandler>(&ScriptCommand::HANDLEEVENT_STRING), "COMMAND_HANDLEEVENT_STRING");
    Register(0xce, static_cast<CommandHandler>(&ScriptCommand::ISOBJECTVALID), "COMMAND_ISOBJECTVALID");
    Register(0xcf, static_cast<CommandHandler>(&ScriptCommand::GETOBJECTTYPE), "COMMAND_GETOBJECTTYPE");
    Register(0xd0, static_cast<CommandHandler>(&ScriptCommand::GETRESREF), "COMMAND_GETRESREF");
    Register(0x346, static_cast<CommandHandler>(&ScriptCommand::GETNAMESTRREF), "COMMAND_GETNAMESTRREF");
    Register(0xd1, static_cast<CommandHandler>(&ScriptCommand::GETTAG), "COMMAND_GETTAG");
    Register(0xd2, static_cast<CommandHandler>(&ScriptCommand::SETTAG), "COMMAND_SETTAG");
    Register(0x132, static_cast<CommandHandler>(&ScriptCommand::CREATEOBJECT), "COMMAND_CREATEOBJECT");
    Register(0xd3, static_cast<CommandHandler>(&ScriptCommand::GETOBJECTBYTAG), "COMMAND_GETOBJECTBYTAG");
    Register(0xd4, static_cast<CommandHandler>(&ScriptCommand::CREATEITEMONOBJECT), "COMMAND_CREATEITEMONOBJECT");
    Register(0xd5, static_cast<CommandHandler>(&ScriptCommand::CREATEPOOL), "COMMAND_CREATEPOOL");
    Register(0xd6, static_cast<CommandHandler>(&ScriptCommand::DESTROYOBJECT), "COMMAND_DESTROYOBJECT");
    Register(0xd7, static_cast<CommandHandler>(&ScriptCommand::ISDESTROYABLE), "COMMAND_ISDESTROYABLE");
    Register(0xd8, static_cast<CommandHandler>(&ScriptCommand::SETDESTROYABLE), "COMMAND_SETDESTROYABLE");
    Register(0xd9, static_cast<CommandHandler>(&ScriptCommand::ISPLOT), "COMMAND_ISPLOT");
    Register(0xda, static_cast<CommandHandler>(&ScriptCommand::SETPLOT), "COMMAND_SETPLOT");
    Register(0xdb, static_cast<CommandHandler>(&ScriptCommand::ISIMMORTAL), "COMMAND_ISIMMORTAL");
    Register(0xdc, static_cast<CommandHandler>(&ScriptCommand::SETIMMORTAL), "COMMAND_SETIMMORTAL");
    Register(0xdd, static_cast<CommandHandler>(&ScriptCommand::GETAILEVEL), "COMMAND_GETAILEVEL");
    Register(0xde, static_cast<CommandHandler>(&ScriptCommand::SETAILEVEL), "COMMAND_SETAILEVEL");
    Register(0xdf, static_cast<CommandHandler>(&ScriptCommand::GetAreaOrAttackTarget), "COMMAND_GETAREA");
    Register(0xe0, static_cast<CommandHandler>(&ScriptCommand::GETMODULE), "COMMAND_GETMODULE");
    Register(0xe2, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_ISITEMIDENTIFIED");
    Register(0xe3, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_SETITEMIDENTIFIED");
    Register(0xe4, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_GETITEMIDENTIFYLOREDIFFICULTY");
    Register(0xe5, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_SETITEMIDENTIFYLOREDIFFICULTY");
    Register(0xe6, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_RESTOREOBJECT");
    Register(0xe7, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_GETCREATURESTEALTHMODE");
    Register(0xe8, FoldedCommandHandler(&CSCommandHandler::AppearStart), "COMMAND_ISCREATURESKILLSUCCESSFUL");
    Register(0x2db, static_cast<CommandHandler>(&ScriptCommand::ISCONJURING), "COMMAND_ISCONJURING");
    Register(0x8d, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETACTIVE");
    Register(0x8c, static_cast<CommandHandler>(&ScriptCommand::SETACTIVE), "COMMAND_SETACTIVE");
    Register(0x18a, static_cast<CommandHandler>(&ScriptCommand::SetAttackOrAimLoopDuration),
             "COMMAND_SETAIMLOOPDURATION");
    Register(0x161, static_cast<CommandHandler>(&ScriptCommand::SetAttackOrAimLoopDuration),
             "COMMAND_SETATTACKDURATION");
    Register(0x2a1, static_cast<CommandHandler>(&ScriptCommand::FilterOrGetObjectsInShape),
             "COMMAND_GETALLOBJECTSINSHAPE");
    Register(0xc5, static_cast<CommandHandler>(&ScriptCommand::FilterOrGetObjectsInShape),
             "COMMAND_FILTEROBJECTSINSHAPE");
    Register(0xcd, static_cast<CommandHandler>(&ScriptCommand::GETCREATURESINMELEERING),
             "COMMAND_GETCREATURESINMELEERING");
    Register(0x25e, static_cast<CommandHandler>(&ScriptCommand::GETMELEERINGPOSITION), "COMMAND_GETMELEERINGPOSITION");
    Register(0xc4, static_cast<CommandHandler>(&ScriptCommand::PLAYOVERLAYANIMATION), "COMMAND_PLAYOVERLAYANIMATION");
    Register(0xbb, static_cast<CommandHandler>(&ScriptCommand::SETFORCEVISIBLE), "COMMAND_SETFORCEVISIBLE");
    Register(0xc1, static_cast<CommandHandler>(&ScriptCommand::FireProjectile), "COMMAND_FIREPROJECTILE");
    Register(0x172, static_cast<CommandHandler>(&ScriptCommand::FireProjectile), "COMMAND_FIREHOMINGPROJECTILE");
    Register(0x173, static_cast<CommandHandler>(&ScriptCommand::SETPROJECTILEIMPACTEVENT),
             "COMMAND_SETPROJECTILEIMPACTEVENT");
    Register(0x2a4, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETINTERACTIVE");
    Register(0x2a5, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETINTERACTIVE");
    Register(0x16b, static_cast<CommandHandler>(&ScriptCommand::GETISHUMANOID), "COMMAND_GETISHUMANOID");
    Register(0x182, static_cast<CommandHandler>(&ScriptCommand::SCALEEQUIPPEDITEMS), "COMMAND_SCALEEQUIPPEDITEMS");
    Register(0x184, static_cast<CommandHandler>(&ScriptCommand::ISMOVING), "COMMAND_ISMOVING");
    Register(0xcc, static_cast<CommandHandler>(&ScriptCommand::UPDATETHREATTABLE), "COMMAND_UPDATETHREATTABLE");
    Register(0xcb, static_cast<CommandHandler>(&ScriptCommand::CLEARENEMYTHREAT), "COMMAND_CLEARENEMYTHREAT");
    Register(0xca, static_cast<CommandHandler>(&ScriptCommand::CLEARTHREATTABLE), "COMMAND_CLEARTHREATTABLE");
    Register(0xc9, static_cast<CommandHandler>(&ScriptCommand::GETTHREATTABLESIZE), "COMMAND_GETTHREATTABLESIZE");
    Register(200, static_cast<CommandHandler>(&ScriptCommand::GETTHREATENEMY), "COMMAND_GETTHREATENEMY");
    Register(199, static_cast<CommandHandler>(&ScriptCommand::GETTHREATVALUEBYINDEX), "COMMAND_GETTHREATVALUEBYINDEX");
    Register(0xc6, static_cast<CommandHandler>(&ScriptCommand::GETTHREATVALUEBYOBJECTID),
             "COMMAND_GETTHREATVALUEBYOBJECTID");
    Register(0xe9, static_cast<CommandHandler>(&ScriptCommand::GETHEALTH), "COMMAND_GETHEALTH");
    Register(0xea, static_cast<CommandHandler>(&ScriptCommand::SETHEALTH), "COMMAND_SETHEALTH");
    Register(0xeb, static_cast<CommandHandler>(&ScriptCommand::GETMAXHEALTH), "COMMAND_GETMAXHEALTH");
    Register(0xec, static_cast<CommandHandler>(&ScriptCommand::SETMAXHEALTH), "COMMAND_SETMAXHEALTH");
    Register(0xed, static_cast<CommandHandler>(&ScriptCommand::ISDEAD), "COMMAND_ISDEAD");
    Register(0x146, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_HASDEATHEFFECT");
    Register(0xee, static_cast<CommandHandler>(&ScriptCommand::GetCreatureManaOrStamina), "COMMAND_GETCREATURESTAMINA");
    Register(0xef, static_cast<CommandHandler>(&ScriptCommand::SetCreatureManaOrStamina), "COMMAND_SETCREATURESTAMINA");
    Register(0xf0, static_cast<CommandHandler>(&ScriptCommand::GetCreatureMaxManaOrStamina),
             "COMMAND_GETCREATUREMAXSTAMINA");
    Register(0xf1, static_cast<CommandHandler>(&ScriptCommand::SetCreatureMaxManaOrStamina),
             "COMMAND_SETCREATUREMAXSTAMINA");
    Register(0xf2, static_cast<CommandHandler>(&ScriptCommand::GetCreatureManaOrStamina), "COMMAND_GETCREATUREMANA");
    Register(0xf3, static_cast<CommandHandler>(&ScriptCommand::SetCreatureManaOrStamina), "COMMAND_SETCREATUREMANA");
    Register(0xf4, static_cast<CommandHandler>(&ScriptCommand::GetCreatureMaxManaOrStamina),
             "COMMAND_GETCREATUREMAXMANA");
    Register(0xf5, static_cast<CommandHandler>(&ScriptCommand::SetCreatureMaxManaOrStamina),
             "COMMAND_SETCREATUREMAXMANA");
    Register(0xf8, static_cast<CommandHandler>(&ScriptCommand::GETCREATUREATTRIBUTE), "COMMAND_GETCREATUREATTRIBUTE");
    Register(0x2e2, static_cast<CommandHandler>(&ScriptCommand::GETCREATUREPROPERTY), "COMMAND_GETCREATUREPROPERTY");
    Register(0x2e3, static_cast<CommandHandler>(&ScriptCommand::GETCREATUREPROPERTYTYPE),
             "COMMAND_GETCREATUREPROPERTYTYPE");
    Register(0x2e4, static_cast<CommandHandler>(&ScriptCommand::SETCREATUREPROPERTY), "COMMAND_SETCREATUREPROPERTY");
    Register(0x2e5, static_cast<CommandHandler>(&ScriptCommand::UPDATECREATUREPROPERTY),
             "COMMAND_UPDATECREATUREPROPERTY");
    Register(0xf9, 0, "COMMAND_HASSPELL");
    Register(0xfa, 0, "COMMAND_ADDSPELL");
    Register(0xfb, 0, "COMMAND_REMOVESPELL");
    Register(0xfc, static_cast<CommandHandler>(&ScriptCommand::HasAddOrRemoveAbility), "COMMAND_GETHASABILITY");
    Register(0x262, static_cast<CommandHandler>(&ScriptCommand::ISABILITYAVAILABLE), "COMMAND_ISABILITYAVAILABLE");
    Register(0xfd, static_cast<CommandHandler>(&ScriptCommand::HasAddOrRemoveAbility), "COMMAND_ADDABILITY");
    Register(0xfe, static_cast<CommandHandler>(&ScriptCommand::HasAddOrRemoveAbility), "COMMAND_REMOVEABILITY");
    Register(0x267, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETABILITYCOUNT");
    Register(0x35b, static_cast<CommandHandler>(&ScriptCommand::GETABILITYLIST), "COMMAND_GETABILITYLIST");
    Register(0xff, 0, "COMMAND_GETCREATURESKILLRANK");
    Register(0x100, 0, "COMMAND_SETCREATURESKILLRANK");
    Register(0x101, 0, "COMMAND_SETCREATUREXP");
    Register(0x102, 0, "COMMAND_GETCREATUREXP");
    Register(0x103, 0, "COMMAND_ADDCREATUREXP");
    Register(0x104, 0, "COMMAND_REMOVECREATUREXP");
    Register(0x105, 0, "COMMAND_GETCREATUREALIGNMENT");
    Register(0x106, 0, "COMMAND_SETCREATUREALIGNMENT");
    Register(0xb7, static_cast<CommandHandler>(&ScriptCommand::GETCREATURERANK), "COMMAND_GETCREATURERANK");
    Register(0x2fe, static_cast<CommandHandler>(&ScriptCommand::SETCREATURERANK), "COMMAND_SETCREATURERANK");
    Register(0xb8, static_cast<CommandHandler>(&ScriptCommand::GETCANDIEPERMANENTLY), "COMMAND_GETCANDIEPERMANENTLY");
    Register(0x2fb, static_cast<CommandHandler>(&ScriptCommand::GETCOMBATANTTYPE), "COMMAND_GETCOMBATANTTYPE");
    Register(0x13b, static_cast<CommandHandler>(&ScriptCommand::GETCREATURETREASURECATEGORY),
             "COMMAND_GETCREATURETREASURECATEGORY");
    Register(0x145, static_cast<CommandHandler>(&ScriptCommand::SETCLASSRANK), "COMMAND_SETCLASSRANK");
    Register(0x26f, static_cast<CommandHandler>(&ScriptCommand::GETCLASSRANK), "COMMAND_GETCLASSRANK");
    Register(0x16c, static_cast<CommandHandler>(&ScriptCommand::SHOWASALLYONMAP), "COMMAND_SHOWASALLYONMAP");
    Register(0x27d, static_cast<CommandHandler>(&ScriptCommand::BACKGROUNDDEFAULTSINDEX),
             "COMMAND_BACKGROUNDDEFAULTSINDEX");
    Register(0x107, static_cast<CommandHandler>(&ScriptCommand::GETCREATUREGENDER), "COMMAND_GETCREATUREGENDER");
    Register(0x108, static_cast<CommandHandler>(&ScriptCommand::SETCREATUREGENDER), "COMMAND_SETCREATUREGENDER");
    Register(0x109, 0, "COMMAND_GETCREATURESIZE");
    Register(0x10a, 0, "COMMAND_SETCREATURESIZE");
    Register(0x10b, 0, "COMMAND_GETCREATURESPEED");
    Register(0x10c, 0, "COMMAND_SETCREATURESPEED");
    Register(0x10d, static_cast<CommandHandler>(&ScriptCommand::GETCREATURERACIALTYPE),
             "COMMAND_GETCREATURERACIALTYPE");
    Register(0x10e, static_cast<CommandHandler>(&ScriptCommand::SETCREATURERACIALTYPE),
             "COMMAND_SETCREATURERACIALTYPE");
    Register(0x10f, 0, "COMMAND_GETCREATUREAGE");
    Register(0x110, 0, "COMMAND_SETCREATUREAGE");
    Register(0x112, 0, "COMMAND_SETCREATUREAPPEARANCE");
    Register(0x113, static_cast<CommandHandler>(&ScriptCommand::GETNAME), "COMMAND_GETNAME");
    Register(0x114, static_cast<CommandHandler>(&ScriptCommand::SETNAME), "COMMAND_SETNAME");
    Register(0x133, static_cast<CommandHandler>(&ScriptCommand::SETLOCNAME), "COMMAND_SETLOCNAME");
    Register(0x115, 0, "COMMAND_GETRANDOMNAME");
    Register(0x2cf, static_cast<CommandHandler>(&ScriptCommand::GETCREATUREGORELEVEL), "COMMAND_GETCREATUREGORELEVEL");
    Register(0x2d0, static_cast<CommandHandler>(&ScriptCommand::SETCREATUREGORELEVEL), "COMMAND_SETCREATUREGORELEVEL");
    Register(0x96, static_cast<CommandHandler>(&ScriptCommand::GETAPPEARANCETYPE), "COMMAND_GETAPPEARANCETYPE");
    Register(0xb2, static_cast<CommandHandler>(&ScriptCommand::SETAPPEARANCETYPE), "COMMAND_SETAPPEARANCETYPE");
    Register(0xab, static_cast<CommandHandler>(&ScriptCommand::GETITEMHERALDRY), "COMMAND_GETITEMHERALDRY");
    Register(0xac, static_cast<CommandHandler>(&ScriptCommand::SETITEMHERALDRY), "COMMAND_SETITEMHERALDRY");
    Register(0x283, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETCREATUREISGHOST");
    Register(0x282, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETCREATUREISSTATUE");
    Register(0x2be, static_cast<CommandHandler>(&ScriptCommand::SETCREATURES_TIME_BEFORE_DECAY),
             "COMMAND_SETCREATURES_TIME_BEFORE_DECAY");
    Register(0x2ba, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETBODYBAG_DECAY_DELAY");
    Register(0x116, 0, "COMMAND_GETAREAPROPERTIES");
    Register(0x289, 0, "COMMAND_SETAREAPROPERTIES");
    Register(0x2c3, static_cast<CommandHandler>(&ScriptCommand::GetObjectsInAreaOrAOE), "COMMAND_GETOBJECTSINAREA");
    Register(0x2e9, static_cast<CommandHandler>(&ScriptCommand::DOAREATRANSITION), "COMMAND_DOAREATRANSITION");
    Register(0x165, static_cast<CommandHandler>(&ScriptCommand::LINKAREAMINIMAPS), "COMMAND_LINKAREAMINIMAPS");
    Register(0x35a, static_cast<CommandHandler>(&ScriptCommand::SETSHAREDCHARAREANAME),
             "COMMAND_SETSHAREDCHARAREANAME");
    Register(0x118, 0, "COMMAND_GETAREAOFEFFECTCREATOR");
    Register(0x1bd, static_cast<CommandHandler>(&ScriptCommand::GETCLUSTERCENTER), "COMMAND_GETCLUSTERCENTER");
    Register(0x14e, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETAOEFLAGS");
    Register(0x14f, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETAOEFLAGS");
    Register(0x150, static_cast<CommandHandler>(&ScriptCommand::IsPerceivingOrInAOE), "COMMAND_ISINAOE");
    Register(0x151, static_cast<CommandHandler>(&ScriptCommand::GetObjectsInAreaOrAOE), "COMMAND_GETCREATURESINAOE");
    Register(0x185, static_cast<CommandHandler>(&ScriptCommand::GETABILITIESDUETOAOES),
             "COMMAND_GETABILITIESDUETOAOES");
    Register(0x34d, static_cast<CommandHandler>(&ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT),
             "COMMAND_SETINDIVIDUALIMPACTAOEEVENT");
    Register(0x119, 0, "COMMAND_GETOPENSTATE");
    Register(0x11a, 0, "COMMAND_ISUSEABLE");
    Register(0x11b, 0, "COMMAND_SETUSEABLE");
    Register(0x11c, 0, "COMMAND_ISCONTAINER");
    Register(0x11d, 0, "COMMAND_SETCONTAINER");
    Register(0x11e, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLESTATE), "COMMAND_GETPLACEABLESTATE");
    Register(0x11f, static_cast<CommandHandler>(&ScriptCommand::SETPLACEABLESTATE), "COMMAND_SETPLACEABLESTATE");
    Register(0x120, 0, "COMMAND_GETTRANSITIONTARGET");
    Register(0x121, 0, "COMMAND_SETTRANSITIONTARGET");
    Register(0x122, 0, "COMMAND_ISDOORCOMMANDPOSSIBLE");
    Register(0x97, static_cast<CommandHandler>(&ScriptCommand::SETPLACEABLEACTIONRESULT),
             "COMMAND_SETPLACEABLEACTIONRESULT");
    Register(0x98, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEACTION), "COMMAND_GETPLACEABLEACTION");
    Register(0x99, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEBASETYPE), "COMMAND_GETPLACEABLEBASETYPE");
    Register(0x9a, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEAUTOREMOVEKEY),
             "COMMAND_GETPLACEABLEAUTOREMOVEKEY");
    Register(0x9b, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEKEYREQUIRED),
             "COMMAND_GETPLACEABLEKEYREQUIRED");
    Register(0x9c, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEKEYTAG), "COMMAND_GETPLACEABLEKEYTAG");
    Register(0x9d, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEPICKLOCKLEVEL),
             "COMMAND_GETPLACEABLEPICKLOCKLEVEL");
    Register(0x332, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLETREASURERANK),
             "COMMAND_GETPLACEABLETREASURERANK");
    Register(0x331, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLETREASURECATEGORY),
             "COMMAND_GETPLACEABLETREASURECATEGORY");
    Register(0x164, static_cast<CommandHandler>(&ScriptCommand::GETPLACEABLEPOPUPTEXT),
             "COMMAND_GETPLACEABLEPOPUPTEXT");
    Register(0x33b, static_cast<CommandHandler>(&ScriptCommand::GETCREATUREBODYBAG), "COMMAND_GETCREATUREBODYBAG");
    Register(0x123, static_cast<CommandHandler>(&ScriptCommand::GETITEMVALUE), "COMMAND_GETITEMVALUE");
    Register(0x124, 0, "COMMAND_GETITEMTYPE");
    Register(0x125, 0, "COMMAND_GETITEMDEFENSEVALUE");
    Register(0x126, 0, "COMMAND_ISWEAPONRANGED");
    Register(0x127, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_ISITEMDROPPABLE");
    Register(0x128, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETITEMDROPPABLE");
    Register(0x129, 0, "COMMAND_ISITEMSTOLEN");
    Register(0x12a, 0, "COMMAND_SETITEMSTOLEN");
    Register(299, static_cast<CommandHandler>(&ScriptCommand::GetItemStackSizes), "COMMAND_GETMAXITEMSTACKSIZE");
    Register(0x28a, 0, "COMMAND_SETMAXITEMSTACKSIZE");
    Register(300, static_cast<CommandHandler>(&ScriptCommand::GetItemStackSizes), "COMMAND_GETITEMSTACKSIZE");
    Register(0x12d, static_cast<CommandHandler>(&ScriptCommand::SETITEMSTACKSIZE), "COMMAND_SETITEMSTACKSIZE");
    Register(0x12e, 0, "COMMAND_HASITEMPROPERTY");
    Register(0x86, static_cast<CommandHandler>(&ScriptCommand::GETITEMATTACKRATING), "COMMAND_GETITEMATTACKRATING");
    Register(0x87, static_cast<CommandHandler>(&ScriptCommand::GETBASEITEMTYPE), "COMMAND_GETBASEITEMTYPE");
    Register(0x88, static_cast<CommandHandler>(&ScriptCommand::GETITEMMATERIALTYPE), "COMMAND_GETITEMMATERIALTYPE");
    Register(0x89, static_cast<CommandHandler>(&ScriptCommand::SETITEMMATERIALTYPE), "COMMAND_SETITEMMATERIALTYPE");
    Register(0x171, static_cast<CommandHandler>(&ScriptCommand::GETITEMMATERIALPROGRESSION),
             "COMMAND_GETITEMMATERIALPROGRESSION");
    Register(0xb4, static_cast<CommandHandler>(&ScriptCommand::GETITEMSININVENTORY), "COMMAND_GETITEMSININVENTORY");
    Register(0xbe, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETITEMABILITYID");
    Register(0xbf, static_cast<CommandHandler>(&ScriptCommand::SETITEMABILITYID), "COMMAND_SETITEMABILITYID");
    Register(0x131, static_cast<CommandHandler>(&ScriptCommand::GETITEMSTAT), "COMMAND_GETITEMSTAT");
    Register(0x32c, static_cast<CommandHandler>(&ScriptCommand::CANUSEITEM), "COMMAND_CANUSEITEM");
    Register(0x32d, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETCRREATURECANUSEITEM");
    Register(0x285, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETITEMDAMAGED");
    Register(0x286, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETITEMDAMAGED");
    Register(0x281, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_ISITEMSTEALABLE");
    Register(0x170, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETITEMUNIQUE");
    Register(0x335, static_cast<CommandHandler>(&ScriptCommand::GETITEMSUBITEMS), "COMMAND_GETITEMSUBITEMS");
    Register(0x336, static_cast<CommandHandler>(&ScriptCommand::ADDITEMSUBITEM), "COMMAND_ADDITEMSUBITEM");
    Register(0x337, static_cast<CommandHandler>(&ScriptCommand::REMOVEITEMSUBITEM), "COMMAND_REMOVEITEMSUBITEM");
    Register(0x154, static_cast<CommandHandler>(&ScriptCommand::LOADITEMSFROMTEMPLATE),
             "COMMAND_LOADITEMSFROMTEMPLATE");
    Register(0x166, static_cast<CommandHandler>(&ScriptCommand::GETITEMEQUIPSLOT), "COMMAND_GETITEMEQUIPSLOT");
    Register(0x177, static_cast<CommandHandler>(&ScriptCommand::SETITEMIRREMOVABLE), "COMMAND_SETITEMIRREMOVABLE");
    Register(0x178, static_cast<CommandHandler>(&ScriptCommand::ISITEMIRREMOVABLE), "COMMAND_ISITEMIRREMOVABLE");
    Register(0x179, static_cast<CommandHandler>(&ScriptCommand::SETITEMINDESTRUCTIBLE),
             "COMMAND_SETITEMINDESTRUCTIBLE");
    Register(0x17a, static_cast<CommandHandler>(&ScriptCommand::ISITEMINDESTRUCTIBLE), "COMMAND_ISITEMINDESTRUCTIBLE");
    Register(0x12f, static_cast<CommandHandler>(&ScriptCommand::ADDITEMPROPERTY), "COMMAND_ADDITEMPROPERTY");
    Register(0x130, static_cast<CommandHandler>(&ScriptCommand::REMOVEITEMPROPERTY), "COMMAND_REMOVEITEMPROPERTY");
    Register(0x13c, static_cast<CommandHandler>(&ScriptCommand::GETITEMPROPERTIES), "COMMAND_GETITEMPROPERTIES");
    Register(0x310, static_cast<CommandHandler>(&ScriptCommand::GETITEMPROPERTYPOWER), "COMMAND_GETITEMPROPERTYPOWER");
    Register(0x18b, static_cast<CommandHandler>(&ScriptCommand::GETPARTYPOOLLIST), "COMMAND_GETPARTYPOOLLIST");
    Register(0x18c, static_cast<CommandHandler>(&ScriptCommand::ADDTOPARTY), "COMMAND_ADDTOPARTY");
    Register(0x18d, static_cast<CommandHandler>(&ScriptCommand::REMOVEFROMPARTY), "COMMAND_REMOVEFROMPARTY");
    Register(0x18e, static_cast<CommandHandler>(&ScriptCommand::GETPARTYSIZE), "COMMAND_GETPARTYSIZE");
    Register(0x1f8, static_cast<CommandHandler>(&ScriptCommand::GETPARTYLIST), "COMMAND_GETPARTYLIST");
    Register(399, static_cast<CommandHandler>(&ScriptCommand::GETFOLLOWERSTATE), "COMMAND_GETFOLLOWERSTATE");
    Register(0x2c2, static_cast<CommandHandler>(&ScriptCommand::SETFOLLOWERSTATE), "COMMAND_SETFOLLOWERSTATE");
    Register(400, static_cast<CommandHandler>(&ScriptCommand::GETFOLLOWERSUBSTATE), "COMMAND_GETFOLLOWERSUBSTATE");
    Register(0x90, static_cast<CommandHandler>(&ScriptCommand::SETFOLLOWERSUBSTATE), "COMMAND_SETFOLLOWERSUBSTATE");
    Register(0x92, static_cast<CommandHandler>(&ScriptCommand::ISFOLLOWERLOCKED), "COMMAND_ISFOLLOWERLOCKED");
    Register(0x93, static_cast<CommandHandler>(&ScriptCommand::SETFOLLOWERLOCKED), "COMMAND_SETFOLLOWERLOCKED");
    Register(0x300, static_cast<CommandHandler>(&ScriptCommand::GETFOLLOWPARTYLEADER), "COMMAND_GETFOLLOWPARTYLEADER");
    Register(0x301, static_cast<CommandHandler>(&ScriptCommand::SETFOLLOWPARTYLEADER), "COMMAND_SETFOLLOWPARTYLEADER");
    Register(0x81, static_cast<CommandHandler>(&ScriptCommand::ISFOLLOWER), "COMMAND_ISFOLLOWER");
    Register(0x2ca, static_cast<CommandHandler>(&ScriptCommand::ISCONTROLLED), "COMMAND_ISCONTROLLED");
    Register(0x303, static_cast<CommandHandler>(&ScriptCommand::SHOWDEATHSCREEN), "COMMAND_SHOWDEATHSCREEN");
    Register(0x141, static_cast<CommandHandler>(&ScriptCommand::SETDEATHHINT), "COMMAND_SETDEATHHINT");
    Register(0x142, static_cast<CommandHandler>(&ScriptCommand::SETLOADHINT), "COMMAND_SETLOADHINT");
    Register(0x169, static_cast<CommandHandler>(&ScriptCommand::IgnoreString), "COMMAND_SETLOADIMAGE");
    Register(0x32e, static_cast<CommandHandler>(&ScriptCommand::SETCONTROLLABLE), "COMMAND_SETCONTROLLABLE");
    Register(0x32f, static_cast<CommandHandler>(&ScriptCommand::SETPRIMARYCONTROLLED), "COMMAND_SETPRIMARYCONTROLLED");
    Register(0x144, static_cast<CommandHandler>(&ScriptCommand::ADJUSTFOLLOWERAPPROVAL),
             "COMMAND_ADJUSTFOLLOWERAPPROVAL");
    Register(0x26e, static_cast<CommandHandler>(&ScriptCommand::GETFOLLOWERAPPROVAL), "COMMAND_GETFOLLOWERAPPROVAL");
    Register(0x17e, static_cast<CommandHandler>(&ScriptCommand::SETFOLLOWERAPPROVALENABLED),
             "COMMAND_SETFOLLOWERAPPROVALENABLED");
    Register(0x33d, static_cast<CommandHandler>(&ScriptCommand::SETFOLLOWERAPPROVALDESCRIPTION),
             "COMMAND_SETFOLLOWERAPPROVALDESCRIPTION");
    Register(0x270, static_cast<CommandHandler>(&ScriptCommand::GETPARTYLEADER), "COMMAND_GETPARTYLEADER");
    Register(0x271, static_cast<CommandHandler>(&ScriptCommand::SETPARTYLEADER), "COMMAND_SETPARTYLEADER");
    Register(0x15f, static_cast<CommandHandler>(&ScriptCommand::ADDNONPARTYFOLLOWER), "COMMAND_ADDNONPARTYFOLLOWER");
    Register(0x160, static_cast<CommandHandler>(&ScriptCommand::REMOVENONPARTYFOLLOWER),
             "COMMAND_REMOVENONPARTYFOLLOWER");
    Register(0x2d8, static_cast<CommandHandler>(&ScriptCommand::GETFOLLOWERWOULDBELOCATION),
             "COMMAND_GETFOLLOWERWOULDBELOCATION");
    Register(0x351, static_cast<CommandHandler>(&ScriptCommand::SETCAMERAZOOM), "COMMAND_SETCAMERAZOOM");
    Register(0x13d, static_cast<CommandHandler>(&ScriptCommand::GETPACKAGE), "COMMAND_GETPACKAGE");
    Register(0x13e, static_cast<CommandHandler>(&ScriptCommand::GETPACKAGEAI), "COMMAND_GETPACKAGEAI");
    Register(0x313, static_cast<CommandHandler>(&ScriptCommand::ISPARTYAIENABLED), "COMMAND_ISPARTYAIENABLED");
    Register(0x304, static_cast<CommandHandler>(&ScriptCommand::GETNUMTACTICS), "COMMAND_GETNUMTACTICS");
    Register(0x305, static_cast<CommandHandler>(&ScriptCommand::SETNUMTACTICS), "COMMAND_SETNUMTACTICS");
    Register(0x306, static_cast<CommandHandler>(&ScriptCommand::ISTACTICENABLED), "COMMAND_ISTACTICENABLED");
    Register(0x307, static_cast<CommandHandler>(&ScriptCommand::GETTACTICTARGETTYPE), "COMMAND_GETTACTICTARGETTYPE");
    Register(0x174, static_cast<CommandHandler>(&ScriptCommand::GETTACTICTARGETOBJECT),
             "COMMAND_GETTACTICTARGETOBJECT");
    Register(0x308, static_cast<CommandHandler>(&ScriptCommand::GETTACTICCONDITION), "COMMAND_GETTACTICCONDITION");
    Register(0x175, static_cast<CommandHandler>(&ScriptCommand::GETTACTICCONDITIONOBJECT),
             "COMMAND_GETTACTICCONDITIONOBJECT");
    Register(0x309, static_cast<CommandHandler>(&ScriptCommand::GETTACTICCOMMAND), "COMMAND_GETTACTICCOMMAND");
    Register(0x30a, static_cast<CommandHandler>(&ScriptCommand::GETTACTICCOMMANDPARAM),
             "COMMAND_GETTACTICCOMMANDPARAM");
    Register(0x176, static_cast<CommandHandler>(&ScriptCommand::GETTACTICCOMMANDITEM), "COMMAND_GETTACTICCOMMANDITEM");
    Register(0x13f, static_cast<CommandHandler>(&ScriptCommand::SETTACTICENTRY), "COMMAND_SETTACTICENTRY");
    Register(0x16d, static_cast<CommandHandler>(&ScriptCommand::GETTACTICPRESETID), "COMMAND_GETTACTICPRESETID");
    Register(0x16e, static_cast<CommandHandler>(&ScriptCommand::SETTACTICPRESETID), "COMMAND_SETTACTICPRESETID");
    Register(0x16f, static_cast<CommandHandler>(&ScriptCommand::ADDTACTICPRESETID), "COMMAND_ADDTACTICPRESETID");
    Register(0x191, static_cast<CommandHandler>(&ScriptCommand::GETITEMINEQUIPSLOT), "COMMAND_GETITEMINEQUIPSLOT");
    Register(0x192, 0, "COMMAND_ADDITEMTOINVENTORY");
    Register(0x193, static_cast<CommandHandler>(&ScriptCommand::REMOVEITEMFROMINVENTORY),
             "COMMAND_REMOVEITEMFROMINVENTORY");
    Register(0x17b, static_cast<CommandHandler>(&ScriptCommand::REMOVEITEMSBYTAG), "COMMAND_REMOVEITEMSBYTAG");
    Register(0x17c, static_cast<CommandHandler>(&ScriptCommand::COUNTITEMSBYTAG), "COMMAND_COUNTITEMSBYTAG");
    Register(0x196, static_cast<CommandHandler>(&ScriptCommand::ADDGOLD), "COMMAND_ADDGOLD");
    Register(0x197, 0, "COMMAND_REMOVEGOLD");
    Register(0x198, static_cast<CommandHandler>(&ScriptCommand::GETGOLD), "COMMAND_GETGOLD");
    Register(0x199, static_cast<CommandHandler>(&ScriptCommand::SETGOLD), "COMMAND_SETGOLD");
    Register(0x19a, static_cast<CommandHandler>(&ScriptCommand::OPENINVENTORY), "COMMAND_OPENINVENTORY");
    Register(0x2a3, static_cast<CommandHandler>(&ScriptCommand::GETITEMPOSSESSEDBY), "COMMAND_GETITEMPOSSESSEDBY");
    Register(0x111, static_cast<CommandHandler>(&ScriptCommand::SWITCHWEAPONSET), "COMMAND_SWITCHWEAPONSET");
    Register(0xa7, static_cast<CommandHandler>(&ScriptCommand::GETACTIVEWEAPONSET), "COMMAND_GETACTIVEWEAPONSET");
    Register(0x188, static_cast<CommandHandler>(&ScriptCommand::EquipOrUnequipItem), "COMMAND_EQUIPITEM");
    Register(0x189, static_cast<CommandHandler>(&ScriptCommand::EquipOrUnequipItem), "COMMAND_UNEQUIPITEM");
    Register(0xa0, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty),
             "COMMAND_GETWEAPONSUNSHEATHEDSTATUS");
    Register(0x187, static_cast<CommandHandler>(&ScriptCommand::SETCANCHANGEEQUIPMENT),
             "COMMAND_SETCANCHANGEEQUIPMENT");
    Register(0x194, static_cast<CommandHandler>(&ScriptCommand::GETMAXINVENTORYSIZE), "COMMAND_GETMAXINVENTORYSIZE");
    Register(0x195, static_cast<CommandHandler>(&ScriptCommand::SETMAXINVENTORYSIZE), "COMMAND_SETMAXINVENTORYSIZE");
    Register(0x159, static_cast<CommandHandler>(&ScriptCommand::STOREPARTYINVENTORY), "COMMAND_STOREPARTYINVENTORY");
    Register(0x15a, static_cast<CommandHandler>(&ScriptCommand::STOREFOLLOWERINVENTORY),
             "COMMAND_STOREFOLLOWERINVENTORY");
    Register(0x15b, static_cast<CommandHandler>(&ScriptCommand::RESTOREPARTYINVENTORY),
             "COMMAND_RESTOREPARTYINVENTORY");
    Register(0x15c, static_cast<CommandHandler>(&ScriptCommand::RESTOREFOLLOWERINVENTORY),
             "COMMAND_RESTOREFOLLOWERINVENTORY");
    Register(0x15d, static_cast<CommandHandler>(&ScriptCommand::MOVEITEM), "COMMAND_MOVEITEM");
    Register(0x15e, static_cast<CommandHandler>(&ScriptCommand::MOVEALLITEMS), "COMMAND_MOVEALLITEMS");
    Register(0x19b, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty),
             "COMMAND_GETTRAPDETECTIONDIFFICULTY");
    Register(0x19c, 0, "COMMAND_SETTRAPDETECTIONDIFFICULTY");
    Register(0x19d, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETTRAPDISARMDIFFICULTY");
    Register(0x19e, 0, "COMMAND_SETTRAPDISARMDIFFICULTY");
    Register(0x19f, 0, "COMMAND_ISTRAPDETECTED");
    Register(0x1a0, static_cast<CommandHandler>(&ScriptCommand::SETTRAPDETECTED), "COMMAND_SETTRAPDETECTED");
    Register(0x1a1, 0, "COMMAND_ISTRAPDISARMED");
    Register(0x1a2, 0, "COMMAND_SETTRAPDISARMED");
    Register(0x1a3, 0, "COMMAND_ISTRAPPED");
    Register(0x1a4, 0, "COMMAND_SETTRAPPED");
    Register(0x1a5, 0, "COMMAND_ISLOCKED");
    Register(0x1a6, 0, "COMMAND_SETLOCKED");
    Register(0x1a7, 0, "COMMAND_GETUNLOCKDIFFICULTY");
    Register(0x1a8, 0, "COMMAND_SETUNLOCKDIFFICULTY");
    Register(0x1a9, 0, "COMMAND_ISKEYREQUIRED");
    Register(0x1aa, 0, "COMMAND_SETKEYREQUIRED");
    Register(0x1ab, 0, "COMMAND_ISREMOVEKEYAFTERUSE");
    Register(0x1ac, 0, "COMMAND_SETREMOVEKEYAFTERUSE");
    Register(0x1ad, 0, "COMMAND_GETUNLOCKKEYTAG");
    Register(0x1ae, 0, "COMMAND_SETUNLOCKKEYTAG");
    Register(0x1af, 0, "COMMAND_GETTRAPCREATOR");
    Register(0x1b0, 0, "COMMAND_SETTRAPCREATOR");
    Register(0x1b1, static_cast<CommandHandler>(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECT");
    Register(0x1b2, static_cast<CommandHandler>(&ScriptCommand::GetNearestObjects),
             "COMMAND_GETNEARESTOBJECTTOLOCATION");
    Register(0x1b3, static_cast<CommandHandler>(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECTBYTAG");
    Register(0x1b4, static_cast<CommandHandler>(&ScriptCommand::GetNearestObjects), "COMMAND_GETNEARESTOBJECTBYGROUP");
    Register(0x7f, static_cast<CommandHandler>(&ScriptCommand::GetNearestObjects),
             "COMMAND_GETNEARESTOBJECTBYHOSTILITY");
    Register(0x168, static_cast<CommandHandler>(&ScriptCommand::GETSINGLENEARESTOBJECTBYTAG),
             "COMMAND_GETSINGLENEARESTOBJECTBYTAG");
    Register(0xa4, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_ISPERCEIVINGHOSTILE");
    Register(0xa5, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_ISPARTYPERCEIVINGHOSTILE");
    Register(0xa6, static_cast<CommandHandler>(&ScriptCommand::TRIGGERPERCEPTION), "COMMAND_TRIGGERPERCEPTION");
    Register(0xa9, static_cast<CommandHandler>(&ScriptCommand::GETPERCEIVEDCREATURELIST),
             "COMMAND_GETPERCEIVEDCREATURELIST");
    Register(0xaa, static_cast<CommandHandler>(&ScriptCommand::IsPerceivingOrInAOE), "COMMAND_ISPERCEIVING");
    Register(0x1be, static_cast<CommandHandler>(&ScriptCommand::CLEARPERCEPTIONLIST), "COMMAND_CLEARPERCEPTIONLIST");
    Register(0x1b5, 0, "COMMAND_SPEAKONELINERCONVERSATION");
    Register(0x1b6, static_cast<CommandHandler>(&ScriptCommand::GETPCSPEAKER), "COMMAND_GETPCSPEAKER");
    Register(0x1b7, 0, "COMMAND_GETLASTSPEAKER");
    Register(0x1b8, static_cast<CommandHandler>(&ScriptCommand::BEGINCONVERSATION), "COMMAND_BEGINCONVERSATION");
    Register(0x1b9, 0, "COMMAND_SETCUSTOMTOKEN");
    Register(0x1ba, 0, "COMMAND_INCONVERSATION");
    Register(0x1bb, static_cast<CommandHandler>(&ScriptCommand::GETCONVERSATIONENTRYPARAMETER),
             "COMMAND_GETCONVERSATIONENTRYPARAMETER");
    Register(0x1bc, static_cast<CommandHandler>(&ScriptCommand::HASCONVERSATION), "COMMAND_HASCONVERSATION");
    Register(0x158, static_cast<CommandHandler>(&ScriptCommand::DIALOGISAMBIENT), "COMMAND_DIALOGISAMBIENT");
    Register(0x278, static_cast<CommandHandler>(&ScriptCommand::BEGINSLIDESHOW), "COMMAND_BEGINSLIDESHOW");
    Register(0x272, static_cast<CommandHandler>(&ScriptCommand::CLEARAMBIENTDIALOGS), "COMMAND_CLEARAMBIENTDIALOGS");
    Register(0x1bf, static_cast<CommandHandler>(&ScriptCommand::OPENSTORE), "COMMAND_OPENSTORE");
    Register(0x1c0, static_cast<CommandHandler>(&ScriptCommand::STOREGETMONEY_STORESETMONEY), "COMMAND_STOREGETMONEY");
    Register(0x1c1, static_cast<CommandHandler>(&ScriptCommand::STOREGETMONEY_STORESETMONEY), "COMMAND_STORESETMONEY");
    Register(0x1c2, static_cast<CommandHandler>(&ScriptCommand::STOREGETMAXBUYPRICE), "COMMAND_STOREGETMAXBUYPRICE");
    Register(0x1c3, static_cast<CommandHandler>(&ScriptCommand::STORESETMAXBUYPRICE), "COMMAND_STORESETMAXBUYPRICE");
    Register(0x1c4, static_cast<CommandHandler>(&ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN),
             "COMMAND_STOREGETMARKUP");
    Register(0x1c5, static_cast<CommandHandler>(&ScriptCommand::STORESETMARKUP), "COMMAND_STORESETMARKUP");
    Register(0x139, static_cast<CommandHandler>(&ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN),
             "COMMAND_STOREGETMARKDOWN");
    Register(0x13a, static_cast<CommandHandler>(&ScriptCommand::STORESETMARKDOWN), "COMMAND_STORESETMARKDOWN");
    Register(0x27c, static_cast<CommandHandler>(&ScriptCommand::OPENITEMUPGRADEGUI), "COMMAND_OPENITEMUPGRADEGUI");
    Register(0x1c6, static_cast<CommandHandler>(&ScriptCommand::LOCATION), "COMMAND_LOCATION");
    Register(0x1c7, static_cast<CommandHandler>(&ScriptCommand::ISLOCATIONVALID), "COMMAND_ISLOCATIONVALID");
    Register(0x1c8, static_cast<CommandHandler>(&ScriptCommand::ISLOCATIONSAFE), "COMMAND_ISLOCATIONSAFE");
    Register(0x293, static_cast<CommandHandler>(&ScriptCommand::GETSAFELOCATION), "COMMAND_GETSAFELOCATION");
    Register(0x1c9, static_cast<CommandHandler>(&ScriptCommand::GETLOCATION), "COMMAND_GETLOCATION");
    Register(0x1ca, static_cast<CommandHandler>(&ScriptCommand::SETLOCATION), "COMMAND_SETLOCATION");
    Register(0x1cb, static_cast<CommandHandler>(&ScriptCommand::GETPOSITIONFROMLOCATION),
             "COMMAND_GETPOSITIONFROMLOCATION");
    Register(0x1cc, static_cast<CommandHandler>(&ScriptCommand::SETLOCATIONPOSITION), "COMMAND_SETLOCATIONPOSITION");
    Register(0x1cd, static_cast<CommandHandler>(&ScriptCommand::GETAREAFROMLOCATION), "COMMAND_GETAREAFROMLOCATION");
    Register(0x1ce, static_cast<CommandHandler>(&ScriptCommand::SETLOCATIONAREA), "COMMAND_SETLOCATIONAREA");
    Register(0x1cf, static_cast<CommandHandler>(&ScriptCommand::GETFACINGFROMLOCATION),
             "COMMAND_GETFACINGFROMLOCATION");
    Register(0x292, static_cast<CommandHandler>(&ScriptCommand::SETLOCATIONFACING), "COMMAND_SETLOCATIONFACING");
    Register(0x1d0, static_cast<CommandHandler>(&ScriptCommand::GETORIENTATIONFROMLOCATION),
             "COMMAND_GETORIENTATIONFROMLOCATION");
    Register(0x1d1, static_cast<CommandHandler>(&ScriptCommand::SETLOCATIONORIENTATION),
             "COMMAND_SETLOCATIONORIENTATION");
    Register(0x1d2, static_cast<CommandHandler>(&ScriptCommand::GETGROUPHOSTILITY), "COMMAND_GETGROUPHOSTILITY");
    Register(0x1d3, static_cast<CommandHandler>(&ScriptCommand::SETGROUPHOSTILITY), "COMMAND_SETGROUPHOSTILITY");
    Register(0x1d4, static_cast<CommandHandler>(&ScriptCommand::ISHOSTILE), "COMMAND_ISHOSTILE");
    Register(0x1d5, static_cast<CommandHandler>(&ScriptCommand::GETGROUPID), "COMMAND_GETGROUPID");
    Register(0x1d6, static_cast<CommandHandler>(&ScriptCommand::SETGROUPID), "COMMAND_SETGROUPID");
    Register(0x1d7, static_cast<CommandHandler>(&ScriptCommand::SETREACTIONOVERRIDE), "COMMAND_SETREACTIONOVERRIDE");
    Register(0x29d, static_cast<CommandHandler>(&ScriptCommand::RESETREACTION), "COMMAND_RESETREACTION");
    Register(0x326, static_cast<CommandHandler>(&ScriptCommand::SETTEAMID), "COMMAND_SETTEAMID");
    Register(0x327, static_cast<CommandHandler>(&ScriptCommand::GETTEAMID), "COMMAND_GETTEAMID");
    Register(0x328, static_cast<CommandHandler>(&ScriptCommand::GETTEAM), "COMMAND_GETTEAM");
    Register(0x1d8, 0, "COMMAND_SENDMESSAGETOPLAYER");
    Register(0x1d9, 0, "COMMAND_SENDMESSAGETOPLAYERBYSTRREF");
    Register(0x1da, 0, "COMMAND_SENDMESSAGETOGM");
    Register(0x1db, 0, "COMMAND_SENDFEEDBACKTOPLAYER");
    Register(0x1dc, 0, "COMMAND_SENDFEEDBACKTOPLAYERBYSTRREF");
    Register(0x1dd, static_cast<CommandHandler>(&ScriptCommand::PLAYSOUND), "COMMAND_PLAYSOUND");
    Register(0x1de, static_cast<CommandHandler>(&ScriptCommand::STOPSOUND), "COMMAND_STOPSOUND");
    Register(0x1df, static_cast<CommandHandler>(&ScriptCommand::PLAYSOUNDSET), "COMMAND_PLAYSOUNDSET");
    Register(0x1e0, static_cast<CommandHandler>(&ScriptCommand::SOUNDOBJECTPLAY), "COMMAND_SOUNDOBJECTPLAY");
    Register(0x1e1, static_cast<CommandHandler>(&ScriptCommand::SOUNDOBJECTSTOP), "COMMAND_SOUNDOBJECTSTOP");
    Register(0x1e2, 0, "COMMAND_SOUND_NOTUSED1");
    Register(0x1e3, 0, "COMMAND_SOUND_NOTUSED2");
    Register(0x1e4, static_cast<CommandHandler>(&ScriptCommand::PlayOrStopMusic), "COMMAND_PLAYMUSIC");
    Register(0x1e5, static_cast<CommandHandler>(&ScriptCommand::PlayOrStopMusic), "COMMAND_STOPMUSIC");
    Register(0x1e6, static_cast<CommandHandler>(&ScriptCommand::MUSIC_SETINTENSITY), "COMMAND_MUSIC_SETINTENSITY");
    Register(0x1e7, static_cast<CommandHandler>(&ScriptCommand::ACTIVATE_SOUND_BY_TAG),
             "COMMAND_ACTIVATE_SOUND_BY_TAG");
    Register(0x1e8, static_cast<CommandHandler>(&ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG),
             "COMMAND_SET_MUSIC_VOLUME_STATE_BY_TAG");
    Register(0x1e9, 0, "COMMAND_SOUND_NOTUSED5");
    Register(0x1ea, 0, "COMMAND_SOUND_NOTUSED6");
    Register(0x1eb, 0, "COMMAND_SOUND_NOTUSED7");
    Register(0x1ec, 0, "COMMAND_SOUND_NOTUSED8");
    Register(0x1ed, 0, "COMMAND_SOUND_NOTUSED9");
    Register(0x1ee, 0, "COMMAND_SOUND_NOTUSED10");
    Register(0xb6, static_cast<CommandHandler>(&ScriptCommand::SETSOUNDSET), "COMMAND_SETSOUNDSET");
    Register(0x1ef, 0, "COMMAND_SETTIME");
    Register(0x1f0, 0, "COMMAND_GETTIMEHOUR");
    Register(0x1f1, 0, "COMMAND_GETTIMEMINUTE");
    Register(0x1f2, 0, "COMMAND_GETTIMESECOND");
    Register(499, 0, "COMMAND_GETTIMEMILLISECOND");
    Register(0x33e, static_cast<CommandHandler>(&ScriptCommand::GETTIMEPLAYEDSECOND), "COMMAND_GETTIMEPLAYEDSECOND");
    Register(500, static_cast<CommandHandler>(&ScriptCommand::ISHERO), "COMMAND_ISHERO");
    Register(0x1f5, 0, "COMMAND_ISGM");
    Register(0x1f6, static_cast<CommandHandler>(&ScriptCommand::GETHERO), "COMMAND_GETHERO");
    Register(0xa8, static_cast<CommandHandler>(&ScriptCommand::GETCONTROLLED), "COMMAND_GETCONTROLLED");
    Register(0x1f7, 0, "COMMAND_ISPLAYERVALID");
    Register(0x53, static_cast<CommandHandler>(&ScriptCommand::GETPARTY), "COMMAND_GETPARTY");
    Register(0x1f9, 0, "COMMAND_GETPLAYERPUBLICCDKEY");
    Register(0x1fa, 0, "COMMAND_GETPLAYERIPADDRESS");
    Register(0x1fb, 0, "COMMAND_GETPLAYERNAME");
    Register(0x1fc, 0, "COMMAND_GETSTARTLOCATION");
    Register(0x1fd, 0, "COMMAND_KICKPLAYER");
    Register(0x1fe, 0, "COMMAND_BANPLAYER");
    Register(0x1ff, 0, "COMMAND_UNBANPLAYER");
    Register(0x200, 0, "COMMAND_ENDGAME");
    Register(0x201, static_cast<CommandHandler>(&ScriptCommand::AUTOSAVE), "COMMAND_AUTOSAVE");
    Register(0x202, 0, "COMMAND_SAVEGAME");
    Register(0x203, 0, "COMMAND_EXPORTCHARACTER");
    Register(0x204, 0, "COMMAND_EXPORTALLCHARACTERS");
    Register(0x205, 0, "COMMAND_EXPLOREAREA");
    Register(0x206, 0, "COMMAND_UNEXPLOREAREA");
    Register(0x207, 0, "COMMAND_DISABLEMINIMAP");
    Register(0x208, 0, "COMMAND_EXPLOREOBJECTRADIUS");
    Register(0x209, 0, "COMMAND_UNEXPLOREOBJECTRADIUS");
    Register(0x340, static_cast<CommandHandler>(&ScriptCommand::SAVEGAMEPOSTCAMPAIGN), "COMMAND_SAVEGAMEPOSTCAMPAIGN");
    Register(0x2f0, static_cast<CommandHandler>(&ScriptCommand::SETWORLDMAPGUISTATUS), "COMMAND_SETWORLDMAPGUISTATUS");
    Register(0x2f1, static_cast<CommandHandler>(&ScriptCommand::SETWORLDMAPLOCATIONSTATUS),
             "COMMAND_SETWORLDMAPLOCATIONSTATUS");
    Register(0x2f2, static_cast<CommandHandler>(&ScriptCommand::SETWORLDMAPPLAYERLOCATION),
             "COMMAND_SETWORLDMAPPLAYERLOCATION");
    Register(0x2f3, static_cast<CommandHandler>(&ScriptCommand::SETWORLDMAPPRIMARY), "COMMAND_SETWORLDMAPPRIMARY");
    Register(0x2f4, static_cast<CommandHandler>(&ScriptCommand::SETWORLDMAPSECONDARY), "COMMAND_SETWORLDMAPSECONDARY");
    Register(0x2f5, static_cast<CommandHandler>(&ScriptCommand::OPENPRIMARYWORLDMAP), "COMMAND_OPENPRIMARYWORLDMAP");
    Register(0x183, static_cast<CommandHandler>(&ScriptCommand::CLOSEPRIMARYWORLDMAP), "COMMAND_CLOSEPRIMARYWORLDMAP");
    Register(0x135, static_cast<CommandHandler>(&ScriptCommand::OPENFADEMAP), "COMMAND_OPENFADEMAP");
    Register(0x14c, static_cast<CommandHandler>(&ScriptCommand::REVEALCURRENTMAP), "COMMAND_REVEALCURRENTMAP");
    Register(0x2b8, static_cast<CommandHandler>(&ScriptCommand::WORLDMAPSTARTTRAVELLING),
             "COMMAND_WORLDMAPSTARTTRAVELLING");
    Register(0x2b9, static_cast<CommandHandler>(&ScriptCommand::WORLDMAPCOMPLETERANDOMENCOUNTER),
             "COMMAND_WORLDMAPCOMPLETERANDOMENCOUNTER");
    Register(600, static_cast<CommandHandler>(&ScriptCommand::SETWORLDMAPLOCATIONLOCNAME),
             "COMMAND_SETWORLDMAPLOCATIONLOCNAME");
    Register(0x20b, 0, "COMMAND_GETSPELLTARGETOBJECT");
    Register(0x20c, 0, "COMMAND_GETSPELLTARGETLOCATION");
    Register(0x20a, static_cast<CommandHandler>(&ScriptCommand::GetAreaOrAttackTarget), "COMMAND_GETATTACKTARGET");
    Register(0x20d, static_cast<CommandHandler>(&ScriptCommand::SETCOMBATSTATE), "COMMAND_SETCOMBATSTATE");
    Register(0x20e, static_cast<CommandHandler>(&ScriptCommand::GETCOMBATSTATE), "COMMAND_GETCOMBATSTATE");
    Register(0x2d5, static_cast<CommandHandler>(&ScriptCommand::SETMODALABILITY), "COMMAND_SETMODALABILITY");
    Register(0x2d6, static_cast<CommandHandler>(&ScriptCommand::ISMODALABILITYACTIVE), "COMMAND_ISMODALABILITYACTIVE");
    Register(0x2b5, static_cast<CommandHandler>(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETWEAPONATTACKRATING");
    Register(699, static_cast<CommandHandler>(&ScriptCommand::GetWeaponCombatStat), "COMMAND_GETWEAPONBASEDAMAGE");
    Register(700, static_cast<CommandHandler>(&ScriptCommand::GetWeaponCombatStat),
             "COMMAND_GETCREATURESTRENGTHMODIFIER");
    Register(0x2bd, static_cast<CommandHandler>(&ScriptCommand::GetWeaponCombatStat),
             "COMMAND_GETWEAPONSTRENGTHMODIFIER");
    Register(0x2bf, static_cast<CommandHandler>(&ScriptCommand::GetWeaponCombatStat),
             "COMMAND_GETWEAPONARMOURPENETRATION");
    Register(0x2b3, static_cast<CommandHandler>(&ScriptCommand::SETATTACKRESULT), "COMMAND_SETATTACKRESULT");
    Register(0x2cb, static_cast<CommandHandler>(&ScriptCommand::SETABILITYRESULT), "COMMAND_SETABILITYRESULT");
    Register(0x2b7, static_cast<CommandHandler>(&ScriptCommand::RETRIEVEATTACKIMPACTDAMAGEEFFECT),
             "COMMAND_RETRIEVEATTACKIMPACTDAMAGEEFFECT");
    Register(0x2a0, static_cast<CommandHandler>(&ScriptCommand::SPAWNBODYBAG), "COMMAND_SPAWNBODYBAG");
    Register(0xb9, static_cast<CommandHandler>(&ScriptCommand::ENABLEWEAPONTRAIL), "COMMAND_ENABLEWEAPONTRAIL");
    Register(0xc2, static_cast<CommandHandler>(&ScriptCommand::SETCOOLDOWN), "COMMAND_SETCOOLDOWN");
    Register(0xc3, static_cast<CommandHandler>(&ScriptCommand::GETREMAININGCOOLDOWN), "COMMAND_GETREMAININGCOOLDOWN");
    Register(0x330, static_cast<CommandHandler>(&ScriptCommand::GETCONDITIONEDABILITIES),
             "COMMAND_GETCONDITIONEDABILITIES");
    Register(0x333, static_cast<CommandHandler>(&ScriptCommand::CANUSECONDITIONEDABILITY),
             "COMMAND_CANUSECONDITIONEDABILITY");
    Register(0x140, static_cast<CommandHandler>(&ScriptCommand::CLEARABILITYLIST), "COMMAND_CLEARABILITYLIST");
    Register(0x162, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETWEAPONSTYLE");
    Register(0x211, static_cast<CommandHandler>(&ScriptCommand::GETGAMEMODE), "COMMAND_GETGAMEMODE");
    Register(0x212, static_cast<CommandHandler>(&ScriptCommand::SETGAMEMODE), "COMMAND_SETGAMEMODE");
    Register(0x16a, static_cast<CommandHandler>(&ScriptCommand::SHOWSTARTMENU), "COMMAND_SHOWSTARTMENU");
    Register(0xbc, static_cast<CommandHandler>(&ScriptCommand::TOGGLEGAMEPAUSE), "COMMAND_TOGGLEGAMEPAUSE");
    Register(0xbd, static_cast<CommandHandler>(&ScriptCommand::GETAUTOPAUSECOMBATSTATUS),
             "COMMAND_GETAUTOPAUSECOMBATSTATUS");
    Register(0x213, 0, "COMMAND_COMMAND");
    Register(0x214, 0, "COMMAND_ISCOMMANDVALID");
    Register(0x215, static_cast<CommandHandler>(&ScriptCommand::ADDCOMMAND), "COMMAND_ADDCOMMAND");
    Register(0x274, static_cast<CommandHandler>(&ScriptCommand::ISCOMMANDPLAYERISSUED),
             "COMMAND_ISCOMMANDPLAYERISSUED");
    Register(0x216, static_cast<CommandHandler>(&ScriptCommand::REMOVECOMMANDBYINDEX), "COMMAND_REMOVECOMMANDBYINDEX");
    Register(0x217, static_cast<CommandHandler>(&ScriptCommand::REMOVECOMMAND), "COMMAND_REMOVECOMMAND");
    Register(0x219, 0, "COMMAND_INSERTCOMMAND");
    Register(0x21a, static_cast<CommandHandler>(&ScriptCommand::CLEARALLCOMMANDS), "COMMAND_CLEARALLCOMMANDS");
    Register(0x14, static_cast<CommandHandler>(&ScriptCommand::GETPREVIOUSCOMMAND), "COMMAND_GETPREVIOUSCOMMAND");
    Register(0x21b, static_cast<CommandHandler>(&ScriptCommand::GETCURRENTCOMMAND), "COMMAND_GETCURRENTCOMMAND");
    Register(0x21c, static_cast<CommandHandler>(&ScriptCommand::CLEARCURRENTCOMMAND), "COMMAND_CLEARCURRENTCOMMAND");
    Register(0x218, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDBYINDEX), "COMMAND_GETCOMMANDBYINDEX");
    Register(0x2d4, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDQUEUESIZE), "COMMAND_GETCOMMANDQUEUESIZE");
    Register(0x21d, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDTYPE), "COMMAND_GETCOMMANDTYPE");
    Register(0x21e, 0, "COMMAND_SETCOMMANDTYPE");
    Register(0x2da, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDPRIORITY), "COMMAND_GETCOMMANDPRIORITY");
    Register(0x21f, 0, "COMMAND_GETCOMMANDID");
    Register(0x220, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDINT), "COMMAND_GETCOMMANDINT");
    Register(0x221, static_cast<CommandHandler>(&ScriptCommand::SETCOMMANDINT), "COMMAND_SETCOMMANDINT");
    Register(0x222, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDFLOAT), "COMMAND_GETCOMMANDFLOAT");
    Register(0x223, static_cast<CommandHandler>(&ScriptCommand::SETCOMMANDFLOAT), "COMMAND_SETCOMMANDFLOAT");
    Register(0x224, 0, "COMMAND_GETCOMMANDBOOL");
    Register(0x225, 0, "COMMAND_SETCOMMANDBOOL");
    Register(0x226, static_cast<CommandHandler>(&ScriptCommand::GETCOMMANDOBJECT), "COMMAND_GETCOMMANDOBJECT");
    Register(0x227, static_cast<CommandHandler>(&ScriptCommand::SETCOMMANDOBJECT), "COMMAND_SETCOMMANDOBJECT");
    Register(0x228, 0, "COMMAND_GETCOMMANDSTRING");
    Register(0x229, 0, "COMMAND_SETCOMMANDSTRING");
    Register(0x22a, 0, "COMMAND_GETCOMMANDVECTOR");
    Register(0x22b, 0, "COMMAND_SETCOMMANDVECTOR");
    Register(0x22e, 0, "COMMAND_COMMANDRANDOMWALK");
    Register(0x22f, static_cast<CommandHandler>(&ScriptCommand::COMMANDMOVETOLOCATION),
             "COMMAND_COMMANDMOVETOLOCATION");
    Register(0x284, static_cast<CommandHandler>(&ScriptCommand::COMMANDMOVETOMULTILOCATIONS),
             "COMMAND_COMMANDMOVETOMULTILOCATIONS");
    Register(0x230, static_cast<CommandHandler>(&ScriptCommand::COMMANDMOVETOOBJECT), "COMMAND_COMMANDMOVETOOBJECT");
    Register(0x231, static_cast<CommandHandler>(&ScriptCommand::COMMANDMOVEAWAYFROMOBJECT),
             "COMMAND_COMMANDMOVEAWAYFROMOBJECT");
    Register(0x32b, static_cast<CommandHandler>(&ScriptCommand::COMMANDFLY), "COMMAND_COMMANDFLY");
    Register(0x232, static_cast<CommandHandler>(&ScriptCommand::CommandEquipOrUnequipItem), "COMMAND_COMMANDEQUIPITEM");
    Register(0x233, static_cast<CommandHandler>(&ScriptCommand::CommandEquipOrUnequipItem),
             "COMMAND_COMMANDUNEQUIPITEM");
    Register(0x234, 0, "COMMAND_COMMANDPICKUPITEM");
    Register(0x235, 0, "COMMAND_COMMANDPUTDOWNITEM");
    Register(0x9e, static_cast<CommandHandler>(&ScriptCommand::CommandSheatheOrUnsheatheWeapons),
             "COMMAND_COMMANDSHEATHEWEAPONS");
    Register(0x9f, static_cast<CommandHandler>(&ScriptCommand::CommandSheatheOrUnsheatheWeapons),
             "COMMAND_COMMANDUNSHEATHEWEAPONS");
    Register(0xa2, static_cast<CommandHandler>(&ScriptCommand::COMMANDSWITCHWEAPONSET),
             "COMMAND_COMMANDSWITCHWEAPONSET");
    Register(0x236, static_cast<CommandHandler>(&ScriptCommand::COMMANDATTACK), "COMMAND_COMMANDATTACK");
    Register(0x237, 0, "COMMAND_COMMANDSPEAKSTRING");
    Register(0x238, 0, "COMMAND_COMMANDSPEAKSTRINGBYSTRREF");
    Register(0x239, static_cast<CommandHandler>(&ScriptCommand::COMMANDPLAYANIMATION), "COMMAND_COMMANDPLAYANIMATION");
    Register(0x23a, 0, "COMMAND_COMMANDOPENDOOR");
    Register(0x23b, 0, "COMMAND_COMMANDCLOSEDOOR");
    Register(0x23c, 0, "COMMAND_COMMANDUNLOCK");
    Register(0x23d, 0, "COMMAND_COMMANDLOCK");
    Register(0x23e, 0, "COMMAND_COMMANDCASTSPELLATOBJECT");
    Register(0x23f, 0, "COMMAND_COMMANDCASTSPELLATLOCATION");
    Register(0x240, 0, "COMMAND_COMMANDGIVEITEM");
    Register(0x241, 0, "COMMAND_COMMANDTAKEITEM");
    Register(0x242, static_cast<CommandHandler>(&ScriptCommand::COMMANDWAIT), "COMMAND_COMMANDWAIT");
    Register(0x243, static_cast<CommandHandler>(&ScriptCommand::COMMANDSTARTCONVERSATION),
             "COMMAND_COMMANDSTARTCONVERSATION");
    Register(0x244, static_cast<CommandHandler>(&ScriptCommand::COMMANDJUMPTOOBJECT), "COMMAND_COMMANDJUMPTOOBJECT");
    Register(0x245, static_cast<CommandHandler>(&ScriptCommand::COMMANDJUMPTOLOCATION),
             "COMMAND_COMMANDJUMPTOLOCATION");
    Register(0x246, static_cast<CommandHandler>(&ScriptCommand::COMMANDUSEABILITY), "COMMAND_COMMANDUSEABILITY");
    Register(0x247, 0, "COMMAND_COMMANDUSESKILL");
    Register(0x248, 0, "COMMAND_COMMANDUSEITEM");
    Register(0x249, static_cast<CommandHandler>(&ScriptCommand::COMMANDDOFUNCTION), "COMMAND_COMMANDDOFUNCTION");
    Register(0x24a, static_cast<CommandHandler>(&ScriptCommand::COMMANDUSEOBJECT), "COMMAND_COMMANDUSEOBJECT");
    Register(0x24c, 0, "COMMAND_COMMANDMOVEAWAYFROMLOCATION");
    Register(0x24d, 0, "COMMAND_COMMANDFORCEMOVETOLOCATION");
    Register(0x24e, 0, "COMMAND_COMMANDFORCEMOVETOOBJECT");
    Register(0x24f, 0, "COMMAND_COMMANDFORCEFOLLOWOBJECT");
    Register(0x250, 0, "COMMAND_COMMANDEXAMINE");
    Register(0x2cc, static_cast<CommandHandler>(&ScriptCommand::SETCOMMANDRESULT), "COMMAND_SETCOMMANDRESULT");
    Register(0x2d1, static_cast<CommandHandler>(&ScriptCommand::COMMANDDOEVENT), "COMMAND_COMMANDDOEVENT");
    Register(0xf6, static_cast<CommandHandler>(&ScriptCommand::COMMANDDEATHBLOW), "COMMAND_COMMANDDEATHBLOW");
    Register(0x147, static_cast<CommandHandler>(&ScriptCommand::COMMANDTURN), "COMMAND_COMMANDTURN");
    Register(0x338, static_cast<CommandHandler>(&ScriptCommand::SETROAMLOCATION), "COMMAND_SETROAMLOCATION");
    Register(0x339, static_cast<CommandHandler>(&ScriptCommand::SETROAMRADIUS), "COMMAND_SETROAMRADIUS");
    Register(0x33a, static_cast<CommandHandler>(&ScriptCommand::GETROAMLOCATION), "COMMAND_GETROAMLOCATION");
    Register(0x24b, static_cast<CommandHandler>(&ScriptCommand::INTERACTWITHOBJECT), "COMMAND_INTERACTWITHOBJECT");
    Register(0x13, static_cast<CommandHandler>(&ScriptCommand::EFFECT), "COMMAND_EFFECT");
    Register(0x253, static_cast<CommandHandler>(&ScriptCommand::GETEFFECTVALID), "COMMAND_GETEFFECTVALID");
    Register(0x254, static_cast<CommandHandler>(&ScriptCommand::APPLYEFFECTATLOCATION),
             "COMMAND_APPLYEFFECTATLOCATION");
    Register(0x255, static_cast<CommandHandler>(&ScriptCommand::APPLYEFFECTONOBJECT), "COMMAND_APPLYEFFECTONOBJECT");
    Register(0x94, static_cast<CommandHandler>(&ScriptCommand::APPLYEFFECTONPARTY), "COMMAND_APPLYEFFECTONPARTY");
    Register(0x256, static_cast<CommandHandler>(&ScriptCommand::REMOVEEFFECT), "COMMAND_REMOVEEFFECT");
    Register(0x251, static_cast<CommandHandler>(&ScriptCommand::REMOVEEFFECTSBYPARAMETERS),
             "COMMAND_REMOVEEFFECTSBYPARAMETERS");
    Register(0x252, static_cast<CommandHandler>(&ScriptCommand::REMOVEALLEFFECTS), "COMMAND_REMOVEALLEFFECTS");
    Register(0x8b, static_cast<CommandHandler>(&ScriptCommand::REMOVEEFFECTSBYCREATOR),
             "COMMAND_REMOVEEFFECTSBYCREATOR");
    Register(0x25c, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTTYPE");
    Register(0x260, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTDURATIONTYPE");
    Register(0x264, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTCREATOR");
    Register(0x265, static_cast<CommandHandler>(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTCREATOR");
    Register(0x266, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTID");
    Register(0x25d, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTFLAGS");
    Register(0x25f, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTANIMATION");
    Register(0x26c, static_cast<CommandHandler>(&ScriptCommand::GetEffectProperty), "COMMAND_GETEFFECTABILITYID");
    Register(0x26d, static_cast<CommandHandler>(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTABILITYID");
    Register(0x261, static_cast<CommandHandler>(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTFLAGS");
    Register(0x263, static_cast<CommandHandler>(&ScriptCommand::SetEffectProperty), "COMMAND_SETEFFECTANIMATION");
    Register(0x2a9, static_cast<CommandHandler>(&ScriptCommand::GETCURRENTEFFECT), "COMMAND_GETCURRENTEFFECT");
    Register(0x2aa, static_cast<CommandHandler>(&ScriptCommand::SETISCURRENTEFFECTVALID),
             "COMMAND_SETISCURRENTEFFECTVALID");
    Register(0x2ab, static_cast<CommandHandler>(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTINTEGER");
    Register(0x2ad, static_cast<CommandHandler>(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTFLOAT");
    Register(0x2af, static_cast<CommandHandler>(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTOBJECT");
    Register(0x2b1, static_cast<CommandHandler>(&ScriptCommand::GetEffectValue), "COMMAND_GETEFFECTSTRING");
    Register(0x2ac, static_cast<CommandHandler>(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTINTEGER");
    Register(0x2ae, static_cast<CommandHandler>(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTFLOAT");
    Register(0x2b0, static_cast<CommandHandler>(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTOBJECT");
    Register(0x2b2, static_cast<CommandHandler>(&ScriptCommand::SetEffectValue), "COMMAND_SETEFFECTSTRING");
    Register(0x2c8, static_cast<CommandHandler>(&ScriptCommand::GetEffectsOrHasEffects), "COMMAND_GETEFFECTS");
    Register(0xc0, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETEFFECTSFLAGS");
    Register(0xb1, static_cast<CommandHandler>(&ScriptCommand::GetEffectsOrHasEffects), "COMMAND_GETHASEFFECT");
    Register(0x2c9, static_cast<CommandHandler>(&ScriptCommand::GETEFFECTSBYCREATOR), "COMMAND_GETEFFECTSBYCREATOR");
    Register(0xba, static_cast<CommandHandler>(&ScriptCommand::GETVISUALEFFECTLOCATION),
             "COMMAND_GETVISUALEFFECTLOCATION");
    Register(0x2f9, static_cast<CommandHandler>(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEFLOAT");
    Register(0x28f, static_cast<CommandHandler>(&ScriptCommand::SetEffectEngineValue),
             "COMMAND_SETEFFECTENGINEINTEGER");
    Register(0x2fa, static_cast<CommandHandler>(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEOBJECT");
    Register(0x2d7, static_cast<CommandHandler>(&ScriptCommand::SetEffectEngineValue), "COMMAND_SETEFFECTENGINEVECTOR");
    Register(0x27a, static_cast<CommandHandler>(&ScriptCommand::EFFECTAREAOFEFFECT), "COMMAND_EFFECTAREAOFEFFECT");
    Register(0x27b, static_cast<CommandHandler>(&ScriptCommand::EFFECTVISUALEFFECT), "COMMAND_EFFECTVISUALEFFECT");
    Register(0x30c, static_cast<CommandHandler>(&ScriptCommand::ADDITEMVFX), "COMMAND_ADDITEMVFX");
    Register(0x30d, static_cast<CommandHandler>(&ScriptCommand::GETITEMVFXS), "COMMAND_GETITEMVFXS");
    Register(0x30e, static_cast<CommandHandler>(&ScriptCommand::REMOVEITEMVFX), "COMMAND_REMOVEITEMVFX");
    Register(0x30f, static_cast<CommandHandler>(&ScriptCommand::REMOVEALLITEMVFXS), "COMMAND_REMOVEALLITEMVFXS");
    Register(0x341, static_cast<CommandHandler>(&ScriptCommand::EFFECTDAMAGE), "COMMAND_EFFECTDAMAGE");
    Register(0x342, static_cast<CommandHandler>(&ScriptCommand::EFFECTIMPACT), "COMMAND_EFFECTIMPACT");
    Register(0x343, static_cast<CommandHandler>(&ScriptCommand::EffectModifyProperty), "COMMAND_EFFECTMODIFYPROPERTY");
    Register(0x347, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETPHYSICSCONTROLLER");
    Register(0x34f, static_cast<CommandHandler>(&ScriptCommand::EffectModifyProperty),
             "COMMAND_EFFECTMODIFYPROPERTYHOSTILE");
    Register(0x356, static_cast<CommandHandler>(&ScriptCommand::ApplyOrRemoveEffectModifyProperty),
             "COMMAND_APPLYEFFECTMODIFYPROPERTY");
    Register(0x357, static_cast<CommandHandler>(&ScriptCommand::ApplyOrRemoveEffectModifyProperty),
             "COMMAND_REMOVEEFFECTMODIFYPROPERTY");
    Register(0x287, static_cast<CommandHandler>(&ScriptCommand::LOADCUTSCENE), "COMMAND_LOADCUTSCENE");
    Register(0x288, static_cast<CommandHandler>(&ScriptCommand::PLAYCUTSCENE), "COMMAND_PLAYCUTSCENE");
    Register(0xad, static_cast<CommandHandler>(&ScriptCommand::PLAYMOVIE), "COMMAND_PLAYMOVIE");
    Register(0x28c, static_cast<CommandHandler>(&ScriptCommand::SETMAPPINSTATE), "COMMAND_SETMAPPINSTATE");
    Register(0x28d, static_cast<CommandHandler>(&ScriptCommand::GETMAPPINSTATE), "COMMAND_GETMAPPINSTATE");
    Register(0x294, static_cast<CommandHandler>(&ScriptCommand::GetPartyPlotFlag), "COMMAND_GETPARTYPLOTFLAG");
    Register(0x295, static_cast<CommandHandler>(&ScriptCommand::SetPartyPlotFlag), "COMMAND_SETPARTYPLOTFLAG");
    Register(0x296, static_cast<CommandHandler>(&ScriptCommand::GetPartyPlotFlag), "COMMAND_GETPARTYPLOTVAR");
    Register(0x297, static_cast<CommandHandler>(&ScriptCommand::SetPartyPlotFlag), "COMMAND_SETPARTYPLOTVAR");
    Register(0x2e6, static_cast<CommandHandler>(&ScriptCommand::GETPLOTRESREF), "COMMAND_GETPLOTRESREF");
    Register(0x355, static_cast<CommandHandler>(&ScriptCommand::GETPLOTGUID), "COMMAND_GETPLOTGUID");
    Register(0x2e7, static_cast<CommandHandler>(&ScriptCommand::GETPLOTFLAGNAME), "COMMAND_GETPLOTFLAGNAME");
    Register(0xb5, static_cast<CommandHandler>(&ScriptCommand::GETPLOTREWARDID), "COMMAND_GETPLOTREWARDID");
    Register(0x2ee, static_cast<CommandHandler>(&ScriptCommand::SETSTORYPLOT), "COMMAND_SETSTORYPLOT");
    Register(0x2ef, static_cast<CommandHandler>(&ScriptCommand::SETPLOTGIVER), "COMMAND_SETPLOTGIVER");
    Register(0x17d, static_cast<CommandHandler>(&ScriptCommand::GETPLOTSUMMARY), "COMMAND_GETPLOTSUMMARY");
    Register(0x298, 0, "COMMAND_GETPLOTENTRY2DA");
    Register(0x299, static_cast<CommandHandler>(&ScriptCommand::GETPLOTNAME), "COMMAND_GETPLOTNAME");
    Register(0x29a, 0, "COMMAND_GETPLOTPRIORITY");
    Register(0x34e, static_cast<CommandHandler>(&ScriptCommand::CLOSEQUESTGROUP), "COMMAND_CLOSEQUESTGROUP");
    Register(0x352, static_cast<CommandHandler>(&ScriptCommand::REMOVEQUEST), "COMMAND_REMOVEQUEST");
    Register(0x2c4, static_cast<CommandHandler>(&ScriptCommand::GETARRAYSIZE), "COMMAND_GETARRAYSIZE");
    Register(0x302, static_cast<CommandHandler>(&ScriptCommand::DISPLAYPORTRAITMESSAGE),
             "COMMAND_DISPLAYPORTRAITMESSAGE");
    Register(0x2e8, static_cast<CommandHandler>(&ScriptCommand::DISPLAYFLOATYMESSAGE), "COMMAND_DISPLAYFLOATYMESSAGE");
    Register(0x167, static_cast<CommandHandler>(&ScriptCommand::SIGNALDAMAGE), "COMMAND_SIGNALDAMAGE");
    Register(0x2ea, static_cast<CommandHandler>(&ScriptCommand::STARTCHARGEN), "COMMAND_STARTCHARGEN");
    Register(0x186, static_cast<CommandHandler>(&ScriptCommand::PRELOADCHARGEN), "COMMAND_PRELOADCHARGEN");
    Register(0x2eb, static_cast<CommandHandler>(&ScriptCommand::DISPLAYSTATUSMESSAGE), "COMMAND_DISPLAYSTATUSMESSAGE");
    Register(0x2ec, static_cast<CommandHandler>(&ScriptCommand::SETQUICKSLOT), "COMMAND_SETQUICKSLOT");
    Register(0x14a, static_cast<CommandHandler>(&ScriptCommand::GETQUICKSLOT), "COMMAND_GETQUICKSLOT");
    Register(0x148, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETQUICKSLOTBAR");
    Register(0x149, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_LOCKQUICKSLOTBAR");
    Register(0x2ed, static_cast<CommandHandler>(&ScriptCommand::SHOWFLOATYICON), "COMMAND_SHOWFLOATYICON");
    Register(0x2f8, static_cast<CommandHandler>(&ScriptCommand::SETCANLEVELUP), "COMMAND_SETCANLEVELUP");
    Register(0x279, static_cast<CommandHandler>(&ScriptCommand::GETCANLEVELUP), "COMMAND_GETCANLEVELUP");
    Register(0x181, static_cast<CommandHandler>(&ScriptCommand::SETAUTOLEVELUP), "COMMAND_SETAUTOLEVELUP");
    Register(0x180, static_cast<CommandHandler>(&ScriptCommand::GETAUTOLEVELUP), "COMMAND_GETAUTOLEVELUP");
    Register(0x348, static_cast<CommandHandler>(&ScriptCommand::GETMAXLEVEL), "COMMAND_GETMAXLEVEL");
    Register(0x14d, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_CLEARPROPERTIES");
    Register(0x30b, static_cast<CommandHandler>(&ScriptCommand::OPENCHANTERSGUI), "COMMAND_OPENCHANTERSGUI");
    Register(0x314, static_cast<CommandHandler>(&ScriptCommand::SHOWGENERALSCOREBOARDGUI),
             "COMMAND_SHOWGENERALSCOREBOARDGUI");
    Register(0x315, static_cast<CommandHandler>(&ScriptCommand::SHOWCHAMPIONSHIPSCOREBOARDGUI),
             "COMMAND_SHOWCHAMPIONSHIPSCOREBOARDGUI");
    Register(0x316, static_cast<CommandHandler>(&ScriptCommand::SHOWTOURNAMENTSCOREBOARDGUI),
             "COMMAND_SHOWTOURNAMENTSCOREBOARDGUI");
    Register(0x317, static_cast<CommandHandler>(&ScriptCommand::ADDGENERALSCOREBOARDENTRY),
             "COMMAND_ADDGENERALSCOREBOARDENTRY");
    Register(0x318, static_cast<CommandHandler>(&ScriptCommand::SETCHAMPIONSHIPSCOREBOARDENTRY),
             "COMMAND_SETCHAMPIONSHIPSCOREBOARDENTRY");
    Register(0x319, static_cast<CommandHandler>(&ScriptCommand::SETTOURNAMENTSCOREBOARDENTRY),
             "COMMAND_SETTOURNAMENTSCOREBOARDENTRY");
    Register(0x31a, static_cast<CommandHandler>(&ScriptCommand::SHOWPARTYPICKERGUI), "COMMAND_SHOWPARTYPICKERGUI");
    Register(0x137, static_cast<CommandHandler>(&ScriptCommand::SETPARTYPICKERGUISTATUS),
             "COMMAND_SETPARTYPICKERGUISTATUS");
    Register(0x138, static_cast<CommandHandler>(&ScriptCommand::GETPARTYPICKERGUISTATUS),
             "COMMAND_GETPARTYPICKERGUISTATUS");
    Register(0x136, static_cast<CommandHandler>(&ScriptCommand::SHOWTUTORIAL), "COMMAND_SHOWTUTORIAL");
    Register(0x34a, static_cast<CommandHandler>(&ScriptCommand::SETTRAININGMODE), "COMMAND_SETTRAININGMODE");
    Register(0x34b, static_cast<CommandHandler>(&ScriptCommand::BEGINTRAININGSTEP), "COMMAND_BEGINTRAININGSTEP");
    Register(0x143, static_cast<CommandHandler>(&ScriptCommand::SHOWPOPUP), "COMMAND_SHOWPOPUP");
    Register(0x163, static_cast<CommandHandler>(&ScriptCommand::SHOWCRAFTINGGUI), "COMMAND_SHOWCRAFTINGGUI");
    Register(0x2d2, static_cast<CommandHandler>(&ScriptCommand::SHOWSPECUNLOCKEDNOTIFICATION),
             "COMMAND_SHOWSPECUNLOCKEDNOTIFICATION");
    Register(0x2d3, static_cast<CommandHandler>(&ScriptCommand::SHOWAREAUNLOCKEDNOTIFICATION),
             "COMMAND_SHOWAREAUNLOCKEDNOTIFICATION");
    Register(0x34c, static_cast<CommandHandler>(&ScriptCommand::SETGAMECOMPLETIONPERCENTAGE),
             "COMMAND_SETGAMECOMPLETIONPERCENTAGE");
    Register(0x350, static_cast<CommandHandler>(&ScriptCommand::HIGHLIGHTGUIELEMENT), "COMMAND_HIGHLIGHTGUIELEMENT");
    Register(0x35c, static_cast<CommandHandler>(&ScriptCommand::REQUESTTARGET), "COMMAND_REQUESTTARGET");
    Register(800, static_cast<CommandHandler>(&ScriptCommand::SETATMOSPHERE), "COMMAND_SETATMOSPHERE");
    Register(0x321, static_cast<CommandHandler>(&ScriptCommand::SETATMOSPHERE_RGB), "COMMAND_SETATMOSPHERE_RGB");
    Register(0x322, static_cast<CommandHandler>(&ScriptCommand::RESETATMOSPHERE), "COMMAND_RESETATMOSPHERE");
    Register(0x323, static_cast<CommandHandler>(&ScriptCommand::FB_SETEFFECTRESOURCE), "COMMAND_FB_SETEFFECTRESOURCE");
    Register(0x324, static_cast<CommandHandler>(&ScriptCommand::FB_SETEFFECTENABLED), "COMMAND_FB_SETEFFECTENABLED");
    Register(0x325, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETLOOKATENABLED");
    Register(0x2f6, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETSTEALTHENABLED");
    Register(0x2f7, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETSTEALTHENABLED");
    Register(0x329, static_cast<CommandHandler>(&ScriptCommand::READINIENTRY), "COMMAND_READINIENTRY");
    Register(0x2b6, static_cast<CommandHandler>(&ScriptCommand::GETPLATFORM), "COMMAND_GETPLATFORM");
    Register(0x273, static_cast<CommandHandler>(&ScriptCommand::SETCHEATUSEDFLAG), "COMMAND_SETCHEATUSEDFLAG");
    Register(0x26b, static_cast<CommandHandler>(&ScriptCommand::SHOWALLCODEXENTRIES), "COMMAND_SHOWALLCODEXENTRIES");
    Register(0x35e, static_cast<CommandHandler>(&ScriptCommand::ISPACKAGELOADED), "COMMAND_ISPACKAGELOADED");
    Register(0x2fc, static_cast<CommandHandler>(&ScriptCommand::SetObjectProperty), "COMMAND_SETCREATURECANBETRACKED");
    Register(0x2fd, static_cast<CommandHandler>(&ScriptCommand::GetObjectProperty), "COMMAND_GETCREATURECANBETRACKED");
    Register(0x32a, static_cast<CommandHandler>(&ScriptCommand::SETPLOTACTIONSET), "COMMAND_SETPLOTACTIONSET");
    Register(0x31b, static_cast<CommandHandler>(&ScriptCommand::SETPLOTACTIONSENABLED),
             "COMMAND_SETPLOTACTIONSENABLED");
    Register(0x31c, static_cast<CommandHandler>(&ScriptCommand::SETPLOTACTIONSTATE), "COMMAND_SETPLOTACTIONSTATE");
    Register(0x31d, static_cast<CommandHandler>(&ScriptCommand::GETPLOTACTIONSTATE), "COMMAND_GETPLOTACTIONSTATE");
    Register(0x31e, static_cast<CommandHandler>(&ScriptCommand::SETPLOTACTIONCOUNT), "COMMAND_SETPLOTACTIONCOUNT");
    Register(799, static_cast<CommandHandler>(&ScriptCommand::GETPLOTACTIONCOUNT), "COMMAND_GETPLOTACTIONCOUNT");
    Register(0x35d, static_cast<CommandHandler>(&ScriptCommand::SETPLOTACTIONCOOLDOWN),
             "COMMAND_SETPLOTACTIONCOOLDOWN");
    Register(0x152, static_cast<CommandHandler>(&ScriptCommand::DEBUGSENDRAWINPUTEVENT),
             "COMMAND_DEBUGSENDRAWINPUTEVENT");
    Register(0x153, static_cast<CommandHandler>(&ScriptCommand::DEBUGSETCURSORPOSITION),
             "COMMAND_DEBUGSETCURSORPOSITION");
    Register(0x155, static_cast<CommandHandler>(&ScriptCommand::GETAUTOLEVELFOLLOWERS),
             "COMMAND_GETAUTOLEVELFOLLOWERS");
    Register(0x259, static_cast<CommandHandler>(&ScriptCommand::GETSHOWSPECIALMOVEFLOATIES),
             "COMMAND_GETSHOWSPECIALMOVEFLOATIES");
    Register(0x156, static_cast<CommandHandler>(&ScriptCommand::INITHEARTBEAT), "COMMAND_INITHEARTBEAT");
    Register(0x157, static_cast<CommandHandler>(&ScriptCommand::ENDHEARTBEAT), "COMMAND_ENDHEARTBEAT");
    Register(0x27e, static_cast<CommandHandler>(&ScriptCommand::UnlockAchievement), "COMMAND_UNLOCKACHIEVEMENT");
    Register(0x268, static_cast<CommandHandler>(&ScriptCommand::UnlockAchievement), "COMMAND_UNLOCKACHIEVEMENTBYID");
    Register(0x275, static_cast<CommandHandler>(&ScriptCommand::GetHasAchievement), "COMMAND_GETHASACHIEVEMENT");
    Register(0x25b, static_cast<CommandHandler>(&ScriptCommand::GetHasAchievement), "COMMAND_GETHASACHIEVEMENTBYID");
    Register(0x26a, static_cast<CommandHandler>(&ScriptCommand::GETACHIEVEMENTCOUNT), "COMMAND_GETACHIEVEMENTCOUNT");
    Register(0x269, static_cast<CommandHandler>(&ScriptCommand::INCREMENTACHIEVEMENTCOUNT),
             "COMMAND_INCREMENTACHIEVEMENTCOUNT");
    Register(0x27f, static_cast<CommandHandler>(&ScriptCommand::UPDATESTAT), "COMMAND_UPDATESTAT");
    Register(0x280, static_cast<CommandHandler>(&ScriptCommand::GETSTAT), "COMMAND_GETSTAT");
    Register(0x276, static_cast<CommandHandler>(&ScriptCommand::SENDTELEMTRY), "COMMAND_SENDTELEMTRY");
    Register(0x277, static_cast<CommandHandler>(&ScriptCommand::UPLOADSCREENSHOT), "COMMAND_UPLOADSCREENSHOT");
    Register(0x345, static_cast<CommandHandler>(&ScriptCommand::LOGSTORYEVENT), "COMMAND_LOGSTORYEVENT");
    Register(0x33c, static_cast<CommandHandler>(&ScriptCommand::GETPRCENABLED), "COMMAND_GETPRCENABLED");
    Register(0x33f, static_cast<CommandHandler>(&ScriptCommand::BUYDOWNLOAD), "COMMAND_BUYDOWNLOAD");
    Register(0x344, static_cast<CommandHandler>(&ScriptCommand::ISPRCAVAILABLE), "COMMAND_ISPRCAVAILABLE");
    Register(0x354, static_cast<CommandHandler>(&ScriptCommand::OPENJOURNALPRCTAB), "COMMAND_OPENJOURNALPRCTAB");
    Register(0x359, static_cast<CommandHandler>(&ScriptCommand::ISPRC), "COMMAND_ISPRC");
}

MapWithDescriptor DAT_00c349b0((LocString()));
MapWithDescriptor DAT_00c349e8((LocString()));
MapWithDescriptor DAT_00c34a20((LocString()));
MapWithDescriptor DAT_00c34a58((LocString()));

// FUNCTION: 0x00AD0CF0 `dynamic initializer for 'DAT_00c349b0''
// FUNCTION: 0x00AD0D20 `dynamic initializer for 'DAT_00c349e8''
// FUNCTION: 0x00AD0D50 `dynamic initializer for 'DAT_00c34a20''
// FUNCTION: 0x00AD0D80 `dynamic initializer for 'DAT_00c34a58''
// FUNCTION: 0x00AD6E20 `dynamic atexit destructor for 'DAT_00c349b0''
// FUNCTION: 0x00AD6E30 `dynamic atexit destructor for 'DAT_00c349e8''
// FUNCTION: 0x00AD6E40 `dynamic atexit destructor for 'DAT_00c34a20''
// FUNCTION: 0x00AD6E50 `dynamic atexit destructor for 'DAT_00c34a58''
