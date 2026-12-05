// The original translation unit of the object 0x0064DC30..0x00653650 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ScriptingPCH.h"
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
#include "SmartData/Attribute.h"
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
#include "CSSubActionHandler.h"
#include "SubAction.h"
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
#include "SubActionPool.h"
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
#include "WideStringStream.h"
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

struct ReportString
{
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline ECBase::ECString &value()
    {
        return *(ECBase::ECString *)storage;
    }
    __forceinline ReportString(const char *text)
    {
        value().ECString::ECString(text);
    }
    __forceinline ~ReportString()
    {
        value().~ECString();
    }
};

extern "C" unsigned long __stdcall GetTickCount();

#pragma intrinsic(_ReadWriteBarrier)
#pragma inline_depth(1)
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
#pragma inline_depth(8)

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

Renderer::FrameBufferEffects *g_currentFrameBufferEffects;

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

template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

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

// These address getters are out of line in the three inventory commands.
template <>
inline __declspec(noinline) Inventory **SmartData::Attribute<Inventory *,
                                                             SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) Backpack **SmartData::Attribute<Backpack *,
                                                            SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) Money **SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &value;
}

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
    if (properties.InlineSize() > 8 && *properties.GetOrDefault(8) != 0)
        return (*properties.GetProperty(8))->GetCurrent();
    return 0.0f;
}

static __forceinline float ReadManaOrStaminaTotal(CreatureProperties &properties)
{
    if (properties.InlineSize() > 8 && *properties.GetOrDefault(8) != 0)
        return (*properties.GetProperty(8))->GetTotal();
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

template __declspec(noinline)
WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long); // 0x00705A30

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

namespace std
{
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;

template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;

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

template __declspec(noinline) std::pair<std::list<SubAction *>::iterator, bool>::pair();

template <>
inline __declspec(noinline) void ECBase::ECDynArray<EventListenerEntry *>::InsertAt(EventListenerEntry *const &value,
                                                                                    unsigned int index)
{
    if (index < this->size())
        this->insert(this->begin() + index, value);
    else
        this->push_back(value);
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

unsigned int GUI::InvokeCallbackMessage::GetType::s_guard;

// Temporarily co-located with its sole caller (0x00653440) until DAOAddressLibrary
// renames 0x004027F0 from ScriptDebugger::LaunchDebugServer to EclipseGame::LaunchDebugServer.
// FUNCTION: 0x004027F0
__declspec(noinline) bool EclipseGame::LaunchDebugServer()
{
    ECBase::ECString args;
    ECBase::ECString path(L"utils/DebugServer.exe");
    static_cast<EngineServices *>(EngineServices::Get())->LaunchProcess(path, args, false);
    return true;
}

// Temporarily co-located with its sole caller (0x006502B0) until DAOAddressLibrary
// renames 0x004C25D0 from std::basic_string::insert to ECBase::ECString::Insert.
// FUNCTION: 0x004C25D0
__declspec(noinline) void ECBase::ECString::Insert(const ECString &value, unsigned position)
{
    if (position <= size())
        insert(position, value, 0, npos);
}

// From src/Messaging/0x0064DC30_AutoLevelUpMessage_AutoLevelUpMessage.cpp
// FUNCTION: 0x0064DC30
inline __declspec(noinline) AutoLevelUpMessage::AutoLevelUpMessage(int value)
{
    this->value = value;
}

AutoLevelUpMessage *dao_emit_AutoLevelUpMessage_ctor(void *mem, int value)
{
    return ::new (mem) AutoLevelUpMessage(value);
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

// Force emission of the inline destructor for the per-file byte verifier.
// Disabling inlining here also emits the scalar deleting destructor/vftable.
#pragma inline_depth(0)

void dao_emit_Token_destructor(General::Token *token)
{
    token->General::Token::~Token();
}

#pragma inline_depth()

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

// FUNCTION: 0x00652550 FixedArray<float>::At
extern __declspec(selectany) float *(FixedArray<float>::*const g_floatArrayAt)(unsigned int) const =
    &FixedArray<float>::At;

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

// From src/Messaging/0x00652650_AutoLevelUpMessage_Clone.cpp
// FUNCTION: 0x00652650
void *AutoLevelUpMessage::Clone()
{
    return new AutoLevelUpMessage(*this);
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

// FUNCTION: 0x00AD0CF0 `dynamic initializer for 'DAT_00c349b0''
// FUNCTION: 0x00AD6E20 `dynamic atexit destructor for 'DAT_00c349b0''
MapWithDescriptor DAT_00c349b0((LocString()));
// FUNCTION: 0x00AD0D20 `dynamic initializer for 'DAT_00c349e8''
// FUNCTION: 0x00AD6E30 `dynamic atexit destructor for 'DAT_00c349e8''
MapWithDescriptor DAT_00c349e8((LocString()));
// FUNCTION: 0x00AD0D50 `dynamic initializer for 'DAT_00c34a20''
// FUNCTION: 0x00AD6E40 `dynamic atexit destructor for 'DAT_00c34a20''
MapWithDescriptor DAT_00c34a20((LocString()));
// FUNCTION: 0x00AD0D80 `dynamic initializer for 'DAT_00c34a58''
// FUNCTION: 0x00AD6E50 `dynamic atexit destructor for 'DAT_00c34a58''
MapWithDescriptor DAT_00c34a58((LocString()));
