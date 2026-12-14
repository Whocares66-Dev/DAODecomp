// The original translation unit of the object 0x0064DBA0..0x00679670 (tools/tu_map.py cuts it at 0x0064DC00,
// 0x0064DC30 and 0x00653650), functions in exe order.

#include "PCH/ScriptingPCH.h"
#include "Diagnostics.h"
#include "InventoryFlagsGuard.h"
#include "Math/MathEpsilon.h"
#include "SmartData/Attribute.h"
#include "SaveLoadProxy.h"

#include "AutoLevelUpMessage.h"
#include "MapWithDescriptor.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "OpenStoreMessage.h"
#include "CVirtualMachineCommands.h"
#include "EngineServices.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CScriptEvent.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CResGFF.h"
#include "CGameEffect.h"
#include "CNetLayer.h"
#include <string.h>
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "CSCommandHandler.h"
#include "CTlkTable.h"
#include "AI.h"
#include "AIMaster.h"
#include "AreaObjectsIterator.h"
#include "CGameObject.h"
#include "CCObject.h"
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
#include "PRCGUIShared.h"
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
#include "CResRef.h"
#include "ResRef.h"
#include "Math/Vector4f.h"
#include "Console/Console.h"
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
#include "dao_vc8_intrin.h"
#include "ECMemory/ECMemory.h"
#include "CCSoundObject.h"
#include "EffectList.h"
#include "CCWayPoint.h"
#include "CCPlaceable.h"
#include "SaveGameMessage.h"
#include "MessageRegistry.h"
#include "GUI/GUIInventory.h"
#include "GUI/GUIPaperdoll.h"
#include "GUIPaperdollScene.h"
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
#include "EventListener.h"
#include "AnimationPlacement.h"
#include "ItemRepository.h"
#include "SpellRimSlots.h"
#include "Input.h"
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
#include "CSAreaList.h"
#include "CResIFO.h"
#include "SharedCharacterStage.h"
#include "Resources.h"
#include "ScriptCache.h"
#include "Gff4/ImageView.h"
#include "GameModeLoading.h"
#include "GameModeLoadingData.h"
#include "OfferManager.h"
#include "WorldDatabase.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "RimLoadedMessage.h"
#include "Pathfinding/AreaGridMap.h"
#include "CastRecord.h"
#include "MovementController.h"
#include "LockerUploadRequest.h"
#include "GraphicsStructures/Array.h"
#include "ItemLocation.h"
#include "GameModeExplore.h"
#include <vector>
#include "GameModeCutsceneData.h"
#include "Math/VectorUA4f.h"
#include "Rect.h"
#include "FilteredGroupedItemView.h"
#include "ECBase/ECStringHashParams.h"
#include "CItem.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "CCreatureAttribute.h"
#include "Ability.h"
#include "AbilityChains.h"
#include "AbilityInstance.h"
#include "GuiAbilityRecords.h"
#include "QuickslotEntry.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include <algorithm>
#include <wchar.h>
#include "WStringMap.h"
#include "CCTrigger.h"
#include "IAreaLayout.h"
#include "ECResMan.h"
#include "ECResMan/ResMan.h"
#include <utility>
#include "EffectsManager.h"
#include "KDCreatureNode.h"
#include "Core/ListQueue.h"
#include "TickCount.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
extern template CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

template Equipment *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Get() const throw();
template float *FixedArray<float>::At(unsigned int index) const;

#ifdef GetObject
#undef GetObject
#endif

// Script command ID constants emitted at 0x00B06EAC..0x00B07BD8 (3,372 bytes, 843 u32s).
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

Messages::ClassInfo OpenStoreMessage::s_classInfo = {-1, 0};

CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static inline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

#undef GetObject
#undef FindResource
namespace ScriptType = Scripting::ScriptType;

namespace VMError = Scripting::VMError;

// Engine structure stack operations use the index within the script.ldf type range.
namespace StructureKind
{
enum Enum
{
    Event = ScriptType::Event - ScriptType::EngineStructure,
    Location = ScriptType::Location - ScriptType::EngineStructure,
    Command = ScriptType::Command - ScriptType::EngineStructure,
    Effect = ScriptType::Effect - ScriptType::EngineStructure,
    ItemProperty = ScriptType::ItemProperty - ScriptType::EngineStructure,
    Player = ScriptType::Player - ScriptType::EngineStructure
};
} // namespace StructureKind

static inline ScriptVariableTable *GetVariables(CCArea *object)
{
    return &object->variableTable;
}

static inline ScriptVariableTable *GetVariables(CCModule *object)
{
    return &object->variableTable;
}

static inline ScriptVariableTable *GetVariables(CCObject *object)
{
    return &object->scriptVariables;
}

extern CRules *g_rules;

extern const bool DAT_00AF1111;

static inline void SetTlkFlagAndGet(CTlkTable *t, unsigned char flag, int id, ECBase::ECString *out)
{
    t->tlkFlag = flag;
    t->GetString(id, out, 0);
}

extern CClientOptions *g_ClientOptions;

extern const float g_lineOfSightEyeHeight;

Messages::ClassInfo ShowPartyPickerMessage::s_classInfo = {-1, 0};

extern const int DAT_00B5940C;

extern const unsigned char DAT_00B593FC;

extern const unsigned char DAT_00B59400;

extern const unsigned char DAT_00B59403;

extern const int g_invalidTeamId;

extern const bool DAT_00B59409;

extern int g_timeBeforeDecay;

static inline unsigned int ReadObjectId(const volatile int &id)
{
    return id;
}

static inline int SecondsToMilliseconds(float seconds)
{
    return static_cast<int>(seconds * 1000.0);
}

extern ECBase::ECString g_partyPickerName;

static inline const ECBase::ECString &NamedCreatureTag(const ECBase::ECString &tag)
{
    return tag;
}

static inline float ReadManaOrStamina(CreatureProperties &properties, bool total)
{
    const unsigned int property = ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA;
    if (properties.InlineSize() > property && properties[property] != 0)
    {
        if (total)
            return (*properties.GetProperty(property))->GetTotal();
        return (*properties.GetProperty(property))->GetCurrent();
    }
    return 0.0f;
}

namespace Items
{
unsigned int MaskToSlot(unsigned int mask);

}

static inline int StackPushString(const ECBase::ECString &s)
{
    return g_pVirtualMachine->StackPushString(&s);
}

Messages::ClassInfo GUI::InvokeCallbackMessage::s_classInfo = {-1, 0};

CVirtualMachine *g_pVirtualMachine;

// FUNCTION: 0x0064DBA0
void Journal::SetStoryPlot(ECBase::ECString w0)
{
    storyPlot.operator=(w0);
}

// FUNCTION: 0x0064DC00
GUI::ShowContainerGUIMessage::ShowContainerGUIMessage(unsigned int container, bool canAddItems) : Messages::Message()
{
    this->container = container;
    this->canAddItems = canAddItems;
}

// FUNCTION: 0x0064DC30 AutoLevelUpMessage::AutoLevelUpMessage(int)

// From src/Messaging/0x0064DC50_AutoLevelUpMessage_GetType.cpp
// FUNCTION: 0x0064DC50
Messages::ClassInfo *AutoLevelUpMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0064DC90_AutoLevelUpMessage_InitType.cpp
// FUNCTION: 0x0064DC90
void AutoLevelUpMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00652650_AutoLevelUpMessage_Clone.cpp
// FUNCTION: 0x00652650
Messages::Message *AutoLevelUpMessage::Clone()
{
    return new AutoLevelUpMessage(*this);
}

// From src/Messaging/0x0064DCF0_OpenStoreMessage_GetType.cpp
// FUNCTION: 0x0064DCF0
Messages::ClassInfo *OpenStoreMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0064DD20_OpenStoreMessage_InitType.cpp
// FUNCTION: 0x0064DD20
void OpenStoreMessage::InitType()
{
    StaticClassInfo();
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
    const int commandCount = NUM_COMMANDS;
    if (index < commandCount && commandTable[index] != 0)
    {
        return (this->*commandTable[index])(index, arg);
    }
    return VMError::InvalidCommand;
}

// FUNCTION: 0x0064DD90 CScriptLocation::CScriptLocation(const CScriptLocation &)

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
Messages::ClassInfo *ShowPartyPickerMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0064DEE0_ShowPartyPickerMessage_InitType.cpp
// FUNCTION: 0x0064DEE0
void ShowPartyPickerMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// The implicit destructor (a jump to Message's); the linker folds every message class's copy into this one.
// FUNCTION: 0x0064DF40 ShowPartyPickerMessage::~ShowPartyPickerMessage

// From src/Scripting/0x0064DF50_ScriptCommand_PRINTINTEGER.cpp
// FUNCTION: 0x0064DF50
int CVirtualMachineCommands::PRINTINTEGER(int, int)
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
int CVirtualMachineCommands::PRINTFLOAT(int, int)
{
    float f;
    int precision;
    int width;
    int showLabel;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&width) == 0)
        return VMError::StackUnderflow;
    if (width < 0x12)
    {
        if (width < 0)
            width = 0;
    }
    else
    {
        width = 0x12;
    }
    if (g_pVirtualMachine->StackPopInteger(&precision) == 0)
        return VMError::StackUnderflow;
    if (precision < 9)
    {
        if (precision < 0)
            precision = 0;
    }
    else
    {
        precision = 9;
    }
    if (g_pVirtualMachine->StackPopInteger(&showLabel) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s;
    if (showLabel == 0)
    {
        if (width >= 10)
            ECBase::ECString::Format(&s, L"<PL> %%%2d.%02df\n", width, precision);
        else
            ECBase::ECString::Format(&s, L"<PL> %%%1d.%02df\n", width, precision);
    }
    else
    {
        if (width >= 10)
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%2d.%02df\n", width, precision);
        else
            ECBase::ECString::Format(&s, L"<PL> PRINTFLOAT: %%%1d.%02df\n", width, precision);
    }
    return 0;
}

// From src/Scripting/0x0064E0F0_ScriptCommand_PRINTSTRING.cpp
// FUNCTION: 0x0064E0F0
int CVirtualMachineCommands::PRINTSTRING(int, int)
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
int CVirtualMachineCommands::PRINTOBJECT(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E1F0_ScriptCommand_PRINTVECTOR.cpp
// FUNCTION: 0x0064E1F0
int CVirtualMachineCommands::PRINTVECTOR(int, int)
{
    Math::Vector4f v;
    int flag;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) != 0)
        return 0;
    return VMError::StackUnderflow;
}

// From src/Scripting/0x0064E250_ScriptCommand_PRINTTOLOGANDFLUSH.cpp
// FUNCTION: 0x0064E250
int CVirtualMachineCommands::PRINTTOLOGANDFLUSH(int, int)
{
    ECBase::ECString *s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return VMError::StackUnderflow;
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x0064E290_ScriptCommand_PRINTTOSCREEN.cpp
// FUNCTION: 0x0064E290
int CVirtualMachineCommands::PRINTTOSCREEN(int, int)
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
int CVirtualMachineCommands::PRINTTOLOGWINDOW(int, int argc)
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
int CVirtualMachineCommands::IgnoreString(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// From src/Scripting/0x0064E4E0_ScriptCommand_SENDGAMEEVENTTORUNDB.cpp
// FUNCTION: 0x0064E4E0
int CVirtualMachineCommands::SENDGAMEEVENTTORUNDB(int, int argc)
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
int CVirtualMachineCommands::SCREENSHOT(int, int argc)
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
int CVirtualMachineCommands::PROBE(int, int)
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
int CVirtualMachineCommands::GETLOWRESTIMER(int, int)
{
    DWORD t = GetTickCount();
    int r = g_pVirtualMachine->StackPushInteger(t);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064E990_ScriptCommand_CONSOLECOMMAND.cpp
// FUNCTION: 0x0064E990
int CVirtualMachineCommands::CONSOLECOMMAND(int, int)
{
    ECBase::ECString command;
    ECBase::ECString output;
    if (g_pVirtualMachine->StackPopString(&command) == 0)
        return Scripting::VMError::StackUnderflow;
    Console::Console *console = Console::Console::Get();
    output = console->ExecuteCommand(command, false);
    if (g_pVirtualMachine->StackPushString(&output) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064EAB0_ScriptCommand_RANDOM.cpp
// FUNCTION: 0x0064EAB0
int CVirtualMachineCommands::RANDOM(int, int)
{
    int range;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger(&range) == 0)
        return VMError::StackUnderflow;
    if (range != 0)
    {
        RandomGenerator *gen = EngineServices::GetRandomGenerator();
        result = gen->Next();
        result = result % range;
        if (range < 0)
            result = -result;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB20_ScriptCommand_RANDOMFLOAT.cpp
// FUNCTION: 0x0064EB20
int CVirtualMachineCommands::RANDOMFLOAT(int, int)
{
    static unsigned s_seed;
    s_seed = s_seed * 0x343fd + 0x269ec3;
    const int v = (s_seed >> 16) & 0x7fff;
    const double scale = 1.0f / 32767.0f;
    float f = v * scale;
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EB80_ScriptCommand_ABS.cpp
// FUNCTION: 0x0064EB80
int CVirtualMachineCommands::ABS(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushInteger(abs(v));
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EBD0_ScriptCommand_FABS.cpp
// FUNCTION: 0x0064EBD0
int CVirtualMachineCommands::FABS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = fabs(v);
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC30_ScriptCommand_COS.cpp
// FUNCTION: 0x0064EC30
int CVirtualMachineCommands::COS(int, int)
{
    float v;
    int r = g_pVirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float cosine = cos(v);
    r = g_pVirtualMachine->StackPushFloat(cosine);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EC90_ScriptCommand_SIN.cpp
// FUNCTION: 0x0064EC90
int CVirtualMachineCommands::SIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = sin(value);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ECF0_ScriptCommand_TAN.cpp
// FUNCTION: 0x0064ECF0
int CVirtualMachineCommands::TAN(int, int)
{
    float angle;
    float tangent;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    tangent = tanf(angle);
    if (g_pVirtualMachine->StackPushFloat(tangent) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064ED50_ScriptCommand_ACOS.cpp
// FUNCTION: 0x0064ED50
int CVirtualMachineCommands::ACOS(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = acos(value);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EDB0_ScriptCommand_ASIN.cpp
// FUNCTION: 0x0064EDB0
int CVirtualMachineCommands::ASIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result = asin(value * 0.01745328f);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EE20_ScriptCommand_ATAN.cpp
// FUNCTION: 0x0064EE20
int CVirtualMachineCommands::ATAN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float radians = value * 0.017453279346227646;
    const double angle = radians;
    float result = atan(angle);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EE90_ScriptCommand_LOG.cpp
// FUNCTION: 0x0064EE90
int CVirtualMachineCommands::LOG(int, int)
{
    float r;
    float x;
    if (g_pVirtualMachine->StackPopFloat(&x) == 0)
        return VMError::StackUnderflow;
    r = 0.0f;
    if (x > 0.0f)
    {
        r = log(x);
    }
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064EF00_ScriptCommand_POW.cpp
// FUNCTION: 0x0064EF00
int CVirtualMachineCommands::POW(int, int)
{
    float base;
    float exponent;
    if (g_pVirtualMachine->StackPopFloat(&base) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&exponent) == 0)
        return VMError::StackUnderflow;
    float value;
    if (base != 0.0 || exponent >= 0.0)
        value = pow(base, exponent);
    else
        value = 0.0;
    if (g_pVirtualMachine->StackPushFloat(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064EFA0_ScriptCommand_SQRT.cpp
// FUNCTION: 0x0064EFA0
int CVirtualMachineCommands::SQRT(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result;
    if (value > 0.0f)
    {
        result = sqrt(value);
    }
    else
        result = 0.0f;
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F010_ScriptCommand_ISVECTOREMPTY.cpp
// FUNCTION: 0x0064F010
int CVirtualMachineCommands::ISVECTOREMPTY(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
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
int CVirtualMachineCommands::VECTOR(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.y) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&v.z) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushVector(&v.x) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F120_ScriptCommand_GETVECTORMAGNITUDE.cpp
// FUNCTION: 0x0064F120
int CVirtualMachineCommands::GETVECTORMAGNITUDE(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return VMError::StackUnderflow;
    float z = v.z;
    float y = v.y;
    float x = v.x;
    float magnitude = sqrtf(x * x + y * y + z * z);
    return g_pVirtualMachine->StackPushFloat(magnitude) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F1B0_ScriptCommand_GETVECTORNORMALIZE.cpp
// FUNCTION: 0x0064F1B0
int CVirtualMachineCommands::GETVECTORNORMALIZE(int, int)
{
    Math::Vector4f in;
    Math::Vector4f out;
    Math::Vector4f tmp;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&in.x) == 0)
        return VMError::StackUnderflow;
    if (in.x != 0.0f && in.y != 0.0f && in.z != 0.0f)
    {
        out.v = Vector3::Normalized(&tmp, &in)->v;
    }
    return g_pVirtualMachine->StackPushVector(&out.x) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F260_ScriptCommand_ANGLETOVECTOR.cpp
// FUNCTION: 0x0064F260
int CVirtualMachineCommands::ANGLETOVECTOR(int, int)
{
    float angle;
    float s;
    float c;
    float rad;
    Math::Vector4f v;
    Math::Vector4f t;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    rad = -angle * 0.017453279346227646;
    DAO_SinCos(rad, &s, &c);
    t.x = s;
    t.y = c;
    t.z = 0.0f;
    v.v = t.v;
    if (g_pVirtualMachine->StackPushVector(&v.x) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064F310_ScriptCommand_VECTORTOANGLE.cpp
// FUNCTION: 0x0064F310
int CVirtualMachineCommands::VECTORTOANGLE(int, int)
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
    float angle = Vector3::ToAngle(v);
    if (g_pVirtualMachine->StackPushFloat(angle) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0064F3A0_ScriptCommand_INTTOFLOAT.cpp
// FUNCTION: 0x0064F3A0
int CVirtualMachineCommands::INTTOFLOAT(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    float f = v;
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F3F0_ScriptCommand_FLOATTOINT.cpp
// FUNCTION: 0x0064F3F0
int CVirtualMachineCommands::FLOATTOINT(int, int)
{
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    int v = f;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064F440_ScriptCommand_INTTOSTRING.cpp
// FUNCTION: 0x0064F440
int CVirtualMachineCommands::INTTOSTRING(int, int)
{
    int v;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    s.IntToWide(v);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F510_ScriptCommand_StringToInt.cpp
// FUNCTION: 0x0064F510
int CVirtualMachineCommands::StringToInt(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = s.WideToLongSigned();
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
Messages::ClassInfo *DisplayFloatyMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0064F690_DisplayFloatyMessage_InitType.cpp
// FUNCTION: 0x0064F690
void DisplayFloatyMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x0064F6F0_DisplayFloatyMessage_Read.cpp
// FUNCTION: 0x0064F6F0
void DisplayFloatyMessage::Read(Messages::DataStream *s)
{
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
int CVirtualMachineCommands::STRINGTOFLOAT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    float f = s.WideToFloat();
    if (g_pVirtualMachine->StackPushFloat(f) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064F890_ScriptCommand_OBJECTTOSTRING.cpp
// FUNCTION: 0x0064F890
int CVirtualMachineCommands::OBJECTTOSTRING(int, int)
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

// From src/Messaging/0x0064F970_DisplayFloatyMessage_DisplayFloatyMessage.cpp
// FUNCTION: 0x0064F970 DisplayFloatyMessage::~DisplayFloatyMessage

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
int CVirtualMachineCommands::VECTORTOSTRING(int, int)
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
int CVirtualMachineCommands::STRINGTOVECTOR(int, int)
{
    Math::Vector4f v;
    ECBase::ECString s;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f %f %f", &v.x, &v.y, &v.z);
    if (g_pVirtualMachine->StackPushVector(&v.x) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FBC0_ScriptCommand_INTTOHEXSTRING.cpp
// FUNCTION: 0x0064FBC0
int CVirtualMachineCommands::INTTOHEXSTRING(int, int)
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
int CVirtualMachineCommands::INTTOCHAR(int, int)
{
    int v;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return VMError::StackUnderflow;
    s.IntToWide(static_cast<char>(v));
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FD70_ScriptCommand_FEETTOMETERS.cpp
// FUNCTION: 0x0064FD70
int CVirtualMachineCommands::FEETTOMETERS(int, int)
{
    float feet;
    if (g_pVirtualMachine->StackPopFloat(&feet) == 0)
        return VMError::StackUnderflow;
    float meters = feet * 0.30480000376701355;
    return g_pVirtualMachine->StackPushFloat(meters) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x0064FDD0_ScriptCommand_YARDSTOMETERS.cpp
// FUNCTION: 0x0064FDD0
int CVirtualMachineCommands::YARDSTOMETERS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = v * 0.9114000201225281;
    if (g_pVirtualMachine->StackPushFloat(r) != 0)
        return 0;
    return VMError::StackOverflow;
}

// From src/Scripting/0x0064FE30_ScriptCommand_STRINGUPPERCASE.cpp
// FUNCTION: 0x0064FE30
int CVirtualMachineCommands::STRINGUPPERCASE(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return VMError::StackUnderflow;
    src.ToUpperAscii(dst);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0064FF30_ScriptCommand_STRINGLOWERCASE.cpp
// FUNCTION: 0x0064FF30
int CVirtualMachineCommands::STRINGLOWERCASE(int, int)
{
    ECBase::ECString text;
    ECBase::ECString lowered;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    text.ToLowerAscii(lowered);
    if (g_pVirtualMachine->StackPushString(&lowered) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650030_ScriptCommand_STRINGRIGHT.cpp
// FUNCTION: 0x00650030
int CVirtualMachineCommands::STRINGRIGHT(int, int)
{
    ECBase::ECString text;
    ECBase::ECString right;
    int count;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&count) == 0)
        return VMError::StackUnderflow;
    right = text.Right(count);
    if (g_pVirtualMachine->StackPushString(&right) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650170_ScriptCommand_STRINGLEFT.cpp
// FUNCTION: 0x00650170
int CVirtualMachineCommands::STRINGLEFT(int, int)
{
    ECBase::ECString text;
    ECBase::ECString left;
    int count;
    if (!g_pVirtualMachine->StackPopString(&text))
        return VMError::StackUnderflow;
    if (!g_pVirtualMachine->StackPopInteger(&count))
        return VMError::StackUnderflow;
    left = text.Left(count);
    if (!g_pVirtualMachine->StackPushString(&left))
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006502B0
int CVirtualMachineCommands::INSERTSTRING(int, int)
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
int CVirtualMachineCommands::SUBSTRING(int, int)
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
int CVirtualMachineCommands::FINDSUBSTRING(int, int)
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
int CVirtualMachineCommands::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    LocString s(id);
    ECBase::ECString *text = s.GetText();
    if (g_pVirtualMachine->StackPushString(text) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00650740_ScriptCommand_GETEVENTINTEGER.cpp
// FUNCTION: 0x00650740
int CVirtualMachineCommands::GETEVENTINTEGER(int, int)
{
    CScriptEvent *event;
    int index;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    value = -1;
    if (event != 0)
        value = event->GetInteger(index);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x006507C0_ScriptCommand_SETEVENTINTEGER.cpp
// FUNCTION: 0x006507C0
int CVirtualMachineCommands::SETEVENTINTEGER(int, int)
{
    CScriptEvent *event;
    int index;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    if (event != 0)
        event->SetInteger(index, value);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, event) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x00650860_ScriptCommand_GETEVENTFLOAT.cpp
// FUNCTION: 0x00650860
int CVirtualMachineCommands::GETEVENTFLOAT(int, int)
{
    CScriptEvent *event;
    int index;
    float value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    value = event->GetFloat(index);
    if (g_pVirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x006508F0_ScriptCommand_SETEVENTFLOAT.cpp
// FUNCTION: 0x006508F0
int CVirtualMachineCommands::SETEVENTFLOAT(int, int)
{
    CScriptEvent *event;
    int index;
    float value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    event->SetFloat(index, value);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, event) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x00650990_ScriptCommand_GETEVENTOBJECT.cpp
// FUNCTION: 0x00650990
int CVirtualMachineCommands::GETEVENTOBJECT(int, int)
{
    CScriptEvent *event;
    int index;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    int value = event->GetObject(index);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x00650A10_ScriptCommand_SETEVENTOBJECT.cpp
// FUNCTION: 0x00650A10
int CVirtualMachineCommands::SETEVENTOBJECT(int, int)
{
    CScriptEvent *event;
    int index;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return VMError::StackUnderflow;
    event->SetObject(index, value);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, event) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x00650AB0_ScriptCommand_GETEVENTSTRING.cpp
// FUNCTION: 0x00650AB0
int CVirtualMachineCommands::GETEVENTSTRING(int, int)
{
    ECBase::ECString value;
    CScriptEvent *event;
    int index;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    value = *event->GetString(index);
    if (g_pVirtualMachine->StackPushString(&value) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Scripting/0x00650BC0_ScriptCommand_SETEVENTSTRING.cpp
// FUNCTION: 0x00650BC0
int CVirtualMachineCommands::SETEVENTSTRING(int, int)
{
    ECBase::ECString value;
    CScriptEvent *event;
    int index;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&value) == 0)
        return VMError::StackUnderflow;
    event->SetString(index, &value);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, event) == 0)
        return VMError::StackOverflow;
    delete event;
    return 0;
}

// From src/Messaging/0x00650CE0_TakeScreenshotMessage_TakeScreenshotMessage.cpp
// FUNCTION: 0x00650CE0
TakeScreenshotMessage::TakeScreenshotMessage() : Messages::GameMessage(), hideInterface(false)
{
}

// From src/Messaging/0x00650D60_TakeScreenshotMessage_GetType.cpp
// FUNCTION: 0x00650D60
Messages::ClassInfo *TakeScreenshotMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x00650DA0_TakeScreenshotMessage_InitType.cpp
// FUNCTION: 0x00650DA0
void TakeScreenshotMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// From src/Messaging/0x00650E00_TakeScreenshotMessage_Read.cpp
// FUNCTION: 0x00650E00
void TakeScreenshotMessage::Read(Messages::DataStream *stream)
{
    stream->ReadBool(&this->hideInterface);
    stream->ReadString(&this->title);
    stream->ReadString(&this->description);
    stream->ReadString(&this->screenshotType);
    stream->ReadString(&this->storyEventIdText);
}

// From
// src/Messaging/0x00650E50_TakeScreenshotMessage_TakeScreenshotMessage_constTakeScreenshotMessage.cpp
// FUNCTION: 0x00650E50
TakeScreenshotMessage::TakeScreenshotMessage(const TakeScreenshotMessage &other)
    : Messages::GameMessage(other), hideInterface(other.hideInterface), title(other.title),
      description(other.description), screenshotType(other.screenshotType), storyEventIdText(other.storyEventIdText)
{
}

// From src/Messaging/0x00650EF0_TakeScreenshotMessage_TakeScreenshotMessage.cpp
// FUNCTION: 0x00650EF0 TakeScreenshotMessage::~TakeScreenshotMessage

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
SmartData::SmartObject *SmartData::TokenManager::GetObjectByName(ECBase::ECString *name)
{
    SmartData::IAttribute *tokensAttr = &tokens;
    return GetObject(tokensAttr->GetMemberId(name));
}

// From src/Scripting/0x00650F90_ScriptCommand_GETAREAFROMLOCATION.cpp
// FUNCTION: 0x00650F90
int CVirtualMachineCommands::GETAREAFROMLOCATION(int, int)
{
    CScriptLocation *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &obj) == 0)
        return VMError::StackUnderflow;
    int v = obj->area;
    if (g_pVirtualMachine->StackPushObject(v) == 0)
        return VMError::StackOverflow;
    if (obj == 0)
        return 0;
    delete obj;
    return 0;
}

// From src/Scripting/0x00651000_ScriptCommand_SETLOCATIONAREA.cpp
// FUNCTION: 0x00651000
int CVirtualMachineCommands::SETLOCATIONAREA(int, int)
{
    CScriptLocation *obj = 0;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return VMError::StackUnderflow;
    obj->area = value;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00651090_ScriptCommand_ISCOMMANDPLAYERISSUED.cpp
// FUNCTION: 0x00651090
int CVirtualMachineCommands::ISCOMMANDPLAYERISSUED(int, int)
{
    Command *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &obj) == 0)
        return VMError::StackUnderflow;
    int value = 0;
    if (obj != 0)
        value = obj->playerIssued;
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x006510F0_ScriptCommand_CLEARAMBIENTDIALOGS.cpp
// FUNCTION: 0x006510F0
int CVirtualMachineCommands::CLEARAMBIENTDIALOGS(int, int)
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
bool CVirtualMachineCommands::PopEquipSlotAndWeaponSet(int *a, int *b)
{
    if (g_pVirtualMachine->StackPopInteger(a) == 0)
        return false;
    if (g_pVirtualMachine->StackPopInteger(b) != 0)
        return true;
    return false;
}

// From src/Scripting/0x00651190_ScriptCommand_STOPSOUND.cpp
// FUNCTION: 0x00651190
int CVirtualMachineCommands::STOPSOUND(int, int)
{
    ECBase::ECString path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return VMError::StackUnderflow;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}

// From src/Scripting/0x00651240_ScriptCommand_PLAYCUTSCENE.cpp
// FUNCTION: 0x00651240
int CVirtualMachineCommands::PLAYCUTSCENE(int, int)
{
    int obj = -1;
    int r = g_pVirtualMachine->StackPopObject(&obj);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00651270_ScriptCommand_GetEffectValue.cpp
// FUNCTION: 0x00651270
int CVirtualMachineCommands::GetEffectValue(int commandId, int)
{
    CGameEffect *effect = 0;
    int index;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effect) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    if (commandId == COMMAND_GETEFFECTINTEGER)
    {
        int value = -1;
        if (effect)
            value = effect->GetInteger(index);
        if (g_pVirtualMachine->StackPushInteger(value) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (commandId == COMMAND_GETEFFECTFLOAT)
    {
        float value = -1.0f;
        if (effect)
            value = effect->GetFloat(index);
        if (g_pVirtualMachine->StackPushFloat(value) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (commandId == COMMAND_GETEFFECTOBJECT)
    {
        int value = -1;
        if (effect)
            value = effect->GetObject(index);
        if (g_pVirtualMachine->StackPushObject(value) == 0)
            return Scripting::VMError::StackOverflow;
    }
    else if (commandId == COMMAND_GETEFFECTSTRING)
    {
        ECBase::ECString value;
        if (effect)
            value = *effect->GetString(index);
        if (g_pVirtualMachine->StackPushString(&value) == 0)
            return Scripting::VMError::StackOverflow;
    }
    delete effect;
    return 0;
}

// From src/Scripting/0x00651430_ScriptCommand_SetEffectValue.cpp
// FUNCTION: 0x00651430
int CVirtualMachineCommands::SetEffectValue(int commandId, int)
{
    CGameEffect *effect = 0;
    int index;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effect) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (commandId == COMMAND_SETEFFECTINTEGER)
    {
        int value;
        if (g_pVirtualMachine->StackPopInteger(&value) == 0)
            return VMError::StackUnderflow;
        if (effect != 0)
            effect->SetInteger(index, value);
    }
    else if (commandId == COMMAND_SETEFFECTFLOAT)
    {
        float value;
        if (g_pVirtualMachine->StackPopFloat(&value) == 0)
            return VMError::StackUnderflow;
        if (effect != 0)
            effect->SetFloat(index, value);
    }
    else if (commandId == COMMAND_SETEFFECTOBJECT)
    {
        int value;
        if (g_pVirtualMachine->StackPopObject(&value) == 0)
            return VMError::StackUnderflow;
        if (effect != 0)
            effect->SetObject(index, value);
    }
    else if (commandId == COMMAND_SETEFFECTSTRING)
    {
        ECBase::ECString value;
        if (g_pVirtualMachine->StackPopString(&value) == 0)
            return VMError::StackUnderflow;
        if (effect != 0)
            effect->SetString(index, &value);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect) == 0)
        return VMError::StackOverflow;
    delete effect;
    return 0;
}

// From src/Scripting/0x00651610_ScriptCommand_GETPARTY.cpp
// FUNCTION: 0x00651610
int CVirtualMachineCommands::GETPARTY(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int r = g_pVirtualMachine->StackPushObject(-1);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651650_ScriptCommand_GETTACTICPRESETID.cpp
// FUNCTION: 0x00651650
int CVirtualMachineCommands::GETTACTICPRESETID(int, int)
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
int CVirtualMachineCommands::SETTACTICPRESETID(int, int)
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
int CVirtualMachineCommands::ADDTACTICPRESETID(int, int)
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
int CVirtualMachineCommands::PRELOADCHARGEN(int, int)
{
    ForScript_PreloadCharGen();
    return 0;
}

// From src/Scripting/0x00651780_ScriptCommand_SHOWTUTORIAL.cpp
// FUNCTION: 0x00651780
int CVirtualMachineCommands::SHOWTUTORIAL(int, int)
{
    int value = 0;
    int r = g_pVirtualMachine->StackPopInteger(&value);
    return (r != 0) ? 0 : VMError::StackUnderflow;
}

// FUNCTION: 0x006517B0
bool EffectMatcherVector::IdIs(CGameEffect *effect, int value)
{
    return effect->id == value;
}

// FUNCTION: 0x006517D0
bool EffectMatcherVector::CreatorIs(CGameEffect *effect, int value)
{
    return effect->creatorId == value;
}

// FUNCTION: 0x006517F0
bool EffectMatcherVector::AbilityIs(CGameEffect *effect, int value)
{
    return effect->abilityId == value;
}

// FUNCTION: 0x00651810
bool EffectMatcherVector::TypeIs(CGameEffect *effect, int value)
{
    return effect->effectType == value;
}

// FUNCTION: 0x00651830
bool EffectMatcherVector::IgnoreDeathIs(CGameEffect *effect, int value)
{
    return effect->GetIgnoreDeath() == value;
}

// FUNCTION: 0x00651850
bool EffectMatcherVector::AbilityIsInjury(CGameEffect *effect, int)
{
    return effect->abilityId > 500000 && effect->abilityId < 500100;
}

// From src/Scripting/0x00651880_ScriptCommand_FB_SETEFFECTRESOURCE.cpp
// FUNCTION: 0x00651880
int CVirtualMachineCommands::FB_SETEFFECTRESOURCE(int, int)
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
        Renderer::FrameBufferEffect *e = g_currentFrameBufferEffects->Find(name);
        if (e == 0)
            return 0;
        {
            Renderer::FBFloat32Resource *r = static_cast<Renderer::FBFloat32Resource *>(e->FindResource(res));
            if (r != 0 && r->kind == 3)
                r->SetValue(value);
        }
    }
    return 0;
}

// From src/Scripting/0x006519B0_ScriptCommand_FB_SETEFFECTENABLED.cpp
// FUNCTION: 0x006519B0
int CVirtualMachineCommands::FB_SETEFFECTENABLED(int, int)
{
    ECBase::ECString name;
    int enabled;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return VMError::StackUnderflow;
    if (g_currentFrameBufferEffects != 0)
    {
        Renderer::FrameBufferEffect *fx = g_currentFrameBufferEffects->Find(name);
        if (fx != 0)
            fx->SetEnabled(enabled != 0);
    }
    return 0;
}

// From src/Game/0x00651A90_CCObject_SetEventScript.cpp
// FUNCTION: 0x00651A90
void CCObject::SetEventScript(ECBase::ECString *name)
{
    eventScriptName = *name;
    eventScriptSet = 1;
}

// From src/Scripting/0x00651AB0_ScriptCommand_GETPLATFORM.cpp
// FUNCTION: 0x00651AB0
int CVirtualMachineCommands::GETPLATFORM(int, int)
{
    int r = g_pVirtualMachine->StackPushInteger(ScriptConst::PLATFORM_PC);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00651AD0_ScriptCommand_DEBUGSENDRAWINPUTEVENT.cpp
// FUNCTION: 0x00651AD0
int CVirtualMachineCommands::DEBUGSENDRAWINPUTEVENT(int, int)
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
int CVirtualMachineCommands::DEBUGSETCURSORPOSITION(int, int)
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
int CVirtualMachineCommands::UnlockAchievement(int id, int)
{
    ECBase::ECString name;
    int index;
    if (id == COMMAND_UNLOCKACHIEVEMENT)
    {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
        if (EclipseGame::Get() != 0)
            EclipseGame::Get()->GetOnlineFeatures()->UnlockAchievementByName(name);
    }
    else if (id == COMMAND_UNLOCKACHIEVEMENTBYID)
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
int CVirtualMachineCommands::GetHasAchievement(int cmd, int argc)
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
int CVirtualMachineCommands::INCREMENTACHIEVEMENTCOUNT(int, int)
{
    int achievementId = 0;
    int result = -1;
    int increment = 1;
    if (g_pVirtualMachine->StackPopInteger(&achievementId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&increment) == 0)
        return Scripting::VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        result =
            EclipseGame::Get()->GetOnlineFeatures()->ForScript_IncrementAchievementCountByID(achievementId, increment);
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00651EC0_ScriptCommand_UPDATESTAT.cpp
// FUNCTION: 0x00651EC0
int CVirtualMachineCommands::UPDATESTAT(int, int)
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
int CVirtualMachineCommands::GETSTAT(int, int)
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
int CVirtualMachineCommands::SENDTELEMTRY(int, int)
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
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, s, 0);
    return 0;
}

// From src/Scripting/0x00652260_ScriptCommand_ISPRC.cpp
// FUNCTION: 0x00652260
int CVirtualMachineCommands::ISPRC(int, int)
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
ItemLocationKey::ItemLocationKey(int *slotAndSet) : ItemLocationKeyTail(UninitializedItemLocationKey())
{
    slot = slotAndSet[0];
    set = slotAndSet[1];
    reserved10 = -1;
    reserved14 = -1;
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

// FUNCTION: 0x00652430 FixedArray<float>::Resize

// The executor calls this checked float lookup at 0x00671E0D and 0x00671E82.
// Its out-of-range result is the float array default at 0x00C34AA4.
// FUNCTION: 0x00652550 FixedArray<float>::At
// From src/GUI/0x00652570_GUI_InvokeCallbackMessage_InvokeCallbackMessage.cpp
// FUNCTION: 0x00652570
GUI::InvokeCallbackMessage::InvokeCallbackMessage(const ECBase::ECString &movie, const ECBase::ECString &function,
                                                  const ECBase::ECString &argument)
    : Messages::GameMessage(), movieName(movie), functionName(function), argument(argument)
{
}

// FUNCTION: 0x00652600
void MapLocation::SetLocName(LocString *update)
{
    update->CopyTo(name.GetValueAddress());
    name.NotifyObservers();
}

// From src/Messaging/0x006526C0_AutoLevelUpMessage_GetName.cpp
// FUNCTION: 0x006526C0
ECBase::ECString *AutoLevelUpMessage::GetName()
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
void AutoLevelUpMessage::Read(Messages::DataStream *stream)
{
    stream->ReadUInt32(&value);
}

// FUNCTION: 0x00652730
void GUI::GUILoading::ForScript_SetLoadHint(LocString *hint)
{
    hint->CopyTo(loadingText.GetValueAddress());
    loadingText.NotifyObservers();
}

// From src/Messaging/0x00652780_OpenStoreMessage_Clone.cpp
// FUNCTION: 0x00652780
Messages::Message *OpenStoreMessage::Clone()
{
    return new OpenStoreMessage(*this);
}

// From src/Messaging/0x006527F0_OpenStoreMessage_GetName.cpp
// FUNCTION: 0x006527F0
ECBase::ECString *OpenStoreMessage::GetName()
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
        delete[] commandTable;
        commandTable = 0;
    }
}

// FUNCTION: 0x00652890
void CVirtualMachineCommands::ReportError(ECBase::ECString *scriptName, int error)
{
    ECBase::ECString unused;
    ECBase::ECString name;
    CCObject *obj = g_clientExoApp->GetObjectById(selfId);
    if (obj != 0)
    {
        name = obj->tagText;
    }
}

// The VM stores the player ID itself in the pointer-sized structure slot.
static inline void *PlayerStructure(unsigned int id)
{
    return reinterpret_cast<void *>(id);
}

static inline int PlayerId(void *structure)
{
    return reinterpret_cast<int>(structure);
}

// Both effects and item properties use the VM's CGameEffect representation.
static inline CGameEffect *EffectStructure(void *structure)
{
    return static_cast<CGameEffect *>(structure);
}

static inline const CGameEffect *EffectStructure(const void *structure)
{
    return static_cast<const CGameEffect *>(structure);
}

// From
// src/Scripting/0x00652940_CVirtualMachineCommands_SaveGameDefinedStructure.cpp
// FUNCTION: 0x00652940
int CVirtualMachineCommands::SaveGameDefinedStructure(int type, void *structure, CResGFF *gff, unsigned int *gffStruct)
{
    unsigned int index;
    gff->AddStructField(&index, gffStruct, "GameDefinedStrct", type);
    if (type == StructureKind::Event)
    {
        return static_cast<CScriptEvent *>(structure)->WriteToResGFF(gff, &index);
    }
    if (type == StructureKind::Location)
    {
        return static_cast<CScriptLocation *>(structure)->WriteToGff(gff, &index);
    }
    if (type == StructureKind::Command)
    {
        Gff4::BlockRef block(0, 0, 0);
        return static_cast<Command *>(structure)->Write(gff, &index, block);
    }
    if (type == StructureKind::Effect)
    {
        Gff4::BlockRef block(0, 0, 0);
        EffectStructure(structure)->WriteToSave(gff, &index, &block);
        return 1;
    }
    if (type == StructureKind::ItemProperty)
    {
        Gff4::BlockRef block(0, 0, 0);
        EffectStructure(structure)->WriteToSave(gff, &index, &block);
        return 1;
    }
    if (type == StructureKind::Player)
    {
        gff->WriteFieldDWORD(gffStruct, PlayerId(structure), "PlayerID");
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00652A60
int CVirtualMachineCommands::LoadGameDefinedStructure(int type, void **out, CResGFF *gff, unsigned int *gffStruct)
{
    unsigned int index;
    int result;
    gff->GetStruct(&index, gffStruct, "GameDefinedStrct");
    if (type == StructureKind::Event)
    {
        CScriptEvent *p = new CScriptEvent();
        *out = p;
        return p->ReadFromResGFF(gff, &index);
    }
    if (type == StructureKind::Location)
    {
        CScriptLocation *p = new CScriptLocation();
        *out = p;
        return p->ReadFromGff(gff, &index);
    }
    if (type == StructureKind::Command)
    {
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        result = 0;
        if (handler != 0)
        {
            Command *c = handler->NewCommand();
            *out = c;
            Gff4::BlockRef block(0, 0, 0);
            result = c->Read(gff, &index, block);
        }
        return result;
    }
    else if (type == StructureKind::Effect)
    {
        CGameEffect *p = new CGameEffect(0);
        *out = p;
        Gff4::BlockRef block(0, 0, 0);
        p->ReadFromSave(gff, &index, &block);
        return 1;
    }
    else if (type == StructureKind::ItemProperty)
    {
        CGameEffect *p = new CGameEffect(0);
        *out = p;
        Gff4::BlockRef block(0, 0, 0);
        p->ReadFromSave(gff, &index, &block);
        return 1;
    }
    else if (type == StructureKind::Player)
    {
        *out = PlayerStructure(gff->ReadFieldDWORD(gffStruct, "PlayerID", &result, 0));
        return 1;
    }
    return 0;
}

template <class T> static inline int StructuresEqual(void *left, const void *right)
{
    return static_cast<T *>(left)->Equals(static_cast<const T *>(right));
}

static inline bool SameEffectId(const void *a, const void *b)
{
    return EffectStructure(a)->id == EffectStructure(b)->id;
}

// From
// src/Scripting/0x00652CF0_CVirtualMachineCommands_CompareGameDefinedStructure.cpp
// FUNCTION: 0x00652CF0
int CVirtualMachineCommands::CompareGameDefinedStructure(int type, void *a, void *b)
{
    if (a != 0 && b != 0)
    {
        if (type == StructureKind::Event)
        {
            return StructuresEqual<CScriptEvent>(a, b);
        }
        if (type == StructureKind::Location)
        {
            return (unsigned char)StructuresEqual<CScriptLocation>(a, b);
        }
        if (type == StructureKind::Command)
        {
            return *static_cast<Command *>(a) == *static_cast<const Command *>(b);
        }
        if (type == StructureKind::Effect)
            return SameEffectId(a, b);
        if (type == StructureKind::ItemProperty)
            return SameEffectId(a, b);
        if (type == StructureKind::Player)
        {
            return a == b;
        }
    }
    return 0;
}

// FUNCTION: 0x00652D60
void *CVirtualMachineCommands::CreateGameDefinedStructure(int type)
{
    if (type == StructureKind::Event)
    {
        return new CScriptEvent();
    }
    if (type == StructureKind::Location)
    {
        return new CScriptLocation();
    }
    if (type == StructureKind::Command)
    {
        Command *result = 0;
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        if (handler != 0)
        {
            result = handler->NewCommand();
        }
        return result;
    }
    if (type == StructureKind::Effect)
    {
        return new CGameEffect(0);
    }
    if (type == StructureKind::ItemProperty)
    {
        return new CGameEffect(0);
    }
    return 0;
}

// FUNCTION: 0x00652EA0
void CVirtualMachineCommands::DescribeObject(unsigned int objectId, int *status, ECBase::ECString **outLabel,
                                             ECBase::ECString **outValue)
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
Messages::Message *ShowPartyPickerMessage::Clone()
{
    return new ShowPartyPickerMessage(*this);
}

// FUNCTION: 0x00653440
int CVirtualMachineCommands::ConnectDebugger()
{
    ECBase::ECString host("127.0.0.1");
    int result = g_clientExoApp->netLayer->ConnectTcpSocket(0, &host, 0x1402);
    EclipseGame *game = GetEclipseGame();
    if (result != 0)
    {
        game->InitDebugHooks();
    }
    else if (game->LaunchDebugServer())
    {
        result = g_clientExoApp->netLayer->ConnectTcpSocket(result, &host, 0x1402);
        if (result != 0)
            GetEclipseGame()->InitDebugHooks();
    }
    return result;
}

// From src/Messaging/0x00653520_ShowPartyPickerMessage_GetName.cpp
// FUNCTION: 0x00653520
ECBase::ECString *ShowPartyPickerMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowPartyPickerMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowPartyPickerMessage::Read(Messages::DataStream *)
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
    GetEclipseGame()->InitDebugHooks();
}

// From src/Scripting/0x006535C0_CVirtualMachineCommands_SendToDebugger.cpp
// FUNCTION: 0x006535C0
void CVirtualMachineCommands::SendToDebugger(char *buffer, int length)
{
    g_clientExoApp->netLayer->SendTcpSocket(0, buffer, length);
}

// From src/Scripting/0x006535F0_CVirtualMachineCommands_ReceiveFromDebugger.cpp
// FUNCTION: 0x006535F0
int CVirtualMachineCommands::ReceiveFromDebugger(char **buffer, int *length)
{
    int local = 0;
    CNetLayer *net = g_clientExoApp->netLayer;
    int result = net->ReceiveTcpSocket(&local, buffer, length);
    if (result != 0 && result != 1)
    {
        *length = 4;
        (*buffer)[0] = 0x44;
        (*buffer)[1] = 0x30;
        (*buffer)[2] = 0x58;
        (*buffer)[3] = 0x65;
        result = 1;
    }
    return result;
}

// From src/Scripting/0x00653650_ScriptCommand_PRINTRESOURCE.cpp
// FUNCTION: 0x00653650
int CVirtualMachineCommands::PRINTRESOURCE(int, int)
{
    CScriptEvent::ResourceName name;
    int value;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    return 0;
}

static inline void AddScreenshotAlert(const LocString &alert)
{
    CCParty *party = g_clientExoApp->GetParty();
    party->notifications.AddScreenshotAlert(alert.GetText(), &g_emptyString, 0);
}

// FUNCTION: 0x00653700
int CVirtualMachineCommands::TAKESCREENSHOT(int, int argc)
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
            return VMError::StackUnderflow;
        if (!(g_pVirtualMachine->StackPopInteger(&id1) && g_pVirtualMachine->StackPopInteger(&id2) &&
              g_pVirtualMachine->StackPopInteger(&id3) && g_pVirtualMachine->StackPopString(&name)))
            return VMError::StackUnderflow;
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
        gm->HandleMessage(msg);
        if (g_ClientOptions->autoScreenshotsNotification.Get() && g_clientExoApp->GetParty() != 0)
        {
            AddScreenshotAlert(LocString(0x60afc));
        }
    }
    return 0;
}

// From src/Scripting/0x00653C30_ScriptCommand_GETDEBUGHELPERSENABLED.cpp
// FUNCTION: 0x00653C30
int CVirtualMachineCommands::GETDEBUGHELPERSENABLED(int, int)
{
    return g_pVirtualMachine->StackPushInteger(0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00653C50_ScriptCommand_GETTIME.cpp
// FUNCTION: 0x00653C50
int CVirtualMachineCommands::GETTIME(int, int)
{
    int t = 0;
    if (g_clientExoApp != 0)
    {
        EC::WorldTimer *w = g_clientExoApp->worldTimer;
        if (w != 0)
            t = w->GetTotalSeconds();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00653C90_ScriptCommand_ASSIGNFUNCTION.cpp
// FUNCTION: 0x00653C90
int CVirtualMachineCommands::ASSIGNFUNCTION(int, int)
{
    CVirtualMachineScript *script = 0;
    int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopCommand(&script) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById(objectId) != 0)
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, selfId, objectId, 1, script);
    return 0;
}

// From src/Scripting/0x00653D20_ScriptCommand_DELAYFUNCTION.cpp
// FUNCTION: 0x00653D20
int CVirtualMachineCommands::DELAYFUNCTION(int, int)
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
int CVirtualMachineCommands::EXECUTESCRIPT(int, int)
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
        g_pVirtualMachine->RunScript(copy, objectId, true, -1);
    else
        g_pVirtualMachine->RunScript(copy, -1, false, -1);
    return 0;
}

// From src/Scripting/0x00653EF0_ScriptCommand_GETM2DASTRING.cpp
// FUNCTION: 0x00653EF0
int CVirtualMachineCommands::GETM2DASTRING(int, int argc)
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
            table = store->FindTableByName(tableName);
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
int CVirtualMachineCommands::GETM2DARESOURCE(int, int argc)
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
        table = store->FindTableByName(name);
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
int CVirtualMachineCommands::GETM2DAROWIDFROMROWINDEX(int, int argc)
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
        table = s->FindTable(tableIdx);
    }
    else
    {
        GdaStore *s = g_rules->gdaStore;
        table = s->FindTableByName(name);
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
int CVirtualMachineCommands::GETM2DAINT(int, int argc)
{
    int tableIdx = -1;
    ECBase::ECString name;
    int rowIdx = 0;
    int out = 0;
    ECBase::ECString name2;
    if (g_pVirtualMachine->StackPopInteger(&tableIdx) == 0)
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
        table = store->FindTableByName(name2);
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
int CVirtualMachineCommands::GETHASHEDM2DAINT(int, int)
{
    int tableId;
    int row;
    int rowId;
    int value;
    tableId = -1;
    row = 0;
    rowId = 0;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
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
int CVirtualMachineCommands::GETM2DAFLOAT(int, int argc)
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
        table = store->FindTableByName(tableName);
    }
    if (table)
        table->GetFloatByRowId(rowId, colName.Trim(L" \t").ToLowerAscii().Crc32(), &value);
    if (!g_pVirtualMachine->StackPushFloat(value))
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006549D0_ScriptCommand_GETM2DAROWS.cpp
// FUNCTION: 0x006549D0
int CVirtualMachineCommands::GETM2DAROWS(int, int argc)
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
        table = store->FindTableByName(name);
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
int CVirtualMachineCommands::GETM2DACOLUMNS(int, int)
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
int CVirtualMachineCommands::GETTLKTABLESTRING(int, int)
{
    CScriptEvent::ResourceName s1;
    ECBase::ECString s2;
    int flag;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    if (flag != static_cast<int>(DAT_00AF1110) && flag != static_cast<int>(DAT_00AF1111))
        flag = DAT_00AF1110;
    SetTlkFlagAndGet(g_tlkTable, flag, id, &s1);
    s2 = s1;
    if (g_pVirtualMachine->StackPushString(&s2) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00654CB0_ScriptCommand_GETGAMEDIFFICULTY.cpp
// FUNCTION: 0x00654CB0
int CVirtualMachineCommands::GETGAMEDIFFICULTY(int, int)
{
    int v = g_ClientOptions->difficultyLevel.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654CE0_ScriptCommand_GETGRAPHICSDETAILLEVEL.cpp
// FUNCTION: 0x00654CE0
int CVirtualMachineCommands::GETGRAPHICSDETAILLEVEL(int, int)
{
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00654D10_ScriptCommand_DEBUGSPAWNDEBUGGER.cpp
// FUNCTION: 0x00654D10
int CVirtualMachineCommands::DEBUGSPAWNDEBUGGER(int, int)
{
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0 && m->allowScriptDebugger != 0)
        g_pVirtualMachine->RequestDebuggerBreak(1);
    return 0;
}

// From src/Scripting/0x00654D40_ScriptCommand_GETCURRENTSCRIPTNAME.cpp
// FUNCTION: 0x00654D40
int CVirtualMachineCommands::GETCURRENTSCRIPTNAME(int, int)
{
    ECBase::ECString *n = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    int r = g_pVirtualMachine->StackPushString(n);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00654D70_ScriptCommand_GETCURRENTSCRIPTRESOURCE.cpp
// FUNCTION: 0x00654D70
int CVirtualMachineCommands::GETCURRENTSCRIPTRESOURCE(int, int)
{
    ECBase::ECString *name = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name;
    ECBase::ECString resource(ECBase::ECString(*name + L".ncs"));
    if (g_pVirtualMachine->StackPushResource(&resource) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x00654E40
int CVirtualMachineCommands::ADDITEMSUBITEM(int, int)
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
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
    {
        AttachRuneToItemMessage msg;
        msg.slotIndex = val;
        msg.runeItemId = obj2;
        item->HandleMessage(msg);
    }
    return 0;
}

// From src/Scripting/0x00654F30_ScriptCommand_REMOVEITEMSUBITEM.cpp
// FUNCTION: 0x00654F30
int CVirtualMachineCommands::REMOVEITEMSUBITEM(int, int)
{
    int itemId;
    int rune;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rune) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
    {
        DetachRuneFromItemMessage msg;
        msg.slotIndex = rune;
        item->HandleMessage(msg);
    }
    return 0;
}

// From src/Scripting/0x00655000_ScriptCommand_GetAreaOrAttackTarget.cpp
// FUNCTION: 0x00655000
int CVirtualMachineCommands::GetAreaOrAttackTarget(int commandId, int)
{
    int objectId = 0xffffffff;
    int value = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        if (commandId == COMMAND_GETAREA)
            value = obj->areaId;
        CCCreature *creature = obj->GetCreature();
        if (creature != 0 && commandId == COMMAND_GETATTACKTARGET && creature->combatData != 0)
            value = creature->combatData->attackTargetId;
    }
    return g_pVirtualMachine->StackPushObject(value) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00655090_ScriptCommand_GETFACING.cpp
// FUNCTION: 0x00655090
int CVirtualMachineCommands::GETFACING(int, int argc)
{
    float facing = -1.0f;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int dir = 1;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&dir) == 0)
        return VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        Math::Vector4f v;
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
void __cdecl SetFacing(CCObject *object, Math::Vector4f *facing)
{
    if (!object->IsActive())
    {
        object->SetOrientation(facing);
        return;
    }
    CCCreature *creature = object->GetCreature();
    if (creature != 0)
    {
        creature->movementController.SetDesiredFacing(&facing->x);
        return;
    }
    object->SetFacingAngle(Vector3::ToAngle(*facing));
}

// From src/Scripting/0x006551D0_ScriptCommand_SETFACING.cpp
// FUNCTION: 0x006551D0
int CVirtualMachineCommands::SETFACING(int, int argc)
{
    int flag;
    float angle;
    int obj;
    Math::Vector4f v;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    flag = 1;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    Vector3::FromAngle(&v, angle);
    if (flag == 1)
        v.y = v.y * -1.0;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        SetFacing(o, &v);
    return 0;
}

// From src/Scripting/0x00655290_ScriptCommand_GETORIENTATION.cpp
// FUNCTION: 0x00655290
int CVirtualMachineCommands::GETORIENTATION(int, int)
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
    return g_pVirtualMachine->StackPushVector(&v.x) != 0 ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00655340_ScriptCommand_SETORIENTATION.cpp
// FUNCTION: 0x00655340
int CVirtualMachineCommands::SETORIENTATION(int, int)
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
                    p->SetOrientation(&v);
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00655400_ScriptCommand_GETPOSITION.cpp
// FUNCTION: 0x00655400
int CVirtualMachineCommands::GETPOSITION(int, int)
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
int CVirtualMachineCommands::SETPOSITION(int, int)
{
    Math::Vector4f pos;
    int objF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int flag;
    Math::Vector4f out;
    if (g_pVirtualMachine->StackPopObject(&objF) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objF);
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
        o->SetPosition((&pos), false);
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
                    diff.v = _mm_sub_ps(pos.v, controlled->position.v);
                    if (Vector3::LengthSquared2D(&diff) < 0.01f)
                        c->PlaceInPartyFormation(controlled, &pos);
                }
            }
        }
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        int r = area->GetSafeLocation(&pos, 5.0f, c->Movement(), 1, &out, true, 1, 0.0f);
        if (r == 1)
        {
            c->RemoveSyncEffects();
            c->syncAlign.SetRate(0.0f);
            c->syncAlign.StopPartnerRate();
            AnimBase *anim = c->GetAnimation();
            anim->rootMotion.Reset();
            c->SetPosition((&out), false);
            return 0;
        }
    }
    return 0;
}

// From src/Scripting/0x006556B0_ScriptCommand_SETFACINGPOSITION.cpp
// FUNCTION: 0x006556B0
int CVirtualMachineCommands::SETFACINGPOSITION(int, int)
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
    diff.v = _mm_sub_ps(pos.v, co->position.v);
    Math::Vector4f *norm = Vector3::Normalized(&tmp, &diff);
    diff.v = norm->v;
    SetFacing(co, &diff);
    return 0;
}

// From src/Scripting/0x00655790_ScriptCommand_SETFACINGOBJECT.cpp
// FUNCTION: 0x00655790
int CVirtualMachineCommands::SETFACINGOBJECT(int, int argc)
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

            SetFacing(self, &v);
        }
    }
    return 0;
}

// From src/Scripting/0x00655910_ScriptCommand_GETANGLEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655910
int CVirtualMachineCommands::GETANGLEBETWEENOBJECTS(int, int)
{
    int firstId;
    int secondId;
    float angle;
    if (g_pVirtualMachine->StackPopObject(&firstId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&secondId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *firstObject = g_clientExoApp->GetObjectById(firstId);
    CCObject *secondObject = g_clientExoApp->GetObjectById(secondId);
    angle = 0.0f;
    if (firstObject != 0 && secondObject != 0)
    {
        Vector3f first(firstObject->position.x, firstObject->position.y, firstObject->position.z);
        Vector3f second(secondObject->position.x, secondObject->position.y, secondObject->position.z);
        Vector3f facing(firstObject->orientation.x, firstObject->orientation.y, firstObject->orientation.z);
        Vector3f difference = Vector3::Normalized(first - second);
        angle = Vector3::SignedAngleBetween(&facing.x, &difference.x) + 180.0;
    }
    return g_pVirtualMachine->StackPushFloat(angle) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00655A50_ScriptCommand_GETDISTANCEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655A50
int CVirtualMachineCommands::GETDISTANCEBETWEENOBJECTS(int, int)
{
    float dist = -1.0f;
    int id1;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    int id2;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -0x27f;
    CGameObject *first = g_clientExoApp->GetGameObjectById(id1);
    CGameObject *second = g_clientExoApp->GetGameObjectById(id2);
    if (first && first->AsObject() && second && second->AsObject())
    {
        CCObject *o1 = first->AsObject();
        CCObject *o2 = second->AsObject();
        if (o1 != 0 && o2 != 0 && o1->AsObject() != 0 && o2->AsObject() != 0)
        {
            Math::Vector4f diff;
            diff.v = _mm_sub_ps(o2->position.v, o1->position.v);
            dist = Vector3::Magnitude(diff);
        }
    }
    return g_pVirtualMachine->StackPushFloat(dist) ? 0 : -0x27e;
}

// From src/Scripting/0x00655B70_ScriptCommand_GETDISTANCEBETWEENLOCATIONS.cpp
// FUNCTION: 0x00655B70
int CVirtualMachineCommands::GETDISTANCEBETWEENLOCATIONS(int, int)
{
    CScriptLocation *locationA;
    CScriptLocation *locationB;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &locationA) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &locationB) == 0)
        return Scripting::VMError::StackUnderflow;
    float distance = -1.0f;
    if (locationA->area == locationB->area)
    {
        Math::Vector4f from(locationA->position.x, locationA->position.y, locationA->position.z);
        Math::Vector4f to(locationB->position.x, locationB->position.y, locationB->position.z);
        Math::Vector4f delta;
        delta.v = _mm_sub_ps(to.v, from.v);
        distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    }
    if (g_pVirtualMachine->StackPushFloat(distance) == 0)
        return Scripting::VMError::StackOverflow;
    delete locationA;
    delete locationB;
    return 0;
}

// From src/Scripting/0x00655CA0_ScriptCommand_CHECKLINEOFSIGHTPOSITION.cpp
// FUNCTION: 0x00655CA0
int CVirtualMachineCommands::CHECKLINEOFSIGHTPOSITION(int, int)
{
    Math::Vector4f from;
    Math::Vector4f to;
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    int value = 0;
    if (g_pVirtualMachine->StackPopVector(&from.x) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&to.x) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(this->selfId);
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
Messages::Message *DisplayFloatyMessage::Clone()
{
    return new DisplayFloatyMessage(*this);
}

// From src/Messaging/0x00655E00_DisplayFloatyMessage_GetName.cpp
// FUNCTION: 0x00655E00
ECBase::ECString *DisplayFloatyMessage::GetName()
{
    static ECBase::ECString s_name(L"DisplayFloatyMessage");
    return &s_name;
}

// FUNCTION: 0x00655E70 DisplayFloatyMessage::`scalar deleting destructor'

// From src/Scripting/0x00655E90_ScriptCommand_RESOURCETOSTRING.cpp
// FUNCTION: 0x00655E90
int CVirtualMachineCommands::RESOURCETOSTRING(int, int)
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
int CVirtualMachineCommands::GETLOCALINT(int, int)
{
    int objId;
    ECBase::ECString name;

    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject());
            }
        }
    }

    int value = 0;
    if (backend != 0)
    {
        ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalInt(&key);
    }

    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656120_ScriptCommand_SETLOCALINT.cpp
// FUNCTION: 0x00656120
int CVirtualMachineCommands::SETLOCALINT(int, int)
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
            b = GetVariables(go->AsArea());
        }
        else if (go->objectType == 3)
        {
            b = GetVariables(go->AsModule());
        }
        else if (go->AsObject() != 0)
        {
            b = GetVariables(go->AsObject());
        }
        if (b != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b->ForScript_SetLocalInt(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656290_ScriptCommand_GETLOCALFLOAT.cpp
// FUNCTION: 0x00656290
int CVirtualMachineCommands::GETLOCALFLOAT(int, int)
{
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
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject());
            }
        }
    }

    value = 0.0f;
    if (backend != 0)
    {
        ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalFloat(&key);
    }

    if (g_pVirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656420_ScriptCommand_SETLOCALFLOAT.cpp
// FUNCTION: 0x00656420
int CVirtualMachineCommands::SETLOCALFLOAT(int, int)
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
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                return 0;
            }
            backend = GetVariables(obj->AsObject());
        }
        if (backend != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalFloat(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656590_ScriptCommand_GETLOCALSTRING.cpp
// FUNCTION: 0x00656590
int CVirtualMachineCommands::GETLOCALSTRING(int, int)
{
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
            CCArea *area = go->AsArea();
            sb = &area->variableTable;
        }
        else if (go->objectType == 3)
        {
            CCModule *module = go->AsModule();
            sb = &module->variableTable;
        }
        else if (go->AsObject() != 0)
        {
            CCObject *object = go->AsObject();
            sb = &object->scriptVariables;
        }
        else
        {
            sb = 0;
        }
        if (sb != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &args, 1);
            result = sb->ForScript_GetLocalString(&key);
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656750_ScriptCommand_SETLOCALSTRING.cpp
// FUNCTION: 0x00656750
int CVirtualMachineCommands::SETLOCALSTRING(int, int)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() == 0)
                return 0;
            backend = GetVariables(obj->AsObject());
        }
        if (backend != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalString(&key, &value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x006568D0_ScriptCommand_GETLOCALOBJECT.cpp
// FUNCTION: 0x006568D0
int CVirtualMachineCommands::GETLOCALOBJECT(int, int)
{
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
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject());
            }
        }
    }

    value = -1;
    if (backend != 0)
    {
        ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        value = backend->ForScript_GetLocalObject(&key);
    }

    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00656A50_ScriptCommand_SETLOCALOBJECT.cpp
// FUNCTION: 0x00656A50
int CVirtualMachineCommands::SETLOCALOBJECT(int, int)
{
    ECBase::ECString name;
    int id;
    int value;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() == 0)
                backend = 0;
            else
            {
                backend = GetVariables(obj->AsObject());
            }
        }
        if (backend != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalObject(&key, value, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00656BC0_ScriptCommand_GETLOCALLOCATION.cpp
// FUNCTION: 0x00656BC0
int CVirtualMachineCommands::GETLOCALLOCATION(int, int)
{
    ECBase::ECString name;
    CScriptLocation *found = 0;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *table = 0;
        if (obj->objectType == 4)
        {
            table = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            table = GetVariables(obj->AsModule());
        }
        else if (obj->AsObject() != 0)
        {
            table = GetVariables(obj->AsObject());
        }
        if (table != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            found = table->ForScript_GetLocalLocation(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, found) == 0)
        return VMError::StackOverflow;
    if (found != 0)
    {
        delete found;
    }
    return 0;
}

// From src/Scripting/0x00656D60_ScriptCommand_SETLOCALLOCATION.cpp
// FUNCTION: 0x00656D60
int CVirtualMachineCommands::SETLOCALLOCATION(int, int)
{
    ECBase::ECString name;
    int id;
    CScriptLocation *loc;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopString(&name) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &loc) == 0)
    {
        return VMError::StackUnderflow;
    }
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    ScriptVariableTable *self = 0;
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            self = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            self = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                self = GetVariables(obj->AsObject());
            }
        }

        if (self != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            self->ForScript_SetLocalLocation(&key, loc, 0, true);
        }
    }
    delete loc;
    return 0;
}

// From src/Scripting/0x00656EF0_ScriptCommand_GETLOCALPLAYER.cpp
// FUNCTION: 0x00656EF0
int CVirtualMachineCommands::GETLOCALPLAYER(int, int)
{
    int id;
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
            backend = GetVariables(obj->AsArea());
        else if (obj->objectType == 3)
            backend = GetVariables(obj->AsModule());
        else if (obj->AsObject())
            backend = GetVariables(obj->AsObject());
    }
    unsigned int result = 0xffffffff;
    if (backend != 0)
    {
        ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        result = backend->ForScript_GetLocalPlayer(&key);
    }
    // Exe quirk: pushes the player ID value cast to void *, whereas SETLOCALPLAYER pops an
    // int * and dereferences *structure; consistent only because CopyGameDefinedStructure
    // (0x00674AF0) returns source unchanged for type 5 (Player).
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Player, PlayerStructure(result)) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657070_ScriptCommand_SETLOCALPLAYER.cpp
// FUNCTION: 0x00657070
int CVirtualMachineCommands::SETLOCALPLAYER(int, int)
{
    ECBase::ECString name;
    int objectId;
    int *structure;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    // Exe quirk: mixes pointer and value with GETLOCALPLAYER (pops type 5 as int * and
    // dereferences *structure, then deletes it); consistent only because
    // CopyGameDefinedStructure (0x00674AF0) returns source verbatim for type 5 (Player).
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Player, &structure) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(objectId);
    if (go != 0)
    {
        ScriptVariableTable *sb;
        if (go->objectType == 4)
        {
            sb = GetVariables(go->AsArea());
        }
        else if (go->objectType == 3)
        {
            sb = GetVariables(go->AsModule());
        }
        else
        {
            if (go->AsObject() == 0)
                sb = 0;
            else
            {
                sb = GetVariables(go->AsObject());
            }
        }
        if (sb != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            sb->ForScript_SetLocalPlayer(&key, *structure, 0, true);
        }
    }
    delete structure;
    return 0;
}

// From src/Scripting/0x006571F0_ScriptCommand_GETLOCALEVENT.cpp
// FUNCTION: 0x006571F0
int CVirtualMachineCommands::GETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    CScriptEvent *b = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *sb = 0;
        if (obj->objectType == 4)
        {
            sb = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            sb = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                sb = GetVariables(obj->AsObject());
            }
        }
        if (sb != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEvent(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, b) == 0)
        return Scripting::VMError::StackOverflow;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x00657380_ScriptCommand_SETLOCALEVENT.cpp
// FUNCTION: 0x00657380
int CVirtualMachineCommands::SETLOCALEVENT(int, int)
{
    ECBase::ECString name;
    int objId;
    CScriptEvent *st;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &st) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                backend = 0;
            }
            else
            {
                backend = GetVariables(obj->AsObject());
            }
        }
        if (backend != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalEvent(&key, st, 0, true);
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
int CVirtualMachineCommands::GETLOCALCOMMAND(int, int)
{
    int obj;
    ECBase::ECString name;
    ScriptVariableTable *sb = 0;
    Command *b = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    if (go != 0)
    {
        if (go->objectType == 4)
        {
            sb = GetVariables(go->AsArea());
        }
        else if (go->objectType == 3)
        {
            sb = GetVariables(go->AsModule());
        }
        else
        {
            if (go->AsObject() != 0)
            {
                sb = GetVariables(go->AsObject());
            }
        }
        if (sb != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalCommand(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, b) == 0)
        return VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657670_ScriptCommand_GETLOCALEFFECT.cpp
// FUNCTION: 0x00657670
int CVirtualMachineCommands::GETLOCALEFFECT(int, int)
{
    ECBase::ECString name;
    int objId;
    CGameEffect *b = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *sb = 0;
        if (obj->objectType == 4)
        {
            sb = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            sb = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() != 0)
            {
                sb = GetVariables(obj->AsObject());
            }
        }
        if (sb != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            b = sb->ForScript_GetLocalEffect(&key);
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, b) == 0)
        return Scripting::VMError::StackOverflow;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x00657800_ScriptCommand_SETLOCALEFFECT.cpp
// FUNCTION: 0x00657800
int CVirtualMachineCommands::SETLOCALEFFECT(int, int)
{
    ECBase::ECString name;
    int objId;
    CGameEffect *st;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &st) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            if (obj->AsObject() == 0)
            {
                backend = 0;
            }
            else
            {
                backend = GetVariables(obj->AsObject());
            }
        }
        if (backend != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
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
int CVirtualMachineCommands::GETLOCALRESOURCE(int, int)
{
    int id;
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
    else if (obj->objectType == 4)
    {
        sb = GetVariables(obj->AsArea());
    }
    else if (obj->objectType == 3)
    {
        sb = GetVariables(obj->AsModule());
    }
    else if (obj->AsObject() == 0)
    {
        sb = 0;
    }
    else
    {
        sb = GetVariables(obj->AsObject());
    }
    if (sb)
    {
        ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
        result = sb->ForScript_GetLocalResource(&key);
    }
    if (g_pVirtualMachine->StackPushResource(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00657B40_ScriptCommand_SETLOCALRESOURCE.cpp
// FUNCTION: 0x00657B40
int CVirtualMachineCommands::SETLOCALRESOURCE(int, int)
{
    int id;
    ECBase::ECString name;
    CScriptEvent::ResourceName res;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        ScriptVariableTable *backend;
        if (obj->objectType == 4)
        {
            backend = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            backend = GetVariables(obj->AsModule());
        }
        else
        {
            backend = 0;
            if (obj->AsObject() != 0)
            {
                backend = GetVariables(obj->AsObject());
            }
        }
        if (backend != 0)
        {
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalResource(&key, &res, 0, true);
        }
    }
    return 0;
}

// From src/Scripting/0x00657CC0_ScriptCommand_GETSTRINGLENGTH.cpp
// FUNCTION: 0x00657CC0
int CVirtualMachineCommands::GETSTRINGLENGTH(int commandId, int argumentCount)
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
int CVirtualMachineCommands::ISSTRINGEMPTY(int commandId, int argumentCount)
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
int CVirtualMachineCommands::SIGNALEVENT(int, int argc)
{
    int id;
    CScriptEvent *st;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &st) == 0)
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
int CVirtualMachineCommands::DELAYEVENT(int, int argc)
{
    float seconds;
    int objId;
    CScriptEvent *obj;
    if (g_pVirtualMachine->StackPopFloat(&seconds) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &obj) == 0)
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
int CVirtualMachineCommands::EVENT(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptEvent *ev = new CScriptEvent();
    ev->type = value;
    ev->creator = this->selfId;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, ev) == 0)
        return Scripting::VMError::StackOverflow;
    delete ev;
    return 0;
}

// From src/Scripting/0x006581B0_ScriptCommand_ISEVENTVALID.cpp
// FUNCTION: 0x006581B0
int CVirtualMachineCommands::ISEVENTVALID(int, int)
{
    CScriptEvent *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &obj) == 0)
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
int CVirtualMachineCommands::GETCURRENTEVENT(int, int)
{
    CScriptEvent *target = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(selfId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *p = obj->AsObject();
            if (p != 0)
                target = p->currentScriptEvent;
        }
        else if (obj->objectType == 4)
        {
            CCArea *p = obj->AsArea();
            if (p != 0)
                target = p->currentEvent;
        }
        else if (obj->objectType == 3)
        {
            CCModule *p = obj->AsModule();
            if (p != 0)
                target = p->currentEvent;
        }
    }
    return g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, target) != 0
               ? 0
               : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006582A0_ScriptCommand_GETEVENTCREATOR.cpp
// FUNCTION: 0x006582A0
int CVirtualMachineCommands::GETEVENTCREATOR(int, int)
{
    CScriptEvent *obj = 0;
    int id = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &obj) == 0)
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
int CVirtualMachineCommands::SETEVENTCREATOR(int, int)
{
    CScriptEvent *obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        obj->creator = value;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658390_ScriptCommand_GETEVENTTYPE.cpp
// FUNCTION: 0x00658390
int CVirtualMachineCommands::GETEVENTTYPE(int, int)
{
    CScriptEvent *s;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &s) == 0)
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
int CVirtualMachineCommands::SETEVENTTYPE(int, int)
{
    CScriptEvent *obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        obj->type = value;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x00658470_ScriptCommand_GETEVENTLOCATION.cpp
// FUNCTION: 0x00658470
int CVirtualMachineCommands::GETEVENTLOCATION(int, int)
{
    CScriptEvent *arr;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &arr) == 0)
        return VMError::StackUnderflow;
    int idx;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    Vector3f pos;

    GraphicsStructures::Array<Vector3f> *vecs = arr->vectors;
    if (vecs != 0)
    {
        int count = vecs->size;
        if (count > idx)
            pos.simd = arr->GetVector(idx)->simd;
    }
    unsigned int id = arr->creator;
    unsigned int objVal = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        objVal = obj->areaId;
    CScriptLocation *loc = new CScriptLocation();
    loc->position = pos;
    loc->area = objVal;
    loc->orientation = Vector3f();
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, loc) == 0)
        return VMError::StackOverflow;
    if (arr != 0)
        delete arr;
    delete loc;
    return 0;
}

// From src/Scripting/0x006585F0_ScriptCommand_SETEVENTLOCATION.cpp
// FUNCTION: 0x006585F0
int CVirtualMachineCommands::SETEVENTLOCATION(int, int)
{
    CScriptEvent *event;
    CScriptLocation *pos = 0;
    int idx;
    Math::Vector4f vec;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &event) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &pos) == 0)
        return Scripting::VMError::StackUnderflow;
    vec.x = pos->position.x;
    vec.y = pos->position.y;
    vec.z = pos->position.z;
    event->SetVector(idx, &vec);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, event) == 0)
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
int CVirtualMachineCommands::HANDLEEVENT(int, int)
{
    ECBase::ECString name;
    int zero = 0;
    CScriptEvent *ev;
    ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &ev) == zero)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&name) == zero)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString script(name);
    int pos = script.find(L'.', zero);
    script = script.Left(pos);
    CGameObject *obj = g_clientExoApp->GetGameObjectById(selfId);

    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *o = obj->AsObject();
            if (script.size() == zero)
                script = o->eventScriptName;
            o->DeliverEventScript(ev, &script);
            ev = 0;
        }
        else if (obj->objectType == 4)
        {
            CCArea *a = obj->AsArea();
            if (script.size() == zero)
                script = a->eventScriptName;
            a->RunEventScript(ev, &script);
            ev = 0;
        }
        else if (obj->objectType == 3)
        {
            CCModule *m = obj->AsModule();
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
int CVirtualMachineCommands::HANDLEEVENT_STRING(int, int)
{
    CGameObject *o = 0;
    ECBase::ECString s;
    CScriptEvent *ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &ev) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    o = g_clientExoApp->GetGameObjectById(selfId);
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
            CCArea *area = o->AsArea();
            if (s.size() == 0)
                s = area->eventScriptName;
            area->RunEventScript(ev, &s);
            ev = 0;
        }
        else if (o->objectType == 3)
        {
            CCModule *module = o->AsModule();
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

// From src/Scripting/0x00658AA0_ScriptCommand_SETEVENTSCRIPT.cpp
// FUNCTION: 0x00658AA0
int CVirtualMachineCommands::SETEVENTSCRIPT(int, int)
{
    int id;
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString script(resource);
    script = script.Left(script.find(L'.', 0));
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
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
                CCArea *p = obj->AsArea();
                p->eventScriptName = script;
            }
            else if (obj->objectType == 3)
            {
                CCModule *p = obj->AsModule();
                p->eventScriptName = script;
            }
        }
    }
    return 0;
}

// From src/Messaging/0x00658C50_TakeScreenshotMessage_Clone.cpp
// FUNCTION: 0x00658C50
Messages::Message *TakeScreenshotMessage::Clone()
{
    return new TakeScreenshotMessage(*this);
}

// From src/Scripting/0x00658CC0_ScriptCommand_ENABLEEVENT.cpp
// FUNCTION: 0x00658CC0
int CVirtualMachineCommands::ENABLEEVENT(int, int)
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
            CCArea *area = obj->AsArea();
            area->SetEventEnabled(event, enable);
            return 0;
        }
        if (obj->objectType == 3)
        {
            CCModule *m = obj->AsModule();
            m->SetEventEnabled(event, enable);
        }
    }
    return 0;
}

// From src/Scripting/0x00658DB0_ScriptCommand_REGISTEREVENTLISTENER.cpp
// FUNCTION: 0x00658DB0
int CVirtualMachineCommands::REGISTEREVENTLISTENER(int, int)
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
    if (eventType == ScriptConst::EVENT_TYPE_LISTENER)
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
        CCArea *a = obj->AsArea();
        a->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 3)
    {
        CCModule *m = obj->AsModule();
        m->RegisterEventListener(listener, eventType);
    }
    return 0;
}

// From src/Messaging/0x00658EB0_TakeScreenshotMessage_GetName.cpp
// FUNCTION: 0x00658EB0
ECBase::ECString *TakeScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"TakeScreenshotMessage");
    return &s_name;
}

// From src/Scripting/0x00658F20_ScriptCommand_UNREGISTEREVENTLISTENER.cpp
// FUNCTION: 0x00658F20
int CVirtualMachineCommands::UNREGISTEREVENTLISTENER(int, int)
{
    int objectId;
    int listenerId;
    int eventId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&listenerId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&eventId) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            CCObject *o = obj->AsObject();
            o->UnregisterEventListener(listenerId, eventId);
            return 0;
        }
        if (obj->objectType == 4)
        {
            CCArea *ar = obj->AsArea();
            ar->UnregisterEventListener(listenerId, eventId);
            return 0;
        }
        if (obj->objectType == 3)
        {
            CCModule *m = obj->AsModule();
            m->UnregisterEventListener(listenerId, eventId);
        }
    }
    return 0;
}

// FUNCTION: 0x00659010 TakeScreenshotMessage::`scalar deleting destructor'

// From src/Scripting/0x00659030_ScriptCommand_GETEVENTTARGET.cpp
// FUNCTION: 0x00659030
int CVirtualMachineCommands::GETEVENTTARGET(int, int)
{
    CScriptEvent *s;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &s) == 0)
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
int CVirtualMachineCommands::GETEVENTRESOURCE(int, int)
{
    CScriptEvent *ev;
    int idx;
    CScriptEvent::ResourceName s;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &ev) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    s = *ev->GetResource(idx);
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
int CVirtualMachineCommands::SETEVENTRESOURCE(int, int)
{
    CScriptEvent *backend;
    int idx;
    CScriptEvent::ResourceName s;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &backend) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    backend->ForScript_SetEventResource(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Event, backend) == 0)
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
int CVirtualMachineCommands::PLAYOVERLAYANIMATION(int, int)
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
int CVirtualMachineCommands::ISOBJECTVALID(int, int)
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
int CVirtualMachineCommands::GETOBJECTTYPE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int t = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        unsigned char ty = obj->objectType;
        t = 1 << (ty - 1);
    }
    if (g_pVirtualMachine->StackPushInteger(t) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x006594E0
int CVirtualMachineCommands::GETRESREF(int, int)
{
    ECBase::ECString result;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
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
                result = obj->AsArea()->GetResRef().GetBuffer();
            }
            else if (obj->objectType == 3)
            {
                result = obj->AsModule()->GetResRef().GetBuffer();
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006596A0_ScriptCommand_GETTAG.cpp
// FUNCTION: 0x006596A0
int CVirtualMachineCommands::GETTAG(int, int)
{
    int id;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            s = obj->AsObject()->tagText;
        }
        else if (obj->objectType == 4)
        {
            s = obj->AsArea()->tag;
        }
        else if (obj->objectType == 3)
        {
            s = obj->AsModule()->tag;
        }
        else if (obj->objectType == 0x11)
        {
            MapLocation *h = obj->AsMapLocation();
            s = *h->tag.Get();
        }
    }
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006597E0_ScriptCommand_GETOBJECTBYTAG.cpp
// FUNCTION: 0x006597E0
int CVirtualMachineCommands::GETOBJECTBYTAG(int, int)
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

// From src/Scripting/0x006598D0_ScriptCommand_CREATEPOOL.cpp
// FUNCTION: 0x006598D0
int CVirtualMachineCommands::CREATEPOOL(int, int)
{
    ECBase::ECString resource;
    bool created = false;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return Scripting::VMError::StackUnderflow;
    int size = 0;
    if (g_pVirtualMachine->StackPopInteger(&size) == 0)
        return Scripting::VMError::StackUnderflow;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        created = area->CreatePool(resource, size);
    }
    if (g_pVirtualMachine->StackPushInteger(created) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006599E0_ScriptCommand_DESTROYOBJECT.cpp
// FUNCTION: 0x006599E0
int CVirtualMachineCommands::DESTROYOBJECT(int, int)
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
int CVirtualMachineCommands::ISDESTROYABLE(int, int)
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
int CVirtualMachineCommands::SETDESTROYABLE(int, int)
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
int CVirtualMachineCommands::ISPLOT(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned char b = 0;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        b = o->plot;
    return g_pVirtualMachine->StackPushInteger(b) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00659B70_ScriptCommand_SETPLOT.cpp
// FUNCTION: 0x00659B70
int CVirtualMachineCommands::SETPLOT(int, int)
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
int CVirtualMachineCommands::ISIMMORTAL(int, int)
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
int CVirtualMachineCommands::SETIMMORTAL(int, int)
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
int CVirtualMachineCommands::ISCONJURING(int, int)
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
int CVirtualMachineCommands::SetAttackOrAimLoopDuration(int a, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    float fv = 65505.0f;
    if (g_pVirtualMachine->StackPopFloat(&fv) == 0)
        return Scripting::VMError::StackUnderflow;
    const int v = SecondsToMilliseconds(fv);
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
int CVirtualMachineCommands::GETAILEVEL(int, int)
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
int CVirtualMachineCommands::SETAILEVEL(int, int)
{
    int objId;
    int level;
    CCObject *obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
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
int CVirtualMachineCommands::UPDATETHREATTABLE(int, int)
{
    int creatureId = -1;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    int enemyId = -1;
    if (g_pVirtualMachine->StackPopObject(&enemyId) == 0)
        return Scripting::VMError::StackUnderflow;
    float threatChange = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&threatChange) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        creature->combatData->threatTable.ForScript_UpdateThreatTable(enemyId, threatChange);
    }
    return 0;
}

// From src/Scripting/0x00659F80_ScriptCommand_CLEARENEMYTHREAT.cpp
// FUNCTION: 0x00659F80
int CVirtualMachineCommands::CLEARENEMYTHREAT(int, int)
{
    int creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    int enemyId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&enemyId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
        creature->combatData->threatTable.ForScript_ClearEnemyThreat(enemyId);
    return 0;
}

// From src/Scripting/0x0065A000_ScriptCommand_GETTHREATENEMY.cpp
// FUNCTION: 0x0065A000
int CVirtualMachineCommands::GETTHREATENEMY(int, int)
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
        value = o->threatTable.ForScript_GetThreatEnemy(idx);
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A0A0_ScriptCommand_GETTHREATVALUEBYINDEX.cpp
// FUNCTION: 0x0065A0A0
int CVirtualMachineCommands::GETTHREATVALUEBYINDEX(int, int)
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
        result = t->threatTable.ForScript_GetThreatValueByIndex(idx);
    }
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A140_ScriptCommand_GETTHREATVALUEBYOBJECTID.cpp
// FUNCTION: 0x0065A140
int CVirtualMachineCommands::GETTHREATVALUEBYOBJECTID(int, int)
{
    int creatureId;
    int enemyId;
    float threat;
    creatureId = -1;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    enemyId = -1;
    if (g_pVirtualMachine->StackPopObject(&enemyId) == 0)
        return Scripting::VMError::StackUnderflow;
    threat = 0.0f;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        CCCombatData *combat = creature->combatData;
        threat = combat->threatTable.ForScript_GetThreatValueByObjectID(enemyId);
    }
    int ok = g_pVirtualMachine->StackPushFloat(threat);
    return ok != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A1E0_ScriptCommand_GETHEALTH.cpp
// FUNCTION: 0x0065A1E0
int CVirtualMachineCommands::GETHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int health = -1;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        health = obj->GetHealth();
    return g_pVirtualMachine->StackPushInteger(health) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A250_ScriptCommand_SETHEALTH.cpp
// FUNCTION: 0x0065A250
int CVirtualMachineCommands::SETHEALTH(int, int)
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
        obj->SetCurrentHealth(static_cast<short>(health), true);
    }
    return 0;
}

// From src/Scripting/0x0065A2C0_ScriptCommand_GETMAXHEALTH.cpp
// FUNCTION: 0x0065A2C0
int CVirtualMachineCommands::GETMAXHEALTH(int, int)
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
int CVirtualMachineCommands::SETMAXHEALTH(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *target = g_clientExoApp->GetObjectById(obj);
    if (target != 0)
    {
        target->SetMaxHealth(static_cast<short>(value));
    }
    return 0;
}

// From src/Scripting/0x0065A3A0_ScriptCommand_ISDEAD.cpp
// FUNCTION: 0x0065A3A0
int CVirtualMachineCommands::ISDEAD(int, int)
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
int CVirtualMachineCommands::GETCREATUREGENDER(int, int)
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
int CVirtualMachineCommands::SETCREATUREGENDER(int, int)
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
    app->SetGender(gender);
    creature->SetAppearance(app, 0, 0, 0);
    creature->SetGender(gender);
    return 0;
}

// From src/Scripting/0x0065A590_ScriptCommand_GETCREATURERACIALTYPE.cpp
// FUNCTION: 0x0065A590
int CVirtualMachineCommands::GETCREATURERACIALTYPE(int, int)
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
int CVirtualMachineCommands::SETCREATURERACIALTYPE(int, int)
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
int CVirtualMachineCommands::ISABILITYAVAILABLE(int, int)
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
int CVirtualMachineCommands::SETTRAPDETECTED(int, int)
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
int CVirtualMachineCommands::TRIGGERPERCEPTION(int, int)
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
            CRoom *room = static_cast<CRoom *>(area->GetRoomById(creature->roomId));
            if (room != 0)
                result = creature->TriggerPerception(id2, active, area, room, creature->position);
        }
    }
    result = g_pVirtualMachine->StackPushInteger(result);
    return result != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065A870_ScriptCommand_CLEARPERCEPTIONLIST.cpp
// FUNCTION: 0x0065A870
int CVirtualMachineCommands::CLEARPERCEPTIONLIST(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        creature->ForScript_ClearPerceptionList();
    return 0;
}

// From src/Scripting/0x0065A8B0_ScriptCommand_OPENSTORE.cpp
// FUNCTION: 0x0065A8B0
int CVirtualMachineCommands::OPENSTORE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetObjectById(id);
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
int CVirtualMachineCommands::STOREGETMONEY_STORESETMONEY(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int money = -1;
    CGameObject *o = g_clientExoApp->GetObjectById(obj);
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
int CVirtualMachineCommands::STOREGETMAXBUYPRICE(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = -1;
    CGameObject *obj = g_clientExoApp->GetObjectById(id);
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
int CVirtualMachineCommands::STORESETMAXBUYPRICE(int, int)
{
    int value;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetObjectById(objId);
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
int CVirtualMachineCommands::STORESETMARKUP(int, int)
{
    int obj;
    int val;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    val = 100;
    if (g_pVirtualMachine->StackPopInteger(&val) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *o = g_clientExoApp->GetObjectById(obj);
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
int CVirtualMachineCommands::STOREGETMARKUP_STOREGETMARKDOWN(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int value = 100;
    CGameObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        Store *s = obj->AsStore();
        if (s != 0)
            value = s->maxBuyPrice;
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065ABC0_ScriptCommand_STORESETMARKDOWN.cpp
// FUNCTION: 0x0065ABC0
int CVirtualMachineCommands::STORESETMARKDOWN(int, int)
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

// FUNCTION: 0x0065AC40
int CVirtualMachineCmdImplementer::OPENITEMUPGRADEGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ItemUpgrade"), g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x0065ACE0_ScriptCommand_LOCATION.cpp
// FUNCTION: 0x0065ACE0
int CVirtualMachineCommands::LOCATION(int, int)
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
    p->position.simd = pos.v;
    Vector3::FromAngle(&dir, angle);
    dir.y = dir.y * -1.0;
    p->orientation.simd = dir.v;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// From src/Scripting/0x0065AE20_ScriptCommand_ISLOCATIONVALID.cpp
// FUNCTION: 0x0065AE20
int CVirtualMachineCommands::ISLOCATIONVALID(int, int)
{
    CScriptLocation *local = 0;
    unsigned result = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &local) == 0)
        return Scripting::VMError::StackUnderflow;
    if (local != 0)
    {
        unsigned areaId = local->area;
        result = 1;
        if (g_clientExoApp->GetAreaById(areaId) == 0)
            result = 0;
        Math::Vector4f a;
        a.v = Math::Vector4f(local->position.x, local->position.y, local->position.z).v;
        {
            Math::Vector4f b;
            b.v = Math::Vector4f(local->orientation.x, local->orientation.y, local->orientation.z).v;
            float zero = 0.0f;
            if ((a.x == zero && a.y == zero && a.z == zero) && Vector3::Magnitude(b) == 0.0f)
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

// From src/Scripting/0x0065AF40_ScriptCommand_ISLOCATIONSAFE.cpp
// FUNCTION: 0x0065AF40
int CVirtualMachineCommands::ISLOCATIONSAFE(int, int)
{
    CScriptLocation *p = 0;
    int value = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &p) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned areaId = p->area;
    CCArea *area = g_clientExoApp->GetAreaById(areaId);
    if (area != 0)
    {
        Math::Vector4f pos;
        MovementParameters params;
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        MovementPath path(world, &params);
        path.SetRadius(0.5f, -1);
        pos.x = p->position.x;
        pos.y = p->position.y;
        pos.z = p->position.z;
        value = area->IsLocationSafe(&pos, &path, false);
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
int CVirtualMachineCommands::GETSAFELOCATION(int, int)
{
    CScriptLocation *obj = 0;
    Math::Vector4f out, pos;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &obj) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned areaId = obj->area;
    CClientExoApp *app = g_clientExoApp;
    CCArea *area = app->GetAreaById(areaId);
    if (area != 0)
    {
        MovementParameters params;
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        MovementPath path(world, &params);
        path.SetRadius(0.5f, -1);
        pos.x = obj->position.x;
        pos.y = obj->position.y;
        pos.z = obj->position.z;
        if (area->GetSafeLocation(&pos, 20.0f, &path, 1, &out, true, 0, 0.0f) == 0)
            obj->position.simd = out.v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, obj) == 0)
        return Scripting::VMError::StackOverflow;
    if (obj)
        delete obj;
    return 0;
}

// From src/Scripting/0x0065B2A0_ScriptCommand_GETLOCATION.cpp
// FUNCTION: 0x0065B2A0
int CVirtualMachineCommands::GETLOCATION(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptLocation *loc = new CScriptLocation();
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        loc->area = obj->areaId;
        loc->position.simd = obj->position.v;
        loc->orientation.simd = obj->orientation.v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, loc) == 0)
        return Scripting::VMError::StackOverflow;
    if (loc != 0)
    {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x0065B3B0_ScriptCommand_SETLOCATION.cpp
// FUNCTION: 0x0065B3B0
int CVirtualMachineCommands::SETLOCATION(int, int)
{
    int objId;
    CScriptLocation *p = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &p) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        Math::Vector4f v;
        if (obj->areaId != p->area)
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
        obj->SetOrientation(&v);
    }
    if (p != 0)
    {
        delete p;
    }
    return 0;
}

// From src/Scripting/0x0065B4D0_ScriptCommand_GETPOSITIONFROMLOCATION.cpp
// FUNCTION: 0x0065B4D0
int CVirtualMachineCommands::GETPOSITIONFROMLOCATION(int, int)
{
    CScriptLocation *raw = 0;
    Math::Vector4f out;
    Math::Vector4f tmp;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &raw) == 0)
        return Scripting::VMError::StackUnderflow;
    tmp.x = raw->position.x;
    tmp.y = raw->position.y;
    tmp.z = raw->position.z;
    out.v = tmp.v;
    if (g_pVirtualMachine->StackPushVector(&out.x) == 0)
        return Scripting::VMError::StackOverflow;
    if (raw != 0)
    {
        delete raw;
    }
    return 0;
}

// From src/Scripting/0x0065B580_ScriptCommand_SETLOCATIONPOSITION.cpp
// FUNCTION: 0x0065B580
int CVirtualMachineCommands::SETLOCATIONPOSITION(int, int)
{
    Math::Vector4f v;
    CScriptLocation *raw = 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &raw) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return Scripting::VMError::StackUnderflow;
    raw->position.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, raw) == 0)
        return Scripting::VMError::StackOverflow;
    if (raw != 0)
    {
        delete raw;
    }
    return 0;
}

// From src/Scripting/0x0065B630_ScriptCommand_GETFACINGFROMLOCATION.cpp
// FUNCTION: 0x0065B630
int CVirtualMachineCommands::GETFACINGFROMLOCATION(int, int)
{
    CScriptLocation *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &obj) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f tmp;
    tmp.x = obj->orientation.x;
    tmp.y = obj->orientation.y;
    tmp.z = obj->orientation.z;
    Math::Vector4f n;
    Vector3::Normalized(&n, &tmp);
    n.y = n.y * -1.0;
    float angle = Vector3::ToAngle(n);
    if (g_pVirtualMachine->StackPushFloat(angle) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
    {
        delete obj;
    }
    return 0;
}

// From src/Scripting/0x0065B6F0_ScriptCommand_SETLOCATIONFACING.cpp
// FUNCTION: 0x0065B6F0
int CVirtualMachineCommands::SETLOCATIONFACING(int, int)
{
    CScriptLocation *obj = 0;
    float angle;
    Math::Vector4f v;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return VMError::StackUnderflow;
    Vector3::FromAngle(&v, angle);
    v.y = v.y * -1.0;
    obj->orientation.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// From src/Scripting/0x0065B7B0_ScriptCommand_GETORIENTATIONFROMLOCATION.cpp
// FUNCTION: 0x0065B7B0
int CVirtualMachineCommands::GETORIENTATIONFROMLOCATION(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    CScriptLocation *p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &p) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f t;
    t.x = p->orientation.x;
    t.y = p->orientation.y;
    t.z = p->orientation.z;
    v.v = t.v;
    if (g_pVirtualMachine->StackPushVector(&v.x) == 0)
        return Scripting::VMError::StackOverflow;
    if (p)
        delete p;
    return 0;
}

// From src/Scripting/0x0065B860_ScriptCommand_SETLOCATIONORIENTATION.cpp
// FUNCTION: 0x0065B860
int CVirtualMachineCommands::SETLOCATIONORIENTATION(int, int)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    CScriptLocation *obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f n;
    v.v = Vector3::Normalized(&n, &v)->v;
    obj->orientation.simd = v.v;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, obj) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
    {
        delete obj;
    }
    return 0;
}

// From src/Scripting/0x0065B920_ScriptCommand_GETGROUPHOSTILITY.cpp
// FUNCTION: 0x0065B920
int CVirtualMachineCommands::GETGROUPHOSTILITY(int, int)
{
    int value = 0;
    int groupB;
    int groupA;
    if (g_pVirtualMachine->StackPopInteger(&groupA) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&groupB) == 0)
        return Scripting::VMError::StackUnderflow;
    GroupHostility *gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_GetGroupHostility(groupA, groupB);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065B9A0_ScriptCommand_SETGROUPHOSTILITY.cpp
// FUNCTION: 0x0065B9A0
int CVirtualMachineCommands::SETGROUPHOSTILITY(int, int)
{
    int groupA;
    int groupB;
    int hostile;
    if (g_pVirtualMachine->StackPopInteger(&groupA) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&groupB) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&hostile) == 0)
        return Scripting::VMError::StackUnderflow;
    GroupHostility *hostility = g_clientExoApp->groupHostility;
    if (hostility != 0)
        hostility->ForScript_SetGroupHostility(groupA, groupB, hostile);
    return 0;
}

// From src/Scripting/0x0065BA20_ScriptCommand_ISHOSTILE.cpp
// FUNCTION: 0x0065BA20
int CVirtualMachineCommands::ISHOSTILE(int, int)
{
    int sourceId;
    int targetId;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&sourceId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
        return Scripting::VMError::StackUnderflow;
    GroupHostility *gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_IsObjectHostile(sourceId, targetId);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BAA0_ScriptCommand_GETGROUPID.cpp
// FUNCTION: 0x0065BAA0
int CVirtualMachineCommands::GETGROUPID(int, int)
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
int CVirtualMachineCommands::SETGROUPID(int, int)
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
int CVirtualMachineCommands::SETREACTIONOVERRIDE(int, int)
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
int CVirtualMachineCommands::RESETREACTION(int, int)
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
int CVirtualMachineCommands::SETTEAMID(int, int)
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
int CVirtualMachineCommands::GETTEAMID(int, int)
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
int CVirtualMachineCommands::SOUNDOBJECTPLAY(int, int)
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
int CVirtualMachineCommands::SOUNDOBJECTSTOP(int, int)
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
int CVirtualMachineCommands::CLEARALLCOMMANDS(int, int)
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
int CVirtualMachineCommands::GETPREVIOUSCOMMAND(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    Command *prev = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        prev = obj->GetPreviousCommand();
    int r = g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, prev);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BEF0_ScriptCommand_GETCURRENTCOMMAND.cpp
// FUNCTION: 0x0065BEF0
int CVirtualMachineCommands::GETCURRENTCOMMAND(int, int)
{
    int obj;
    Command *esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        esi = o->GetCurrentCommand();
    return g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, esi) != 0
               ? 0
               : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065BF50_ScriptCommand_CLEARCURRENTCOMMAND.cpp
// FUNCTION: 0x0065BF50
int CVirtualMachineCommands::CLEARCURRENTCOMMAND(int, int)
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
int CVirtualMachineCommands::GETCOMMANDBYINDEX(int, int)
{
    int objId;
    Command *command = 0;
    int index = 0;
    CCObject *obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    obj = g_clientExoApp->GetObjectById(objId);
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    if (obj != 0)
        command = obj->GetCommandByIndex(index);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065C040_ScriptCommand_REMOVECOMMANDBYINDEX.cpp
// Exe quirk: returns StackOverflow (-638) instead of StackUnderflow (-639)
// when popping the command index fails.
// FUNCTION: 0x0065C040
int CVirtualMachineCommands::REMOVECOMMANDBYINDEX(int, int)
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
        obj->ForScript_RemoveCommandByIndex(index);
    return 0;
}

// From src/Scripting/0x0065C0B0_ScriptCommand_SETCOMMANDRESULT.cpp
// FUNCTION: 0x0065C0B0
int CVirtualMachineCommands::SETCOMMANDRESULT(int, int)
{
    int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->commandResult = value;
    return 0;
}

// From src/Scripting/0x0065C110_ScriptCommand_INTERACTWITHOBJECT.cpp
// FUNCTION: 0x0065C110
int CVirtualMachineCommands::INTERACTWITHOBJECT(int, int)
{
    int creatureId;
    int targetId;
    int i1;
    int i2;
    int i3;
    int i4;
    int i5;
    CCCreature *creature;

    creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    targetId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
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
    creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        creature->ForScript_InteractWithObject(targetId, 1, i1, i2, i3, i4 != 0, i5 != 0);
        creature = g_clientExoApp->GetCreatureById(targetId);
        if (creature != 0)
            creature->ForScript_InteractWithObject(creatureId, 0, i1, i2, i3, i4 != 0, i5 != 0);
    }
    return 0;
}

// From src/Scripting/0x0065C270_ScriptCommand_GetEffectProperty.cpp
// FUNCTION: 0x0065C270
int CVirtualMachineCommands::GetEffectProperty(int prop, int)
{
    CGameEffect *obj;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &obj) == 0)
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
int CVirtualMachineCommands::SetEffectProperty(int prop, int)
{
    CGameEffect *eff;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &eff) == 0)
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
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, eff) == 0)
        return Scripting::VMError::StackOverflow;
    if (eff != 0)
        delete eff;
    return 0;
}

// From src/Scripting/0x0065C460_ScriptCommand_EFFECT.cpp
// FUNCTION: 0x0065C460
int CVirtualMachineCommands::EFFECT(int, int)
{
    int type = 0;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameEffect *effect = new CGameEffect(type);
    CGameObject *obj;
    CGameObjectArray *arr = g_clientExoApp->objectArray;
    bool ok = arr->GetGameObject(selfId, &obj);
    if (ok == DAT_00B59409 && obj != 0) // DAT_00B59409 = 0 (success)
        CGameEffect::SetCreatorFromObjectId(effect, selfId);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect) == 0)
        return Scripting::VMError::StackOverflow;
    if (effect != 0)
        delete effect;
    return 0;
}

static inline Vector3f GetPosition(const CScriptLocation &location)
{
    return location.position;
}

// From src/Scripting/0x0065C580_ScriptCommand_SETINDIVIDUALIMPACTAOEEVENT.cpp
// FUNCTION: 0x0065C580
int CVirtualMachineCommands::SETINDIVIDUALIMPACTAOEEVENT(int, int argc)
{
    CScriptLocation *location;
    int delay = 0;
    int impact;
    int target;
    int source;
    if (g_pVirtualMachine->StackPopObject(&source) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&target) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&impact) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &location) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc >= 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&delay) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x42a;
    ev->creator = selfId;
    ev->SetInteger(0, impact);
    ev->SetObject(1, target);
    ev->SetObject(0, source);
    if (location != 0)
    {
        ev->SetObject(2, location->area);
        ev->SetFloat(2, GetPosition(*location).z);
        ev->SetFloat(1, GetPosition(*location).y);
        ev->SetFloat(0, GetPosition(*location).x);
    }
    ev->SetString(0, &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name);
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai != 0)
    {
        int t = selfId;
        ai->AddEventDeltaTime(0, rand() % 0x96 + delay, t, t, 0x1d, ev);
    }
    return 0;
}

// FUNCTION: 0x0065C760
void CVirtualMachineCommands::Prepare(CGameEffect *self, int type, float f, unsigned int creatorId, int ability)
{
    if (type > ScriptConst::EFFECT_DURATION_TYPE_INVALID &&
        (type <= 4 || type == ScriptConst::EFFECT_DURATION_TYPE_DEATH))
        self->durationType = static_cast<unsigned char>(type);
    else
        self->durationType = ScriptConst::EFFECT_DURATION_TYPE_PERMANENT;
    if (type == ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY)
    {
        const int r = SecondsToMilliseconds(f);
        if (r == 0)
            IsLogSuppressed();
        self->duration = r;
    }
    CGameEffect::SetCreatorFromObjectId(self, creatorId);
    self->abilityId = ability;
}

// From src/World/0x0065C7D0_IsObjectInArea.cpp
// FUNCTION: 0x0065C7D0
bool CVirtualMachineCommands::IsObjectInArea(unsigned int objectId, CCArea *area)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    bool result = false;
    if (obj != 0)
    {
        CCObject *comp = obj->AsObject();
        if (comp != 0)
            result = comp->GetArea() == area;
        else
            result = obj->AsArea() == area;
    }
    return result;
}

// FUNCTION: 0x0065C830
int CVirtualMachineCommands::APPLYEFFECTATLOCATION(int, int argumentCount)
{
    int durationType;
    CGameEffect *rawEffect;
    CScriptLocation *rawLocation;
    float duration;
    int creatorId = -1;
    int ability = 0;

    if (!g_pVirtualMachine->StackPopInteger(&durationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &rawEffect) ||
        !g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &rawLocation) ||
        !g_pVirtualMachine->StackPopFloat(&duration) || !g_pVirtualMachine->StackPopObject(&creatorId) ||
        (argumentCount >= 6 && !g_pVirtualMachine->StackPopInteger(&ability)))
    {
        return Scripting::VMError::StackUnderflow;
    }

    if (!rawEffect)
        return 0;

    CCArea *area = 0;
    if (rawLocation)
    {
        int areaId = rawLocation->area;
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
        Prepare(rawEffect, durationType, duration, creatorId, ability);
        Math::Vector4f vector;
        vector.x = rawLocation->position.x;
        vector.y = rawLocation->position.y;
        vector.z = rawLocation->position.z;
        rawEffect->SetVector(0, &vector);
        vector.x = rawLocation->orientation.x;
        vector.y = rawLocation->orientation.y;
        vector.z = rawLocation->orientation.z;
        rawEffect->SetVector(1, &vector);
        area->AddEffect(rawEffect);
    }
    else if (rawEffect)
    {
        delete rawEffect;
        rawEffect = 0;
    }
    if (rawLocation)
        delete rawLocation;
    return 0;
}

// From src/Scripting/0x0065CA20_ScriptCommand_APPLYEFFECTONOBJECT.cpp
// FUNCTION: 0x0065CA20
int CVirtualMachineCommands::APPLYEFFECTONOBJECT(int, int argumentCount)
{
    int durationType;
    CGameEffect *effect;
    int targetId;
    float duration;
    int creatorId = 0xFFFFFFFF;
    int ability = 0;

    if (!g_pVirtualMachine->StackPopInteger(&durationType) ||
        !g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effect) ||
        !g_pVirtualMachine->StackPopObject(&targetId) || !g_pVirtualMachine->StackPopFloat(&duration) ||
        !g_pVirtualMachine->StackPopObject(&creatorId) ||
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
int CVirtualMachineCommands::GETITEMPOSSESSEDBY(int, int)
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
        ItemPossessor *p = g_clientExoApp->GetItemPossessorById(id);
        if (p != 0)
        {
            CCItem *r = p->FindItemByTag(&s);
            if (r != 0)
            {
                result = r->CGameObject_data.Get();
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065CCC0_ScriptCommand_SWITCHWEAPONSET.cpp
// FUNCTION: 0x0065CCC0
int CVirtualMachineCommands::SWITCHWEAPONSET(int, int)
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
int CVirtualMachineCommands::GETACTIVEWEAPONSET(int, int)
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
int CVirtualMachineCommands::EquipOrUnequipItem(int commandId, int)
{
    int weaponSet;
    int slot;
    int creatureId;
    int itemId;
    unsigned int success = 0;
    slot = 0;
    weaponSet = -1;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (commandId == COMMAND_EQUIPITEM)
    {
        if (!PopEquipSlotAndWeaponSet(&slot, &weaponSet))
            return Scripting::VMError::StackUnderflow;
    }
    CCCreature *self = g_clientExoApp->GetCreatureById(creatureId);
    if (self != 0)
    {
        CCItem *item = g_clientExoApp->GetItemById(itemId);
        if (item != 0)
        {
            if (commandId == COMMAND_EQUIPITEM)
            {
                success = self->Equip(item, slot, weaponSet);
            }
            else
            {
                success = self->Unequip(item).success;
            }
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(success);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065CEB0_ScriptCommand_PLAYSOUND.cpp
// FUNCTION: 0x0065CEB0
int CVirtualMachineCommands::PLAYSOUND(int, int)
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
        (SoundManager::Get())->PlayOneShot(&name, &pos, false, 0);
    }
    return 0;
}

// From src/Scripting/0x0065CFD0_ScriptCommand_PlayOrStopMusic.cpp
// FUNCTION: 0x0065CFD0
int CVirtualMachineCommands::PlayOrStopMusic(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    SoundManager::Get();
    return 0;
}

// From src/Scripting/0x0065D070_ScriptCommand_MUSIC_SETINTENSITY.cpp
// FUNCTION: 0x0065D070
int CVirtualMachineCommands::MUSIC_SETINTENSITY(int, int)
{
    int state;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return Scripting::VMError::StackUnderflow;
    SoundManager *sm = SoundManager::Get();
    MusicController *mc = sm->music;
    if (mc != 0)
        mc->SetIntensity(state, 0.0f);
    return 0;
}

// From src/Scripting/0x0065D0C0_ScriptCommand_ACTIVATE_SOUND_BY_TAG.cpp
// FUNCTION: 0x0065D0C0
int CVirtualMachineCommands::ACTIVATE_SOUND_BY_TAG(int, int)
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
int CVirtualMachineCommands::SET_MUSIC_VOLUME_STATE_BY_TAG(int, int)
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
int CVirtualMachineCommands::GETEFFECTVALID(int, int)
{
    CGameEffect *p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &p) == 0)
        return VMError::StackUnderflow;
    int r = 1;
    if (p == 0 || p->effectType == 0 || p->invalid == 1)
        r = 0;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return VMError::StackOverflow;
    if (p != 0)
        delete p;
    return 0;
}

// From src/Scripting/0x0065D300_ScriptCommand_EFFECTVISUALEFFECT.cpp
// FUNCTION: 0x0065D300
int CVirtualMachineCommands::EFFECTVISUALEFFECT(int, int)
{
    int durationType;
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
    if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameEffect *e = new CGameEffect(4);
    if (e != 0)
    {
        e->durationType = static_cast<unsigned char>(durationType);
        e->SetInteger(0, value);
        e->duration = static_cast<unsigned int>(f * 1000.0);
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
int CVirtualMachineCommands::ADDITEMVFX(int, int)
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
        effect->durationType = ScriptConst::EFFECT_DURATION_TYPE_PERMANENT;
        effect->SetInteger(0, duration);
        CGameEffect::SetCreatorFromObjectId(effect, objectId);
        CCObject *obj = g_clientExoApp->GetObjectById(objectId);
        if (obj != 0)
        {
            CCItem *item = obj->AsItem();
            if (item != 0)
            {
                if (item->wearerId != -1)
                {
                    obj->AddEffect(effect);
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
int CVirtualMachineCommands::GETCREATUREGORELEVEL(int, int)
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
int CVirtualMachineCommands::SETCREATUREGORELEVEL(int, int)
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
int CVirtualMachineCommands::GETAPPEARANCETYPE(int, int)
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
int CVirtualMachineCommands::GETITEMHERALDRY(int, int)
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
int CVirtualMachineCommands::SETITEMHERALDRY(int, int)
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
    item->heraldry = value;
    unsigned int cid = item->ownerId;
    CClientExoApp *app = g_clientExoApp;
    CCCreature *creature = app->GetCreatureById(cid);
    if (creature == 0 || creature->appearance == 0)
        return 0;
    unsigned int slot = CAppearance::SlotOfInventorySlot(Items::MaskToSlot(item->GetEquippableSlots()));
    creature->appearance->SetSlotHeraldry(slot, value);
    creature->SetAppearance(creature->appearance, 0, 1, 0);
    return 0;
}

// From src/Scripting/0x0065D8A0_ScriptCommand_LOADITEMSFROMTEMPLATE.cpp
// FUNCTION: 0x0065D8A0
int CVirtualMachineCommands::LOADITEMSFROMTEMPLATE(int, int)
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
int CVirtualMachineCommands::BEGINCONVERSATION(int, int argc)
{
    int targetId;
    int speakerId;
    speakerId = -1;
    targetId = -1;
    int value = 0;
    ECBase::ECString resource;
    if (argc > 0)
    {
        if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
            return Scripting::VMError::StackUnderflow;
        if (g_pVirtualMachine->StackPopObject(&speakerId) == 0)
            return Scripting::VMError::StackUnderflow;
        if (g_pVirtualMachine->StackPopResource(&resource) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    ECBase::ECString name(resource);
    name = name.Left(name.find(0x2e, 0));
    if (targetId == speakerId)
        targetId = g_clientExoApp->GetControlledCreatureId();
    CCObject *obj = g_clientExoApp->GetObjectById(speakerId);
    if (obj != 0)
    {
        if (obj->IsActive())
        {
            if (obj->ForScript_IsDead() == 0)
                value = obj->BeginConversation(targetId, &name);
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065DB60_ScriptCommand_HASCONVERSATION.cpp
// FUNCTION: 0x0065DB60
int CVirtualMachineCommands::HASCONVERSATION(int, int)
{
    int result = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *go = g_clientExoApp->GetObjectById(obj);
    if (go != 0)
    {
        result = (go->resRef.IsNotEmpty() != 0);
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DBD0_ScriptCommand_GETCONVERSATIONENTRYPARAMETER.cpp
// FUNCTION: 0x0065DBD0
int CVirtualMachineCommands::GETCONVERSATIONENTRYPARAMETER(int, int)
{
    int v = g_clientExoApp->conversationParameter;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DC00_ScriptCommand_DIALOGISAMBIENT.cpp
// FUNCTION: 0x0065DC00
int CVirtualMachineCommands::DIALOGISAMBIENT(int, int)
{
    unsigned char b = g_clientExoApp->conversationAmbient;
    int r = g_pVirtualMachine->StackPushInteger(b != 0);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065DC30_ScriptCommand_BEGINSLIDESHOW.cpp
// FUNCTION: 0x0065DC30
int CVirtualMachineCommands::BEGINSLIDESHOW(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name(s);
    name = (&name)->Left(name.find(0x2e, 0));
    GameModeData *dlg = GameModeDialogData::Create(0xffffffff, 0xffffffff, &name, 1);
    if (dlg != 0)
        g_clientExoApp->gameModeController->SetGameMode(ScriptConst::GM_DIALOG, 1, dlg);
    return 0;
}

// From src/Scripting/0x0065DD60_ScriptCommand_SETCOMBATSTATE.cpp
// FUNCTION: 0x0065DD60
int CVirtualMachineCommands::SETCOMBATSTATE(int, int)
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
int CVirtualMachineCommands::GETCOMBATSTATE(int, int)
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
int CVirtualMachineCommands::SETATTACKRESULT(int, int)
{
    int creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    int resultMain = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultMain) == 0)
        return VMError::StackUnderflow;
    CGameEffect *effectMain = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effectMain) == 0)
        return VMError::StackUnderflow;
    int resultOff = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultOff) == 0)
        return VMError::StackUnderflow;
    CGameEffect *effectOff = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effectOff) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        Command *cmd = creature->GetCurrentCommand();
        if (cmd != 0)
        {
            CDataArrays *data = cmd->data;
            const int obj = data->GetObject(0);
            if (obj != -1)
            {
                AttackRecord *rec = creature->GetMainHandAttackRecord();
                rec->targetId = obj;
                rec->result = resultMain;
                if (resultMain != 3 && effectMain != 0 && effectMain->effectType != 0)
                {
                    int id = effectMain->id;
                    rec->effectId = id;
                    CGameEffect *e = new CGameEffect(*effectMain);
                    creature->combatData->StoreImpactEffect(e);
                }
                rec = creature->GetOffHandAttackRecord();
                rec->targetId = obj;
                rec->result = resultOff;
                if (resultOff != 3 && effectOff != 0 && effectOff->effectType != 0)
                {
                    int id = effectOff->id;
                    rec->effectId = id;
                    CGameEffect *e = new CGameEffect(*effectOff);
                    creature->combatData->StoreImpactEffect(e);
                }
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
int CVirtualMachineCommands::SETABILITYRESULT(int, int argc)
{
    int creatureId = -1;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    int result = -1;
    if (g_pVirtualMachine->StackPopInteger(&result) == 0)
        return VMError::StackUnderflow;
    int targetHook = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&targetHook) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature == 0)
        return 1;
    Command *cmd = creature->GetCurrentCommand();
    if (cmd == 0)
        return 1;
    {
        {
            int ability = cmd->data->GetInteger(0);
            int itemId = cmd->data->GetObject(1);
            int targetId = cmd->data->GetObject(0);
            const Vector3f *vec = cmd->data->GetVector(0);
            Math::Vector4f location;
            location.x = vec->x;
            location.y = vec->y;
            location.z = vec->z;
            CastRecord *castRecord = creature->GetCastRecord();
            if (castRecord != 0)
            {
                castRecord->targetId = targetId;
                castRecord->ability = ability;
                castRecord->result = result;
                castRecord->location.v = location.v;
                castRecord->itemId = itemId;
                castRecord->targetHook = targetHook;
            }
            return 0;
        }
    }
}

// From
// src/Scripting/0x0065E180_ScriptCommand_RETRIEVEATTACKIMPACTDAMAGEEFFECT.cpp
// FUNCTION: 0x0065E180
int CVirtualMachineCommands::RETRIEVEATTACKIMPACTDAMAGEEFFECT(int, int)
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
        b = cd->ForScript_GetAttackImpactDamageEffect(id);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, b) == 0)
        return Scripting::VMError::StackOverflow;
    if (b != 0)
        delete b;
    return 0;
}

// From src/Scripting/0x0065E230_ScriptCommand_GETITEMATTACKRATING.cpp
// FUNCTION: 0x0065E230
int CVirtualMachineCommands::GETITEMATTACKRATING(int, int)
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
int CVirtualMachineCommands::GETBASEITEMTYPE(int, int)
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
int CVirtualMachineCommands::SETITEMABILITYID(int, int)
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
int CVirtualMachineCommands::SPAWNBODYBAG(int, int argc)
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
int CVirtualMachineCommands::ENABLEWEAPONTRAIL(int, int)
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
int CVirtualMachineCommands::GETGAMEMODE(int, int)
{
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == ScriptConst::GM_FLYCAM)
        mode = g_clientExoApp->gameModeController->previousMode;
    int r = g_pVirtualMachine->StackPushInteger(mode);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E4E0_ScriptCommand_SETGAMEMODE.cpp
// FUNCTION: 0x0065E4E0
int CVirtualMachineCommands::SETGAMEMODE(int, int)
{
    int mode;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->gameModeController->SetGameMode(mode, 0, 0);
    return 0;
}

// From src/Scripting/0x0065E520_ScriptCommand_GETAUTOPAUSECOMBATSTATUS.cpp
// FUNCTION: 0x0065E520
int CVirtualMachineCommands::GETAUTOPAUSECOMBATSTATUS(int, int)
{
    unsigned char v = g_ClientOptions->autoPauseCombat.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065E560_ScriptCommand_ADDTOPARTY.cpp
// FUNCTION: 0x0065E560
int CVirtualMachineCommands::ADDTOPARTY(int, int)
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
            party->SetFollowerState(id, ScriptConst::FOLLOWER_STATE_ACTIVE);
    }
    return 0;
}

// From src/Scripting/0x0065E5C0_ScriptCommand_REMOVEFROMPARTY.cpp
// FUNCTION: 0x0065E5C0
int CVirtualMachineCommands::REMOVEFROMPARTY(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *p = g_clientExoApp->player;
    if (p != 0)
    {
        CCParty *party = p->party;
        if (party != 0)
            party->SetFollowerState(obj, ScriptConst::FOLLOWER_STATE_INVALID);
    }
    return 0;
}

// From src/Scripting/0x0065E610_ScriptCommand_GETPARTYSIZE.cpp
// FUNCTION: 0x0065E610
int CVirtualMachineCommands::GETPARTYSIZE(int, int)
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
int CVirtualMachineCommands::GETFOLLOWERSTATE(int, int)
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
int CVirtualMachineCommands::SETFOLLOWERSTATE(int, int)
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
            C2DASource *table = store->FindTableByName(picker);
            CCCreature *creature = g_clientExoApp->GetCreatureById(object);
            if (event != 0x4e554c4c && creature && creature->tagText.size() &&
                creature->tagText != &NamedCreatureTag("player") && table)
            {
                int count = table->vf14();
                for (int i = 0; i < count; ++i)
                {
                    ECBase::ECString name;
                    if (table->GetStringByRowId(i, 0x88578372, &name) && creature->tagText == name)
                    {
                        ECBase::ECString part = name.CheckedSubstring(8u, ~0u);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, event, part, 0);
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
int CVirtualMachineCommands::GETFOLLOWERSUBSTATE(int, int)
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
int CVirtualMachineCommands::SETFOLLOWERSUBSTATE(int, int)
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
int CVirtualMachineCommands::ISFOLLOWERLOCKED(int, int)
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
int CVirtualMachineCommands::SETFOLLOWERLOCKED(int, int)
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
int CVirtualMachineCommands::GETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0 && player->party != 0)
    {
        result = player->party->ForScript_GetFollowPartyLeader(obj);
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EC30_ScriptCommand_SETFOLLOWPARTYLEADER.cpp
// FUNCTION: 0x0065EC30
int CVirtualMachineCommands::SETFOLLOWPARTYLEADER(int, int)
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
int CVirtualMachineCommands::PLAYMOVIE(int, int)
{
    CScriptEvent::ResourceName name;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    GameModeController *ctl = g_clientExoApp->gameModeController;
    GameModeMovie *movie = GameModeMovie::FromController(*ctl);
    movie->PlayMovie(ECBase::ECString(name));
    return 0;
}

// From src/Scripting/0x0065ED90_ScriptCommand_SETMAPPINSTATE.cpp
// FUNCTION: 0x0065ED90
int CVirtualMachineCommands::SETMAPPINSTATE(int, int)
{
    int obj;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CCWayPoint *wp = g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        wp->ForScript_SetMapPinState(flag != 0);
    return 0;
}

// From src/Scripting/0x0065EE00_ScriptCommand_GETMAPPINSTATE.cpp
// FUNCTION: 0x0065EE00
int CVirtualMachineCommands::GETMAPPINSTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCWayPoint *wp = g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        state = wp->mapNoteEnabled;
    return g_pVirtualMachine->StackPushInteger(state) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0065EE60_ScriptCommand_SETPLACEABLESTATE.cpp
// FUNCTION: 0x0065EE60
int CVirtualMachineCommands::SETPLACEABLESTATE(int, int)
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
int CVirtualMachineCommands::SETPLACEABLEACTIONRESULT(int, int)
{
    int obj;
    int variation;
    int updateState;
    int action;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&action) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&updateState) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&variation) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableActionResult(action, updateState != 0, variation != 0);
    return 0;
}

// From src/Scripting/0x0065EF60_ScriptCommand_GETPLACEABLEACTION.cpp
// FUNCTION: 0x0065EF60
int CVirtualMachineCommands::GETPLACEABLEACTION(int, int)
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
int CVirtualMachineCommands::GETPLACEABLEBASETYPE(int, int)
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
int CVirtualMachineCommands::GETPLACEABLEAUTOREMOVEKEY(int, int)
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
int CVirtualMachineCommands::GETPLACEABLEKEYREQUIRED(int, int)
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
int CVirtualMachineCommands::GETPLACEABLEKEYTAG(int, int)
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
int CVirtualMachineCommands::GETPLACEABLEPICKLOCKLEVEL(int, int)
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
int CVirtualMachineCommands::GETPLACEABLETREASURERANK(int, int)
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
int CVirtualMachineCommands::GETPLACEABLETREASURECATEGORY(int, int)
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
int CVirtualMachineCommands::GETPLACEABLEPOPUPTEXT(int, int)
{
    ECBase::ECString text;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0)
        text = *placeable->locPopupText.GetText();
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0065F3D0_ScriptCommand_GETCREATUREBODYBAG.cpp
// FUNCTION: 0x0065F3D0
int CVirtualMachineCommands::GETCREATUREBODYBAG(int, int)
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
int CVirtualMachineCommands::GETCREATURETREASURECATEGORY(int, int)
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
int CVirtualMachineCommands::SETCLASSRANK(int, int)
{
    int creatureId;
    int rank;
    int classId;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackOverflow;
    if (g_pVirtualMachine->StackPopInteger(&classId) == 0)
        return Scripting::VMError::StackOverflow;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return Scripting::VMError::StackOverflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
        creature->ForScript_SetClassRank(classId, rank);
    return 0;
}

// From src/Scripting/0x0065F510_ScriptCommand_GETCLASSRANK.cpp
// Exe quirk: swapped VM error codes — returns StackOverflow (-638) on failed
// pops and StackUnderflow (-639) on rank failed push.
// FUNCTION: 0x0065F510
int CVirtualMachineCommands::GETCLASSRANK(int, int)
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
int CVirtualMachineCommands::GETPLACEABLESTATE(int, int)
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
int CVirtualMachineCommands::DOAREATRANSITION(int, int)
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
int CVirtualMachineCommands::LINKAREAMINIMAPS(int, int)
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
int CVirtualMachineCommands::SETSHAREDCHARAREANAME(int, int)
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
int CVirtualMachineCommands::OPENINVENTORY(int, int argc)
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
                   g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x0065FB90_ScriptCommand_SetPartyPlotFlag.cpp
// FUNCTION: 0x0065FB90
int CVirtualMachineCommands::SetPartyPlotFlag(int commandId, int argumentCount)
{
    int flag = 0;
    int value = 0;
    int callScript = 0;
    ECBase::ECString plotGuid;
    int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&plotGuid) == 0)
        return Scripting::VMError::StackUnderflow;
    if (commandId == COMMAND_SETPARTYPLOTFLAG)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (commandId == COMMAND_SETPARTYPLOTFLAG && argumentCount >= 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&callScript) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
        if (creature != 0)
            party = creature->GetParty();
    }
    if (party != 0 && party->plotManager != 0 && commandId == COMMAND_SETPARTYPLOTFLAG)
        party->plotManager->SetPlotFlag(plotGuid, flag, value != 0, callScript != 0, selfId);
    return 0;
}

// From src/Scripting/0x0065FD30_ScriptCommand_GETPLOTRESREF.cpp
// FUNCTION: 0x0065FD30
int CVirtualMachineCommands::GETPLOTRESREF(int, int)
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
int CVirtualMachineCommands::GETPLOTGUID(int, int)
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
int CVirtualMachineCommands::GETPLOTFLAGNAME(int, int)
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
int CVirtualMachineCommands::GETPLOTREWARDID(int, int)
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
int CVirtualMachineCommands::GetPartyPlotFlag(int commandId, int argumentCount)
{
    unsigned int value = 0;
    int flag = 0;
    int runScript = 0;
    int objectId;
    ECBase::ECString plotGuid;
    CCParty *party;
    CCCreature *creature;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&plotGuid) == 0)
        return Scripting::VMError::StackUnderflow;
    if (commandId == COMMAND_GETPARTYPLOTFLAG)
    {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return Scripting::VMError::StackUnderflow;
        if (argumentCount > 3)
        {
            if (g_pVirtualMachine->StackPopInteger(&runScript) == 0)
                return Scripting::VMError::StackUnderflow;
        }
    }
    party = g_clientExoApp->GetParty();
    if (party == 0)
    {
        creature = g_clientExoApp->GetCreatureById(objectId);
        if (creature != 0)
        {
            party = creature->GetParty();
        }
    }
    if (party && party->plotManager && commandId == COMMAND_GETPARTYPLOTFLAG)
        value = party->plotManager->GetPlotFlag(&plotGuid, flag, runScript != 0, selfId);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00660390_ScriptCommand_GETPLOTNAME.cpp
// FUNCTION: 0x00660390
int CVirtualMachineCommands::GETPLOTNAME(int, int)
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
int CVirtualMachineCommands::GETCURRENTEFFECT(int, int)
{
    CGameEffect *effect = 0;
    CScriptEvent *event = 0;
    CGameObject *object = g_clientExoApp->GetGameObjectById(selfId);
    if (object != 0)
    {
        if (object->AsObject() != 0)
        {
            CCObject *p = object->AsObject();
            if (p != 0)
                event = p->currentScriptEvent;
        }
        else if (object->objectType == 4)
        {
            CCArea *p = object->AsArea();
            if (p != 0)
                event = p->currentEvent;
        }
        else if (object->objectType == 3)
        {
            CCModule *p = object->AsModule();
            if (p != 0)
                event = p->currentEvent;
        }
        if (event != 0)
        {
            int eventType = event->type;
            if (eventType == ScriptConst::EVENT_TYPE_APPLY_EFFECT || eventType == ScriptConst::EVENT_TYPE_REMOVE_EFFECT)
                effect = event->GetAttachedEffect(0);
        }
    }
    int r = g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect);
    return r ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660580_ScriptCommand_SETISCURRENTEFFECTVALID.cpp
// FUNCTION: 0x00660580
int CVirtualMachineCommands::SETISCURRENTEFFECTVALID(int, int)
{
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(selfId);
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
            CCArea *r = obj->AsArea();
            if (r == 0)
                return 0;
            ev = r->currentEvent;
        }
        else
        {
            if (obj->objectType != 3)
                return 0;
            CCModule *r = obj->AsModule();
            if (r == 0)
                return 0;
            ev = r->currentEvent;
        }
    }
    if (ev != 0 &&
        (ev->type == ScriptConst::EVENT_TYPE_APPLY_EFFECT || ev->type == ScriptConst::EVENT_TYPE_REMOVE_EFFECT))
    {
        CGameEffect *e = ev->GetAttachedEffect(0);
        if (e != 0)
            e->SetInvalidWord(flag == 0);
    }
    return 0;
}

// From src/Scripting/0x00660650_ScriptCommand_SetEffectEngineValue.cpp
// FUNCTION: 0x00660650
int CVirtualMachineCommands::SetEffectEngineValue(int commandId, int)
{
    CGameEffect *effect = 0;
    int index;
    int intValue;
    float floatValue;
    int objectId;
    Math::Vector4f vectorValue;

    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effect) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    floatValue = 0.0f;
    vectorValue.x = 0.0f;
    vectorValue.y = 0.0f;
    intValue = 0;
    vectorValue.z = 0.0f;
    objectId = -1;
    switch (commandId)
    {
    case COMMAND_SETEFFECTENGINEINTEGER:
        if (g_pVirtualMachine->StackPopInteger(&intValue) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    case COMMAND_SETEFFECTENGINEFLOAT:
        if (g_pVirtualMachine->StackPopFloat(&floatValue) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    case COMMAND_SETEFFECTENGINEOBJECT:
        if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    case COMMAND_SETEFFECTENGINEVECTOR:
        if (g_pVirtualMachine->StackPopVector(&vectorValue.x) == 0)
            return Scripting::VMError::StackUnderflow;
        break;
    }
    if (effect != 0)
    {
        CDataArrays *parameters = &effect->engineParams;
        switch (commandId)
        {
        case COMMAND_SETEFFECTENGINEINTEGER:
            parameters->SetInteger(index, intValue);
            break;
        case COMMAND_SETEFFECTENGINEFLOAT:
            parameters->SetFloat(index, floatValue);
            break;
        case COMMAND_SETEFFECTENGINEOBJECT:
            parameters->SetObject(index, objectId);
            break;
        case COMMAND_SETEFFECTENGINEVECTOR:
            parameters->SetVector(index, &vectorValue);
            break;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect) == 0)
        return Scripting::VMError::StackOverflow;
    if (effect != 0)
        delete effect;
    return 0;
}

// From src/Scripting/0x006608F0_ScriptCommand_GETARRAYSIZE.cpp
// FUNCTION: 0x006608F0
int CVirtualMachineCommands::GETARRAYSIZE(int, int)
{
    int value = 0;
    ScriptStackValue local;
    if (g_pVirtualMachine->StackPopValue(&local) == 0)
        return Scripting::VMError::StackUnderflow;
    if ((local.tag == 0x40 || local.tag == 0x41 || local.tag == 0x42 || local.tag == 0x43 || local.tag == 0x44 ||
         local.tag == 0x50 || local.tag == 0x51 || local.tag == 0x52 || local.tag == 0x53 || local.tag == 0x54 ||
         local.tag == 0x55 || local.tag == 0x56 || local.tag == 0x57 || local.tag == 0x58 || local.tag == 0x59) &&
        local.value.p != 0)
    {
        value = local.value.array->Size();
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00660A20_ScriptCommand_ISHERO.cpp
// FUNCTION: 0x00660A20
int CVirtualMachineCommands::ISHERO(int, int)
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
int CVirtualMachineCommands::GETHERO(int, int)
{
    DWORD id = 0xffffffff;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        id = party->GetHero();
    int r = g_pVirtualMachine->StackPushObject(id);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00660AE0_ScriptCommand_GETCONTROLLED.cpp
// FUNCTION: 0x00660AE0
int CVirtualMachineCommands::GETCONTROLLED(int, int)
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
int CVirtualMachineCommands::AUTOSAVE(int, int)
{
    if (g_ClientOptions->autoSave.Get())
    {
        SaveGameMessage msg;
        msg.slot = -1;
        msg.kind = 1;
        msg.name.Assign(L"");
        SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
        Messages::Send(&msg, proxy);
    }
    return 0;
}

// From src/Scripting/0x00660BE0_ScriptCommand_SAVEGAMEPOSTCAMPAIGN.cpp
// FUNCTION: 0x00660BE0
int CVirtualMachineCommands::SAVEGAMEPOSTCAMPAIGN(int, int)
{
    SaveGameMessage msg;
    msg.slot = -1;
    msg.kind = 3;
    msg.name.Assign(L"");
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    return 0;
}

// From src/Scripting/0x00660C90_ScriptCommand_ISCONTROLLED.cpp
// FUNCTION: 0x00660C90
int CVirtualMachineCommands::ISCONTROLLED(int, int)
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
int CVirtualMachineCommands::ISFOLLOWER(int, int)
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
int CVirtualMachineCommands::SHOWDEATHSCREEN(int, int)
{
    int show = 0;
    if (g_pVirtualMachine->StackPopInteger(&show) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->GetParty()->ForScript_ShowDeathScreen(show == 1);
    g_clientExoApp->gameModeController->SetGameMode(ScriptConst::GM_DEAD, 0, 0);
    return 0;
}

// From src/Scripting/0x00660DC0_ScriptCommand_SETDEATHHINT.cpp
// FUNCTION: 0x00660DC0
int CVirtualMachineCommands::SETDEATHHINT(int, int argc)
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
    GUI::GUIDeath *death =
        static_cast<GUI::GUIDeath *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_DEATH_SCREEN));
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
int CVirtualMachineCommands::SETLOADHINT(int, int argc)
{
    int tableId;
    int hintId = 0;
    if (g_pVirtualMachine->StackPopInteger(&hintId) == 0)
        return Scripting::VMError::StackUnderflow;
    tableId = 0xce;
    if (argc >= 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&tableId) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::GUILoading *backend = GUI::GUILoading::FromSystem(*g_clientExoApp->guiSystem);
    if (backend == 0)
        return 0;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table == 0)
        return 0;
    if (table->GetIntByRowId(hintId, 0x406341be, &argc))
    {
        backend->ForScript_SetLoadHint(&LocString(argc));
    }
    return 0;
}

// From src/Scripting/0x00660FF0_ScriptCommand_SETCONTROLLABLE.cpp
// FUNCTION: 0x00660FF0
int CVirtualMachineCommands::SETCONTROLLABLE(int, int)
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
int CVirtualMachineCommands::SETPRIMARYCONTROLLED(int, int)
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
int CVirtualMachineCommands::ADJUSTFOLLOWERAPPROVAL(int, int argc)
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
int CVirtualMachineCommands::GETFOLLOWERAPPROVAL(int, int)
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
int CVirtualMachineCommands::SETFOLLOWERAPPROVALENABLED(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetApprovalEnabled(obj, flag != 0);
    return 0;
}

// From
// src/Scripting/0x00661250_ScriptCommand_SETFOLLOWERAPPROVALDESCRIPTION.cpp
// FUNCTION: 0x00661250
int CVirtualMachineCommands::SETFOLLOWERAPPROVALDESCRIPTION(int, int)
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
int CVirtualMachineCommands::SETPARTYLEADER(int, int)
{
    int leaderId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&leaderId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetLeader(leaderId);
    return 0;
}

// From src/Scripting/0x00661370_ScriptCommand_ADDNONPARTYFOLLOWER.cpp
// FUNCTION: 0x00661370
int CVirtualMachineCommands::ADDNONPARTYFOLLOWER(int, int)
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
int CVirtualMachineCommands::REMOVENONPARTYFOLLOWER(int, int)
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
int CVirtualMachineCommands::GETPACKAGE(int, int)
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
int CVirtualMachineCommands::GETPACKAGEAI(int, int)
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
int CVirtualMachineCommands::GETTACTICCOMMANDITEM(int, int)
{
    int row;
    int obj;
    ECBase::ECString s(L"");
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return Scripting::VMError::StackUnderflow;
    row = row - 1;
    PartyTacticEntry *e = PartyTactics::EntryOf(obj, row);
    if (e != 0)
        s = e->itemTag;
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006615F0_ScriptCommand_SETTACTICENTRY.cpp
// FUNCTION: 0x006615F0
int CVirtualMachineCommands::SETTACTICENTRY(int, int)
{
    int obj;
    int row;
    int enabled;
    int target;
    int condition;
    int command;
    int commandParam;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return Scripting::VMError::StackUnderflow;
    row = row - 1;
    if (g_pVirtualMachine->StackPopInteger(&enabled) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&target) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&condition) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&command) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&commandParam) == 0)
        return Scripting::VMError::StackUnderflow;
    int conditionValid = 0;
    int targetValid = 0;
    int commandValid = 0;
    int conditionGroupValid = 0;
    int conditionGroup = 0;
    C2DASource *t89 = g_rules->gdaStore->FindTable(0x89);
    C2DASource *t8b = g_rules->gdaStore->FindTable(0x8b);
    C2DASource *t8c = g_rules->gdaStore->FindTable(0x8c);
    C2DASource *t8d = g_rules->gdaStore->FindTable(0x8d);
    if (t89 != 0)
    {
        t89->GetIntByRowId(condition, 0x2a1af533, &conditionValid);
        t89->GetIntByRowId(condition, 0x56bb2ec7, &conditionGroup);
        if (t8b != 0 && conditionGroup >= 0)
            t8b->GetIntByRowId(conditionGroup, 0x2a1af533, &conditionGroupValid);
    }
    if (t8c != 0)
        t8c->GetIntByRowId(target, 0x2a1af533, &targetValid);
    if (t8d != 0)
        t8d->GetIntByRowId(command, 0x2a1af533, &commandValid);
    bool ok = PartyTactics::IsCommandValid(obj, target, conditionGroupValid, command, commandParam, -1);
    if (conditionValid != 0 && targetValid != 0 && commandValid != 0 && conditionGroupValid != 0 && ok)
    {
        PartyTacticEntry *p = PartyTactics::EntryOf(obj, row);
        if (p != 0)
        {
            p->enabled.Set(enabled != 0);
            p->target.Set(target);
            p->condition.Set(condition);
            p->command.Set(command);
            p->commandParam.Set(commandParam);
        }
    }
    return 0;
}

// From src/Scripting/0x00661870_ScriptCommand_GETPCSPEAKER.cpp
// FUNCTION: 0x00661870
int CVirtualMachineCommands::GETPCSPEAKER(int, int)
{
    DWORD id = 0xffffffff;
    if (selfValid == 1)
        id = g_clientExoApp->GetControlledCreatureId();
    int r = g_pVirtualMachine->StackPushObject(id);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006618B0_ScriptCommand_SETACTIVE.cpp
// FUNCTION: 0x006618B0
int CVirtualMachineCommands::SETACTIVE(int, int argc)
{
    int mode = 0;
    int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    int animation = 0;
    if (argc >= 3)
    {
        if (g_pVirtualMachine->StackPopInteger(&animation) == 0)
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
        if (obj->IsActive())
            return 0;
        if (obj->deactivationPending != 0)
            obj->ForScript_ClearAllCommands(1, 1);
        obj->SetActive(1);
        if (animation != 0 && pri <= 0)
        {
            obj->Play(animation, 1.0f, -1.0f, 1);
            AIMaster *aiMaster = g_clientExoApp->aiMaster;
            CSCommandHandler *pool = aiMaster->commandHandler;
            Command *cmd = pool->NewCommand();
            int len = obj->AnimationLength(animation);
            int blend = len - obj->BlendLength(len, -2.0f);
            CDataArrays *d = new CDataArrays();
            d->SetInteger(0, blend);
            cmd->SetType(ScriptConst::COMMAND_TYPE_WAIT);
            cmd->data = d;
            cmd->isStatic = 1;
            obj->AddCommand(cmd, 1, -1);
        }
    }
    if (!modeSet)
    {
        if (!obj->IsActive())
            return 0;
        if (animation != 0 && pri <= 0)
        {
            AIMaster *aiMaster = g_clientExoApp->aiMaster;
            CSCommandHandler *pool = aiMaster->commandHandler;
            Command *cmd = pool->NewCommand();
            CDataArrays *d = new CDataArrays();
            d->SetInteger(0, animation);
            cmd->SetType(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION);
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
    if (b != 0 && animation != 0 && pri <= 0)
    {
        CGameEffect *eff = new CGameEffect(4);
        if (eff != 0)
        {
            int duration = 0;
            int type;
            if (animation != 0)
            {
                duration = obj->AnimationLength(animation);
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
int CVirtualMachineCommands::SETFORCEVISIBLE(int, int)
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
int CVirtualMachineCommands::FireProjectile(int cmd, int argc)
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
        p->sourcePosition.v = src.v;
        p->destination.v = tgt.v;
        p->targetId = obj;
        p->attachedVfxRow = crust;
        p->wideAngle = wide != 0;
        p->eventTargetId = event;
        CCItem *item = g_clientExoApp->GetItemById(obj);
        if (item == 0 || item->GetArea() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_pVirtualMachine->StackPushObject(ret) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00661E50_ScriptCommand_SETPROJECTILEIMPACTEVENT.cpp
// FUNCTION: 0x00661E50
int CVirtualMachineCommands::SETPROJECTILEIMPACTEVENT(int, int)
{
    int id = 0xffffffff;
    CScriptEvent *ev;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &ev) == 0)
        return Scripting::VMError::StackUnderflow;
    CProjectile *p = g_clientExoApp->GetProjectileById(id);
    if (p != 0 && ev != 0)
    {
        CScriptEvent *copy = new CScriptEvent(*ev);
        p->impactEvent = copy;
    }
    if (ev != 0)
        delete ev;
    return 0;
}

// From src/Scripting/0x00661F40_ScriptCommand_DISPLAYPORTRAITMESSAGE.cpp
// FUNCTION: 0x00661F40
int CVirtualMachineCommands::DISPLAYPORTRAITMESSAGE(int, int)
{
    int obj = -1;
    ECBase::ECString s;
    int n = 0xffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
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
            &GUI::InvokeCallbackMessage(L"Portraits", L"SharedLibrary.Portrait.DisplayPortraitMessage", text), gui);
    }
    return 0;
}

// From src/Scripting/0x00662180_ScriptCommand_DISPLAYFLOATYMESSAGE.cpp
// FUNCTION: 0x00662180
int CVirtualMachineCommands::DISPLAYFLOATYMESSAGE(int, int argc)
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
            Messages::Send(&DisplayFloatyMessage(objectId, text, style, colour, duration), obj);
        }
    }
    return 0;
}

// From src/Scripting/0x00662310_ScriptCommand_SIGNALDAMAGE.cpp
// FUNCTION: 0x00662310
int CVirtualMachineCommands::SIGNALDAMAGE(int, int)
{
    int creatureId = -1;
    int partyMemberId = -1;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&partyMemberId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    CCCreature *partyMember = g_clientExoApp->GetCreatureById(partyMemberId);
    if (creature != 0 && partyMember != 0)
    {
        if (partyMember->isInParty.Get())
        {
            if (creature->isHostile.Get())
            {
                if (IsObjectOnScreen(partyMember, 0, 0, 0))
                {
                    if (!IsObjectOnScreen(creature, 0, 0, 0))
                    {
                        FloatyLayer::Get()->SignalDamage(creature);
                    }
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x006623E0_ScriptCommand_DISPLAYSTATUSMESSAGE.cpp
// FUNCTION: 0x006623E0
int CVirtualMachineCommands::DISPLAYSTATUSMESSAGE(int, int)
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
int CVirtualMachineCommands::PLAYSOUNDSET(int, int argc)
{
    int soundSet = 0;
    ECBase::ECString s;
    float volume = 0.0;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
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
        GUI::GUIInventory *h = GUI::GUIInventory::FromSystem(*g_clientExoApp->guiSystem);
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
int CVirtualMachineCommands::EFFECTAREAOFEFFECT(int, int argc)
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
    lower.ReplaceFirst(L".ncs", L"", 0);
    effect->SetInteger(0, id);
    effect->SetString(0, &lower);
    if (g_clientExoApp->GetGameObjectById(selfId) != 0)
        effect->SetCreator(selfId);
    if (extra > 0)
        effect->engineParams.SetInteger(2, extra);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect) == 0)
        return Scripting::VMError::StackOverflow;
    delete effect;
    return 0;
}

// From src/Scripting/0x00662870_ScriptCommand_EFFECTDAMAGE.cpp
// FUNCTION: 0x00662870
int CVirtualMachineCommands::EFFECTDAMAGE(int, int)
{
    int a;
    int b;
    int c;
    float damage;
    CGameObject *obj;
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
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect) == 0)
        return Scripting::VMError::StackOverflow;
    if (effect != 0)
        delete effect;
    return 0;
}

// From src/Scripting/0x00662A00_ScriptCommand_EFFECTIMPACT.cpp
// FUNCTION: 0x00662A00
int CVirtualMachineCommands::EFFECTIMPACT(int, int)
{
    float f;
    int obj;
    int i0;
    int i1;
    int i2;
    CGameObject *found;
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
    if (!g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, effect))
        return Scripting::VMError::StackOverflow;
    if (effect)
        delete effect;
    return 0;
}

// From src/Scripting/0x00662BB0_ScriptCommand_EffectModifyProperty.cpp
// FUNCTION: 0x00662BB0
int CVirtualMachineCommands::EffectModifyProperty(int kind, int unused)
{
    int i0;
    float f0;
    int i1;
    float f1;
    int i2;
    float f2;
    CGameObject *obj;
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

    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Effect, e) == 0)
        return Scripting::VMError::StackOverflow;
    delete e;
    return 0;
}

// From src/Scripting/0x00662DB0_ScriptCommand_SHOWFLOATYICON.cpp
// FUNCTION: 0x00662DB0
int CVirtualMachineCommands::SHOWFLOATYICON(int, int)
{
    int object = -1;
    ECBase::ECString icon;
    if (g_pVirtualMachine->StackPopObject(&object) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&icon) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *creature = g_clientExoApp->GetCreatureById(object);
    if (creature != 0)
        FloatyLayer::Get()->ShowFloatyIcon(creature, &icon);
    return 0;
}

// From src/Scripting/0x00662EA0_ScriptCommand_SETCANLEVELUP.cpp
// FUNCTION: 0x00662EA0
int CVirtualMachineCommands::SETCANLEVELUP(int, int count)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (count >= 2 && g_pVirtualMachine->StackPopInteger(&count) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->UpdateCanLevelUp();
    return 0;
}

// From src/Scripting/0x00662F00_ScriptCommand_GETMAXLEVEL.cpp
// FUNCTION: 0x00662F00
int CVirtualMachineCommands::GETMAXLEVEL(int, int)
{
    int level = 0;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
        level = party->maxLevel;
    // The original reports underflow on this failed push.
    return g_pVirtualMachine->StackPushInteger(level) != 0 ? 0 : VMError::StackUnderflow;
}

// From src/Scripting/0x00662F40_ScriptCommand_OPENCHANTERSGUI.cpp
// FUNCTION: 0x00662F40
int CVirtualMachineCommands::OPENCHANTERSGUI(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    g_clientExoApp->GetJournal()->BuildChanterBoard(id);
    {
        SetFullScreenGUIMessage msg(L"Chanters");
        IGUISystem *gs = g_clientExoApp->guiSystem;
        Messages::Send(&msg, gs);
    }
    return 0;
}

// From src/Scripting/0x00663030_ScriptCommand_SHOWGENERALSCOREBOARDGUI.cpp
// FUNCTION: 0x00663030
int CVirtualMachineCommands::SHOWGENERALSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"GeneralScoreboard"), g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x006630D0_ScriptCommand_SHOWCHAMPIONSHIPSCOREBOARDGUI.cpp
// FUNCTION: 0x006630D0
int CVirtualMachineCommands::SHOWCHAMPIONSHIPSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"ChampionshipScoreboard"), g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x00663170_ScriptCommand_SHOWTOURNAMENTSCOREBOARDGUI.cpp
// FUNCTION: 0x00663170
int CVirtualMachineCommands::SHOWTOURNAMENTSCOREBOARDGUI(int, int)
{
    Messages::Send(&SetFullScreenGUIMessage(L"TournamentScoreboard"), g_clientExoApp->GetGUISystem());
    return 0;
}

// FUNCTION: 0x00663210
int CVirtualMachineCommands::ADDGENERALSCOREBOARDENTRY(int, int)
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
        GUI::GUIGeneralScoreboard *sb =
            static_cast<GUI::GUIGeneralScoreboard *>(gs->Scene(ScriptConst::GUI_GENERAL_SCOREBOARD));
        if (sb != 0)
            sb->ForScript_AddGeneralScoreboardEntry(name, v[3], v[1], v[0], v[2] != 0, v[4] != 0);
    }
    return 0;
}

// FUNCTION: 0x00663380
int CVirtualMachineCommands::SETCHAMPIONSHIPSCOREBOARDENTRY(int, int)
{
    int index = -1;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    int winner = 0;
    if (g_pVirtualMachine->StackPopInteger(&winner) == 0)
        return Scripting::VMError::StackUnderflow;
    int isPlayer = 0;
    if (g_pVirtualMachine->StackPopInteger(&isPlayer) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUIChampionshipScoreboard *sb =
            static_cast<GUI::GUIChampionshipScoreboard *>(gui->Scene(ScriptConst::GUI_CHAMPIONSHIP_SCOREBOARD));
        if (sb != 0)
        {
            sb->ForScript_SetChampionshipScoreboardEntry(index, name, winner != 0, isPlayer != 0);
        }
    }
    return 0;
}

// FUNCTION: 0x006634B0
int CVirtualMachineCommands::SETTOURNAMENTSCOREBOARDENTRY(int, int)
{
    int index = -1;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    int defeated = 0;
    if (g_pVirtualMachine->StackPopInteger(&defeated) == 0)
        return Scripting::VMError::StackUnderflow;
    int isPlayer = 0;
    if (g_pVirtualMachine->StackPopInteger(&isPlayer) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUITournamentScoreboard *sb =
            static_cast<GUI::GUITournamentScoreboard *>(gui->Scene(ScriptConst::GUI_TOURNAMENT_SCOREBOARD));
        if (sb != 0)
        {
            sb->ForScript_SetTournamentScoreboardEntry(index, name, defeated != 0, isPlayer != 0);
        }
    }
    return 0;
}

// From src/Scripting/0x006635E0_ScriptCommand_SHOWPARTYPICKERGUI.cpp
// FUNCTION: 0x006635E0
int CVirtualMachineCommands::SHOWPARTYPICKERGUI(int, int)
{
    ShowPartyPickerMessage msg;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    GameMode *v = *gmc->modes;
    Messages::Send(&msg, v);
    return 0;
}

// From src/Scripting/0x00663660_ScriptCommand_SETPARTYPICKERGUISTATUS.cpp
// FUNCTION: 0x00663660
int CVirtualMachineCommands::SETPARTYPICKERGUISTATUS(int, int)
{
    int status = 0;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    party->partyPickerGuiStatus.Set(status);
    return 0;
}

// From src/Scripting/0x006636B0_ScriptCommand_GETPARTYPICKERGUISTATUS.cpp
// FUNCTION: 0x006636B0
int CVirtualMachineCommands::GETPARTYPICKERGUISTATUS(int, int)
{
    unsigned int v = g_clientExoApp->GetParty()->partyPickerGuiStatus.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006636F0_ScriptCommand_SETTRAININGMODE.cpp
// FUNCTION: 0x006636F0
int CVirtualMachineCommands::SETTRAININGMODE(int, int)
{
    int mode = 0;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetModule() != 0)
        {
            if (g_clientExoApp->GetModule()->tutorialControl != 0)
            {
                CCModule *m = g_clientExoApp->GetModule();
                m->tutorialControl->ForScript_SetTrainingMode(mode);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00663760_ScriptCommand_BEGINTRAININGSTEP.cpp
// FUNCTION: 0x00663760
int CVirtualMachineCommands::BEGINTRAININGSTEP(int, int argc)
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
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 && g_clientExoApp->GetModule()->tutorialControl != 0)
    {
        CCModule *m = g_clientExoApp->GetModule();
        m->tutorialControl->ForScript_BeginTrainingStep(a, b, c);
    }
    return 0;
}

// From src/Scripting/0x00663810_ScriptCommand_SHOWPOPUP.cpp
// FUNCTION: 0x00663810
int CVirtualMachineCommands::SHOWPOPUP(int, int argc)
{
    int rowId;
    int inputTextId;
    int showInputBox;
    int objectId;
    int messageId;
    if (g_pVirtualMachine->StackPopInteger(&messageId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rowId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    showInputBox = 0;
    if (argc >= 4 && g_pVirtualMachine->StackPopInteger(&showInputBox) == 0)
        return Scripting::VMError::StackUnderflow;
    inputTextId = 0;
    if (argc >= 5 && g_pVirtualMachine->StackPopInteger(&inputTextId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (rowId != 0)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0xcf);
        if (table != 0)
        {
            PopupData popup;
            popup.first.SetStringId(messageId);
            popup.showInputBox = showInputBox != 0;
            popup.tail13c.SetStringId(inputTextId);
            int out = 0;
            bool ok = table->GetIntByRowId(rowId, 0x335f4422, &out);
            popup.locs28[0].SetStringId(out);
            ok = ok & table->GetIntByRowId(rowId, 0x187217e1, &out);
            popup.locs28[1].SetStringId(out);
            ok = ok & table->GetIntByRowId(rowId, 0x16926a0, &out);
            popup.locs28[2].SetStringId(out);
            ok = ok & table->GetIntByRowId(rowId, 0x4e28b067, &out);
            popup.locs28[3].SetStringId(out);
            if (ok)
            {
                ECBase::ECString s;
                int i = 0;
                ECBase::ECString *p = popup.slots;
                do
                {
                    ECBase::ECString::Format(&s, L"GUIPopupLayer.ScriptDialogResult %d %d %d", rowId, i + 1, objectId);
                    *p = s;
                    p = p + 1;
                    ++i;
                } while (i < 4);
            }
            GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
            if (gui != 0)
                gui->ShowPopup(&popup);
        }
    }
    return 0;
}

// From src/Scripting/0x00663AB0_ScriptCommand_SHOWCRAFTINGGUI.cpp
// FUNCTION: 0x00663AB0
int CVirtualMachineCommands::SHOWCRAFTINGGUI(int commandId, int)
{
    if (commandId == 0x163)
    {
        commandId = 0;
        int ok = g_pVirtualMachine->StackPopInteger(&commandId);
        if (ok == 0)
            return Scripting::VMError::StackUnderflow;
        if (commandId != 0)
        {
            ShowCraftingGUIMessage msg(commandId);
            IGUISystem *gui = g_clientExoApp->guiSystem;
            Messages::Send(&msg, gui);
        }
    }
    return 0;
}

// From src/Scripting/0x00663B80_ScriptCommand_SHOWSPECUNLOCKEDNOTIFICATION.cpp
// FUNCTION: 0x00663B80
int CVirtualMachineCommands::SHOWSPECUNLOCKEDNOTIFICATION(int, int)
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
int CVirtualMachineCommands::SHOWAREAUNLOCKEDNOTIFICATION(int, int argc)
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
    party->notifications.ForScript_ShowAreaUnlockedNotification(&a, &b);
    return 0;
}

// From src/Scripting/0x00663CD0_ScriptCommand_SETGAMECOMPLETIONPERCENTAGE.cpp
// FUNCTION: 0x00663CD0
int CVirtualMachineCommands::SETGAMECOMPLETIONPERCENTAGE(int, int)
{
    float v = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return Scripting::VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::GUICharacterRecord *rec = GUI::GUICharacterRecord::FromSystem(*gui);
        if (rec != 0)
            rec->ForScript_SetGameCompletionPercentage(v);
    }
    return 0;
}

// From src/Scripting/0x00663D30_ScriptCommand_HIGHLIGHTGUIELEMENT.cpp
// FUNCTION: 0x00663D30
int CVirtualMachineCommands::HIGHLIGHTGUIELEMENT(int, int argumentCount)
{
    int index;
    int arg;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    arg = 0;
    if (argumentCount > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&arg) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::DragonAgeGUISystem *gui = GUI::DragonAgeGUISystem::FromClient(*g_clientExoApp);
    if (gui != 0)
        gui->SetGuiHighlight(index, true, arg);
    return 0;
}

// From src/Scripting/0x00663DA0_ScriptCommand_SETSTORYPLOT.cpp
// FUNCTION: 0x00663DA0
int CVirtualMachineCommands::SETSTORYPLOT(int, int)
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
int CVirtualMachineCommands::SETPLOTGIVER(int, int)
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
int CVirtualMachineCommands::CLOSEQUESTGROUP(int, int)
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
int CVirtualMachineCommands::REMOVEQUEST(int, int)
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
int CVirtualMachineCommands::GETPLOTSUMMARY(int commandId, int argumentCount)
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
    if (open == ECBase::ECString::npos || close == ECBase::ECString::npos)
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
int CVirtualMachineCommands::SETSOUNDSET(int, int)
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
int CVirtualMachineCommands::SETLOCNAME(int, int)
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
int CVirtualMachineCommands::SETCREATURERANK(int, int)
{
    int obj = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->rank.Set(rank);
    return 0;
}

// From src/Scripting/0x006645A0_ScriptCommand_GETCANDIEPERMANENTLY.cpp
// FUNCTION: 0x006645A0
int CVirtualMachineCommands::GETCANDIEPERMANENTLY(int, int)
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
int CVirtualMachineCommands::GETCOMBATANTTYPE(int, int)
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
int CVirtualMachineCommands::GETVISUALEFFECTLOCATION(int, int)
{
    CScriptLocation *loc = new CScriptLocation();
    CGameEffect *arr;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &arr) == 0)
        return Scripting::VMError::StackUnderflow;
    if (arr != 0 && arr->effectType == 4)
    {
        unsigned id = arr->GetObject(0);
        __m128 pos;
        __m128 dir;
        bool found = false;
        if (g_clientExoApp->GetAreaById(id) != 0)
        {
            pos = arr->GetVector(0)->simd;
            dir = arr->GetVector(1)->simd;
            found = true;
        }
        else
        {
            CGameObject *o = g_clientExoApp->GetGameObjectById(id);
            if (o != 0)
            {
                CCObject *d = o->AsObject();
                if (d != 0)
                {
                    pos = d->position.v;
                    dir = d->orientation.v;
                    id = d->areaId;
                    found = true;
                }
            }
        }
        if (found && id != 0)
        {
            loc->area = id;
            loc->orientation = dir;
            loc->position = pos;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, loc) == 0)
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
int CVirtualMachineCommands::REQUESTTARGET(int, int argc)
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
int CVirtualMachineCommands::SETATMOSPHERE(int, int)
{
    int mode;
    float value;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCArea *area = party->GetControlledArea();
    if (area != 0)
    {
        AtmosphereSky *atmosphere = &area->chunkManager->liveAtmosphere;
        switch (mode)
        {
        case 0:
            atmosphere->sunColor.r = value;
            break;
        case 1:
            atmosphere->sunColor.g = value;
            break;
        case 2:
            atmosphere->sunColor.b = value;
            break;
        case 3:
            atmosphere->sunIntensity = value;
            break;
        case 4:
            atmosphere->turbidity = value;
            break;
        case 5:
            atmosphere->earthReflectance = value;
            break;
        case 6:
            atmosphere->mieMultiplier = value;
            break;
        case 7:
            atmosphere->rayleighMultiplier = value;
            break;
        case 9:
            atmosphere->distanceMultiplier = value;
            break;
        case 10:
            atmosphere->phaseEccentricity = value;
            break;
        case 11:
            atmosphere->cloudColor.r = value;
            break;
        case 12:
            atmosphere->cloudColor.g = value;
            break;
        case 13:
            atmosphere->cloudColor.b = value;
            break;
        case 14:
            atmosphere->cloudDensity = value;
            break;
        case 15:
            atmosphere->cloudSharpness = value;
            break;
        case 16:
            atmosphere->cloudDepth = value;
            break;
        case 17:
            atmosphere->cloudRangeMultiplier1 = value;
            break;
        case 18:
            atmosphere->cloudRangeMultiplier2 = value;
            break;
        case 22:
            atmosphere->atmosphereAlpha = value;
            break;
        case 24:
            atmosphere->fogIntensity = value;
            break;
        case 25:
            atmosphere->fogCap = value;
            break;
        case 26:
            atmosphere->fogZenith = value;
            break;
        case 27:
            atmosphere->moonScale = value;
            break;
        case 28:
            atmosphere->moonAlpha = value;
            break;
        case 29:
            atmosphere->moonRotation = value;
            break;
        default:
            return Scripting::VMError::InvalidOpCode;
        }
        atmosphere->dirty = 1;
    }
    return 0;
}

inline void SetAtmosphereColor(AtmosphereSky::Rgb &target, const Vector3 &color)
{
    target.r = color.x;
    target.g = color.y;
    // VC8 keeps the last colour store before the dirty flag when using a reference.
    float &blue = target.b;
    blue = color.z;
}

// From src/Scripting/0x00664D60_ScriptCommand_SETATMOSPHERE_RGB.cpp
// FUNCTION: 0x00664D60
int CVirtualMachineCommands::SETATMOSPHERE_RGB(int, int)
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
        AtmosphereSky *atmo = &area->chunkManager->liveAtmosphere;
        switch (type)
        {
        case 0x14:
            SetAtmosphereColor(atmo->sunColor, color);
            break;
        case 0x15:
            SetAtmosphereColor(atmo->cloudColor, color);
            break;
        case 0x17:
            SetAtmosphereColor(atmo->fogColor, color);
            break;
        default:
            return Scripting::VMError::InvalidOpCode;
        }
        atmo->dirty = 1;
    }
    return 0;
}

// From src/Scripting/0x00664E80_ScriptCommand_RESETATMOSPHERE.cpp
// FUNCTION: 0x00664E80
int CVirtualMachineCommands::RESETATMOSPHERE(int, int)
{
    CCParty *party = g_clientExoApp->GetParty();
    CCArea *area = party->GetControlledArea();
    if (area != 0)
    {
        area->chunkManager->ResetAtmosphere();
    }
    return 0;
}

// From src/Scripting/0x00664EB0_ScriptCommand_SETWORLDMAPGUISTATUS.cpp
// FUNCTION: 0x00664EB0
int CVirtualMachineCommands::SETWORLDMAPGUISTATUS(int, int)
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
int CVirtualMachineCommands::SETWORLDMAPPLAYERLOCATION(int, int)
{
    int mapId;
    int pinId;
    if (g_pVirtualMachine->StackPopObject(&mapId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&pinId) == 0)
        return Scripting::VMError::StackUnderflow;
    MapObject *map = g_clientExoApp->GetMapObjectById(mapId);
    if (map != 0)
        map->SetPlayerLocationByPinId(pinId);
    return 0;
}

// From src/Scripting/0x00664F50_ScriptCommand_SETWORLDMAPPRIMARY.cpp
// FUNCTION: 0x00664F50
int CVirtualMachineCommands::SETWORLDMAPPRIMARY(int, int)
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
int CVirtualMachineCommands::SETWORLDMAPSECONDARY(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    WorldMap *worldMap = g_clientExoApp->GetWorldMap();
    if (worldMap != 0)
    {
        worldMap->ForScript_SetWorldMapSecondary(obj);
    }
    return 0;
}

// From src/Scripting/0x00664FD0_ScriptCommand_OPENPRIMARYWORLDMAP.cpp
// FUNCTION: 0x00664FD0
int CVirtualMachineCommands::OPENPRIMARYWORLDMAP(int, int)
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
int CVirtualMachineCommands::CLOSEPRIMARYWORLDMAP(int, int)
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
int CVirtualMachineCommands::OPENFADEMAP(int, int)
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
int CVirtualMachineCommands::REVEALCURRENTMAP(int, int)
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
int CVirtualMachineCommands::WORLDMAPSTARTTRAVELLING(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int obj;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    obj = -1;
    if (argc > 2 && g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    MapLocation *startPin = g_clientExoApp->GetMapLocationById(obj);
    WorldMap *map = g_clientExoApp->GetWorldMap();
    if (map != 0)
        map->StartTravelling(a, b, startPin);
    return 0;
}

// From
// src/Scripting/0x006651A0_ScriptCommand_WORLDMAPCOMPLETERANDOMENCOUNTER.cpp
// FUNCTION: 0x006651A0
int CVirtualMachineCommands::WORLDMAPCOMPLETERANDOMENCOUNTER(int, int)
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
int CVirtualMachineCommands::SETWORLDMAPLOCATIONLOCNAME(int, int)
{
    int objId;
    int locId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&locId) == 0)
        return Scripting::VMError::StackUnderflow;
    MapLocation *loc = g_clientExoApp->GetMapLocationById(objId);
    if (loc != 0)
    {
        LocString name(locId);
        loc->SetLocName(&name);
    }
    return 0;
}

// From src/Scripting/0x00665290_ScriptCommand_ADDITEMPROPERTY.cpp
// FUNCTION: 0x00665290
int CVirtualMachineCommands::ADDITEMPROPERTY(int, int)
{
    int itemId = -1;
    int propertyId = 0;
    int power = 0;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&propertyId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&power) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0 && propertyId > 0 && power > 0)
    {
        unsigned int wearer = item->wearerId;
        CCCreature *creature = g_clientExoApp->GetCreatureById(wearer);
        if (creature != 0)
        {
            creature->ForScript_AddItemProperty(item, propertyId, power);
            return 0;
        }
        item->AddProperty(propertyId, power, -1, -1);
    }
    return 0;
}

// From src/Scripting/0x00665370_ScriptCommand_REMOVEITEMPROPERTY.cpp
// FUNCTION: 0x00665370
int CVirtualMachineCommands::REMOVEITEMPROPERTY(int, int)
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
int CVirtualMachineCommands::GETITEMEQUIPSLOT(int, int)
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
            slot = (creature->equipment.Get())->FindItemLocationOrInvalid(item).slot;
        }
    }
    return g_pVirtualMachine->StackPushInteger(slot) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006654B0_ScriptCommand_SETITEMIRREMOVABLE.cpp
// FUNCTION: 0x006654B0
int CVirtualMachineCommands::SETITEMIRREMOVABLE(int, int)
{
    int objectId;
    int value;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(objectId);
    if (item != 0)
        item->SetIrremovable(value != 0);
    return 0;
}

// From src/Scripting/0x00665510_ScriptCommand_SETITEMINDESTRUCTIBLE.cpp
// FUNCTION: 0x00665510
int CVirtualMachineCommands::SETITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    int flag;
    // flag is an int slot read back as bool at the call
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
        item->SetIndestructible(flag);
    return 0;
}

// From src/Scripting/0x00665570_ScriptCommand_GETITEMPROPERTYPOWER.cpp
// FUNCTION: 0x00665570
int CVirtualMachineCommands::GETITEMPROPERTYPOWER(int, int)
{
    int includeRunes = 0;
    int propertyId = -1;
    int itemId;

    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&propertyId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&includeRunes) == 0)
        return Scripting::VMError::StackUnderflow;
    unsigned int power = 0;
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
        item->SumPropertyPower(propertyId, &power, includeRunes != 0);
    if (g_pVirtualMachine->StackPushInteger(power) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From
// src/Scripting/0x00665630_ScriptCommand_SETCREATURES_TIME_BEFORE_DECAY.cpp
// FUNCTION: 0x00665630
int CVirtualMachineCommands::SETCREATURES_TIME_BEFORE_DECAY(int param, int)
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
int CVirtualMachineCommands::GETITEMSTAT(int, int)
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
int CVirtualMachineCommands::CANUSEITEM(int, int)
{
    int creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    int itemId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    int value = 0;
    if (creature != 0 && item != 0)
        value = creature->ForScript_CanUseItem(item) != 0;
    int pushed = g_pVirtualMachine->StackPushInteger(value);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x006657B0_ScriptCommand_ISPACKAGELOADED.cpp
// FUNCTION: 0x006657B0
int CVirtualMachineCommands::ISPACKAGELOADED(int, int)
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
int CVirtualMachineCommands::SETCHEATUSEDFLAG(int, int)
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
int CVirtualMachineCommands::SHOWALLCODEXENTRIES(int, int)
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
int CVirtualMachineCommands::SETPLOTACTIONSET(int, int)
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
int CVirtualMachineCommands::SETPLOTACTIONSENABLED(int, int)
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
int CVirtualMachineCommands::SETPLOTACTIONSTATE(int, int)
{
    int plotId;
    int state;
    if (g_pVirtualMachine->StackPopInteger(&plotId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        module->armyControl->ForScript_SetPlotActionState(plotId, state);
    return 0;
}

// From src/Scripting/0x006659E0_ScriptCommand_GETPLOTACTIONSTATE.cpp
// FUNCTION: 0x006659E0
int CVirtualMachineCommands::GETPLOTACTIONSTATE(int, int)
{
    int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        result = module->armyControl->ForScript_GetPlotActionState(id);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : VMError::StackOverflow;
}

// From src/Scripting/0x00665A50_ScriptCommand_SETPLOTACTIONCOUNT.cpp
// FUNCTION: 0x00665A50
int CVirtualMachineCommands::SETPLOTACTIONCOUNT(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    CCModule *m = g_clientExoApp->GetModule();
    if (m->armyControl != 0)
    {
        m->armyControl->ForScript_SetPlotActionCount(a, b);
    }
    return 0;
}

// FUNCTION: 0x00665AB0
int CVirtualMachineCommands::GETPLOTACTIONCOUNT(int, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    ArmyControl *army = module->armyControl;
    if (army != 0)
        value = army->ForScript_GetPlotActionCount(id);
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x00665B20
int CVirtualMachineCommands::SETPLOTACTIONCOOLDOWN(int, int argc)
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
int CVirtualMachineCommands::SETCANCHANGEEQUIPMENT(int, int)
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
int CVirtualMachineCommands::STOREPARTYINVENTORY(int, int)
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
int CVirtualMachineCommands::STOREFOLLOWERINVENTORY(int, int)
{
    int followerId = 0;
    if (g_pVirtualMachine->StackPopObject(&followerId) == 0)
        return Scripting::VMError::StackUnderflow;
    int placeableId = 0;
    if (g_pVirtualMachine->StackPopObject(&placeableId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *creature = g_clientExoApp->GetCreatureById(followerId);
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(placeableId);
    if (party != 0 && creature != 0 && placeable != 0)
    {
        party->ForScript_StoreFollowerInventory(creature, placeable);
    }
    return 0;
}

// From src/Scripting/0x00665DF0_ScriptCommand_RESTOREPARTYINVENTORY.cpp
// FUNCTION: 0x00665DF0
int CVirtualMachineCommands::RESTOREPARTYINVENTORY(int, int)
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
int CVirtualMachineCommands::RESTOREFOLLOWERINVENTORY(int, int)
{
    int followerId = 0;
    if (g_pVirtualMachine->StackPopObject(&followerId) == 0)
        return Scripting::VMError::StackUnderflow;
    int placeableId = 0;
    if (g_pVirtualMachine->StackPopObject(&placeableId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    CCCreature *creature = g_clientExoApp->GetCreatureById(followerId);
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(placeableId);
    if (party != 0 && creature != 0 && placeable != 0)
    {
        party->ForScript_RestoreFollowerInventory(creature, placeable);
    }
    return 0;
}

// From src/Scripting/0x00665EF0_ScriptCommand_MOVEITEM.cpp
// FUNCTION: 0x00665EF0
int CVirtualMachineCommands::MOVEITEM(int, int)
{
    int sourceId = 0;
    if (g_pVirtualMachine->StackPopObject(&sourceId) == 0)
        return Scripting::VMError::StackUnderflow;
    int targetId = 0;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
        return Scripting::VMError::StackUnderflow;
    int itemId = 0;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    ItemPossessor *source = g_clientExoApp->GetItemPossessorById(sourceId);
    ItemPossessor *target = g_clientExoApp->GetItemPossessorById(targetId);
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0 && source != 0 && target != 0)
    {
        InventoryFlagsGuard flags(0x10);
        target->MoveItemIn(item);
    }
    return 0;
}

// From src/Scripting/0x00666020_ScriptCommand_MOVEALLITEMS.cpp
// FUNCTION: 0x00666020
int CVirtualMachineCommands::MOVEALLITEMS(int, int)
{
    int sourceId = 0;
    if (g_pVirtualMachine->StackPopObject(&sourceId) == 0)
        return Scripting::VMError::StackUnderflow;
    int targetId = 0;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
        return Scripting::VMError::StackUnderflow;
    ItemPossessor *source = g_clientExoApp->GetItemPossessorById(sourceId);
    ItemPossessor *target = g_clientExoApp->GetItemPossessorById(targetId);
    if (source != 0 && target != 0)
    {
        target->MoveAllItemsIn(sourceId);
    }
    return 0;
}

// From src/Scripting/0x006660C0_ScriptCommand_REMOVEITEMSBYTAG.cpp
// FUNCTION: 0x006660C0
int CVirtualMachineCommands::REMOVEITEMSBYTAG(int, int argc)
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
    ItemPossessor *p = g_clientExoApp->GetItemPossessorById(objId);
    if (p != 0)
    {
        ItemMove move = p->TakeItemsByTag(&tag, count);
        move.DestroyDisplacedItems();
    }
    return 0;
}

// From src/Scripting/0x00666210_ScriptCommand_COUNTITEMSBYTAG.cpp
// FUNCTION: 0x00666210
int CVirtualMachineCommands::COUNTITEMSBYTAG(int, int)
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
int CVirtualMachineCommands::GETAUTOLEVELFOLLOWERS(int, int)
{
    unsigned char b = g_clientExoApp->GetParty()->autoLevelDefault.Get();
    int r = g_pVirtualMachine->StackPushInteger(b);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666340_ScriptCommand_GETSHOWSPECIALMOVEFLOATIES.cpp
// FUNCTION: 0x00666340
int CVirtualMachineCommands::GETSHOWSPECIALMOVEFLOATIES(int, int)
{
    unsigned char b = g_ClientOptions->showSpecialMoveFloaties.Get();
    int r = g_pVirtualMachine->StackPushInteger(b);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666380_ScriptCommand_INITHEARTBEAT.cpp
// FUNCTION: 0x00666380
int CVirtualMachineCommands::INITHEARTBEAT(int, int)
{
    int obj;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    float interval = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&interval) == 0)
        return Scripting::VMError::StackUnderflow;
    if (creature != 0)
        creature->ForScript_InitHeartbeat(interval);
    return 0;
}

// From src/Scripting/0x00666400_ScriptCommand_ENDHEARTBEAT.cpp
// FUNCTION: 0x00666400
int CVirtualMachineCommands::ENDHEARTBEAT(int, int)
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
int CVirtualMachineCommands::GETISHUMANOID(int, int)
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
int CVirtualMachineCommands::SCALEEQUIPPEDITEMS(int, int)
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
int CVirtualMachineCommands::ISMOVING(int, int)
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
int CVirtualMachineCommands::SHOWASALLYONMAP(int, int)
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
int CVirtualMachineCommands::GETFOLLOWERWOULDBELOCATION(int, int)
{
    int followerId = -1;
    if (g_pVirtualMachine->StackPopObject(&followerId) == 0)
        return Scripting::VMError::StackUnderflow;

    Math::Vector4f position(0.0f, 0.0f, 0.0f);
    bool found = g_clientExoApp->GetParty()->GetFollowerFormationPositionForControlled(followerId, &position);
    CScriptLocation *location = new CScriptLocation;
    if (found)
    {
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        location->area = creature->areaId;
        location->position.simd = position.v;
        location->orientation.simd = creature->orientation.v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, location) == 0)
        return Scripting::VMError::StackOverflow;

    delete location;
    return 0;
}

// From src/Scripting/0x00666790_ScriptCommand_SETCAMERAZOOM.cpp
// FUNCTION: 0x00666790
int CVirtualMachineCommands::SETCAMERAZOOM(int, int)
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
int CVirtualMachineCommands::GETACHIEVEMENTCOUNT(int, int)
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
int CVirtualMachineCommands::GETROAMLOCATION(int, int)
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
        loc->position.simd = v.v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        loc->orientation.simd = v.v;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, loc) == 0)
        return Scripting::VMError::StackOverflow;
    if (loc != 0)
    {
        delete loc;
    }
    return 0;
}

// From src/Scripting/0x00666A10_ScriptCommand_SETROAMLOCATION.cpp
// FUNCTION: 0x00666A10
int CVirtualMachineCommands::SETROAMLOCATION(int, int)
{
    int objectId;
    CScriptLocation *data;
    Math::Vector4f v;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &data) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
    {
        v.x = data->position.x;
        v.y = data->position.y;
        v.z = data->position.z;
        creature->roamCenter.v = v.v;
    }
    if (data != 0)
    {
        delete data;
    }
    return 0;
}

// From src/Scripting/0x00666AB0_ScriptCommand_SETROAMRADIUS.cpp
// FUNCTION: 0x00666AB0
int CVirtualMachineCommands::SETROAMRADIUS(int, int)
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
int CVirtualMachineCommands::GETGAMEPLOTASSIST(int, int)
{
    int v = g_ClientOptions->plotAssist.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00666B40_ScriptCommand_GETTIMEPLAYEDSECOND.cpp
// FUNCTION: 0x00666B40
int CVirtualMachineCommands::GETTIMEPLAYEDSECOND(int, int)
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
int CVirtualMachineCommands::BUYDOWNLOAD(int, int)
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
int CVirtualMachineCommands::OPENJOURNALPRCTAB(int, int count)
{
    ECBase::ECString text;
    if (0 < count)
    {
        if (g_pVirtualMachine->StackPopString(&text) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    GUI::GoToJournalPRCTabMessage msg;
    msg.name = text;
    Messages::Send(&msg, g_clientExoApp->GetGUISystem());
    return 0;
}

// From src/Scripting/0x00666DA0_ScriptCommand_LOGSTORYEVENT.cpp
// FUNCTION: 0x00666DA0
int CVirtualMachineCommands::LOGSTORYEVENT(int, int)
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

// FUNCTION: 0x00666E70 FixedArray<unsigned char>::Resize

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
        *out = object->AsArea()->tag;
    }
    else if (object->objectType == 3)
    {
        *out = object->AsModule()->tag;
    }
}

static inline const float &Component(const Vector3f &position, unsigned index)
{
    return position.simd.m128_f32[index];
}

static inline int EventType(const CScriptEvent &source)
{
    return source.type;
}

static inline unsigned Creator(const CScriptEvent &source)
{
    return source.creator;
}

static inline int AreaId(const CScriptLocation &source)
{
    return source.area;
}

static inline CDataArrays *Parameters(const Command &source)
{
    return source.data;
}

static inline int EffectType(const CGameEffect &source)
{
    return source.effectType;
}

static inline int Duration(const CGameEffect &source)
{
    return source.duration;
}

static __forceinline const unsigned &EffectObjectId(ECBase::ECDynArray<unsigned> &objects, unsigned index)
{
    if (index < objects.InlineSize())
        return objects.CheckedAt(index);
    if (index < objects.InlineSize())
        _invalid_parameter_noinfo();
    return ECBase::ECDynArray<unsigned>::s_default;
}

template <class T>
static __forceinline void DescribeNumericFields(ECBase::ECDynArray<T> *fields, const wchar_t *labelFormat,
                                                const wchar_t *valueFormat, int *count, ECString **labels,
                                                ECString **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, labelFormat, index);
        ECString::Format(value, valueFormat, (*fields)[index]);
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}

static __forceinline void DescribeStringFields(ECBase::ECDynArray<ECString> *fields, int *count, ECString **labels,
                                               ECString **values)
{
    for (unsigned index = 0; index < fields->size(); ++index)
    {
        ECString *label = new ECString;
        ECString *value = new ECString;
        ECString::Format(label, L"String %d", index);
        *value = (*fields)[index];
        labels[*count] = label;
        values[*count] = value;
        ++*count;
    }
}

// FUNCTION: 0x00666F10
void CVirtualMachineCommands::DescribeGameDefinedStructure(int type, void *structure, int *status,
                                                           ECBase::ECString **outLabel, ECBase::ECString **outValue)
{
    ECString *label;
    ECString *value;
    unsigned i;
    if (!structure)
    {
        *status = 0;
        return;
    }
    if (type == StructureKind::Event)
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
            ECString::Format(value, L"%f", data->GetFloat(i));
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
    else if (type == StructureKind::Location)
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
    else if (type == StructureKind::Command)
    {
        Command *command = static_cast<Command *>(structure);
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Command Id");
        ECString::Format(value, L"%d", command->type);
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
                CGameObject *object = g_clientExoApp->GetGameObjectById((*array)[i]);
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
    else if (type == StructureKind::Effect)
    {
        CGameEffect *data = EffectStructure(structure);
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
        case ScriptConst::EFFECT_DURATION_TYPE_INSTANT:
            ECString::Format(value, L"DURATION_TYPE_INSTANT");
            break;
        case ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY:
            ECString::Format(value, L"DURATION_TYPE_TEMPORARY");
            break;
        case ScriptConst::EFFECT_DURATION_TYPE_PERMANENT:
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
    else if (type == StructureKind::ItemProperty)
    {
        *status = 1;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Item Property!");
        ECString::Format(value, L"To Be Defined");
        *outLabel = label;
        *outValue = value;
    }
    else if (type == StructureKind::Player)
    {
        *status = 1;
        label = new ECString;
        value = new ECString;
        ECString::Format(label, L"Player Number");
        ECString::Format(value, L"%d", PlayerId(structure));
        *outLabel = label;
        *outValue = value;
    }
}

// From src/Scripting/0x00668820_ScriptCommand_PRINTTOLOG.cpp
// FUNCTION: 0x00668820
int CVirtualMachineCommands::PRINTTOLOG(int, int)
{
    ECBase::ECString *s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return Scripting::VMError::StackUnderflow;
    if (!IsLogSuppressed())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::LogNoFlush(EngineServices::GetLog(), L".\\svmachinecommands.cpp", 0x1025, 0x14, L"%ls", s->c_str());
        }
    }
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}

// From src/Scripting/0x006688A0_ScriptCommand_LOGTRACE.cpp
// FUNCTION: 0x006688A0
int CVirtualMachineCommands::LOGTRACE(int, int)
{
    ECBase::ECString msg;
    int objectId;
    int unused;
    unused = 0;
    objectId = -1;

    if (g_pVirtualMachine->StackPopInteger(&unused) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return Scripting::VMError::StackUnderflow;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString a;
    ECBase::ECString b;
    CGameObject *go = g_clientExoApp->GetGameObjectById(objectId);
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
int CVirtualMachineCommands::GetObjectProperty(int propertyId, int argc)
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
    CCItem *item = 0;
    CCPlaceable *placeable = 0;
    CCAreaOfEffectObject *aoe = 0;
    if (obj != 0)
    {
        bool found = true;
        switch (propertyId)
        {
        case 0x8d:
            result = obj->IsActive() != 0;
            break;
        case 0xc0:
            result = obj->GetEffectsFlags();
            break;
        case 0x2a5:
            result = obj->interactive != 0;
            break;
        default:
            found = false;
            break;
        }
        if (!found)
        {
            creature = obj->GetCreature();
            if (creature != 0)
            {
                found = true;
                switch (propertyId)
                {
                case 0xa0:
                    if (creature->combatData)
                        result = creature->combatData->WeaponsDrawn();
                    break;
                case 0xa4:
                    result = creature->IsPerceivingHostiles();
                    break;
                case 0xa5: {
                    CCParty *party = creature->GetParty();
                    if (party)
                        result = party->IsPerceivingHostiles();
                    break;
                }
                case 0x146:
                    result = creature->HasTopDeathEffect(first > 0);
                    break;
                case 0x162:
                    result = creature->GetWeaponStyle();
                    break;
                case 0x267: {
                    CCCreatureStats *stats = creature->stats.Get();
                    result = stats->CountAbilities(first, second);
                    break;
                }
                case 0x2f7:
                    result = creature->stealthMode;
                    break;
                case 0x2fd:
                    result = creature->trackable;
                    break;
                default:
                    found = false;
                    break;
                }
            }

            if (!found)
            {
                item = obj->AsItem();
                if (item != 0)
                {
                    found = true;
                    switch (propertyId)
                    {
                    case 0xbe:
                        result = item->abilityId.Get();
                        break;
                    case 0x127:
                        result = item->droppable != 0;
                        break;
                    case 0x170:
                        result = item->unique.Get();
                        break;
                    case 0x281:
                        result = item->stealable != 0;
                        break;
                    case 0x286:
                        result = item->damaged.Get();
                        break;
                    default:
                        found = false;
                        break;
                    }
                }
            }

            if (!found)
            {
                placeable = obj->AsPlaceable();
                if (placeable != 0)
                {
                    found = true;
                    switch (propertyId)
                    {
                    case 0x19b:
                        result = placeable->trapDetection;
                        break;
                    case 0x19d:
                        result = placeable->trapDisarm;
                        break;
                    default:
                        found = false;
                        break;
                    }
                }
            }

            if (!found)
            {
                aoe = obj->AsAreaOfEffectObject();
                if (aoe != 0 && propertyId == 0x14e)
                    result = aoe->flags;
            }
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00668DB0_ScriptCommand_CHECKLINEOFSIGHTOBJECT.cpp
// FUNCTION: 0x00668DB0
int CVirtualMachineCommands::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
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
        vA.v = a->AsObject()->position.v;
        if (area != 0 && area->CGameObject_data.Get() != b->AsObject()->areaId)
            return g_pVirtualMachine->StackPushInteger(0) != 0 ? 0 : Scripting::VMError::StackOverflow;
        {
            vB.v = b->AsObject()->position.v;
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
int CVirtualMachineCommands::TOSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECString t;
    ScriptStackValue v;
    if (!g_pVirtualMachine->StackPopValue(&v))
        return Scripting::VMError::StackUnderflow;
    if (v.tag == 3)
        s.IntToWide(v.value.i);
    else if (v.tag == 4)
        s.FloatToWide(v.value.f);
    else if (v.tag == 6)
    {
        CGameObject *o = g_clientExoApp->GetGameObjectById(v.value.i);
        if (o)
        {
            if (o->AsObject())
            {
                CCObject *info = o->AsObject();
                s.Assign(info->tagText.c_str());
            }
            else
            {
                s.Assign(L"OBJECT_INVALID");
            }
        }
    }
    else
        s.Assign(L"(can not cast variable to string)");
    if (!g_pVirtualMachine->StackPushString(&s))
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00669100_ScriptCommand_FLOATTOSTRING.cpp
// FUNCTION: 0x00669100
int CVirtualMachineCommands::FLOATTOSTRING(int, int)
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
    ECBase::ECString::Format(&out, fmt.c_str(), f);
    if (g_pVirtualMachine->StackPushString(&out) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x006692A0_ScriptCommand_CHARTOINT.cpp
// FUNCTION: 0x006692A0
int CVirtualMachineCommands::CHARTOINT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    const int c = *s.c_str();
    if (g_pVirtualMachine->StackPushInteger(c) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00669370_ScriptCommand_GETNAMESTRREF.cpp
// FUNCTION: 0x00669370
int CVirtualMachineCommands::GETNAMESTRREF(int, int)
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
int CVirtualMachineCommands::SETTAG(int, int)
{
    int objId;
    ECBase::ECString tag;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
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
static inline CCObject *CreateObjectAt(CCArea *area, int type, const ResRef &templateRef,
                                       const CScriptLocation *location)
{
    Math::Vector4f pos;
    pos.x = location->position.x;
    pos.y = location->position.y;
    pos.z = location->position.z;
    return area->CreateObject(type, &templateRef, &pos);
}

// From src/Scripting/0x00669550_ScriptCommand_CREATEOBJECT.cpp
// FUNCTION: 0x00669550
int CVirtualMachineCommands::CREATEOBJECT(int, int argc)
{
    int objectType = 0;
    if (g_pVirtualMachine->StackPopInteger(&objectType) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return Scripting::VMError::StackUnderflow;
    CScriptLocation *location = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &location) == 0)
        return Scripting::VMError::StackUnderflow;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    int active = 1;
    if (g_pVirtualMachine->StackPopInteger(&active) == 0)
        return Scripting::VMError::StackUnderflow;
    int noPermanentDeath = 0;
    if (argc > 5)
    {
        if (g_pVirtualMachine->StackPopInteger(&noPermanentDeath) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    unsigned int result = 0xffffffff;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area)
    {
        const double mask = objectType;
        objectType = static_cast<int>(log(mask) / log(2.0)) + 1;
        CCObject *obj = CreateObjectAt(area, objectType, resource, location);
        if (obj)
        {
            Math::Vector4f ori;
            ori.x = location->orientation.x;
            ori.y = location->orientation.y;
            ori.z = location->orientation.z;
            obj->SetOrientation(&ori);
            obj->SetActive(active != 0);
            if (name.size() != 0)
                obj->SetEventScript(&name);
            CCCreature *creature = obj->GetCreature();
            if (creature && creature->creaturePoolRef.ptr != 0)
            {
                creature->ResetPooledCreature();
                if (noPermanentDeath != 0)
                    creature->noPermanentDeath = noPermanentDeath;
            }
            result = obj->CGameObject_data.Get();
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    if (location)
    {
        delete location;
        location = 0;
    }
    return 0;
}

// From src/Scripting/0x00669850_ScriptCommand_GETMODULE.cpp
// FUNCTION: 0x00669850
int CVirtualMachineCommands::GETMODULE(int, int)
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
int CVirtualMachineCommands::SETCREATUREPROPERTY(int, int)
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
    CCCreature *creature = g_clientExoApp->GetCreatureById(objId);
    if (creature == 0)
        return 0;
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *attr = &creature->stats;
    if (attr->Get() == 0)
        return 0;
    switch (flag)
    {
    case ScriptConst::PROPERTY_VALUE_TOTAL:
    case ScriptConst::PROPERTY_VALUE_BASE:
        attr->Get()->SetBase(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_CURRENT:
        attr->Get()->SetCurrent(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_MODIFIER:
        attr->Get()->SetModifier(value, f, 1);
        return 0;
    }
    return 0;
}

// From src/Scripting/0x006699C0_ScriptCommand_UPDATECREATUREPROPERTY.cpp
// FUNCTION: 0x006699C0
int CVirtualMachineCommands::UPDATECREATUREPROPERTY(int, int)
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
        c->stats.Get()->AddModifier(prop, val, 1);
        break;
    case ScriptConst::PROPERTY_VALUE_CURRENT:
        c->stats.Get()->AddToCurrent(prop, val, 1);
        break;
    }
    return 0;
}

// FUNCTION: 0x00669AB0
int CVirtualMachineCommands::HasAddOrRemoveAbility(int commandId, int argumentCount)
{
    int objectId = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    int abilityId = 0;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return Scripting::VMError::StackUnderflow;
    int notify = 0;
    if (argumentCount > 2 && g_pVirtualMachine->StackPopInteger(&notify) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    int abilityType = 0;
    bool ok = g_rules->GetInt(1, abilityId, 0xe1a8f4ea, &abilityType);
    if (abilityId > 0 && creature != 0 && ok)
    {
        switch (commandId)
        {
        case COMMAND_GETHASABILITY: {
            CCCreatureStats *stats = creature->stats.Get();
            bool has = stats->HasAbility(abilityId, abilityType);
            if (g_pVirtualMachine->StackPushInteger(has) == 0)
                return Scripting::VMError::StackOverflow;
            break;
        }
        case COMMAND_ADDABILITY: {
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
        case COMMAND_REMOVEABILITY:
            if (abilityType == 4)
                break;
            creature->stats.Get()->RemoveAbility(abilityId, abilityType, 0, 3);
            break;
        default:
            break;
        }
    }
    else if (commandId == COMMAND_GETHASABILITY)
    {
        if (g_pVirtualMachine->StackPushInteger(0) == 0)
            return Scripting::VMError::StackOverflow;
    }
    return 0;
}

// From src/Scripting/0x00669C70_ScriptCommand_GETITEMINEQUIPSLOT.cpp
// FUNCTION: 0x00669C70
int CVirtualMachineCommands::GETITEMINEQUIPSLOT(int, int argc)
{
    CGameObject *gameObj = 0;
    int type;
    int objId;
    int slot;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    int defaultSlot = ScriptConst::INVALID_WEAPON_SET;
    slot = defaultSlot;
    if (argc >= 3)
    {
        if (g_pVirtualMachine->StackPopInteger(&slot) == 0)
            return VMError::StackUnderflow;
    }
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    int result = DAT_00B5940C; // OBJECT_INVALID (-1)
    bool ok = objects->GetGameObject(objId, &gameObj);
    CCCreature *body;
    if (ok == DAT_00B59409 && (body = gameObj->GetCreature()) != 0 && body->equipment.Get() != 0)
    {
        CCItem *item = 0;
        if (type == ScriptConst::INVENTORY_SLOT_MAIN)
        {
            int slotAndSet[2];
            slotAndSet[0] = ScriptConst::INVENTORY_SLOT_BITE;
            slotAndSet[1] = defaultSlot;
            ItemLocationKey key1(slotAndSet);
            item = body->equipment.Get()->GetItemAt(key1);
        }
        if (item == 0)
        {
            int slotAndSet[2];
            slotAndSet[0] = type;
            slotAndSet[1] = slot;
            ItemLocationKey key2(slotAndSet);
            item = body->equipment.Get()->GetItemAt(key2);
        }
        if (item != 0 && item->defaultAmmo.Get() == 0)
            result = item->CGameObject_data.Get();
    }
    return g_pVirtualMachine->StackPushObject(result) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x00669DE0
ClusterEntry::ClusterEntry()
{
    friendlyCount = 0;
    memberCount = 0;
}

// FUNCTION: 0x00669E60
ClusterEntry::~ClusterEntry()
{
}

// From src/Scripting/0x00669E80_ScriptCommand_SETMODALABILITY.cpp
// FUNCTION: 0x00669E80
int CVirtualMachineCommands::SETMODALABILITY(int, int)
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
int CVirtualMachineCommands::GETITEMMATERIALTYPE(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = item->materialType.Get();
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x00669F90_ScriptCommand_SETITEMMATERIALTYPE.cpp
// FUNCTION: 0x00669F90
int CVirtualMachineCommands::SETITEMMATERIALTYPE(int, int)
{
    int obj = -1;
    int mat = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mat) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    ECBase::ECDynArray<unsigned int> &runes = *item->runeSlots.GetValueAddress();
    const unsigned count = runes.size();
    for (unsigned i = 0; i < count; ++i)
        if (runes[i] != 0xffffffff)
            return 0;
    item->SetMaterialType(mat);
    return 0;
}

// From src/Scripting/0x0066A060_ScriptCommand_GETITEMMATERIALPROGRESSION.cpp
// FUNCTION: 0x0066A060
int CVirtualMachineCommands::GETITEMMATERIALPROGRESSION(int, int)
{
    int id = 0xffffffff;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        SmartData::Attribute<int> *attr = &item->materialProgression;
        result = attr->Get();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066A0D0_ScriptCommand_CLEARABILITYLIST.cpp
// FUNCTION: 0x0066A0D0
int CVirtualMachineCommands::CLEARABILITYLIST(int, int b)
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
int CVirtualMachineCommands::SETCOOLDOWN(int, int argc)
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
int CVirtualMachineCommands::GETREMAININGCOOLDOWN(int, int argc)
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
        cooldown = sb->ForScript_GetRemainingCooldown(id, &s);
    }
    if (g_pVirtualMachine->StackPushFloat(cooldown) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x0066A3B0
int CVirtualMachineCommands::GetWeaponCombatStat(int commandId, int)
{
    float floatValue = -0.1f;
    int intValue = -1;
    int creatureId = -1;
    int targetId = -1;
    int hand = 1;
    int pushed;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *self = g_clientExoApp->GetCreatureById(creatureId);
    switch (commandId)
    {
    case COMMAND_GETWEAPONATTACKRATING:
        if (g_pVirtualMachine->StackPopInteger(&hand) == 0)
            return Scripting::VMError::StackUnderflow;
        if (self != 0)
            floatValue = self->GetWeaponCombatRating(hand);
        break;
    case COMMAND_GETWEAPONBASEDAMAGE:
        if (g_pVirtualMachine->StackPopInteger(&hand) == 0)
            return Scripting::VMError::StackUnderflow;
        if (self != 0)
            intValue = self->GetWeaponBaseDamage(hand);
        pushed = g_pVirtualMachine->StackPushInteger(intValue);
        goto check;
    case COMMAND_GETCREATURESTRENGTHMODIFIER:
        if (self != 0 && self->stats.Get() != 0)
            intValue = 0;
        pushed = g_pVirtualMachine->StackPushInteger(intValue);
        goto check;
    case COMMAND_GETWEAPONSTRENGTHMODIFIER: {
        if (g_pVirtualMachine->StackPopInteger(&hand) == 0)
            return Scripting::VMError::StackUnderflow;
        // Exe quirk: looks up 0xffffffff (OBJECT_INVALID), so target is always
        // null and the command always returns the initial -0.1f.
        CCCreature *target = g_clientExoApp->GetCreatureById(0xffffffff);
        if (self != 0 && target != 0)
            floatValue = self->GetHandWeaponStrengthModifier(hand);
        break;
    }
    case COMMAND_GETWEAPONARMOURPENETRATION:
        if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
            return Scripting::VMError::StackUnderflow;
        if (g_pVirtualMachine->StackPopInteger(&hand) == 0)
            return Scripting::VMError::StackUnderflow;
        {
            CCCreature *target = g_clientExoApp->GetCreatureById(targetId);
            if (self != 0 && target != 0)
                floatValue = self->GetHandWeaponArmourPenetration(target, hand);
        }
        break;
    default:
        goto end;
    }
    pushed = g_pVirtualMachine->StackPushFloat(floatValue);
check:
    if (pushed == 0)
        return Scripting::VMError::StackOverflow;
end:
    return 0;
}

static inline SmartData::Attribute<Money *, SmartData::PointerMemberLookup> &GetMoneyAttribute(CCCreature *c)
{
    return c->inventory.Get()->money;
}

static inline int GetMoneyTotal(Money *m)
{
    return m->total.Get();
}

static inline void SetShowCredits(MusicController *mc, bool enabled)
{
    mc->endOfGameCredits = enabled;
}

// From src/Scripting/0x0066A5A0_ScriptCommand_SHOWSTARTMENU.cpp
// FUNCTION: 0x0066A5A0
int CVirtualMachineCommands::SHOWSTARTMENU(int, int argc)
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
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x474d4e59, s, 0);
                    }
                }
            }
            IGUISystem *gs = g_clientExoApp->guiSystem;
            if (gs != 0)
            {
                GUI::GUICharacterRecord *o = GUI::GUICharacterRecord::FromSystem(*gs);
                if (o != 0)
                {
                    double f = o->attr.Get();
                    ECBase::ECString::Format(&s, L"%.2f", f);
                    EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x51534143, s, 0);
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066A7A0_ScriptCommand_TOGGLEGAMEPAUSE.cpp
// FUNCTION: 0x0066A7A0
int CVirtualMachineCommands::TOGGLEGAMEPAUSE(int, int)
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
int CVirtualMachineCommands::GetItemStackSizes(int command, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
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
    return VMError::StackOverflow;
}

// From src/Scripting/0x0066A8A0_ScriptCommand_SETITEMSTACKSIZE.cpp
// FUNCTION: 0x0066A8A0
int CVirtualMachineCommands::SETITEMSTACKSIZE(int, int)
{
    int n = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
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
int CVirtualMachineCommands::GETGOLD(int, int)
{
    int obj;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
    {
        value = c->inventory.Get()->money.Get()->total.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x0066AA00
int CVirtualMachineCommands::SETGOLD(int, int)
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
int CVirtualMachineCommands::ADDGOLD(int, int)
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
int CVirtualMachineCommands::GETPARTYLEADER(int, int)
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
int CVirtualMachineCommands::ISPARTYAIENABLED(int, int)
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
int CVirtualMachineCommands::ISTACTICENABLED(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        value = entry->command.Get() != 0;
        value &= entry->condition.Get() != 0;
        value &= entry->target.Get() != 0;
        const int enabled = entry->enabled.Get();
        value &= enabled;
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AD80_ScriptCommand_GETTACTICTARGETTYPE.cpp
// FUNCTION: 0x0066AD80
int CVirtualMachineCommands::GETTACTICTARGETTYPE(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *e = PartyTactics::EntryOf(obj, idx);
    if (e != 0)
    {
        value = e->target.Get();
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AE10_ScriptCommand_GETTACTICTARGETOBJECT.cpp
// FUNCTION: 0x0066AE10
int CVirtualMachineCommands::GETTACTICTARGETOBJECT(int, int)
{
    int obj;
    int idx;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        value = entry->targetId.Get();
    }
    return g_pVirtualMachine->StackPushObject(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AEA0_ScriptCommand_GETTACTICCONDITION.cpp
// FUNCTION: 0x0066AEA0
int CVirtualMachineCommands::GETTACTICCONDITION(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        value = entry->condition.Get();
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AF30_ScriptCommand_GETTACTICCONDITIONOBJECT.cpp
// FUNCTION: 0x0066AF30
int CVirtualMachineCommands::GETTACTICCONDITIONOBJECT(int, int)
{
    int value = -1;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
    {
        SmartData::Attribute<unsigned int> *attr = &entry->conditionId;
        value = attr->Get();
    }
    if (g_pVirtualMachine->StackPushObject(value) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066AFC0_ScriptCommand_GETTACTICCOMMAND.cpp
// FUNCTION: 0x0066AFC0
int CVirtualMachineCommands::GETTACTICCOMMAND(int, int)
{
    int value = 0;
    int obj;
    int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    idx = idx - 1;
    PartyTacticEntry *entry = PartyTactics::EntryOf(obj, idx);
    if (entry != 0)
        value = entry->command.Get();
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066B050_ScriptCommand_GETTACTICCOMMANDPARAM.cpp
// FUNCTION: 0x0066B050
int CVirtualMachineCommands::GETTACTICCOMMANDPARAM(int, int)
{
    int value = 0;
    int obj;
    int index;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    index = index - 1;
    PartyTacticEntry *entry = PartyTactics::EntryOf(obj, index);
    if (entry != 0)
    {
        value = entry->commandParam.Get();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// FUNCTION: 0x0066B0E0
int CVirtualMachineCommands::STARTCHARGEN(int, int)
{
    int creatureId = -1;
    int mode = 0;
    int enableImport = 0;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&enableImport) == 0)
        return Scripting::VMError::StackUnderflow;
    if (mode != 0 || (GetEclipseGame()->hideGui == 0 && !g_ClientOptions->debugOptions.skipCharGen.Get() &&
                      GetEclipseGame()->startupCutsceneRequested == 0))
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
        if (creature != 0)
        {
            CCCreatureStats *stats = creature->stats.Get();
            if (stats != 0 && mode == 1)
            {
                if (stats->GetAutoLevelUp() != 0)
                {
                    AutoLevelUpMessage msg(creatureId);
                    {
                        ECBase::ECString name("GUILevelUp");
                        Messages::Send(&msg, SmartData::TokenManager::Get()->GetObjectByName(&name));
                    }
                    if (creatureId == g_clientExoApp->GetParty()->GetHero())
                    {
                        ECBase::ECString value("1");
                        GetEclipseGame()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4c415554, value, 0);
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
                    scene = GUI::GUICharGen::FromSystem(*gui);
                else if (mode == 1)
                    scene = static_cast<GUI::GUILevelUp *>(gui->Scene(ScriptConst::GUI_LEVEL_UP));
                if (scene != 0)
                {
                    scene->creatureId = creatureId;
                    if (mode == 0)
                        static_cast<GUI::GUICharGen *>(scene)->importEnabled.Set(enableImport != 0);
                }
            }
            GameModeCharGen *charGen = GameModeCharGen::FromController(*g_clientExoApp->gameModeController);
            if (charGen != 0)
                charGen->levelUp = mode == 1;
            g_clientExoApp->gameModeController->SetGameMode(ScriptConst::GM_CHARGEN, 0, 0);
        }
    }
    return 0;
}

// From
// src/Scripting/0x0066B3C0_ScriptCommand_ApplyOrRemoveEffectModifyProperty.cpp
// FUNCTION: 0x0066B3C0
int CVirtualMachineCommands::ApplyOrRemoveEffectModifyProperty(int flag, int)
{
    CGameEffect *arr;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &arr) == 0)
        return Scripting::VMError::StackUnderflow;
    if (arr != 0 && (arr->effectType == 0x3f4 || arr->effectType == 0x422))
    {
        CGameObject *obj = 0;
        CGameObjectArray *objs = g_clientExoApp->objectArray;
        bool ok = objs->GetGameObject(selfId, &obj);
        if (ok == DAT_00B59409 && obj != 0) // DAT_00B59409 = 0 (success)
        {
            CCCreature *o = obj->GetCreature();
            if (o != 0)
            {
                CCCreatureStats *cs = o->stats.Get();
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

static inline CCCreatureStats *GetQuickslotStats(CCCreature *creature)
{
    return creature->stats.Get();
}

// FUNCTION: 0x0066B690
int CVirtualMachineCommands::SETQUICKSLOT(int, int argc)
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
        GetQuickslotStats(creature)->SetQuickslot(slot, ability, tag, r);
    }
    return 0;
}

// From src/Scripting/0x0066B800_ScriptCommand_GETQUICKSLOT.cpp
// FUNCTION: 0x0066B800
int CVirtualMachineCommands::GETQUICKSLOT(int, int)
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
int CVirtualMachineCommands::GETCANLEVELUP(int, int)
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
int CVirtualMachineCommands::SETAUTOLEVELUP(int, int)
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
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
            stats->ForScript_SetAutoLevelUp(value);
    }
    return 0;
}

// From src/Scripting/0x0066B980_ScriptCommand_GETAUTOLEVELUP.cpp
// FUNCTION: 0x0066B980
int CVirtualMachineCommands::GETAUTOLEVELUP(int, int)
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
int CVirtualMachineCommands::SETNAME(int, int)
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
int CVirtualMachineCommands::GETCREATURERANK(int, int)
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
int CVirtualMachineCommands::GETNAME(int, int)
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
int CVirtualMachineCommands::GETITEMVALUE(int, int)
{
    int id;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        value = item->cost.Get();
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BD70_ScriptCommand_ISITEMIRREMOVABLE.cpp
// FUNCTION: 0x0066BD70
int CVirtualMachineCommands::ISITEMIRREMOVABLE(int, int)
{
    int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        result = item->irremovable.Get();
    }
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BDE0_ScriptCommand_ISITEMINDESTRUCTIBLE.cpp
// FUNCTION: 0x0066BDE0
int CVirtualMachineCommands::ISITEMINDESTRUCTIBLE(int, int)
{
    int obj;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
    {
        result = item->indestructible.Get();
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066BE50_ScriptCommand_SetObjectProperty.cpp
// FUNCTION: 0x0066BE50
int CVirtualMachineCommands::SetObjectProperty(int commandId, int argc)
{
    int value = 0;
    int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0)
        return 0;
    {
        CCCreature *creature = obj->GetCreature();
        if (creature != 0)
        {
            switch (commandId)
            {
            case 0x148:
                creature->stats.Get()->SetQuickslotBar(value);
                return 0;
            case 0x149:
                creature->stats.Get()->SetQuickbarLocked(0 < value);
                return 0;
            case 0x14d:
                creature->stats.Get()->properties.ResetToDefaults();
                return 0;
            case 0x282:
                creature->SetIsStatue(value != 0);
                return 0;
            case 0x283:
                creature->SetGhost(value);
                return 0;
            case 0x2f6:
                creature->SetStealthEnabled(value);
                return 0;
            case 0x325:
                creature->SetLookAtEnabled(value != 0);
                return 0;
            case 0x2fc:
                creature->trackable = value;
                return 0;
            case 0x32d:
                creature->itemConditionResult = value;
                return 0;
            case 0x347: {
                ScriptVariableKey key;
                key.mode = 0xb;
                creature->scriptVariables.ForScript_SetLocalInt(&key, value == 0, 0, true);
                if (value != 0)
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
        }
        CCItem *item = obj->AsItem();
        if (item != 0)
        {
            switch (commandId)
            {
            case 0x128:
                item->droppable = value != 0;
                return 0;
            case 0x285:
                item->SetDamaged(value);
                return 0;
            }
        }
        CCAreaOfEffectObject *aoe = obj->AsAreaOfEffectObject();
        if (aoe != 0 && commandId == 0x14f)
        {
            aoe->flags = value;
            return 0;
        }
        CCPlaceable *p = obj->AsPlaceable();
        if (p == 0 || commandId != 0x2ba)
        {
            if (commandId == 0x2a4)
            {
                obj->SetObjectInteractive(value != 0);
            }
        }
        else if (p->isBodyBag != 0)
        {
            unsigned int cid = p->lootableObjectId;
            CCCreature *c2 = g_clientExoApp->GetCreatureById(cid);
            if (c2 != 0)
            {
                c2->SetDecayDelay(value);
                return 0;
            }
        }
    }
    return 0;
}

// From src/Scripting/0x0066C1F0_ScriptCommand_CANUSECONDITIONEDABILITY.cpp
// FUNCTION: 0x0066C1F0
int CVirtualMachineCommands::CANUSECONDITIONEDABILITY(int, int)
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
        CCCreatureStats *stats = creature->stats.Get();
        value = (stats->ForScript_CanUseConditionedAbility(a, b, 0) == 1);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066C2A0_ScriptCommand_GETMAXINVENTORYSIZE.cpp
// FUNCTION: 0x0066C2A0
int CVirtualMachineCommands::GETMAXINVENTORYSIZE(int, int)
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
int CVirtualMachineCommands::SETMAXINVENTORYSIZE(int, int)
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
int CVirtualMachineCommands::REMOVEITEMFROMINVENTORY(int, int argc)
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
int CVirtualMachineCommands::BACKGROUNDDEFAULTSINDEX(int, int)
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
int CVirtualMachineCommands::UPLOADSCREENSHOT(int, int)
{
    int tmp = 0;
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&c) == 0)
        return VMError::StackUnderflow;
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

// FUNCTION: 0x0066C770
int CreatureProperties::ForScript_GetCreaturePropertyType(unsigned int id)
{
    if (id < 1000 && id < size() && *GetOrDefault(id))
    {
        return (*GetProperty(id))->vf00();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() && *heroicProperties.At(id - 1000))
    {
        return (*heroicProperties.At(id - 1000))->vf00();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.GetOrDefault(id - 2000))
    {
        return (*s_partyProperties.At(id - 2000))->vf00();
    }
    return 0;
}

// FUNCTION: 0x0066C870
void CreatureProperties::SetBase(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        (*At(id))->SetBase(value);
        return;
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() && (*heroicProperties.At(id - 1000)))
    {
        (*heroicProperties.At(id - 1000))->SetBase(value);
        return;
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        (*s_partyProperties.At(id - 2000))->SetBase(value);
        return;
    }
    dirty = true;
}

// FUNCTION: 0x0066C960
void CreatureProperties::SetCurrent(unsigned int id, float value)
{
    if (id < 1000)
    {
        if (id < InlineSize() && (*this)[id])
        {
            (*At(id))->SetCurrent(value);
            dirty = true;
            return;
        }
    }
    else if (id < 2000)
    {
        unsigned int n = heroicProperties.InlineSize();
        unsigned int idx = id - 1000;
        if (idx < n && (*heroicProperties.At(idx)))
        {
            (*heroicProperties.At(idx))->SetCurrent(value);
            dirty = true;
            return;
        }
    }
    if (id >= 2000)
    {
        unsigned int n = s_partyProperties.InlineSize();
        unsigned int idx = id - 2000;
        if (idx < n && s_partyProperties[idx])
        {
            (*s_partyProperties.At(idx))->SetCurrent(value);
        }
    }
    dirty = true;
}

// From src/Scripting/0x0066CAC0_ScriptCommand_GETMELEERINGPOSITION.cpp
// FUNCTION: 0x0066CAC0
int CVirtualMachineCommands::GETMELEERINGPOSITION(int, int)
{
    int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    int index = 0;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(objectId);
    if (c != 0)
    {
        MeleeRings *r = &c->meleeRings;
        if (index < r->rings.InlineSize())
        {
            MeleeRing *p = r->At(index);
            Math::Vector4f tmp;
            tmp.x = p->centre.x;
            tmp.y = p->centre.y;
            tmp.z = p->centre.z;
            pos.v = tmp.v;
        }
    }
    return g_pVirtualMachine->StackPushVector(&pos.x) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CBA0_ScriptCommand_GETTHREATTABLESIZE.cpp
// FUNCTION: 0x0066CBA0
int CVirtualMachineCommands::GETTHREATTABLESIZE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int count = 0;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        const int size = c->combatData->threatTable.entries.size();
        count = size;
    }
    return g_pVirtualMachine->StackPushInteger(count) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CC30_ScriptCommand_GetCreatureManaOrStamina.cpp
// FUNCTION: 0x0066CC30
int CVirtualMachineCommands::GetCreatureManaOrStamina(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        if (c->stats.Get() != 0)
        {
            CCCreatureStats *d = c->stats.Get();
            float f = ReadManaOrStamina(d->properties, false);
            result = f;
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CD00_ScriptCommand_SetCreatureManaOrStamina.cpp
// FUNCTION: 0x0066CD00
int CVirtualMachineCommands::SetCreatureManaOrStamina(int, int)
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
    float f = amount;
    CCCreatureStats *r = c->stats.Get();
    CreatureProperties *p = &r->properties;
    if (p->InlineSize() > ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA)
    {
        if ((*p)[ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA] != 0)
        {
            CreatureProperty **q = p->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA);
            (*q)->SetCurrent(f);
        }
    }
    p->dirty = 1;
    return 0;
}

// From src/Scripting/0x0066CDC0_ScriptCommand_GetCreatureMaxManaOrStamina.cpp
// FUNCTION: 0x0066CDC0
int CVirtualMachineCommands::GetCreatureMaxManaOrStamina(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return Scripting::VMError::StackUnderflow;
    int result = -1;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0)
    {
        if (c->stats.Get() != 0)
        {
            CCCreatureStats *d = c->stats.Get();
            float f = ReadManaOrStamina(d->properties, true);
            result = f;
        }
    }
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066CE90_ScriptCommand_SetCreatureMaxManaOrStamina.cpp
// FUNCTION: 0x0066CE90
int CVirtualMachineCommands::SetCreatureMaxManaOrStamina(int, int)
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
    float f = amount;
    CCCreatureStats *r = c->stats.Get();
    CreatureProperties *p = &r->properties;
    if (p->InlineSize() > ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA)
    {
        if ((*p)[ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA] != 0)
        {
            CreatureProperty **q = p->GetProperty(ScriptConst::PROPERTY_DEPLETABLE_MANA_STAMINA);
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
int CVirtualMachineCommands::GETCREATUREATTRIBUTE(int, int)
{
    float value = -1.0f;
    int status = GetCreatureProperty(&value);
    if (status == 0)
    {
        int v = value;
        int r = g_pVirtualMachine->StackPushInteger(v);
        return (r != 0) ? 0 : Scripting::VMError::StackOverflow;
    }
    return status;
}

// From src/Scripting/0x0066D0E0_ScriptCommand_GETCREATUREPROPERTY.cpp
// FUNCTION: 0x0066D0E0
int CVirtualMachineCommands::GETCREATUREPROPERTY(int, int)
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
int CVirtualMachineCommands::GETCREATUREPROPERTYTYPE(int, int)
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
int CVirtualMachineCommands::GETCOMMANDQUEUESIZE(int, int)
{
    unsigned int size = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        size = o->commandQueue.GetSize();
    }
    return g_pVirtualMachine->StackPushInteger(size) != 0 ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066D230_ScriptCommand_LOADCUTSCENE.cpp
// FUNCTION: 0x0066D230
int CVirtualMachineCommands::LOADCUTSCENE(int, int)
{
    ECBase::ECString name;
    int objectId = -1;
    int firstOption = 1;
    ScriptArray *actorTags = 0;
    ScriptArray *actorObjects = 0;
    int lastOption = 0;
    Gff4::StructReader root;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString copy(name);
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&firstOption) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopArray(&actorTags) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopArray(&actorObjects) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&lastOption) == 0)
        return VMError::StackUnderflow;

    Resources res = Resources::Find(copy, DAT_00AF046C);
    if (res.resource == 0)
        return 0;
    {
        int size = res.Size();
        Gff4::ImageView view(res.Data(), size);
        if (view.IsValid())
        {
            if (GetEclipseGame()->disableCutscenes != 0)
            {
                view.GetRootStructReader(&root);
                const wchar_t *dflt = 0;
                const wchar_t *s = root.ReadStringById(Gff4::FieldId::CutsceneEndScript, &dflt);
                ECBase::ECString text(s);
                if (!text.empty())
                    g_pVirtualMachine->RunScript(text, -1, 0, -1);
            }
            else
            {
                GameModeCutsceneData *cd = GameModeCutsceneData::Create(&copy);
                if (cd != 0)
                {
                    g_clientExoApp->gameModeController->SetGameMode(ScriptConst::GM_CUTSCENE, 1, cd);
                    unsigned int n = actorTags->Size();
                    ScriptArray::StringArray *strs = actorTags->GetStringVector();
                    ScriptArray::ObjectArray *objs = actorObjects->GetObjectVector();
                    for (unsigned int i = 0; i < n; ++i)
                    {
                        ECBase::ECString s(**strs->At(i));
                        int id = *objs->At(i);
                        CutscenePlayer *player = cd->player4;
                        player->BindObjectIdToActorByTag(s, id, true);
                    }
                }
            }
            delete actorTags;
            delete actorObjects;
        }
    }

    return 0;
}

// From src/Scripting/0x0066D580_ScriptCommand_GETNUMTACTICS.cpp
// FUNCTION: 0x0066D580
int CVirtualMachineCommands::GETNUMTACTICS(int, int)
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
int CVirtualMachineCommands::SETNUMTACTICS(int, int argc)
{
    int obj;
    int count;
    int extra;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&count) == 0)
        return Scripting::VMError::StackUnderflow;
    extra = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&extra) == 0)
        return Scripting::VMError::StackUnderflow;
    PartyTactics *t = PartyTactics::Of(obj);
    if (t != 0)
    {
        ECBase::ECDynArray<PartyTacticEntry *> *v = t->tacticsList.GetValueAddress();
        const int old = v->InlineSize();
        const int diff = count - old;
        t->SetNumTactics(count);
        if (diff > 0 && extra != 0)
        {
            CCParty *p = g_clientExoApp->GetParty();
            p->notifications.AddTacticsSlotAlert(obj, diff);
        }
    }
    return 0;
}

// FUNCTION: 0x0066D6D0
int CVirtualMachineCommands::GETPRCENABLED(int, int)
{
    unsigned int value = 0;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    AddInsManager *mgr = GetEclipseGame()->GetAddInManager();
    unsigned int i = 0;
    if (i < mgr->GetCount())
    {
        do
        {
            AddInRecord *rec = &(*mgr)[i];
            if (rec->uid == name)
            {
                value = (*mgr)[i].enabled;
                if ((*mgr)[i].requiresAuthorization != 0)
                {
                    if ((*mgr)[i].authorized == 0)
                        value = 0;
                }
                if ((*mgr)[i].coreMounted != 0)
                {
                    if ((*mgr)[i].moduleMounted != 0)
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
int CVirtualMachineCommands::ISPRCAVAILABLE(int, int)
{
    int available = 0;
    if (GetEclipseGame() != 0)
    {
        if (EclipseGame::Get() != 0)
        {
            EclipseGame *g = GetEclipseGame();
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
int CVirtualMachineCommands::INTRIGGER(int, int)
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
int CVirtualMachineCommands::GETSINGLENEARESTOBJECTBYTAG(int, int)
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
                result = (*objs.At(0));
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x0066DC90_ScriptCommand_SETWORLDMAPLOCATIONSTATUS.cpp
// FUNCTION: 0x0066DC90
int CVirtualMachineCommands::SETWORLDMAPLOCATIONSTATUS(int, int argumentCount)
{
    int locationId;
    int status;
    int flagInt;
    if (g_pVirtualMachine->StackPopObject(&locationId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return Scripting::VMError::StackUnderflow;
    flagInt = 0;
    if (argumentCount > 2)
    {
        if (g_pVirtualMachine->StackPopInteger(&flagInt) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    bool flag = flagInt != 0;
    MapLocation *location = g_clientExoApp->GetMapLocationById(locationId);
    if (location != 0)
        location->SetStatus(status, flag);
    return 0;
}

// FUNCTION: 0x0066DD20 ECBase::ECDynArray<CreatureTreeEntry>::DataOrNull

// FUNCTION: 0x0066DD60
bool CCCreatureStats::HasActiveModalAbility(int ability)
{
    return activeModalAbilities.VectorContains(ability);
}

// From src/Scripting/0x0066DD80_ScriptCommand_ISMODALABILITYACTIVE.cpp
// FUNCTION: 0x0066DD80
int CVirtualMachineCommands::ISMODALABILITYACTIVE(int, int)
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

// FUNCTION: 0x0066DE30 ChunkPool<Command>::Release

// FUNCTION: 0x0066DF50 ECBase::ECDynArray<CCItem*>::Back

// From
// src/Scripting/0x0066DFB0_CVirtualMachineCommands_DestroyGameDefinedStructure.cpp
// FUNCTION: 0x0066DFB0
void CVirtualMachineCommands::DestroyGameDefinedStructure(int type, void *obj)
{
    if (type == StructureKind::Event)
    {
        delete static_cast<CScriptEvent *>(obj);
    }
    else if (type == StructureKind::Location)
    {
        delete static_cast<CScriptLocation *>(obj);
    }
    else if (type == StructureKind::Command)
    {
        CSCommandHandler *h = g_clientExoApp->aiMaster->commandHandler;
        if (h != 0)
        {
            Command *local = static_cast<Command *>(obj);
            h->pool.Release(&local);
        }
    }
    else if (type == StructureKind::Effect || type == StructureKind::ItemProperty)
    {
        delete EffectStructure(obj);
    }
}

// From src/Scripting/0x0066E040_ScriptCommand_IsPerceivingOrInAOE.cpp
// FUNCTION: 0x0066E040
int CVirtualMachineCommands::IsPerceivingOrInAOE(int commandId, int)
{
    int creatureId;
    int targetId;
    unsigned int value = 0;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&targetId) == 0)
        return Scripting::VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        bool result;
        if (commandId == COMMAND_ISPERCEIVING)
        {
            unsigned long id = targetId;
            result = creature->perceivedIds.Contains(&id);
        }
        else
        {
            result = creature->IsInsideTriggerOrAOE(targetId);
        }
        value = result;
    }
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066E0E0_ScriptCommand_ADDCOMMAND.cpp
// FUNCTION: 0x0066E0E0
int CVirtualMachineCommands::ADDCOMMAND(int, int argumentCount)
{
    int value = 0;
    Command *command = 0;
    int mode = -1;
    CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
    int objectId;
    int isStatic;
    int where;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &command) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&where) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&isStatic) == 0)
        return Scripting::VMError::StackUnderflow;
    if (argumentCount > 4)
    {
        if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj == 0 || command == 0)
    {
        if (handler != 0 && command != 0)
        {
            handler->pool.Release(&command);
        }
    }
    else
    {
        command->isStatic = isStatic;
        value = obj->AddCommand(command, where, mode);
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : Scripting::VMError::StackOverflow;
}

// From src/Scripting/0x0066E1F0_ScriptCommand_COMMANDSTARTCONVERSATION.cpp
// FUNCTION: 0x0066E1F0
int CVirtualMachineCommands::COMMANDSTARTCONVERSATION(int, int argc)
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
    if (selfValid == 1)
    {
        CDataArrays *arr = new CDataArrays;
        arr->SetObject(0, obj);
        arr->SetString(0, &s);
        cmd->SetType(ScriptConst::COMMAND_TYPE_START_CONVERSATION);
        cmd->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    AIMaster *master2 = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master2->commandHandler;
    handler->pool.Release(&cmd);
    return 0;
}

// From src/Game/0x0066E3A0_CommandPool_ReleaseCommand.cpp
// FUNCTION: 0x0066E3A0
void CVirtualMachineCmdImplementer::ReleaseCommand(Command **command)
{
    if (*command != 0)
        g_clientExoApp->aiMaster->commandHandler->pool.Release(command);
}

// FUNCTION: 0x0066E3D0
ECBase::ECDynArray<unsigned int> *CCArea::GetTeam(int teamId, int teamType)
{
    return GetTeamMapForType(teamType)->FindValue(teamId);
}

// From src/Scripting/0x0066E3F0_ScriptCommand_SETLOCALCOMMAND.cpp
// FUNCTION: 0x0066E3F0
int CVirtualMachineCommands::SETLOCALCOMMAND(int, int)
{
    Command *cmd;
    int objectId;
    ECBase::ECString name;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj)
    {
        ScriptVariableTable *table;
        if (obj->objectType == 4)
        {
            table = GetVariables(obj->AsArea());
        }
        else if (obj->objectType == 3)
        {
            table = GetVariables(obj->AsModule());
        }
        else
        {
            table = 0;
            if (obj->AsObject() != 0)
            {
                table = GetVariables(obj->AsObject());
            }
        }
        if (table)
        {
            // This header has no default constructor; the original key is
            // uninitialized storage.
            ScriptVariableKey key(g_pVirtualMachine->GetDword_0x0(), &name, 1);
            table->ForScript_SetLocalCommand(&key, cmd, 0, true);
        }
    }
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066E570_ScriptCommand_GETTEAM.cpp
// FUNCTION: 0x0066E570
int CVirtualMachineCommands::GETTEAM(int, int argc)
{
    int team = g_invalidTeamId;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return VMError::StackUnderflow;
    int teamType = 6;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&teamType) == 0)
            return VMError::StackUnderflow;
        const double mask = teamType;
        teamType = static_cast<int>(log(mask) / log(2.0)) + 1;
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
                ScriptArray::ObjectArray *members = area->GetTeam(team, teamType);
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
int CVirtualMachineCommands::COMMANDATTACK(int, int argc)
{
    Command *cmd = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    int ival = 0;
    if (argc > 1)
    {
        if (g_pVirtualMachine->StackPopInteger(&ival) == 0)
            return Scripting::VMError::StackUnderflow;
    }
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    if (handler != 0)
    {
        cmd = handler->NewCommand();
        if (cmd != 0)
        {
            CDataArrays *arr = new CDataArrays();
            arr->SetObject(0, obj);
            arr->SetInteger(2, ival);
            cmd->SetType(ScriptConst::COMMAND_TYPE_ATTACK);
            cmd->data = arr;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066E860_ScriptCommand_COMMANDDEATHBLOW.cpp
// FUNCTION: 0x0066E860
int CVirtualMachineCommands::COMMANDDEATHBLOW(int, int argc)
{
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
    if (pool != 0)
    {
        cmd = pool->NewCommand();
        if (cmd != 0)
        {
            CDataArrays *arr = new CDataArrays();
            arr->SetInteger(0, value);
            arr->SetObject(0, obj);
            cmd->data = arr;
            cmd->SetType(ScriptConst::COMMAND_TYPE_DEATHBLOW);
            cmd->isStatic = 1;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066E9D0_ScriptCommand_COMMANDTURN.cpp
// FUNCTION: 0x0066E9D0
int CVirtualMachineCommands::COMMANDTURN(int, int)
{
    float angle = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return Scripting::VMError::StackUnderflow;
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *pool = ai->commandHandler;
    Command *cmd = 0;
    if (pool != 0)
    {
        cmd = pool->NewCommand();
        if (cmd != 0)
        {
            CDataArrays *d = new CDataArrays();
            Math::Vector4f v;
            Vector3::FromAngle(&v, angle);
            v.y = v.y * -1.0;
            d->SetVector(0, &v);
            cmd->data = d;
            cmd->SetType(0x29);
            cmd->isStatic = 0;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EB20_ScriptCommand_REMOVECOMMAND.cpp
// FUNCTION: 0x0066EB20
int CVirtualMachineCommands::REMOVECOMMAND(int, int)
{
    int obj;
    Command *cmd;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->ForScript_RemoveCommand(cmd->sequence);
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EBA0_ScriptCommand_GETCOMMANDTYPE.cpp
// FUNCTION: 0x0066EBA0
int CVirtualMachineCommands::GETCOMMANDTYPE(int, int)
{
    Command *cmd = 0;
    unsigned char type = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    if (cmd != 0)
        type = cmd->type;
    if (g_pVirtualMachine->StackPushInteger(type) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EC10_ScriptCommand_GETCOMMANDPRIORITY.cpp
// FUNCTION: 0x0066EC10
int CVirtualMachineCommands::GETCOMMANDPRIORITY(int, int)
{
    Command *cmd = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066EC70_ScriptCommand_GETCOMMANDINT.cpp
// FUNCTION: 0x0066EC70
int CVirtualMachineCommands::GETCOMMANDINT(int, int)
{
    int value = 0;
    Command *cmd = 0;
    int idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &cmd) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return Scripting::VMError::StackUnderflow;
    if (cmd != 0)
        value = cmd->data->GetInteger(idx);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066ED10_ScriptCommand_SETCOMMANDINT.cpp
// FUNCTION: 0x0066ED10
int CVirtualMachineCommands::SETCOMMANDINT(int, int)
{
    Command *command = 0;
    int index = 0;
    int value = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &command) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    if (command != 0)
        command->data->SetInteger(index, value);
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066EDB0_ScriptCommand_GETCOMMANDFLOAT.cpp
// FUNCTION: 0x0066EDB0
int CVirtualMachineCommands::GETCOMMANDFLOAT(int, int)
{
    float result = 0.0f;
    Command *command = 0;
    int index = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &command) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (command != 0)
        result = command->data->GetFloat(index);
    if (g_pVirtualMachine->StackPushFloat(result) == 0)
        return VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066EE60_ScriptCommand_SETCOMMANDFLOAT.cpp
// FUNCTION: 0x0066EE60
int CVirtualMachineCommands::SETCOMMANDFLOAT(int, int)
{
    Command *command = 0;
    float value = 0.0f;
    int index = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &command) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (command != 0)
        command->data->SetFloat(index, value);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066EF20_ScriptCommand_GETCOMMANDOBJECT.cpp
// FUNCTION: 0x0066EF20
int CVirtualMachineCommands::GETCOMMANDOBJECT(int, int)
{
    Command *command = 0;
    int index = 0;
    int value = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &command) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    if (command != 0)
        value = command->data->GetObject(index);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066EFC0_ScriptCommand_SETCOMMANDOBJECT.cpp
// FUNCTION: 0x0066EFC0
int CVirtualMachineCommands::SETCOMMANDOBJECT(int, int)
{
    Command *command = 0;
    int index = 0;
    int objectId = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Command, &command) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return Scripting::VMError::StackUnderflow;
    if (command != 0)
        command->data->SetObject(index, objectId);
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066F080_ScriptCommand_COMMANDMOVETOLOCATION.cpp
// FUNCTION: 0x0066F080
int CVirtualMachineCommands::COMMANDMOVETOLOCATION(int, int argc)
{
    Command *cmd = 0;
    int mode = 1;
    int flag = 0;
    CScriptLocation *args;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &args) == 0)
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
        cmd->SetType(ScriptConst::COMMAND_TYPE_MOVE_TO_LOCATION);
        cmd->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    if (args != 0)
    {
        delete args;
        args = 0;
    }
    ReleaseCommand(&cmd);
    return 0;
}

// FUNCTION: 0x0066F260
int CVirtualMachineCommands::COMMANDMOVETOOBJECT(int, int)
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
        command->SetType(ScriptConst::COMMAND_TYPE_MOVE_TO_OBJECT);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x0066F430
int CVirtualMachineCommands::COMMANDMOVEAWAYFROMOBJECT(int, int)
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
        command->SetType(ScriptConst::COMMAND_TYPE_MOVE_TO_OBJECT);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x0066F5C0
int CVirtualMachineCommands::COMMANDFLY(int, int argc)
{
    CScriptLocation *loc = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &loc) == 0)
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
    command->SetType(ScriptConst::COMMAND_TYPE_FLY);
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
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    if (loc != 0)
    {
        delete loc;
        loc = 0;
    }
    ReleaseCommand(&command);
    return 0;
}

// FUNCTION: 0x0066F770
int CVirtualMachineCommands::COMMANDUSEOBJECT(int, int)
{
    int objectId;
    int useOption;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&useOption) == 0)
        return Scripting::VMError::StackUnderflow;

    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    Command *command = 0;
    if (handler != 0)
    {
        command = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        data->SetObject(0, objectId);
        data->SetInteger(0, useOption);
        command->SetType(ScriptConst::COMMAND_TYPE_USE_OBJECT);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066F8B0_ScriptCommand_CommandEquipOrUnequipItem.cpp
// FUNCTION: 0x0066F8B0
int CVirtualMachineCommands::CommandEquipOrUnequipItem(int commandId, int)
{
    int itemId;
    if (g_pVirtualMachine->StackPopObject(&itemId) == 0)
        return Scripting::VMError::StackUnderflow;
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *cmd = 0;
    if (handler)
    {
        cmd = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        data->SetObject(0, itemId);
        if (commandId == COMMAND_COMMANDEQUIPITEM)
        {
            int slot = 0;
            int weaponSet = -1;
            if (!PopEquipSlotAndWeaponSet(&slot, &weaponSet))
                return Scripting::VMError::StackUnderflow;
            data->SetInteger(0, slot);
            data->SetInteger(1, weaponSet);
            cmd->SetType(ScriptConst::COMMAND_TYPE_EQUIP_ITEM);
        }
        else
        {
            cmd->SetType(ScriptConst::COMMAND_TYPE_UNEQUIP_ITEM);
        }
        cmd->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066FA20_ScriptCommand_COMMANDSWITCHWEAPONSET.cpp
// FUNCTION: 0x0066FA20
int CVirtualMachineCommands::COMMANDSWITCHWEAPONSET(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return Scripting::VMError::StackUnderflow;
    AIMaster *master = g_clientExoApp->aiMaster;
    Command *cmd = master->commandHandler->NewCommand();
    CDataArrays *arr = new CDataArrays();
    arr->SetInteger(0, value);
    cmd->SetType(ScriptConst::COMMAND_TYPE_SWITCH_WEAPON_SETS);
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From
// src/Scripting/0x0066FB30_ScriptCommand_CommandSheatheOrUnsheatheWeapons.cpp
// FUNCTION: 0x0066FB30
int CVirtualMachineCommands::CommandSheatheOrUnsheatheWeapons(int commandId, int)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    Command *cmd = master->commandHandler->NewCommand();
    CDataArrays *arr = new CDataArrays();
    if (commandId == COMMAND_COMMANDSHEATHEWEAPONS)
        arr->SetInteger(0, 0);
    else
        arr->SetInteger(0, 1);
    cmd->SetType(0x27);
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x0066FC20_ScriptCommand_COMMANDPLAYANIMATION.cpp
// FUNCTION: 0x0066FC20
int CVirtualMachineCommands::COMMANDPLAYANIMATION(int, int argc)
{
    int useDefault;
    int animation = 0;
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *command = 0;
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
        command = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        int flag = 0;
        if (useDefault == 0)
            flag = 2;
        data->SetInteger(0, animation);
        data->SetInteger(2, animationOption);
        data->SetInteger(7, flag);
        data->SetFlag(4, animationFlag);
        command->SetType(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION);
        command->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x0066FDB0_ScriptCommand_COMMANDWAIT.cpp
// FUNCTION: 0x0066FDB0
int CVirtualMachineCommands::COMMANDWAIT(int, int)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *current = 0;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return Scripting::VMError::StackUnderflow;
    if (handler != 0)
    {
        current = handler->NewCommand();
        CDataArrays *data = new CDataArrays();
        if (f <= 0.0f)
            f = 0.0f;
        const int ms = SecondsToMilliseconds(f);
        data->SetInteger(0, ms);
        current->SetType(ScriptConst::COMMAND_TYPE_WAIT);
        current->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, current) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&current);
    return 0;
}

// From src/Scripting/0x0066FEF0_ScriptCommand_COMMANDJUMPTOOBJECT.cpp
// FUNCTION: 0x0066FEF0
int CVirtualMachineCommands::COMMANDJUMPTOOBJECT(int, int)
{
    CSCommandHandler *pool;
    {
        AIMaster *master = g_clientExoApp->aiMaster;
        pool = master->commandHandler;
    }
    int obj;
    Command *current = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return Scripting::VMError::StackUnderflow;
    if (pool != 0)
    {
        current = pool->NewCommand();
        CDataArrays *arr = new CDataArrays();
        arr->SetObject(0, obj);
        current->SetType(ScriptConst::COMMAND_TYPE_JUMP_TO_OBJECT);
        current->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, current) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&current);
    return 0;
}

// From src/Scripting/0x00670010_ScriptCommand_COMMANDJUMPTOLOCATION.cpp
// FUNCTION: 0x00670010
int CVirtualMachineCommands::COMMANDJUMPTOLOCATION(int, int)
{
    CSCommandHandler *handler;
    {
        AIMaster *master = g_clientExoApp->aiMaster;
        handler = master->commandHandler;
    }
    CScriptLocation *params;
    Command *cmd = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &params) == 0)
        return Scripting::VMError::StackUnderflow;
    if (handler != 0)
    {
        cmd = handler->NewCommand();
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
        cmd->SetType(ScriptConst::COMMAND_TYPE_JUMP_TO_LOCATION);
        cmd->data = arrays;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    if (params != 0)
    {
        delete params;
        params = 0;
    }
    ReleaseCommand(&cmd);
    return 0;
}

// FUNCTION: 0x006701B0
int CVirtualMachineCommands::COMMANDUSEABILITY(int, int)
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

    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&cmd);
    return Scripting::VMError::Success;
}

// FUNCTION: 0x006703C0
int CVirtualMachineCommands::COMMANDDOFUNCTION(int, int)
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
        command->SetType(ScriptConst::COMMAND_TYPE_DO_FUNCTION);
        command->data = data;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command))
        return Scripting::VMError::StackOverflow;
    if (command)
        ReleaseCommand(&command);
    return 0;
}

// From src/Scripting/0x006704D0_ScriptCommand_COMMANDDOEVENT.cpp
// FUNCTION: 0x006704D0
int CVirtualMachineCommands::COMMANDDOEVENT(int, int)
{
    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    Command *command = 0;
    CScriptEvent *ev;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Event, &ev) == 0)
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
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, command) == 0)
        return Scripting::VMError::StackOverflow;
    ReleaseCommand(&command);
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

static inline bool DiffersFrom(const ECBase::ECString *a, const ECBase::ECString &b)
{
    return *a != &b;
}

// FUNCTION: 0x00670940
void CVirtualMachineCommands::ReportMessage(const ECBase::ECString *text)
{
    AIMaster *master = g_clientExoApp->aiMaster;
    bool differs = DiffersFrom(text, "");
    if (differs)
    {
        master->AppendCommaText(*text);
    }
}

// FUNCTION: 0x006709D0 std::vector<EffectMatcher>::insert
// FUNCTION: 0x00670A80 std::vector<EffectMatcher>::push_back

// FUNCTION: 0x00670B20 ECBase::ECDynArray<EffectMatcher>::ECDynArray

// FUNCTION: 0x00670BA0
void ThreatTable::Resize(int n)
{
    entries.resize(n, MakeDefaultThreatEntry());
}

// From src/Scripting/0x00670BE0_ScriptCommand_GETITEMSUBITEMS.cpp
// FUNCTION: 0x00670BE0 CVirtualMachineCommands::GETITEMSUBITEMS
int CVirtualMachineCommands::GETITEMSUBITEMS(int, int)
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

// FUNCTION: 0x00670D40 CVirtualMachineCommands::GETPERCEIVEDCREATURELIST
int CVirtualMachineCommands::GETPERCEIVEDCREATURELIST(int, int)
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
// FUNCTION: 0x00670EB0 CVirtualMachineCommands::FilterOrGetObjectsInShape
int CVirtualMachineCommands::FilterOrGetObjectsInShape(int command, int argc)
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
    if (!g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &loc))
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
                CCObject *obj = app->GetObjectById(*objects->At(index));
                char keep = 0;
                if (obj && obj->IsActive() && obj->IsOfTypeMask(mask) && (!alive || !obj->ForScript_IsDead()))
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
                        keep = Geometry::WithinRadius2D(&obj->position, obj->PersonalSpace(), &p, coneAngleOrRadius);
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

// From src/Scripting/0x006712F0_ScriptCommand_GETCREATURESINMELEERING.cpp
// FUNCTION: 0x006712F0 CVirtualMachineCommands::GETCREATURESINMELEERING
int CVirtualMachineCommands::GETCREATURESINMELEERING(int, int argc)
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
        float angle = Vector3::SignedAngleBetween(&creature->orientation.x, &Vector3::UnitY()->x);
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
                if (hostility->ForScript_IsObjectHostile(objectId, *bodies.At(index)) == 0)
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
// FUNCTION: 0x00671510 CVirtualMachineCommands::GetNearestObjects
int CVirtualMachineCommands::GetNearestObjects(int command, int argc)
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
        if (!g_pVirtualMachine->StackPopEngineStructure(StructureKind::Location, &location))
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
        position.v = temp.v;
        int areaId = location->area;
        CCArea *area = static_cast<CCArea *>(app->GetGameObjectById(areaId));
        if (area)
            found = area->GetNearestObjectsToLocation(&position, flags, count);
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
    result.Resize(n);
    for (int i = 0; i < n; ++i)
        *result.At(i) = *found.At(i);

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

static inline float PerceptionRange(CCCreature &creature)
{
    return creature.stats.Get()->perceptionRange;
}

static inline void GetClusterPosition(Math::Vector4f &point, const CCCreature &creature)
{
    point.x = creature.position.x;
    point.y = creature.position.y;
    point.z = creature.position.z;
}

static inline Math::Vector4f OffsetToClusterCenter(const Math::Vector4f &center, const Math::Vector4f &point)
{
    return Math::Vector4f(_mm_sub_ps(center.v, point.v));
}

// FUNCTION: 0x00671980
int CVirtualMachineCommands::GETCLUSTERCENTER(int, int)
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

        Math::Sphere sphere(source->position, PerceptionRange(*source));
        int roomId = source->roomId;
        IRoomLayout *room = source->Area()->GetRoomById(roomId);
        RoomMask *roomMask = &room->masks;
        ECBase::ECDynArray<CreatureTreeEntry> *hits = source->Area()->SpatialQuerySphere(roomMask, &sphere);
        unsigned int hitCount = hits->size();
        const CreatureTreeEntry *hit = hits->DataOrNull();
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
            FixedArray<unsigned int> &members = cluster.members;
            FixedArray<unsigned char> &flags = cluster.friendlyFlags;
            FixedArray<float> &distances = cluster.distances;
            members.Resize(count);
            flags.Resize(count);
            distances.Resize(count);
            CCCreature *seed = creatures[i];
            if (!hostility->IsCreatureHostile(source->GetCreature(), seed) || seed->IsDead() == 1)
                continue;
            Math::Vector4f center;
            GetClusterPosition(center, *seed);
            for (unsigned int j = 0; j < count; ++j)
            {
                float distance;
                if (j == i)
                {
                    distance = 0.0f;
                    distances[j] = distance;
                }
                else
                {
                    CCCreature *other = creatures[j];
                    if (other->IsDead() == 1)
                        continue;
                    distance = 0.0f;
                    // An earlier seed may already have measured this pair.
                    if (j < i)
                        distance = *clusters[j].distances.At(i);
                    if (distance == 0.0f)
                    {
                        Math::Vector4f point;
                        GetClusterPosition(point, *other);
                        distance = Vector3::Magnitude(OffsetToClusterCenter(center, point));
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
                        unsigned int member = members[k];
                        float separation;
                        if (member <= i)
                            separation = clusters[member].distances[j];
                        else
                        {
                            const CCCreature *other = creatures[member];
                            Math::Vector4f point;
                            GetClusterPosition(point, *other);
                            separation = Vector3::Magnitude(OffsetToClusterCenter(center, point));
                        }
                        if (separation > radius)
                        {
                            fits = false;
                            break;
                        }
                    }
                    if (!fits)
                        continue;
                }
                members[cluster.memberCount++] = j;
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
                RandomGenerator *random = EngineServices::GetRandomGenerator();
                const int roll = random->Next() % 100;
                if (roll >= friendly * friendlyPenalty)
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
                if (!*cluster.friendlyFlags.At(i))
                {
                    CCCreature *member = creatures[cluster.members[i]];
                    center.simd = _mm_add_ps(member->position.v, center.simd);
                }
            }
            float enemies = enemyCount;
            center.x /= enemies;
            center.y /= enemies;
            center.z /= enemies;
            result.area = area->CGameObject_data.Get();
            result.position = center;
        }
        delete[] clusters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(StructureKind::Location, &result))
        return Scripting::VMError::StackOverflow;
    return 0;
}

// From src/Scripting/0x00672200_ScriptCommand_APPLYEFFECTONPARTY.cpp
// FUNCTION: 0x00672200 CVirtualMachineCommands::APPLYEFFECTONPARTY
int CVirtualMachineCommands::APPLYEFFECTONPARTY(int, int)
{
    int abilityId = 0;
    int excludeCreator = 0;
    int creatorId = -1;
    int durationType;
    CGameEffect *effect;
    float duration;
    if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &effect) == 0)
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
            Prepare(effect, durationType, duration, creatorId, abilityId);
            ECBase::ECDynArray<unsigned int> ids(0);
            ids = party->activePartyIds;
            for (unsigned int i = 0; i < ids.InlineSize(); ++i)
            {
                CClientExoApp *app = g_clientExoApp;
                CCObject *obj = app->GetObjectById(*ids.At(i));
                if (obj != 0)
                {
                    IsLogSuppressed();
                    if (creatorId != *ids.At(i) || excludeCreator == 0)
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
// FUNCTION: 0x00672410 CVirtualMachineCommands::GETITEMSININVENTORY
int CVirtualMachineCommands::GETITEMSININVENTORY(int commandId, int argumentCount)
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
                    ItemIteratorHandle it(creature->equipment.Get());
                    for (;;)
                    {
                        if (!(it.handle ? it.handle->IsValidBool() : false))
                            break;
                        if (it.handle ? it.handle->Current() : 0)
                        {
                            if ((!filter || ((it.handle ? it.handle->Current() : 0))->baseItemRow == filter) &&
                                (!tag.size() || ((it.handle ? it.handle->Current() : 0))->tagText == tag))
                            {
                                unsigned int id = it.CurrentId();
                                items.push_back(id);
                            }
                        }
                        if (it.handle)
                            it.handle->Next();
                    }
                }
                if (mode != 2)
                {
                    if (extra)
                    {
                        SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> &holder =
                            creature->inventory.Get()->backpack;
                        ItemIteratorHandle it(holder.Get());
                        for (;;)
                        {
                            if (!(it.handle ? it.handle->IsValidBool() : false))
                                break;
                            if (it.handle ? it.handle->Current() : 0)
                            {
                                if ((!filter || ((it.handle ? it.handle->Current() : 0))->baseItemRow == filter) &&
                                    (!tag.size() || ((it.handle ? it.handle->Current() : 0))->tagText == tag))
                                {
                                    unsigned int id = it.CurrentId();
                                    items.push_back(id);
                                }
                            }
                            if (it.handle)
                                it.handle->Next();
                        }
                    }
                    else
                    {
                        ItemIteratorHandle it(creature->inventory.Get());
                        for (;;)
                        {
                            if (!(it.handle ? it.handle->IsValidBool() : false))
                                break;
                            if (it.handle ? it.handle->Current() : 0)
                            {
                                if ((!filter || ((it.handle ? it.handle->Current() : 0))->baseItemRow == filter) &&
                                    (!tag.size() || ((it.handle ? it.handle->Current() : 0))->tagText == tag))
                                {
                                    unsigned int id = it.CurrentId();
                                    items.push_back(id);
                                }
                            }
                            if (it.handle)
                                it.handle->Next();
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
                ItemIteratorHandle it(placeable->inventory.Get());
                for (;;)
                {
                    if (!(it.handle ? it.handle->IsValidBool() : false))
                        break;
                    if ((it.handle ? it.handle->Current() : 0) &&
                        (!tag.size() || ((it.handle ? it.handle->Current() : 0))->tagText == tag))
                    {
                        unsigned int id = it.CurrentId();
                        items.push_back(id);
                    }
                    if (it.handle)
                        it.handle->Next();
                }
            }
        }
        else if (obj->objectType == DAT_00B59403) // 5 (store)
        {
            Store *placeable = obj->AsStore();
            if (placeable && placeable->inventory.Get())
            {
                ItemIteratorHandle it(placeable->inventory.Get());
                for (;;)
                {
                    if (!(it.handle ? it.handle->IsValidBool() : false))
                        break;
                    if ((it.handle ? it.handle->Current() : 0) &&
                        (!tag.size() || ((it.handle ? it.handle->Current() : 0))->tagText == tag))
                    {
                        unsigned int id = it.CurrentId();
                        items.push_back(id);
                    }
                    if (it.handle)
                        it.handle->Next();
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
// FUNCTION: 0x00672AC0 CVirtualMachineCommands::GETPARTYPOOLLIST
int CVirtualMachineCommands::GETPARTYPOOLLIST(int, int)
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

// FUNCTION: 0x00672BA0 CVirtualMachineCommands::GETPARTYLIST
int CVirtualMachineCommands::GETPARTYLIST(int, int)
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
// FUNCTION: 0x00672CC0 CVirtualMachineCommands::GetObjectsInAreaOrAOE
int CVirtualMachineCommands::GetObjectsInAreaOrAOE(int id, int argc)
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
        CCAreaOfEffectObject *aoe = g_clientExoApp->GetAreaOfEffectObjectById(objectId);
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
void EffectMatcherVector::PushBackMatcher(EffectMatcher::Predicate testFunction, int value, bool flag)
{
    push_back(EffectMatcher(testFunction, value, flag));
}

// FUNCTION: 0x00672EA0 CVirtualMachineCommands::SPLITSTRING
int CVirtualMachineCommands::SPLITSTRING(int, int)
{
    ECBase::ECString s;
    ECBase::ECDynArray<ECBase::ECString> parts;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return Scripting::VMError::StackUnderflow;
    s.Split(L",", &parts);
    // the parts are not passed on: the result is a new empty string list (copied
    // by ScriptArray and never freed)
    ScriptArray *p = new ScriptArray(new ScriptArray::StringArray());
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// From src/Scripting/0x00673030_ScriptCommand_CLEARTHREATTABLE.cpp
// FUNCTION: 0x00673030 CVirtualMachineCommands::CLEARTHREATTABLE
int CVirtualMachineCommands::CLEARTHREATTABLE(int, int)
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
// FUNCTION: 0x00673080 CVirtualMachineCommands::GETABILITYLIST
int CVirtualMachineCommands::GETABILITYLIST(int, int)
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
    scriptValues.Resize(abilities.InlineSize());
    for (unsigned int i = 0; i < abilities.InlineSize(); ++i)
        scriptValues[i] = abilities[i];
    ScriptArray *param = new ScriptArray(&scriptValues);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return Scripting::VMError::StackOverflow;
    delete param;
    return 0;
}

// From src/Scripting/0x00673280_ScriptCommand_COMMANDMOVETOMULTILOCATIONS.cpp
// FUNCTION: 0x00673280 CVirtualMachineCommands::COMMANDMOVETOMULTILOCATIONS
int CVirtualMachineCommands::COMMANDMOVETOMULTILOCATIONS(int, int)
{
    CDataArrays *data = 0;
    ScriptArray *arr = 0;
    if (g_pVirtualMachine->StackPopArray(&arr) == 0)
        return Scripting::VMError::StackUnderflow;
    int b;
    ScriptArray::StructureArray *elems;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return Scripting::VMError::StackUnderflow;
    int c = 0;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return Scripting::VMError::StackUnderflow;

    int count = arr->Size();
    elems = arr->GetStructureVector();
    AIMaster *master = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = master->commandHandler;
    Command *cmd = 0;
    if (handler != 0)
    {
        cmd = handler->NewCommand();
        data = new CDataArrays();
        cmd->SetType(ScriptConst::COMMAND_TYPE_MOVE_TO_POINTS);
        cmd->data = data;
        for (int i = 0; i < count; ++i)
        {
            const CScriptLocation *loc = static_cast<const CScriptLocation *>(*elems->At(i));
            if (loc != 0)
            {
                Math::Vector4f v;
                v.x = loc->position.x;
                v.y = loc->position.y;
                v.z = loc->position.z;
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
    if (g_pVirtualMachine->StackPushEngineStructure(StructureKind::Command, cmd) == 0)
        return Scripting::VMError::StackOverflow;
    if (elems != 0)
        elems->DeleteAll(false);
    if (arr != 0)
    {
        delete arr;
        arr = 0;
    }
    ReleaseCommand(&cmd);
    return 0;
}

// From src/Scripting/0x006734B0_ScriptCommand_GETABILITIESDUETOAOES.cpp
// FUNCTION: 0x006734B0 CVirtualMachineCommands::GETABILITIESDUETOAOES
int CVirtualMachineCommands::GETABILITIESDUETOAOES(int, int)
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
                CCAreaOfEffectObject *aoe = g_clientExoApp->GetAreaOfEffectObjectById((*triggers)[i]);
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

// FUNCTION: 0x00673630 CVirtualMachineCommands::CREATEITEMONOBJECT
int CVirtualMachineCommands::CREATEITEMONOBJECT(int, int argc)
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
            if (CCItem::CreateItemsFromTemplate(resName, tag, args[0], &bc))
            {
                for (unsigned int i = 0; i < bc.size(); ++i)
                {
                    bool interactive = args[3] != 0;
                    CCItem **e = bc.At(i);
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

// FUNCTION: 0x00673940 CVirtualMachineCommands::REMOVEEFFECTSBYPARAMETERS
int CVirtualMachineCommands::REMOVEEFFECTSBYPARAMETERS(int, int)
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
    EffectsHolder *holder = obj->AsEffectsHolder();
    if (holder == 0)
        return 0;
    EffectMatcherVector matchers(0);
    if (typeValue != 0)
    {
        matchers.push_back(EffectMatcher(&EffectMatcherVector::TypeIs, typeValue, false));
    }
    if (abilityValue > 0)
    {
        matchers.push_back(EffectMatcher(&EffectMatcherVector::AbilityIs, abilityValue, false));
    }
    if (creatorValue != -1)
    {
        matchers.push_back(EffectMatcher(&EffectMatcherVector::CreatorIs, creatorValue, false));
    }
    holder->RemoveMatchingEffects(&matchers, false);
    return 0;
}

// FUNCTION: 0x00673AB0 CVirtualMachineCommands::REMOVEALLEFFECTS
int CVirtualMachineCommands::REMOVEALLEFFECTS(int, int)
{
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
        EffectsHolder *holder = obj->AsEffectsHolder();
        if (holder != 0)
        {
            EffectMatcherVector matchers(0);
            if (ignoreDeath != 0)
                matchers.PushBackMatcher(&EffectMatcherVector::IgnoreDeathIs, 0, false);
            if (injury != 0)
            {
                matchers.push_back(EffectMatcher(&EffectMatcherVector::AbilityIsInjury, 0, true));
            }
            holder->RemoveMatchingEffects(&matchers, false);
        }
    }
    return 0;
}

// FUNCTION: 0x00673BE0
int CVirtualMachineCommands::GETITEMVFXS(int, int)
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
// FUNCTION: 0x00673D70 CVirtualMachineCommands::GetEffectsOrHasEffects
int CVirtualMachineCommands::GetEffectsOrHasEffects(int effectType, int argc)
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
        holder = go->AsEffectsHolder();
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
int CVirtualMachineCommands::GETEFFECTSBYCREATOR(int, int argumentCount)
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
        area = object->AsArea();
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
            EffectsHolder *holder = member->AsEffectsHolder();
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
    push_back(EffectMatcher(testFunction, value, flag));
}

// From src/Scripting/0x00674260_ScriptCommand_GETITEMPROPERTIES.cpp
// FUNCTION: 0x00674260 CVirtualMachineCommands::GETITEMPROPERTIES
int CVirtualMachineCommands::GETITEMPROPERTIES(int, int)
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

// FUNCTION: 0x006743A0 CVirtualMachineCommands::GETCONDITIONEDABILITIES
int CVirtualMachineCommands::GETCONDITIONEDABILITIES(int, int)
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
        stats->ForScript_GetConditionedAbilities(&abilities, conditions);
    }
    p = new ScriptArray(&abilities);
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return Scripting::VMError::StackOverflow;
    delete p;
    return 0;
}

// FUNCTION: 0x006744E0 ChunkPool<Command>::Grow

// From src/Scripting/0x00674590_ScriptCommand_REMOVEEFFECT.cpp
// FUNCTION: 0x00674590 CVirtualMachineCommands::REMOVEEFFECT
int CVirtualMachineCommands::REMOVEEFFECT(int, int)
{
    int objId;
    CGameEffect *obj = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return Scripting::VMError::StackUnderflow;
    if (g_pVirtualMachine->StackPopEngineStructure(StructureKind::Effect, &obj) == 0)
        return Scripting::VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById(objId);
    EffectsHolder *h = go->AsEffectsHolder();
    if (h != 0 && obj != 0 && obj->durationType != ScriptConst::EFFECT_DURATION_TYPE_DEATH && obj->durationType != 5)
    {
        h->RemoveMatchingEffects(&EffectMatcherVector(&EffectMatcherVector::IdIs, obj->id, false), false);
    }
    if (obj != 0)
    {
        delete obj;
    }
    return 0;
}

static inline unsigned int *ElementOrDefault(ECBase::ECDynArray<unsigned int> *objects, unsigned int index)
{
    if (index < objects->InlineSize())
    {
        if (!(index < objects->InlineSize()))
            _invalid_parameter_noinfo();
        return &objects->RawFirst()[index];
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x00674690 CVirtualMachineCommands::REMOVEEFFECTSBYCREATOR
int CVirtualMachineCommands::REMOVEEFFECTSBYCREATOR(int, int)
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
        for (unsigned i = 0; i < areaVec->size(); ++i)
        {
            unsigned int *elem = ElementOrDefault(areaVec, i);
            CCObject *o2 = g_clientExoApp->GetObjectById(*elem);
            if (o2 != 0)
            {
                EffectMatcherVector matchers(&EffectMatcherVector::CreatorIs, creator, false);

                if (ability != 0)
                {
                    matchers.push_back(EffectMatcher(&EffectMatcherVector::AbilityIs, ability, false));
                }
                o2->RemoveMatchingEffects(&matchers, false);
            }
        }
    }
    return 0;
}

// From src/Scripting/0x006747F0_ScriptCommand_REMOVEITEMVFX.cpp
// FUNCTION: 0x006747F0 CVirtualMachineCommands::REMOVEITEMVFX
int CVirtualMachineCommands::REMOVEITEMVFX(int, int)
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
        EffectMatcherVector filter(&EffectMatcherVector::TypeIs, 4, false);
        filter.push_back(EffectMatcher(&EffectMatcherVector::IdIs, id, false));
        item->immediate = true;
        item->RemoveMatchingEffects(&filter, false);
        item->immediate = false;
    }
    return 0;
}

// FUNCTION: 0x006748E0 CVirtualMachineCommands::REMOVEALLITEMVFXS
int CVirtualMachineCommands::REMOVEALLITEMVFXS(int, int)
{
    int id;
    if (!g_pVirtualMachine->StackPopObject(&id))
        return Scripting::VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item)
    {
        item->immediate = true;
        item->RemoveMatchingEffects(&EffectMatcherVector(&EffectMatcherVector::TypeIs, 4, false), false);
        item->immediate = false;
    }
    return 0;
}

// FUNCTION: 0x006749A0 ChunkPool<Command>::Acquire

// FUNCTION: 0x00674A90 ChunkPool<Command>::AcquireAndInit

// FUNCTION: 0x00674AF0
void *CVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void *source)
{
    if (structureType == StructureKind::Event)
    {
        return source ? new CScriptEvent(*static_cast<const CScriptEvent *>(source)) : 0;
    }
    if (structureType == StructureKind::Location)
    {
        return source ? new CScriptLocation(*static_cast<const CScriptLocation *>(source)) : 0;
    }
    if (structureType == StructureKind::Command)
    {
        if (!source)
            return 0;
        CSCommandHandler *handler = g_clientExoApp->aiMaster->commandHandler;
        if (!handler)
            return 0;
        Command *command = handler->pool.AcquireAndInit();
        command->CopyFrom(static_cast<const Command *>(source));
        return command;
    }
    if (structureType == StructureKind::Effect || structureType == StructureKind::ItemProperty)
    {
        return source ? new CGameEffect(*EffectStructure(source)) : 0;
    }
    return structureType == StructureKind::Player ? source : 0;
}

// From src/Scripting/0x00674C80_ScriptCommand_SETAPPEARANCETYPE.cpp
// FUNCTION: 0x00674C80 CVirtualMachineCommands::SETAPPEARANCETYPE
int CVirtualMachineCommands::SETAPPEARANCETYPE(int, int argc)
{
    int objectId = -1;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return Scripting::VMError::StackUnderflow;
    int type = 0;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return Scripting::VMError::StackUnderflow;
    int subType = 0;
    if (argc >= 3 && g_pVirtualMachine->StackPopInteger(&subType) == 0)
        return Scripting::VMError::StackUnderflow;
    if (type != -1 && type <= 0)
        return 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature == 0)
        return 0;
    CAppearance *app = creature->appearance;
    if (app == 0)
        return 0;
    if (subType != 0 && type > 0)
        app->SetOriginalType(type);
    if (static_cast<unsigned short>(type) != app->GetAppearanceType())
    {
        CAppearance *newApp = new CAppearance();
        newApp->CopyFrom(app);
        if (type == -1)
        {
            newApp->SizeFromAprBase(app->GetOriginalAppearanceType());
        }
        else
        {
            newApp->SizeFromAprBase(type);
            Multithreading::SynchSafePointer<GraphicsStructures::Morph> ref(0);
            newApp->morphRef = ref;
        }
        bool compatible = true;
        if (creature->GetAnimation())
        {
            unsigned char flags = creature->GetAnimation()->flags;
            if (!(flags & newApp->GetModelKind(0)))
                compatible = false;
        }
        if (compatible)
        {
            if (creature->modelBuildAllowed)
            {
                creature->SetAppearance(newApp, false, false, false);
            }
            else
            {
                creature->appearance->SizeFromAprBase(newApp->GetAppearanceType());
                Multithreading::SynchSafePointer<GraphicsStructures::Morph> ref2(0);
                CAppearance *appearance = creature->appearance;
                appearance->morphRef = ref2;
            }
        }
        delete newApp;
    }
    return 0;
}

// From src/Scripting/0x00674E90_ScriptCommand_READINIENTRY.cpp
// FUNCTION: 0x00674E90 CVirtualMachineCommands::READINIENTRY
int CVirtualMachineCommands::READINIENTRY(int, int)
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
        ECBase::ECString path = g_ClientOptions->settingsDirectory + L"DragonAge.ini";
        if (!ini.ReadIniString(value, path, section, key))
        {
            value = "";
        }
        static ECBase::ECString g_debugOptionsKey(L"DebugOptions");
        static ECBase::ECString g_skipCharGenKey(L"SkipCharGen");
        if (GetEclipseGame()->startupCutsceneRequested != 0 && section.EqualsNoCase(g_debugOptionsKey) &&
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

// Slots 0xE2 through 0xE8 share a return-zero handler folded at 0x00A21F90.
int CVirtualMachineCommands::IgnoreCommand(int, int)
{
    return 0;
}

// FUNCTION: 0x00675210
void CVirtualMachineCommands::InitializeCommands()
{
    commandTable = new CommandHandler[NUM_COMMANDS];
    const int commandCount = NUM_COMMANDS;
    for (int i = 0; i < commandCount; ++i)
    {
        commandTable[i] = 0;
    }
    Register(0, &CVirtualMachineCommands::PRINTINTEGER, "COMMAND_PRINTINTEGER");
    Register(1, &CVirtualMachineCommands::PRINTFLOAT, "COMMAND_PRINTFLOAT");
    Register(2, &CVirtualMachineCommands::PRINTSTRING, "COMMAND_PRINTSTRING");
    Register(3, &CVirtualMachineCommands::PRINTOBJECT, "COMMAND_PRINTOBJECT");
    Register(4, &CVirtualMachineCommands::PRINTVECTOR, "COMMAND_PRINTVECTOR");
    Register(5, &CVirtualMachineCommands::PRINTTOLOG, "COMMAND_PRINTTOLOG");
    Register(0x8f, &CVirtualMachineCommands::LOGTRACE, "COMMAND_LOGTRACE");
    Register(0x82, &CVirtualMachineCommands::PRINTTOLOGANDFLUSH, "COMMAND_PRINTTOLOGANDFLUSH");
    Register(0x2a2, &CVirtualMachineCommands::IgnoreString, "COMMAND_WARNING");
    Register(0x2a8, &CVirtualMachineCommands::PROBE, "COMMAND_PROBE");
    Register(0x2c1, &CVirtualMachineCommands::GETTIME, "COMMAND_GETTIME");
    Register(0xb0, &CVirtualMachineCommands::GETLOWRESTIMER, "COMMAND_GETLOWRESTIMER");
    Register(0x51, &CVirtualMachineCommands::PRINTTOSCREEN, "COMMAND_PRINTTOSCREEN");
    Register(0x52, &CVirtualMachineCommands::PRINTTOLOGWINDOW, "COMMAND_PRINTTOLOGWINDOW");
    Register(0x2dd, &CVirtualMachineCommands::PRINTRESOURCE, "COMMAND_PRINTRESOURCE");
    Register(0xae, &CVirtualMachineCommands::IgnoreString, "COMMAND_SENDTORUNDB");
    Register(0xaf, &CVirtualMachineCommands::SENDGAMEEVENTTORUNDB, "COMMAND_SENDGAMEEVENTTORUNDB");
    Register(599, &CVirtualMachineCommands::TAKESCREENSHOT, "COMMAND_TAKESCREENSHOT");
    Register(0x334, &CVirtualMachineCommands::SCREENSHOT, "COMMAND_SCREENSHOT");
    Register(0x14b, &CVirtualMachineCommands::GETDEBUGHELPERSENABLED, "COMMAND_GETDEBUGHELPERSENABLED");
    Register(6, &CVirtualMachineCommands::ASSIGNFUNCTION, "COMMAND_ASSIGNFUNCTION");
    Register(7, &CVirtualMachineCommands::DELAYFUNCTION, "COMMAND_DELAYFUNCTION");
    Register(8, &CVirtualMachineCommands::EXECUTESCRIPT, "COMMAND_EXECUTESCRIPT");
    Register(9, &CVirtualMachineCommands::GETM2DASTRING, "COMMAND_GETM2DASTRING");
    Register(0xd, &CVirtualMachineCommands::GETM2DARESOURCE, "COMMAND_GETM2DARESOURCE");
    Register(0x29b, &CVirtualMachineCommands::GETM2DAINT, "COMMAND_GETM2DAINT");
    Register(0x8a, &CVirtualMachineCommands::GETM2DAFLOAT, "COMMAND_GETM2DAFLOAT");
    Register(0xb, &CVirtualMachineCommands::GETM2DAROWS, "COMMAND_GETM2DAROWS");
    Register(0xc, &CVirtualMachineCommands::GETM2DACOLUMNS, "COMMAND_GETM2DACOLUMNS");
    Register(0xe, &CVirtualMachineCommands::GETTLKTABLESTRING, "COMMAND_GETTLKTABLESTRING");
    Register(0xf, &CVirtualMachineCommands::GETGAMEDIFFICULTY, "COMMAND_GETGAMEDIFFICULTY");
    Register(0x353, &CVirtualMachineCommands::GETGRAPHICSDETAILLEVEL, "COMMAND_GETGRAPHICSDETAILLEVEL");
    Register(0x10, &CVirtualMachineCommands::DEBUGSPAWNDEBUGGER, "COMMAND_DEBUGSPAWNDEBUGGER");
    Register(0x2c0, &CVirtualMachineCommands::CONSOLECOMMAND, "COMMAND_CONSOLECOMMAND");
    Register(0x91, &CVirtualMachineCommands::GETCURRENTSCRIPTNAME, "COMMAND_GETCURRENTSCRIPTNAME");
    Register(0x134, &CVirtualMachineCommands::GETCURRENTSCRIPTRESOURCE, "COMMAND_GETCURRENTSCRIPTRESOURCE");
    Register(0x25a, &CVirtualMachineCommands::GETGAMEPLOTASSIST, "COMMAND_GETGAMEPLOTASSIST");
    Register(0x349, &CVirtualMachineCommands::GETHASHEDM2DAINT, "COMMAND_GETHASHEDM2DAINT");
    Register(0x358, &CVirtualMachineCommands::GETM2DAROWIDFROMROWINDEX, "COMMAND_GETM2DAROWIDFROMROWINDEX");
    Register(0x11, &CVirtualMachineCommands::GETFACING, "COMMAND_GETFACING");
    Register(0x12, &CVirtualMachineCommands::SETFACING, "COMMAND_SETFACING");
    Register(0x290, &CVirtualMachineCommands::GETORIENTATION, "COMMAND_GETORIENTATION");
    Register(0x291, &CVirtualMachineCommands::SETORIENTATION, "COMMAND_SETORIENTATION");
    Register(0x15, &CVirtualMachineCommands::GETPOSITION, "COMMAND_GETPOSITION");
    Register(0x16, &CVirtualMachineCommands::SETPOSITION, "COMMAND_SETPOSITION");
    Register(0x17, &CVirtualMachineCommands::SETFACINGPOSITION, "COMMAND_SETFACINGPOSITION");
    Register(0x18, &CVirtualMachineCommands::SETFACINGOBJECT, "COMMAND_SETFACINGOBJECT");
    Register(0xa1, &CVirtualMachineCommands::GETANGLEBETWEENOBJECTS, "COMMAND_GETANGLEBETWEENOBJECTS");
    Register(0x19, &CVirtualMachineCommands::RANDOM, "COMMAND_RANDOM");
    Register(0x2ff, &CVirtualMachineCommands::RANDOMFLOAT, "COMMAND_RANDOMFLOAT");
    Register(0x1a, &CVirtualMachineCommands::ABS, "COMMAND_ABS");
    Register(0x1b, &CVirtualMachineCommands::FABS, "COMMAND_FABS");
    Register(0x1c, &CVirtualMachineCommands::COS, "COMMAND_COS");
    Register(0x1d, &CVirtualMachineCommands::SIN, "COMMAND_SIN");
    Register(0x1e, &CVirtualMachineCommands::TAN, "COMMAND_TAN");
    Register(0x1f, &CVirtualMachineCommands::ACOS, "COMMAND_ACOS");
    Register(0x20, &CVirtualMachineCommands::ASIN, "COMMAND_ASIN");
    Register(0x21, &CVirtualMachineCommands::ATAN, "COMMAND_ATAN");
    Register(0x22, &CVirtualMachineCommands::LOG, "COMMAND_LOG");
    Register(0x23, &CVirtualMachineCommands::POW, "COMMAND_POW");
    Register(0x24, &CVirtualMachineCommands::SQRT, "COMMAND_SQRT");
    Register(0x25, &CVirtualMachineCommands::GETDISTANCEBETWEENOBJECTS, "COMMAND_GETDISTANCEBETWEENOBJECTS");
    Register(0x26, &CVirtualMachineCommands::GETDISTANCEBETWEENLOCATIONS, "COMMAND_GETDISTANCEBETWEENLOCATIONS");
    Register(0x27, &CVirtualMachineCommands::INTRIGGER, "COMMAND_INTRIGGER");
    Register(0x28, &CVirtualMachineCommands::ISVECTOREMPTY, "COMMAND_ISVECTOREMPTY");
    Register(0x29, &CVirtualMachineCommands::VECTOR, "COMMAND_VECTOR");
    Register(0x2a, &CVirtualMachineCommands::GETVECTORMAGNITUDE, "COMMAND_GETVECTORMAGNITUDE");
    Register(0x2b, &CVirtualMachineCommands::GETVECTORNORMALIZE, "COMMAND_GETVECTORNORMALIZE");
    Register(0x2c, &CVirtualMachineCommands::ANGLETOVECTOR, "COMMAND_ANGLETOVECTOR");
    Register(0x2d, &CVirtualMachineCommands::VECTORTOANGLE, "COMMAND_VECTORTOANGLE");
    Register(0x2e, &CVirtualMachineCommands::CHECKLINEOFSIGHTOBJECT, "COMMAND_CHECKLINEOFSIGHTOBJECT");
    Register(0x2f, &CVirtualMachineCommands::CHECKLINEOFSIGHTPOSITION, "COMMAND_CHECKLINEOFSIGHTPOSITION");
    Register(0x30, &CVirtualMachineCommands::INTTOFLOAT, "COMMAND_INTTOFLOAT");
    Register(0x31, &CVirtualMachineCommands::FLOATTOINT, "COMMAND_FLOATTOINT");
    Register(0x32, &CVirtualMachineCommands::INTTOSTRING, "COMMAND_INTTOSTRING");
    Register(0x95, &CVirtualMachineCommands::TOSTRING, "COMMAND_TOSTRING");
    Register(0x33, &CVirtualMachineCommands::StringToInt, "COMMAND_STRINGTOINT");
    Register(0x34, &CVirtualMachineCommands::FLOATTOSTRING, "COMMAND_FLOATTOSTRING");
    Register(0x35, &CVirtualMachineCommands::STRINGTOFLOAT, "COMMAND_STRINGTOFLOAT");
    Register(0x36, &CVirtualMachineCommands::OBJECTTOSTRING, "COMMAND_OBJECTTOSTRING");
    Register(0x37, &CVirtualMachineCommands::VECTORTOSTRING, "COMMAND_VECTORTOSTRING");
    Register(0x38, &CVirtualMachineCommands::STRINGTOVECTOR, "COMMAND_STRINGTOVECTOR");
    Register(0x39, &CVirtualMachineCommands::INTTOHEXSTRING, "COMMAND_INTTOHEXSTRING");
    Register(0x3a, &CVirtualMachineCommands::StringToInt, "COMMAND_HEXSTRINGTOINT");
    Register(0x3b, &CVirtualMachineCommands::CHARTOINT, "COMMAND_CHARTOINT");
    Register(0x3c, &CVirtualMachineCommands::INTTOCHAR, "COMMAND_INTTOCHAR");
    Register(0x3d, &CVirtualMachineCommands::FEETTOMETERS, "COMMAND_FEETTOMETERS");
    Register(0x3e, &CVirtualMachineCommands::YARDSTOMETERS, "COMMAND_YARDSTOMETERS");
    Register(0x2dc, &CVirtualMachineCommands::RESOURCETOSTRING, "COMMAND_RESOURCETOSTRING");
    Register(0x17f, &CVirtualMachineCommands::SPLITSTRING, "COMMAND_SPLITSTRING");
    Register(0x3f, &CVirtualMachineCommands::GETLOCALINT, "COMMAND_GETLOCALINT");
    Register(0x40, &CVirtualMachineCommands::SETLOCALINT, "COMMAND_SETLOCALINT");
    Register(0x42, &CVirtualMachineCommands::GETLOCALFLOAT, "COMMAND_GETLOCALFLOAT");
    Register(0x43, &CVirtualMachineCommands::SETLOCALFLOAT, "COMMAND_SETLOCALFLOAT");
    Register(0x45, &CVirtualMachineCommands::GETLOCALSTRING, "COMMAND_GETLOCALSTRING");
    Register(0x46, &CVirtualMachineCommands::SETLOCALSTRING, "COMMAND_SETLOCALSTRING");
    Register(0x48, &CVirtualMachineCommands::GETLOCALOBJECT, "COMMAND_GETLOCALOBJECT");
    Register(0x49, &CVirtualMachineCommands::SETLOCALOBJECT, "COMMAND_SETLOCALOBJECT");
    Register(0x4b, &CVirtualMachineCommands::GETLOCALLOCATION, "COMMAND_GETLOCALLOCATION");
    Register(0x4c, &CVirtualMachineCommands::SETLOCALLOCATION, "COMMAND_SETLOCALLOCATION");
    Register(0x4e, &CVirtualMachineCommands::GETLOCALPLAYER, "COMMAND_GETLOCALPLAYER");
    Register(0x4f, &CVirtualMachineCommands::SETLOCALPLAYER, "COMMAND_SETLOCALPLAYER");
    Register(0x54, &CVirtualMachineCommands::GETLOCALEVENT, "COMMAND_GETLOCALEVENT");
    Register(0x55, &CVirtualMachineCommands::SETLOCALEVENT, "COMMAND_SETLOCALEVENT");
    Register(0x57, &CVirtualMachineCommands::GETLOCALCOMMAND, "COMMAND_GETLOCALCOMMAND");
    Register(0x58, &CVirtualMachineCommands::SETLOCALCOMMAND, "COMMAND_SETLOCALCOMMAND");
    Register(0x5a, &CVirtualMachineCommands::GETLOCALEFFECT, "COMMAND_GETLOCALEFFECT");
    Register(0x5b, &CVirtualMachineCommands::SETLOCALEFFECT, "COMMAND_SETLOCALEFFECT");
    Register(0x5d, 0, "COMMAND_GETLOCALITEMPROPERTY");
    Register(0x5e, 0, "COMMAND_SETLOCALITEMPROPERTY");
    Register(0x2e0, &CVirtualMachineCommands::GETLOCALRESOURCE, "COMMAND_GETLOCALRESOURCE");
    Register(0x2e1, &CVirtualMachineCommands::SETLOCALRESOURCE, "COMMAND_SETLOCALRESOURCE");
    Register(0x60, &CVirtualMachineCommands::GETSTRINGLENGTH, "COMMAND_GETSTRINGLENGTH");
    Register(0x61, &CVirtualMachineCommands::STRINGUPPERCASE, "COMMAND_STRINGUPPERCASE");
    Register(0x62, &CVirtualMachineCommands::STRINGLOWERCASE, "COMMAND_STRINGLOWERCASE");
    Register(99, &CVirtualMachineCommands::STRINGRIGHT, "COMMAND_STRINGRIGHT");
    Register(100, &CVirtualMachineCommands::STRINGLEFT, "COMMAND_STRINGLEFT");
    Register(0x65, &CVirtualMachineCommands::INSERTSTRING, "COMMAND_INSERTSTRING");
    Register(0x66, &CVirtualMachineCommands::SUBSTRING, "COMMAND_SUBSTRING");
    Register(0x67, &CVirtualMachineCommands::FINDSUBSTRING, "COMMAND_FINDSUBSTRING");
    Register(0x68, &CVirtualMachineCommands::ISSTRINGEMPTY, "COMMAND_ISSTRINGEMPTY");
    Register(0xb3, &CVirtualMachineCommands::GETSTRINGBYSTRID, "COMMAND_GETSTRINGBYSTRID");
    Register(0x69, &CVirtualMachineCommands::SIGNALEVENT, "COMMAND_SIGNALEVENT");
    Register(0x6a, &CVirtualMachineCommands::EVENT, "COMMAND_EVENT");
    Register(0x6b, &CVirtualMachineCommands::ISEVENTVALID, "COMMAND_ISEVENTVALID");
    Register(0x6c, &CVirtualMachineCommands::GETCURRENTEVENT, "COMMAND_GETCURRENTEVENT");
    Register(0x6d, &CVirtualMachineCommands::GETEVENTCREATOR, "COMMAND_GETEVENTCREATOR");
    Register(0x6e, &CVirtualMachineCommands::SETEVENTCREATOR, "COMMAND_SETEVENTCREATOR");
    Register(0x6f, &CVirtualMachineCommands::GETEVENTTYPE, "COMMAND_GETEVENTTYPE");
    Register(0x70, &CVirtualMachineCommands::SETEVENTTYPE, "COMMAND_SETEVENTTYPE");
    Register(0x71, &CVirtualMachineCommands::GETEVENTINTEGER, "COMMAND_GETEVENTINTEGER");
    Register(0x72, &CVirtualMachineCommands::SETEVENTINTEGER, "COMMAND_SETEVENTINTEGER");
    Register(0x73, &CVirtualMachineCommands::GETEVENTFLOAT, "COMMAND_GETEVENTFLOAT");
    Register(0x74, &CVirtualMachineCommands::SETEVENTFLOAT, "COMMAND_SETEVENTFLOAT");
    Register(0x75, &CVirtualMachineCommands::GETEVENTOBJECT, "COMMAND_GETEVENTOBJECT");
    Register(0x76, &CVirtualMachineCommands::SETEVENTOBJECT, "COMMAND_SETEVENTOBJECT");
    Register(0x77, &CVirtualMachineCommands::GETEVENTSTRING, "COMMAND_GETEVENTSTRING");
    Register(0x78, &CVirtualMachineCommands::SETEVENTSTRING, "COMMAND_SETEVENTSTRING");
    Register(0x83, &CVirtualMachineCommands::GETEVENTLOCATION, "COMMAND_GETEVENTLOCATION");
    Register(0x84, &CVirtualMachineCommands::SETEVENTLOCATION, "COMMAND_SETEVENTLOCATION");
    Register(0x2df, &CVirtualMachineCommands::GETEVENTRESOURCE, "COMMAND_GETEVENTRESOURCE");
    Register(0x2de, &CVirtualMachineCommands::SETEVENTRESOURCE, "COMMAND_SETEVENTRESOURCE");
    Register(0x79, &CVirtualMachineCommands::HANDLEEVENT, "COMMAND_HANDLEEVENT");
    Register(0x7a, &CVirtualMachineCommands::SETEVENTSCRIPT, "COMMAND_SETEVENTSCRIPT");
    Register(0x7b, &CVirtualMachineCommands::ENABLEEVENT, "COMMAND_ENABLEEVENT");
    Register(0x7c, &CVirtualMachineCommands::REGISTEREVENTLISTENER, "COMMAND_REGISTEREVENTLISTENER");
    Register(0x7d, &CVirtualMachineCommands::UNREGISTEREVENTLISTENER, "COMMAND_UNREGISTEREVENTLISTENER");
    Register(0x7e, &CVirtualMachineCommands::GETEVENTTARGET, "COMMAND_GETEVENTTARGET");
    Register(0x80, &CVirtualMachineCommands::DELAYEVENT, "COMMAND_DELAYEVENT");
    Register(0x85, &CVirtualMachineCommands::HANDLEEVENT_STRING, "COMMAND_HANDLEEVENT_STRING");
    Register(0xce, &CVirtualMachineCommands::ISOBJECTVALID, "COMMAND_ISOBJECTVALID");
    Register(0xcf, &CVirtualMachineCommands::GETOBJECTTYPE, "COMMAND_GETOBJECTTYPE");
    Register(0xd0, &CVirtualMachineCommands::GETRESREF, "COMMAND_GETRESREF");
    Register(0x346, &CVirtualMachineCommands::GETNAMESTRREF, "COMMAND_GETNAMESTRREF");
    Register(0xd1, &CVirtualMachineCommands::GETTAG, "COMMAND_GETTAG");
    Register(0xd2, &CVirtualMachineCommands::SETTAG, "COMMAND_SETTAG");
    Register(0x132, &CVirtualMachineCommands::CREATEOBJECT, "COMMAND_CREATEOBJECT");
    Register(0xd3, &CVirtualMachineCommands::GETOBJECTBYTAG, "COMMAND_GETOBJECTBYTAG");
    Register(0xd4, &CVirtualMachineCommands::CREATEITEMONOBJECT, "COMMAND_CREATEITEMONOBJECT");
    Register(0xd5, &CVirtualMachineCommands::CREATEPOOL, "COMMAND_CREATEPOOL");
    Register(0xd6, &CVirtualMachineCommands::DESTROYOBJECT, "COMMAND_DESTROYOBJECT");
    Register(0xd7, &CVirtualMachineCommands::ISDESTROYABLE, "COMMAND_ISDESTROYABLE");
    Register(0xd8, &CVirtualMachineCommands::SETDESTROYABLE, "COMMAND_SETDESTROYABLE");
    Register(0xd9, &CVirtualMachineCommands::ISPLOT, "COMMAND_ISPLOT");
    Register(0xda, &CVirtualMachineCommands::SETPLOT, "COMMAND_SETPLOT");
    Register(0xdb, &CVirtualMachineCommands::ISIMMORTAL, "COMMAND_ISIMMORTAL");
    Register(0xdc, &CVirtualMachineCommands::SETIMMORTAL, "COMMAND_SETIMMORTAL");
    Register(0xdd, &CVirtualMachineCommands::GETAILEVEL, "COMMAND_GETAILEVEL");
    Register(0xde, &CVirtualMachineCommands::SETAILEVEL, "COMMAND_SETAILEVEL");
    Register(0xdf, &CVirtualMachineCommands::GetAreaOrAttackTarget, "COMMAND_GETAREA");
    Register(0xe0, &CVirtualMachineCommands::GETMODULE, "COMMAND_GETMODULE");
    Register(COMMAND_ISITEMIDENTIFIED, &CVirtualMachineCommands::IgnoreCommand, "COMMAND_ISITEMIDENTIFIED");
    Register(COMMAND_SETITEMIDENTIFIED, &CVirtualMachineCommands::IgnoreCommand, "COMMAND_SETITEMIDENTIFIED");
    Register(COMMAND_GETITEMIDENTIFYLOREDIFFICULTY, &CVirtualMachineCommands::IgnoreCommand,
             "COMMAND_GETITEMIDENTIFYLOREDIFFICULTY");
    Register(COMMAND_SETITEMIDENTIFYLOREDIFFICULTY, &CVirtualMachineCommands::IgnoreCommand,
             "COMMAND_SETITEMIDENTIFYLOREDIFFICULTY");
    Register(COMMAND_RESTOREOBJECT, &CVirtualMachineCommands::IgnoreCommand, "COMMAND_RESTOREOBJECT");
    Register(COMMAND_GETCREATURESTEALTHMODE, &CVirtualMachineCommands::IgnoreCommand, "COMMAND_GETCREATURESTEALTHMODE");
    Register(COMMAND_ISCREATURESKILLSUCCESSFUL, &CVirtualMachineCommands::IgnoreCommand,
             "COMMAND_ISCREATURESKILLSUCCESSFUL");
    Register(0x2db, &CVirtualMachineCommands::ISCONJURING, "COMMAND_ISCONJURING");
    Register(0x8d, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETACTIVE");
    Register(0x8c, &CVirtualMachineCommands::SETACTIVE, "COMMAND_SETACTIVE");
    Register(0x18a, &CVirtualMachineCommands::SetAttackOrAimLoopDuration, "COMMAND_SETAIMLOOPDURATION");
    Register(0x161, &CVirtualMachineCommands::SetAttackOrAimLoopDuration, "COMMAND_SETATTACKDURATION");
    Register(0x2a1, &CVirtualMachineCommands::FilterOrGetObjectsInShape, "COMMAND_GETALLOBJECTSINSHAPE");
    Register(0xc5, &CVirtualMachineCommands::FilterOrGetObjectsInShape, "COMMAND_FILTEROBJECTSINSHAPE");
    Register(0xcd, &CVirtualMachineCommands::GETCREATURESINMELEERING, "COMMAND_GETCREATURESINMELEERING");
    Register(0x25e, &CVirtualMachineCommands::GETMELEERINGPOSITION, "COMMAND_GETMELEERINGPOSITION");
    Register(0xc4, &CVirtualMachineCommands::PLAYOVERLAYANIMATION, "COMMAND_PLAYOVERLAYANIMATION");
    Register(0xbb, &CVirtualMachineCommands::SETFORCEVISIBLE, "COMMAND_SETFORCEVISIBLE");
    Register(0xc1, &CVirtualMachineCommands::FireProjectile, "COMMAND_FIREPROJECTILE");
    Register(0x172, &CVirtualMachineCommands::FireProjectile, "COMMAND_FIREHOMINGPROJECTILE");
    Register(0x173, &CVirtualMachineCommands::SETPROJECTILEIMPACTEVENT, "COMMAND_SETPROJECTILEIMPACTEVENT");
    Register(0x2a4, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETINTERACTIVE");
    Register(0x2a5, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETINTERACTIVE");
    Register(0x16b, &CVirtualMachineCommands::GETISHUMANOID, "COMMAND_GETISHUMANOID");
    Register(0x182, &CVirtualMachineCommands::SCALEEQUIPPEDITEMS, "COMMAND_SCALEEQUIPPEDITEMS");
    Register(0x184, &CVirtualMachineCommands::ISMOVING, "COMMAND_ISMOVING");
    Register(0xcc, &CVirtualMachineCommands::UPDATETHREATTABLE, "COMMAND_UPDATETHREATTABLE");
    Register(0xcb, &CVirtualMachineCommands::CLEARENEMYTHREAT, "COMMAND_CLEARENEMYTHREAT");
    Register(0xca, &CVirtualMachineCommands::CLEARTHREATTABLE, "COMMAND_CLEARTHREATTABLE");
    Register(0xc9, &CVirtualMachineCommands::GETTHREATTABLESIZE, "COMMAND_GETTHREATTABLESIZE");
    Register(200, &CVirtualMachineCommands::GETTHREATENEMY, "COMMAND_GETTHREATENEMY");
    Register(199, &CVirtualMachineCommands::GETTHREATVALUEBYINDEX, "COMMAND_GETTHREATVALUEBYINDEX");
    Register(0xc6, &CVirtualMachineCommands::GETTHREATVALUEBYOBJECTID, "COMMAND_GETTHREATVALUEBYOBJECTID");
    Register(0xe9, &CVirtualMachineCommands::GETHEALTH, "COMMAND_GETHEALTH");
    Register(0xea, &CVirtualMachineCommands::SETHEALTH, "COMMAND_SETHEALTH");
    Register(0xeb, &CVirtualMachineCommands::GETMAXHEALTH, "COMMAND_GETMAXHEALTH");
    Register(0xec, &CVirtualMachineCommands::SETMAXHEALTH, "COMMAND_SETMAXHEALTH");
    Register(0xed, &CVirtualMachineCommands::ISDEAD, "COMMAND_ISDEAD");
    Register(0x146, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_HASDEATHEFFECT");
    Register(0xee, &CVirtualMachineCommands::GetCreatureManaOrStamina, "COMMAND_GETCREATURESTAMINA");
    Register(0xef, &CVirtualMachineCommands::SetCreatureManaOrStamina, "COMMAND_SETCREATURESTAMINA");
    Register(0xf0, &CVirtualMachineCommands::GetCreatureMaxManaOrStamina, "COMMAND_GETCREATUREMAXSTAMINA");
    Register(0xf1, &CVirtualMachineCommands::SetCreatureMaxManaOrStamina, "COMMAND_SETCREATUREMAXSTAMINA");
    Register(0xf2, &CVirtualMachineCommands::GetCreatureManaOrStamina, "COMMAND_GETCREATUREMANA");
    Register(0xf3, &CVirtualMachineCommands::SetCreatureManaOrStamina, "COMMAND_SETCREATUREMANA");
    Register(0xf4, &CVirtualMachineCommands::GetCreatureMaxManaOrStamina, "COMMAND_GETCREATUREMAXMANA");
    Register(0xf5, &CVirtualMachineCommands::SetCreatureMaxManaOrStamina, "COMMAND_SETCREATUREMAXMANA");
    Register(0xf8, &CVirtualMachineCommands::GETCREATUREATTRIBUTE, "COMMAND_GETCREATUREATTRIBUTE");
    Register(0x2e2, &CVirtualMachineCommands::GETCREATUREPROPERTY, "COMMAND_GETCREATUREPROPERTY");
    Register(0x2e3, &CVirtualMachineCommands::GETCREATUREPROPERTYTYPE, "COMMAND_GETCREATUREPROPERTYTYPE");
    Register(0x2e4, &CVirtualMachineCommands::SETCREATUREPROPERTY, "COMMAND_SETCREATUREPROPERTY");
    Register(0x2e5, &CVirtualMachineCommands::UPDATECREATUREPROPERTY, "COMMAND_UPDATECREATUREPROPERTY");
    Register(0xf9, 0, "COMMAND_HASSPELL");
    Register(0xfa, 0, "COMMAND_ADDSPELL");
    Register(0xfb, 0, "COMMAND_REMOVESPELL");
    Register(0xfc, &CVirtualMachineCommands::HasAddOrRemoveAbility, "COMMAND_GETHASABILITY");
    Register(0x262, &CVirtualMachineCommands::ISABILITYAVAILABLE, "COMMAND_ISABILITYAVAILABLE");
    Register(0xfd, &CVirtualMachineCommands::HasAddOrRemoveAbility, "COMMAND_ADDABILITY");
    Register(0xfe, &CVirtualMachineCommands::HasAddOrRemoveAbility, "COMMAND_REMOVEABILITY");
    Register(0x267, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETABILITYCOUNT");
    Register(0x35b, &CVirtualMachineCommands::GETABILITYLIST, "COMMAND_GETABILITYLIST");
    Register(0xff, 0, "COMMAND_GETCREATURESKILLRANK");
    Register(0x100, 0, "COMMAND_SETCREATURESKILLRANK");
    Register(0x101, 0, "COMMAND_SETCREATUREXP");
    Register(0x102, 0, "COMMAND_GETCREATUREXP");
    Register(0x103, 0, "COMMAND_ADDCREATUREXP");
    Register(0x104, 0, "COMMAND_REMOVECREATUREXP");
    Register(0x105, 0, "COMMAND_GETCREATUREALIGNMENT");
    Register(0x106, 0, "COMMAND_SETCREATUREALIGNMENT");
    Register(0xb7, &CVirtualMachineCommands::GETCREATURERANK, "COMMAND_GETCREATURERANK");
    Register(0x2fe, &CVirtualMachineCommands::SETCREATURERANK, "COMMAND_SETCREATURERANK");
    Register(0xb8, &CVirtualMachineCommands::GETCANDIEPERMANENTLY, "COMMAND_GETCANDIEPERMANENTLY");
    Register(0x2fb, &CVirtualMachineCommands::GETCOMBATANTTYPE, "COMMAND_GETCOMBATANTTYPE");
    Register(0x13b, &CVirtualMachineCommands::GETCREATURETREASURECATEGORY, "COMMAND_GETCREATURETREASURECATEGORY");
    Register(0x145, &CVirtualMachineCommands::SETCLASSRANK, "COMMAND_SETCLASSRANK");
    Register(0x26f, &CVirtualMachineCommands::GETCLASSRANK, "COMMAND_GETCLASSRANK");
    Register(0x16c, &CVirtualMachineCommands::SHOWASALLYONMAP, "COMMAND_SHOWASALLYONMAP");
    Register(0x27d, &CVirtualMachineCommands::BACKGROUNDDEFAULTSINDEX, "COMMAND_BACKGROUNDDEFAULTSINDEX");
    Register(0x107, &CVirtualMachineCommands::GETCREATUREGENDER, "COMMAND_GETCREATUREGENDER");
    Register(0x108, &CVirtualMachineCommands::SETCREATUREGENDER, "COMMAND_SETCREATUREGENDER");
    Register(0x109, 0, "COMMAND_GETCREATURESIZE");
    Register(0x10a, 0, "COMMAND_SETCREATURESIZE");
    Register(0x10b, 0, "COMMAND_GETCREATURESPEED");
    Register(0x10c, 0, "COMMAND_SETCREATURESPEED");
    Register(0x10d, &CVirtualMachineCommands::GETCREATURERACIALTYPE, "COMMAND_GETCREATURERACIALTYPE");
    Register(0x10e, &CVirtualMachineCommands::SETCREATURERACIALTYPE, "COMMAND_SETCREATURERACIALTYPE");
    Register(0x10f, 0, "COMMAND_GETCREATUREAGE");
    Register(0x110, 0, "COMMAND_SETCREATUREAGE");
    Register(0x112, 0, "COMMAND_SETCREATUREAPPEARANCE");
    Register(0x113, &CVirtualMachineCommands::GETNAME, "COMMAND_GETNAME");
    Register(0x114, &CVirtualMachineCommands::SETNAME, "COMMAND_SETNAME");
    Register(0x133, &CVirtualMachineCommands::SETLOCNAME, "COMMAND_SETLOCNAME");
    Register(0x115, 0, "COMMAND_GETRANDOMNAME");
    Register(0x2cf, &CVirtualMachineCommands::GETCREATUREGORELEVEL, "COMMAND_GETCREATUREGORELEVEL");
    Register(0x2d0, &CVirtualMachineCommands::SETCREATUREGORELEVEL, "COMMAND_SETCREATUREGORELEVEL");
    Register(0x96, &CVirtualMachineCommands::GETAPPEARANCETYPE, "COMMAND_GETAPPEARANCETYPE");
    Register(0xb2, &CVirtualMachineCommands::SETAPPEARANCETYPE, "COMMAND_SETAPPEARANCETYPE");
    Register(0xab, &CVirtualMachineCommands::GETITEMHERALDRY, "COMMAND_GETITEMHERALDRY");
    Register(0xac, &CVirtualMachineCommands::SETITEMHERALDRY, "COMMAND_SETITEMHERALDRY");
    Register(0x283, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETCREATUREISGHOST");
    Register(0x282, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETCREATUREISSTATUE");
    Register(0x2be, &CVirtualMachineCommands::SETCREATURES_TIME_BEFORE_DECAY, "COMMAND_SETCREATURES_TIME_BEFORE_DECAY");
    Register(0x2ba, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETBODYBAG_DECAY_DELAY");
    Register(0x116, 0, "COMMAND_GETAREAPROPERTIES");
    Register(0x289, 0, "COMMAND_SETAREAPROPERTIES");
    Register(0x2c3, &CVirtualMachineCommands::GetObjectsInAreaOrAOE, "COMMAND_GETOBJECTSINAREA");
    Register(0x2e9, &CVirtualMachineCommands::DOAREATRANSITION, "COMMAND_DOAREATRANSITION");
    Register(0x165, &CVirtualMachineCommands::LINKAREAMINIMAPS, "COMMAND_LINKAREAMINIMAPS");
    Register(0x35a, &CVirtualMachineCommands::SETSHAREDCHARAREANAME, "COMMAND_SETSHAREDCHARAREANAME");
    Register(0x118, 0, "COMMAND_GETAREAOFEFFECTCREATOR");
    Register(0x1bd, &CVirtualMachineCommands::GETCLUSTERCENTER, "COMMAND_GETCLUSTERCENTER");
    Register(0x14e, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETAOEFLAGS");
    Register(0x14f, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETAOEFLAGS");
    Register(0x150, &CVirtualMachineCommands::IsPerceivingOrInAOE, "COMMAND_ISINAOE");
    Register(0x151, &CVirtualMachineCommands::GetObjectsInAreaOrAOE, "COMMAND_GETCREATURESINAOE");
    Register(0x185, &CVirtualMachineCommands::GETABILITIESDUETOAOES, "COMMAND_GETABILITIESDUETOAOES");
    Register(0x34d, &CVirtualMachineCommands::SETINDIVIDUALIMPACTAOEEVENT, "COMMAND_SETINDIVIDUALIMPACTAOEEVENT");
    Register(0x119, 0, "COMMAND_GETOPENSTATE");
    Register(0x11a, 0, "COMMAND_ISUSEABLE");
    Register(0x11b, 0, "COMMAND_SETUSEABLE");
    Register(0x11c, 0, "COMMAND_ISCONTAINER");
    Register(0x11d, 0, "COMMAND_SETCONTAINER");
    Register(0x11e, &CVirtualMachineCommands::GETPLACEABLESTATE, "COMMAND_GETPLACEABLESTATE");
    Register(0x11f, &CVirtualMachineCommands::SETPLACEABLESTATE, "COMMAND_SETPLACEABLESTATE");
    Register(0x120, 0, "COMMAND_GETTRANSITIONTARGET");
    Register(0x121, 0, "COMMAND_SETTRANSITIONTARGET");
    Register(0x122, 0, "COMMAND_ISDOORCOMMANDPOSSIBLE");
    Register(0x97, &CVirtualMachineCommands::SETPLACEABLEACTIONRESULT, "COMMAND_SETPLACEABLEACTIONRESULT");
    Register(0x98, &CVirtualMachineCommands::GETPLACEABLEACTION, "COMMAND_GETPLACEABLEACTION");
    Register(0x99, &CVirtualMachineCommands::GETPLACEABLEBASETYPE, "COMMAND_GETPLACEABLEBASETYPE");
    Register(0x9a, &CVirtualMachineCommands::GETPLACEABLEAUTOREMOVEKEY, "COMMAND_GETPLACEABLEAUTOREMOVEKEY");
    Register(0x9b, &CVirtualMachineCommands::GETPLACEABLEKEYREQUIRED, "COMMAND_GETPLACEABLEKEYREQUIRED");
    Register(0x9c, &CVirtualMachineCommands::GETPLACEABLEKEYTAG, "COMMAND_GETPLACEABLEKEYTAG");
    Register(0x9d, &CVirtualMachineCommands::GETPLACEABLEPICKLOCKLEVEL, "COMMAND_GETPLACEABLEPICKLOCKLEVEL");
    Register(0x332, &CVirtualMachineCommands::GETPLACEABLETREASURERANK, "COMMAND_GETPLACEABLETREASURERANK");
    Register(0x331, &CVirtualMachineCommands::GETPLACEABLETREASURECATEGORY, "COMMAND_GETPLACEABLETREASURECATEGORY");
    Register(0x164, &CVirtualMachineCommands::GETPLACEABLEPOPUPTEXT, "COMMAND_GETPLACEABLEPOPUPTEXT");
    Register(0x33b, &CVirtualMachineCommands::GETCREATUREBODYBAG, "COMMAND_GETCREATUREBODYBAG");
    Register(0x123, &CVirtualMachineCommands::GETITEMVALUE, "COMMAND_GETITEMVALUE");
    Register(0x124, 0, "COMMAND_GETITEMTYPE");
    Register(0x125, 0, "COMMAND_GETITEMDEFENSEVALUE");
    Register(0x126, 0, "COMMAND_ISWEAPONRANGED");
    Register(0x127, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_ISITEMDROPPABLE");
    Register(0x128, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETITEMDROPPABLE");
    Register(0x129, 0, "COMMAND_ISITEMSTOLEN");
    Register(0x12a, 0, "COMMAND_SETITEMSTOLEN");
    Register(299, &CVirtualMachineCommands::GetItemStackSizes, "COMMAND_GETMAXITEMSTACKSIZE");
    Register(0x28a, 0, "COMMAND_SETMAXITEMSTACKSIZE");
    Register(300, &CVirtualMachineCommands::GetItemStackSizes, "COMMAND_GETITEMSTACKSIZE");
    Register(0x12d, &CVirtualMachineCommands::SETITEMSTACKSIZE, "COMMAND_SETITEMSTACKSIZE");
    Register(0x12e, 0, "COMMAND_HASITEMPROPERTY");
    Register(0x86, &CVirtualMachineCommands::GETITEMATTACKRATING, "COMMAND_GETITEMATTACKRATING");
    Register(0x87, &CVirtualMachineCommands::GETBASEITEMTYPE, "COMMAND_GETBASEITEMTYPE");
    Register(0x88, &CVirtualMachineCommands::GETITEMMATERIALTYPE, "COMMAND_GETITEMMATERIALTYPE");
    Register(0x89, &CVirtualMachineCommands::SETITEMMATERIALTYPE, "COMMAND_SETITEMMATERIALTYPE");
    Register(0x171, &CVirtualMachineCommands::GETITEMMATERIALPROGRESSION, "COMMAND_GETITEMMATERIALPROGRESSION");
    Register(0xb4, &CVirtualMachineCommands::GETITEMSININVENTORY, "COMMAND_GETITEMSININVENTORY");
    Register(0xbe, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETITEMABILITYID");
    Register(0xbf, &CVirtualMachineCommands::SETITEMABILITYID, "COMMAND_SETITEMABILITYID");
    Register(0x131, &CVirtualMachineCommands::GETITEMSTAT, "COMMAND_GETITEMSTAT");
    Register(0x32c, &CVirtualMachineCommands::CANUSEITEM, "COMMAND_CANUSEITEM");
    Register(0x32d, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETCRREATURECANUSEITEM");
    Register(0x285, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETITEMDAMAGED");
    Register(0x286, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETITEMDAMAGED");
    Register(0x281, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_ISITEMSTEALABLE");
    Register(0x170, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETITEMUNIQUE");
    Register(0x335, &CVirtualMachineCommands::GETITEMSUBITEMS, "COMMAND_GETITEMSUBITEMS");
    Register(0x336, &CVirtualMachineCommands::ADDITEMSUBITEM, "COMMAND_ADDITEMSUBITEM");
    Register(0x337, &CVirtualMachineCommands::REMOVEITEMSUBITEM, "COMMAND_REMOVEITEMSUBITEM");
    Register(0x154, &CVirtualMachineCommands::LOADITEMSFROMTEMPLATE, "COMMAND_LOADITEMSFROMTEMPLATE");
    Register(0x166, &CVirtualMachineCommands::GETITEMEQUIPSLOT, "COMMAND_GETITEMEQUIPSLOT");
    Register(0x177, &CVirtualMachineCommands::SETITEMIRREMOVABLE, "COMMAND_SETITEMIRREMOVABLE");
    Register(0x178, &CVirtualMachineCommands::ISITEMIRREMOVABLE, "COMMAND_ISITEMIRREMOVABLE");
    Register(0x179, &CVirtualMachineCommands::SETITEMINDESTRUCTIBLE, "COMMAND_SETITEMINDESTRUCTIBLE");
    Register(0x17a, &CVirtualMachineCommands::ISITEMINDESTRUCTIBLE, "COMMAND_ISITEMINDESTRUCTIBLE");
    Register(0x12f, &CVirtualMachineCommands::ADDITEMPROPERTY, "COMMAND_ADDITEMPROPERTY");
    Register(0x130, &CVirtualMachineCommands::REMOVEITEMPROPERTY, "COMMAND_REMOVEITEMPROPERTY");
    Register(0x13c, &CVirtualMachineCommands::GETITEMPROPERTIES, "COMMAND_GETITEMPROPERTIES");
    Register(0x310, &CVirtualMachineCommands::GETITEMPROPERTYPOWER, "COMMAND_GETITEMPROPERTYPOWER");
    Register(0x18b, &CVirtualMachineCommands::GETPARTYPOOLLIST, "COMMAND_GETPARTYPOOLLIST");
    Register(0x18c, &CVirtualMachineCommands::ADDTOPARTY, "COMMAND_ADDTOPARTY");
    Register(0x18d, &CVirtualMachineCommands::REMOVEFROMPARTY, "COMMAND_REMOVEFROMPARTY");
    Register(0x18e, &CVirtualMachineCommands::GETPARTYSIZE, "COMMAND_GETPARTYSIZE");
    Register(0x1f8, &CVirtualMachineCommands::GETPARTYLIST, "COMMAND_GETPARTYLIST");
    Register(399, &CVirtualMachineCommands::GETFOLLOWERSTATE, "COMMAND_GETFOLLOWERSTATE");
    Register(0x2c2, &CVirtualMachineCommands::SETFOLLOWERSTATE, "COMMAND_SETFOLLOWERSTATE");
    Register(400, &CVirtualMachineCommands::GETFOLLOWERSUBSTATE, "COMMAND_GETFOLLOWERSUBSTATE");
    Register(0x90, &CVirtualMachineCommands::SETFOLLOWERSUBSTATE, "COMMAND_SETFOLLOWERSUBSTATE");
    Register(0x92, &CVirtualMachineCommands::ISFOLLOWERLOCKED, "COMMAND_ISFOLLOWERLOCKED");
    Register(0x93, &CVirtualMachineCommands::SETFOLLOWERLOCKED, "COMMAND_SETFOLLOWERLOCKED");
    Register(0x300, &CVirtualMachineCommands::GETFOLLOWPARTYLEADER, "COMMAND_GETFOLLOWPARTYLEADER");
    Register(0x301, &CVirtualMachineCommands::SETFOLLOWPARTYLEADER, "COMMAND_SETFOLLOWPARTYLEADER");
    Register(0x81, &CVirtualMachineCommands::ISFOLLOWER, "COMMAND_ISFOLLOWER");
    Register(0x2ca, &CVirtualMachineCommands::ISCONTROLLED, "COMMAND_ISCONTROLLED");
    Register(0x303, &CVirtualMachineCommands::SHOWDEATHSCREEN, "COMMAND_SHOWDEATHSCREEN");
    Register(0x141, &CVirtualMachineCommands::SETDEATHHINT, "COMMAND_SETDEATHHINT");
    Register(0x142, &CVirtualMachineCommands::SETLOADHINT, "COMMAND_SETLOADHINT");
    Register(0x169, &CVirtualMachineCommands::IgnoreString, "COMMAND_SETLOADIMAGE");
    Register(0x32e, &CVirtualMachineCommands::SETCONTROLLABLE, "COMMAND_SETCONTROLLABLE");
    Register(0x32f, &CVirtualMachineCommands::SETPRIMARYCONTROLLED, "COMMAND_SETPRIMARYCONTROLLED");
    Register(0x144, &CVirtualMachineCommands::ADJUSTFOLLOWERAPPROVAL, "COMMAND_ADJUSTFOLLOWERAPPROVAL");
    Register(0x26e, &CVirtualMachineCommands::GETFOLLOWERAPPROVAL, "COMMAND_GETFOLLOWERAPPROVAL");
    Register(0x17e, &CVirtualMachineCommands::SETFOLLOWERAPPROVALENABLED, "COMMAND_SETFOLLOWERAPPROVALENABLED");
    Register(0x33d, &CVirtualMachineCommands::SETFOLLOWERAPPROVALDESCRIPTION, "COMMAND_SETFOLLOWERAPPROVALDESCRIPTION");
    Register(0x270, &CVirtualMachineCommands::GETPARTYLEADER, "COMMAND_GETPARTYLEADER");
    Register(0x271, &CVirtualMachineCommands::SETPARTYLEADER, "COMMAND_SETPARTYLEADER");
    Register(0x15f, &CVirtualMachineCommands::ADDNONPARTYFOLLOWER, "COMMAND_ADDNONPARTYFOLLOWER");
    Register(0x160, &CVirtualMachineCommands::REMOVENONPARTYFOLLOWER, "COMMAND_REMOVENONPARTYFOLLOWER");
    Register(0x2d8, &CVirtualMachineCommands::GETFOLLOWERWOULDBELOCATION, "COMMAND_GETFOLLOWERWOULDBELOCATION");
    Register(0x351, &CVirtualMachineCommands::SETCAMERAZOOM, "COMMAND_SETCAMERAZOOM");
    Register(0x13d, &CVirtualMachineCommands::GETPACKAGE, "COMMAND_GETPACKAGE");
    Register(0x13e, &CVirtualMachineCommands::GETPACKAGEAI, "COMMAND_GETPACKAGEAI");
    Register(0x313, &CVirtualMachineCommands::ISPARTYAIENABLED, "COMMAND_ISPARTYAIENABLED");
    Register(0x304, &CVirtualMachineCommands::GETNUMTACTICS, "COMMAND_GETNUMTACTICS");
    Register(0x305, &CVirtualMachineCommands::SETNUMTACTICS, "COMMAND_SETNUMTACTICS");
    Register(0x306, &CVirtualMachineCommands::ISTACTICENABLED, "COMMAND_ISTACTICENABLED");
    Register(0x307, &CVirtualMachineCommands::GETTACTICTARGETTYPE, "COMMAND_GETTACTICTARGETTYPE");
    Register(0x174, &CVirtualMachineCommands::GETTACTICTARGETOBJECT, "COMMAND_GETTACTICTARGETOBJECT");
    Register(0x308, &CVirtualMachineCommands::GETTACTICCONDITION, "COMMAND_GETTACTICCONDITION");
    Register(0x175, &CVirtualMachineCommands::GETTACTICCONDITIONOBJECT, "COMMAND_GETTACTICCONDITIONOBJECT");
    Register(0x309, &CVirtualMachineCommands::GETTACTICCOMMAND, "COMMAND_GETTACTICCOMMAND");
    Register(0x30a, &CVirtualMachineCommands::GETTACTICCOMMANDPARAM, "COMMAND_GETTACTICCOMMANDPARAM");
    Register(0x176, &CVirtualMachineCommands::GETTACTICCOMMANDITEM, "COMMAND_GETTACTICCOMMANDITEM");
    Register(0x13f, &CVirtualMachineCommands::SETTACTICENTRY, "COMMAND_SETTACTICENTRY");
    Register(0x16d, &CVirtualMachineCommands::GETTACTICPRESETID, "COMMAND_GETTACTICPRESETID");
    Register(0x16e, &CVirtualMachineCommands::SETTACTICPRESETID, "COMMAND_SETTACTICPRESETID");
    Register(0x16f, &CVirtualMachineCommands::ADDTACTICPRESETID, "COMMAND_ADDTACTICPRESETID");
    Register(0x191, &CVirtualMachineCommands::GETITEMINEQUIPSLOT, "COMMAND_GETITEMINEQUIPSLOT");
    Register(0x192, 0, "COMMAND_ADDITEMTOINVENTORY");
    Register(0x193, &CVirtualMachineCommands::REMOVEITEMFROMINVENTORY, "COMMAND_REMOVEITEMFROMINVENTORY");
    Register(0x17b, &CVirtualMachineCommands::REMOVEITEMSBYTAG, "COMMAND_REMOVEITEMSBYTAG");
    Register(0x17c, &CVirtualMachineCommands::COUNTITEMSBYTAG, "COMMAND_COUNTITEMSBYTAG");
    Register(0x196, &CVirtualMachineCommands::ADDGOLD, "COMMAND_ADDGOLD");
    Register(0x197, 0, "COMMAND_REMOVEGOLD");
    Register(0x198, &CVirtualMachineCommands::GETGOLD, "COMMAND_GETGOLD");
    Register(0x199, &CVirtualMachineCommands::SETGOLD, "COMMAND_SETGOLD");
    Register(0x19a, &CVirtualMachineCommands::OPENINVENTORY, "COMMAND_OPENINVENTORY");
    Register(0x2a3, &CVirtualMachineCommands::GETITEMPOSSESSEDBY, "COMMAND_GETITEMPOSSESSEDBY");
    Register(0x111, &CVirtualMachineCommands::SWITCHWEAPONSET, "COMMAND_SWITCHWEAPONSET");
    Register(0xa7, &CVirtualMachineCommands::GETACTIVEWEAPONSET, "COMMAND_GETACTIVEWEAPONSET");
    Register(0x188, &CVirtualMachineCommands::EquipOrUnequipItem, "COMMAND_EQUIPITEM");
    Register(0x189, &CVirtualMachineCommands::EquipOrUnequipItem, "COMMAND_UNEQUIPITEM");
    Register(0xa0, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETWEAPONSUNSHEATHEDSTATUS");
    Register(0x187, &CVirtualMachineCommands::SETCANCHANGEEQUIPMENT, "COMMAND_SETCANCHANGEEQUIPMENT");
    Register(0x194, &CVirtualMachineCommands::GETMAXINVENTORYSIZE, "COMMAND_GETMAXINVENTORYSIZE");
    Register(0x195, &CVirtualMachineCommands::SETMAXINVENTORYSIZE, "COMMAND_SETMAXINVENTORYSIZE");
    Register(0x159, &CVirtualMachineCommands::STOREPARTYINVENTORY, "COMMAND_STOREPARTYINVENTORY");
    Register(0x15a, &CVirtualMachineCommands::STOREFOLLOWERINVENTORY, "COMMAND_STOREFOLLOWERINVENTORY");
    Register(0x15b, &CVirtualMachineCommands::RESTOREPARTYINVENTORY, "COMMAND_RESTOREPARTYINVENTORY");
    Register(0x15c, &CVirtualMachineCommands::RESTOREFOLLOWERINVENTORY, "COMMAND_RESTOREFOLLOWERINVENTORY");
    Register(0x15d, &CVirtualMachineCommands::MOVEITEM, "COMMAND_MOVEITEM");
    Register(0x15e, &CVirtualMachineCommands::MOVEALLITEMS, "COMMAND_MOVEALLITEMS");
    Register(0x19b, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETTRAPDETECTIONDIFFICULTY");
    Register(0x19c, 0, "COMMAND_SETTRAPDETECTIONDIFFICULTY");
    Register(0x19d, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETTRAPDISARMDIFFICULTY");
    Register(0x19e, 0, "COMMAND_SETTRAPDISARMDIFFICULTY");
    Register(0x19f, 0, "COMMAND_ISTRAPDETECTED");
    Register(0x1a0, &CVirtualMachineCommands::SETTRAPDETECTED, "COMMAND_SETTRAPDETECTED");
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
    Register(0x1b1, &CVirtualMachineCommands::GetNearestObjects, "COMMAND_GETNEARESTOBJECT");
    Register(0x1b2, &CVirtualMachineCommands::GetNearestObjects, "COMMAND_GETNEARESTOBJECTTOLOCATION");
    Register(0x1b3, &CVirtualMachineCommands::GetNearestObjects, "COMMAND_GETNEARESTOBJECTBYTAG");
    Register(0x1b4, &CVirtualMachineCommands::GetNearestObjects, "COMMAND_GETNEARESTOBJECTBYGROUP");
    Register(0x7f, &CVirtualMachineCommands::GetNearestObjects, "COMMAND_GETNEARESTOBJECTBYHOSTILITY");
    Register(0x168, &CVirtualMachineCommands::GETSINGLENEARESTOBJECTBYTAG, "COMMAND_GETSINGLENEARESTOBJECTBYTAG");
    Register(0xa4, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_ISPERCEIVINGHOSTILE");
    Register(0xa5, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_ISPARTYPERCEIVINGHOSTILE");
    Register(0xa6, &CVirtualMachineCommands::TRIGGERPERCEPTION, "COMMAND_TRIGGERPERCEPTION");
    Register(0xa9, &CVirtualMachineCommands::GETPERCEIVEDCREATURELIST, "COMMAND_GETPERCEIVEDCREATURELIST");
    Register(0xaa, &CVirtualMachineCommands::IsPerceivingOrInAOE, "COMMAND_ISPERCEIVING");
    Register(0x1be, &CVirtualMachineCommands::CLEARPERCEPTIONLIST, "COMMAND_CLEARPERCEPTIONLIST");
    Register(0x1b5, 0, "COMMAND_SPEAKONELINERCONVERSATION");
    Register(0x1b6, &CVirtualMachineCommands::GETPCSPEAKER, "COMMAND_GETPCSPEAKER");
    Register(0x1b7, 0, "COMMAND_GETLASTSPEAKER");
    Register(0x1b8, &CVirtualMachineCommands::BEGINCONVERSATION, "COMMAND_BEGINCONVERSATION");
    Register(0x1b9, 0, "COMMAND_SETCUSTOMTOKEN");
    Register(0x1ba, 0, "COMMAND_INCONVERSATION");
    Register(0x1bb, &CVirtualMachineCommands::GETCONVERSATIONENTRYPARAMETER, "COMMAND_GETCONVERSATIONENTRYPARAMETER");
    Register(0x1bc, &CVirtualMachineCommands::HASCONVERSATION, "COMMAND_HASCONVERSATION");
    Register(0x158, &CVirtualMachineCommands::DIALOGISAMBIENT, "COMMAND_DIALOGISAMBIENT");
    Register(0x278, &CVirtualMachineCommands::BEGINSLIDESHOW, "COMMAND_BEGINSLIDESHOW");
    Register(0x272, &CVirtualMachineCommands::CLEARAMBIENTDIALOGS, "COMMAND_CLEARAMBIENTDIALOGS");
    Register(0x1bf, &CVirtualMachineCommands::OPENSTORE, "COMMAND_OPENSTORE");
    Register(0x1c0, &CVirtualMachineCommands::STOREGETMONEY_STORESETMONEY, "COMMAND_STOREGETMONEY");
    Register(0x1c1, &CVirtualMachineCommands::STOREGETMONEY_STORESETMONEY, "COMMAND_STORESETMONEY");
    Register(0x1c2, &CVirtualMachineCommands::STOREGETMAXBUYPRICE, "COMMAND_STOREGETMAXBUYPRICE");
    Register(0x1c3, &CVirtualMachineCommands::STORESETMAXBUYPRICE, "COMMAND_STORESETMAXBUYPRICE");
    Register(0x1c4, &CVirtualMachineCommands::STOREGETMARKUP_STOREGETMARKDOWN, "COMMAND_STOREGETMARKUP");
    Register(0x1c5, &CVirtualMachineCommands::STORESETMARKUP, "COMMAND_STORESETMARKUP");
    Register(0x139, &CVirtualMachineCommands::STOREGETMARKUP_STOREGETMARKDOWN, "COMMAND_STOREGETMARKDOWN");
    Register(0x13a, &CVirtualMachineCommands::STORESETMARKDOWN, "COMMAND_STORESETMARKDOWN");
    Register(0x27c, &CVirtualMachineCmdImplementer::OPENITEMUPGRADEGUI, "COMMAND_OPENITEMUPGRADEGUI");
    Register(0x1c6, &CVirtualMachineCommands::LOCATION, "COMMAND_LOCATION");
    Register(0x1c7, &CVirtualMachineCommands::ISLOCATIONVALID, "COMMAND_ISLOCATIONVALID");
    Register(0x1c8, &CVirtualMachineCommands::ISLOCATIONSAFE, "COMMAND_ISLOCATIONSAFE");
    Register(0x293, &CVirtualMachineCommands::GETSAFELOCATION, "COMMAND_GETSAFELOCATION");
    Register(0x1c9, &CVirtualMachineCommands::GETLOCATION, "COMMAND_GETLOCATION");
    Register(0x1ca, &CVirtualMachineCommands::SETLOCATION, "COMMAND_SETLOCATION");
    Register(0x1cb, &CVirtualMachineCommands::GETPOSITIONFROMLOCATION, "COMMAND_GETPOSITIONFROMLOCATION");
    Register(0x1cc, &CVirtualMachineCommands::SETLOCATIONPOSITION, "COMMAND_SETLOCATIONPOSITION");
    Register(0x1cd, &CVirtualMachineCommands::GETAREAFROMLOCATION, "COMMAND_GETAREAFROMLOCATION");
    Register(0x1ce, &CVirtualMachineCommands::SETLOCATIONAREA, "COMMAND_SETLOCATIONAREA");
    Register(0x1cf, &CVirtualMachineCommands::GETFACINGFROMLOCATION, "COMMAND_GETFACINGFROMLOCATION");
    Register(0x292, &CVirtualMachineCommands::SETLOCATIONFACING, "COMMAND_SETLOCATIONFACING");
    Register(0x1d0, &CVirtualMachineCommands::GETORIENTATIONFROMLOCATION, "COMMAND_GETORIENTATIONFROMLOCATION");
    Register(0x1d1, &CVirtualMachineCommands::SETLOCATIONORIENTATION, "COMMAND_SETLOCATIONORIENTATION");
    Register(0x1d2, &CVirtualMachineCommands::GETGROUPHOSTILITY, "COMMAND_GETGROUPHOSTILITY");
    Register(0x1d3, &CVirtualMachineCommands::SETGROUPHOSTILITY, "COMMAND_SETGROUPHOSTILITY");
    Register(0x1d4, &CVirtualMachineCommands::ISHOSTILE, "COMMAND_ISHOSTILE");
    Register(0x1d5, &CVirtualMachineCommands::GETGROUPID, "COMMAND_GETGROUPID");
    Register(0x1d6, &CVirtualMachineCommands::SETGROUPID, "COMMAND_SETGROUPID");
    Register(0x1d7, &CVirtualMachineCommands::SETREACTIONOVERRIDE, "COMMAND_SETREACTIONOVERRIDE");
    Register(0x29d, &CVirtualMachineCommands::RESETREACTION, "COMMAND_RESETREACTION");
    Register(0x326, &CVirtualMachineCommands::SETTEAMID, "COMMAND_SETTEAMID");
    Register(0x327, &CVirtualMachineCommands::GETTEAMID, "COMMAND_GETTEAMID");
    Register(0x328, &CVirtualMachineCommands::GETTEAM, "COMMAND_GETTEAM");
    Register(0x1d8, 0, "COMMAND_SENDMESSAGETOPLAYER");
    Register(0x1d9, 0, "COMMAND_SENDMESSAGETOPLAYERBYSTRREF");
    Register(0x1da, 0, "COMMAND_SENDMESSAGETOGM");
    Register(0x1db, 0, "COMMAND_SENDFEEDBACKTOPLAYER");
    Register(0x1dc, 0, "COMMAND_SENDFEEDBACKTOPLAYERBYSTRREF");
    Register(0x1dd, &CVirtualMachineCommands::PLAYSOUND, "COMMAND_PLAYSOUND");
    Register(0x1de, &CVirtualMachineCommands::STOPSOUND, "COMMAND_STOPSOUND");
    Register(0x1df, &CVirtualMachineCommands::PLAYSOUNDSET, "COMMAND_PLAYSOUNDSET");
    Register(0x1e0, &CVirtualMachineCommands::SOUNDOBJECTPLAY, "COMMAND_SOUNDOBJECTPLAY");
    Register(0x1e1, &CVirtualMachineCommands::SOUNDOBJECTSTOP, "COMMAND_SOUNDOBJECTSTOP");
    Register(0x1e2, 0, "COMMAND_SOUND_NOTUSED1");
    Register(0x1e3, 0, "COMMAND_SOUND_NOTUSED2");
    Register(0x1e4, &CVirtualMachineCommands::PlayOrStopMusic, "COMMAND_PLAYMUSIC");
    Register(0x1e5, &CVirtualMachineCommands::PlayOrStopMusic, "COMMAND_STOPMUSIC");
    Register(0x1e6, &CVirtualMachineCommands::MUSIC_SETINTENSITY, "COMMAND_MUSIC_SETINTENSITY");
    Register(0x1e7, &CVirtualMachineCommands::ACTIVATE_SOUND_BY_TAG, "COMMAND_ACTIVATE_SOUND_BY_TAG");
    Register(0x1e8, &CVirtualMachineCommands::SET_MUSIC_VOLUME_STATE_BY_TAG, "COMMAND_SET_MUSIC_VOLUME_STATE_BY_TAG");
    Register(0x1e9, 0, "COMMAND_SOUND_NOTUSED5");
    Register(0x1ea, 0, "COMMAND_SOUND_NOTUSED6");
    Register(0x1eb, 0, "COMMAND_SOUND_NOTUSED7");
    Register(0x1ec, 0, "COMMAND_SOUND_NOTUSED8");
    Register(0x1ed, 0, "COMMAND_SOUND_NOTUSED9");
    Register(0x1ee, 0, "COMMAND_SOUND_NOTUSED10");
    Register(0xb6, &CVirtualMachineCommands::SETSOUNDSET, "COMMAND_SETSOUNDSET");
    Register(0x1ef, 0, "COMMAND_SETTIME");
    Register(0x1f0, 0, "COMMAND_GETTIMEHOUR");
    Register(0x1f1, 0, "COMMAND_GETTIMEMINUTE");
    Register(0x1f2, 0, "COMMAND_GETTIMESECOND");
    Register(499, 0, "COMMAND_GETTIMEMILLISECOND");
    Register(0x33e, &CVirtualMachineCommands::GETTIMEPLAYEDSECOND, "COMMAND_GETTIMEPLAYEDSECOND");
    Register(500, &CVirtualMachineCommands::ISHERO, "COMMAND_ISHERO");
    Register(0x1f5, 0, "COMMAND_ISGM");
    Register(0x1f6, &CVirtualMachineCommands::GETHERO, "COMMAND_GETHERO");
    Register(0xa8, &CVirtualMachineCommands::GETCONTROLLED, "COMMAND_GETCONTROLLED");
    Register(0x1f7, 0, "COMMAND_ISPLAYERVALID");
    Register(0x53, &CVirtualMachineCommands::GETPARTY, "COMMAND_GETPARTY");
    Register(0x1f9, 0, "COMMAND_GETPLAYERPUBLICCDKEY");
    Register(0x1fa, 0, "COMMAND_GETPLAYERIPADDRESS");
    Register(0x1fb, 0, "COMMAND_GETPLAYERNAME");
    Register(0x1fc, 0, "COMMAND_GETSTARTLOCATION");
    Register(0x1fd, 0, "COMMAND_KICKPLAYER");
    Register(0x1fe, 0, "COMMAND_BANPLAYER");
    Register(0x1ff, 0, "COMMAND_UNBANPLAYER");
    Register(0x200, 0, "COMMAND_ENDGAME");
    Register(0x201, &CVirtualMachineCommands::AUTOSAVE, "COMMAND_AUTOSAVE");
    Register(0x202, 0, "COMMAND_SAVEGAME");
    Register(0x203, 0, "COMMAND_EXPORTCHARACTER");
    Register(0x204, 0, "COMMAND_EXPORTALLCHARACTERS");
    Register(0x205, 0, "COMMAND_EXPLOREAREA");
    Register(0x206, 0, "COMMAND_UNEXPLOREAREA");
    Register(0x207, 0, "COMMAND_DISABLEMINIMAP");
    Register(0x208, 0, "COMMAND_EXPLOREOBJECTRADIUS");
    Register(0x209, 0, "COMMAND_UNEXPLOREOBJECTRADIUS");
    Register(0x340, &CVirtualMachineCommands::SAVEGAMEPOSTCAMPAIGN, "COMMAND_SAVEGAMEPOSTCAMPAIGN");
    Register(0x2f0, &CVirtualMachineCommands::SETWORLDMAPGUISTATUS, "COMMAND_SETWORLDMAPGUISTATUS");
    Register(0x2f1, &CVirtualMachineCommands::SETWORLDMAPLOCATIONSTATUS, "COMMAND_SETWORLDMAPLOCATIONSTATUS");
    Register(0x2f2, &CVirtualMachineCommands::SETWORLDMAPPLAYERLOCATION, "COMMAND_SETWORLDMAPPLAYERLOCATION");
    Register(0x2f3, &CVirtualMachineCommands::SETWORLDMAPPRIMARY, "COMMAND_SETWORLDMAPPRIMARY");
    Register(0x2f4, &CVirtualMachineCommands::SETWORLDMAPSECONDARY, "COMMAND_SETWORLDMAPSECONDARY");
    Register(0x2f5, &CVirtualMachineCommands::OPENPRIMARYWORLDMAP, "COMMAND_OPENPRIMARYWORLDMAP");
    Register(0x183, &CVirtualMachineCommands::CLOSEPRIMARYWORLDMAP, "COMMAND_CLOSEPRIMARYWORLDMAP");
    Register(0x135, &CVirtualMachineCommands::OPENFADEMAP, "COMMAND_OPENFADEMAP");
    Register(0x14c, &CVirtualMachineCommands::REVEALCURRENTMAP, "COMMAND_REVEALCURRENTMAP");
    Register(0x2b8, &CVirtualMachineCommands::WORLDMAPSTARTTRAVELLING, "COMMAND_WORLDMAPSTARTTRAVELLING");
    Register(0x2b9, &CVirtualMachineCommands::WORLDMAPCOMPLETERANDOMENCOUNTER,
             "COMMAND_WORLDMAPCOMPLETERANDOMENCOUNTER");
    Register(600, &CVirtualMachineCommands::SETWORLDMAPLOCATIONLOCNAME, "COMMAND_SETWORLDMAPLOCATIONLOCNAME");
    Register(0x20b, 0, "COMMAND_GETSPELLTARGETOBJECT");
    Register(0x20c, 0, "COMMAND_GETSPELLTARGETLOCATION");
    Register(0x20a, &CVirtualMachineCommands::GetAreaOrAttackTarget, "COMMAND_GETATTACKTARGET");
    Register(0x20d, &CVirtualMachineCommands::SETCOMBATSTATE, "COMMAND_SETCOMBATSTATE");
    Register(0x20e, &CVirtualMachineCommands::GETCOMBATSTATE, "COMMAND_GETCOMBATSTATE");
    Register(0x2d5, &CVirtualMachineCommands::SETMODALABILITY, "COMMAND_SETMODALABILITY");
    Register(0x2d6, &CVirtualMachineCommands::ISMODALABILITYACTIVE, "COMMAND_ISMODALABILITYACTIVE");
    Register(0x2b5, &CVirtualMachineCommands::GetWeaponCombatStat, "COMMAND_GETWEAPONATTACKRATING");
    Register(699, &CVirtualMachineCommands::GetWeaponCombatStat, "COMMAND_GETWEAPONBASEDAMAGE");
    Register(700, &CVirtualMachineCommands::GetWeaponCombatStat, "COMMAND_GETCREATURESTRENGTHMODIFIER");
    Register(0x2bd, &CVirtualMachineCommands::GetWeaponCombatStat, "COMMAND_GETWEAPONSTRENGTHMODIFIER");
    Register(0x2bf, &CVirtualMachineCommands::GetWeaponCombatStat, "COMMAND_GETWEAPONARMOURPENETRATION");
    Register(0x2b3, &CVirtualMachineCommands::SETATTACKRESULT, "COMMAND_SETATTACKRESULT");
    Register(0x2cb, &CVirtualMachineCommands::SETABILITYRESULT, "COMMAND_SETABILITYRESULT");
    Register(0x2b7, &CVirtualMachineCommands::RETRIEVEATTACKIMPACTDAMAGEEFFECT,
             "COMMAND_RETRIEVEATTACKIMPACTDAMAGEEFFECT");
    Register(0x2a0, &CVirtualMachineCommands::SPAWNBODYBAG, "COMMAND_SPAWNBODYBAG");
    Register(0xb9, &CVirtualMachineCommands::ENABLEWEAPONTRAIL, "COMMAND_ENABLEWEAPONTRAIL");
    Register(0xc2, &CVirtualMachineCommands::SETCOOLDOWN, "COMMAND_SETCOOLDOWN");
    Register(0xc3, &CVirtualMachineCommands::GETREMAININGCOOLDOWN, "COMMAND_GETREMAININGCOOLDOWN");
    Register(0x330, &CVirtualMachineCommands::GETCONDITIONEDABILITIES, "COMMAND_GETCONDITIONEDABILITIES");
    Register(0x333, &CVirtualMachineCommands::CANUSECONDITIONEDABILITY, "COMMAND_CANUSECONDITIONEDABILITY");
    Register(0x140, &CVirtualMachineCommands::CLEARABILITYLIST, "COMMAND_CLEARABILITYLIST");
    Register(0x162, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETWEAPONSTYLE");
    Register(0x211, &CVirtualMachineCommands::GETGAMEMODE, "COMMAND_GETGAMEMODE");
    Register(0x212, &CVirtualMachineCommands::SETGAMEMODE, "COMMAND_SETGAMEMODE");
    Register(0x16a, &CVirtualMachineCommands::SHOWSTARTMENU, "COMMAND_SHOWSTARTMENU");
    Register(0xbc, &CVirtualMachineCommands::TOGGLEGAMEPAUSE, "COMMAND_TOGGLEGAMEPAUSE");
    Register(0xbd, &CVirtualMachineCommands::GETAUTOPAUSECOMBATSTATUS, "COMMAND_GETAUTOPAUSECOMBATSTATUS");
    Register(0x213, 0, "COMMAND_COMMAND");
    Register(0x214, 0, "COMMAND_ISCOMMANDVALID");
    Register(0x215, &CVirtualMachineCommands::ADDCOMMAND, "COMMAND_ADDCOMMAND");
    Register(0x274, &CVirtualMachineCommands::ISCOMMANDPLAYERISSUED, "COMMAND_ISCOMMANDPLAYERISSUED");
    Register(0x216, &CVirtualMachineCommands::REMOVECOMMANDBYINDEX, "COMMAND_REMOVECOMMANDBYINDEX");
    Register(0x217, &CVirtualMachineCommands::REMOVECOMMAND, "COMMAND_REMOVECOMMAND");
    Register(0x219, 0, "COMMAND_INSERTCOMMAND");
    Register(0x21a, &CVirtualMachineCommands::CLEARALLCOMMANDS, "COMMAND_CLEARALLCOMMANDS");
    Register(0x14, &CVirtualMachineCommands::GETPREVIOUSCOMMAND, "COMMAND_GETPREVIOUSCOMMAND");
    Register(0x21b, &CVirtualMachineCommands::GETCURRENTCOMMAND, "COMMAND_GETCURRENTCOMMAND");
    Register(0x21c, &CVirtualMachineCommands::CLEARCURRENTCOMMAND, "COMMAND_CLEARCURRENTCOMMAND");
    Register(0x218, &CVirtualMachineCommands::GETCOMMANDBYINDEX, "COMMAND_GETCOMMANDBYINDEX");
    Register(0x2d4, &CVirtualMachineCommands::GETCOMMANDQUEUESIZE, "COMMAND_GETCOMMANDQUEUESIZE");
    Register(0x21d, &CVirtualMachineCommands::GETCOMMANDTYPE, "COMMAND_GETCOMMANDTYPE");
    Register(0x21e, 0, "COMMAND_SETCOMMANDTYPE");
    Register(0x2da, &CVirtualMachineCommands::GETCOMMANDPRIORITY, "COMMAND_GETCOMMANDPRIORITY");
    Register(0x21f, 0, "COMMAND_GETCOMMANDID");
    Register(0x220, &CVirtualMachineCommands::GETCOMMANDINT, "COMMAND_GETCOMMANDINT");
    Register(0x221, &CVirtualMachineCommands::SETCOMMANDINT, "COMMAND_SETCOMMANDINT");
    Register(0x222, &CVirtualMachineCommands::GETCOMMANDFLOAT, "COMMAND_GETCOMMANDFLOAT");
    Register(0x223, &CVirtualMachineCommands::SETCOMMANDFLOAT, "COMMAND_SETCOMMANDFLOAT");
    Register(0x224, 0, "COMMAND_GETCOMMANDBOOL");
    Register(0x225, 0, "COMMAND_SETCOMMANDBOOL");
    Register(0x226, &CVirtualMachineCommands::GETCOMMANDOBJECT, "COMMAND_GETCOMMANDOBJECT");
    Register(0x227, &CVirtualMachineCommands::SETCOMMANDOBJECT, "COMMAND_SETCOMMANDOBJECT");
    Register(0x228, 0, "COMMAND_GETCOMMANDSTRING");
    Register(0x229, 0, "COMMAND_SETCOMMANDSTRING");
    Register(0x22a, 0, "COMMAND_GETCOMMANDVECTOR");
    Register(0x22b, 0, "COMMAND_SETCOMMANDVECTOR");
    Register(0x22e, 0, "COMMAND_COMMANDRANDOMWALK");
    Register(0x22f, &CVirtualMachineCommands::COMMANDMOVETOLOCATION, "COMMAND_COMMANDMOVETOLOCATION");
    Register(0x284, &CVirtualMachineCommands::COMMANDMOVETOMULTILOCATIONS, "COMMAND_COMMANDMOVETOMULTILOCATIONS");
    Register(0x230, &CVirtualMachineCommands::COMMANDMOVETOOBJECT, "COMMAND_COMMANDMOVETOOBJECT");
    Register(0x231, &CVirtualMachineCommands::COMMANDMOVEAWAYFROMOBJECT, "COMMAND_COMMANDMOVEAWAYFROMOBJECT");
    Register(0x32b, &CVirtualMachineCommands::COMMANDFLY, "COMMAND_COMMANDFLY");
    Register(0x232, &CVirtualMachineCommands::CommandEquipOrUnequipItem, "COMMAND_COMMANDEQUIPITEM");
    Register(0x233, &CVirtualMachineCommands::CommandEquipOrUnequipItem, "COMMAND_COMMANDUNEQUIPITEM");
    Register(0x234, 0, "COMMAND_COMMANDPICKUPITEM");
    Register(0x235, 0, "COMMAND_COMMANDPUTDOWNITEM");
    Register(0x9e, &CVirtualMachineCommands::CommandSheatheOrUnsheatheWeapons, "COMMAND_COMMANDSHEATHEWEAPONS");
    Register(0x9f, &CVirtualMachineCommands::CommandSheatheOrUnsheatheWeapons, "COMMAND_COMMANDUNSHEATHEWEAPONS");
    Register(0xa2, &CVirtualMachineCommands::COMMANDSWITCHWEAPONSET, "COMMAND_COMMANDSWITCHWEAPONSET");
    Register(0x236, &CVirtualMachineCommands::COMMANDATTACK, "COMMAND_COMMANDATTACK");
    Register(0x237, 0, "COMMAND_COMMANDSPEAKSTRING");
    Register(0x238, 0, "COMMAND_COMMANDSPEAKSTRINGBYSTRREF");
    Register(0x239, &CVirtualMachineCommands::COMMANDPLAYANIMATION, "COMMAND_COMMANDPLAYANIMATION");
    Register(0x23a, 0, "COMMAND_COMMANDOPENDOOR");
    Register(0x23b, 0, "COMMAND_COMMANDCLOSEDOOR");
    Register(0x23c, 0, "COMMAND_COMMANDUNLOCK");
    Register(0x23d, 0, "COMMAND_COMMANDLOCK");
    Register(0x23e, 0, "COMMAND_COMMANDCASTSPELLATOBJECT");
    Register(0x23f, 0, "COMMAND_COMMANDCASTSPELLATLOCATION");
    Register(0x240, 0, "COMMAND_COMMANDGIVEITEM");
    Register(0x241, 0, "COMMAND_COMMANDTAKEITEM");
    Register(0x242, &CVirtualMachineCommands::COMMANDWAIT, "COMMAND_COMMANDWAIT");
    Register(0x243, &CVirtualMachineCommands::COMMANDSTARTCONVERSATION, "COMMAND_COMMANDSTARTCONVERSATION");
    Register(0x244, &CVirtualMachineCommands::COMMANDJUMPTOOBJECT, "COMMAND_COMMANDJUMPTOOBJECT");
    Register(0x245, &CVirtualMachineCommands::COMMANDJUMPTOLOCATION, "COMMAND_COMMANDJUMPTOLOCATION");
    Register(0x246, &CVirtualMachineCommands::COMMANDUSEABILITY, "COMMAND_COMMANDUSEABILITY");
    Register(0x247, 0, "COMMAND_COMMANDUSESKILL");
    Register(0x248, 0, "COMMAND_COMMANDUSEITEM");
    Register(0x249, &CVirtualMachineCommands::COMMANDDOFUNCTION, "COMMAND_COMMANDDOFUNCTION");
    Register(0x24a, &CVirtualMachineCommands::COMMANDUSEOBJECT, "COMMAND_COMMANDUSEOBJECT");
    Register(0x24c, 0, "COMMAND_COMMANDMOVEAWAYFROMLOCATION");
    Register(0x24d, 0, "COMMAND_COMMANDFORCEMOVETOLOCATION");
    Register(0x24e, 0, "COMMAND_COMMANDFORCEMOVETOOBJECT");
    Register(0x24f, 0, "COMMAND_COMMANDFORCEFOLLOWOBJECT");
    Register(0x250, 0, "COMMAND_COMMANDEXAMINE");
    Register(0x2cc, &CVirtualMachineCommands::SETCOMMANDRESULT, "COMMAND_SETCOMMANDRESULT");
    Register(0x2d1, &CVirtualMachineCommands::COMMANDDOEVENT, "COMMAND_COMMANDDOEVENT");
    Register(0xf6, &CVirtualMachineCommands::COMMANDDEATHBLOW, "COMMAND_COMMANDDEATHBLOW");
    Register(0x147, &CVirtualMachineCommands::COMMANDTURN, "COMMAND_COMMANDTURN");
    Register(0x338, &CVirtualMachineCommands::SETROAMLOCATION, "COMMAND_SETROAMLOCATION");
    Register(0x339, &CVirtualMachineCommands::SETROAMRADIUS, "COMMAND_SETROAMRADIUS");
    Register(0x33a, &CVirtualMachineCommands::GETROAMLOCATION, "COMMAND_GETROAMLOCATION");
    Register(0x24b, &CVirtualMachineCommands::INTERACTWITHOBJECT, "COMMAND_INTERACTWITHOBJECT");
    Register(0x13, &CVirtualMachineCommands::EFFECT, "COMMAND_EFFECT");
    Register(0x253, &CVirtualMachineCommands::GETEFFECTVALID, "COMMAND_GETEFFECTVALID");
    Register(0x254, &CVirtualMachineCommands::APPLYEFFECTATLOCATION, "COMMAND_APPLYEFFECTATLOCATION");
    Register(0x255, &CVirtualMachineCommands::APPLYEFFECTONOBJECT, "COMMAND_APPLYEFFECTONOBJECT");
    Register(0x94, &CVirtualMachineCommands::APPLYEFFECTONPARTY, "COMMAND_APPLYEFFECTONPARTY");
    Register(0x256, &CVirtualMachineCommands::REMOVEEFFECT, "COMMAND_REMOVEEFFECT");
    Register(0x251, &CVirtualMachineCommands::REMOVEEFFECTSBYPARAMETERS, "COMMAND_REMOVEEFFECTSBYPARAMETERS");
    Register(0x252, &CVirtualMachineCommands::REMOVEALLEFFECTS, "COMMAND_REMOVEALLEFFECTS");
    Register(0x8b, &CVirtualMachineCommands::REMOVEEFFECTSBYCREATOR, "COMMAND_REMOVEEFFECTSBYCREATOR");
    Register(0x25c, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTTYPE");
    Register(0x260, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTDURATIONTYPE");
    Register(0x264, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTCREATOR");
    Register(0x265, &CVirtualMachineCommands::SetEffectProperty, "COMMAND_SETEFFECTCREATOR");
    Register(0x266, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTID");
    Register(0x25d, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTFLAGS");
    Register(0x25f, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTANIMATION");
    Register(0x26c, &CVirtualMachineCommands::GetEffectProperty, "COMMAND_GETEFFECTABILITYID");
    Register(0x26d, &CVirtualMachineCommands::SetEffectProperty, "COMMAND_SETEFFECTABILITYID");
    Register(0x261, &CVirtualMachineCommands::SetEffectProperty, "COMMAND_SETEFFECTFLAGS");
    Register(0x263, &CVirtualMachineCommands::SetEffectProperty, "COMMAND_SETEFFECTANIMATION");
    Register(0x2a9, &CVirtualMachineCommands::GETCURRENTEFFECT, "COMMAND_GETCURRENTEFFECT");
    Register(0x2aa, &CVirtualMachineCommands::SETISCURRENTEFFECTVALID, "COMMAND_SETISCURRENTEFFECTVALID");
    Register(0x2ab, &CVirtualMachineCommands::GetEffectValue, "COMMAND_GETEFFECTINTEGER");
    Register(0x2ad, &CVirtualMachineCommands::GetEffectValue, "COMMAND_GETEFFECTFLOAT");
    Register(0x2af, &CVirtualMachineCommands::GetEffectValue, "COMMAND_GETEFFECTOBJECT");
    Register(0x2b1, &CVirtualMachineCommands::GetEffectValue, "COMMAND_GETEFFECTSTRING");
    Register(0x2ac, &CVirtualMachineCommands::SetEffectValue, "COMMAND_SETEFFECTINTEGER");
    Register(0x2ae, &CVirtualMachineCommands::SetEffectValue, "COMMAND_SETEFFECTFLOAT");
    Register(0x2b0, &CVirtualMachineCommands::SetEffectValue, "COMMAND_SETEFFECTOBJECT");
    Register(0x2b2, &CVirtualMachineCommands::SetEffectValue, "COMMAND_SETEFFECTSTRING");
    Register(0x2c8, &CVirtualMachineCommands::GetEffectsOrHasEffects, "COMMAND_GETEFFECTS");
    Register(0xc0, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETEFFECTSFLAGS");
    Register(0xb1, &CVirtualMachineCommands::GetEffectsOrHasEffects, "COMMAND_GETHASEFFECT");
    Register(0x2c9, &CVirtualMachineCommands::GETEFFECTSBYCREATOR, "COMMAND_GETEFFECTSBYCREATOR");
    Register(0xba, &CVirtualMachineCommands::GETVISUALEFFECTLOCATION, "COMMAND_GETVISUALEFFECTLOCATION");
    Register(0x2f9, &CVirtualMachineCommands::SetEffectEngineValue, "COMMAND_SETEFFECTENGINEFLOAT");
    Register(0x28f, &CVirtualMachineCommands::SetEffectEngineValue, "COMMAND_SETEFFECTENGINEINTEGER");
    Register(0x2fa, &CVirtualMachineCommands::SetEffectEngineValue, "COMMAND_SETEFFECTENGINEOBJECT");
    Register(0x2d7, &CVirtualMachineCommands::SetEffectEngineValue, "COMMAND_SETEFFECTENGINEVECTOR");
    Register(0x27a, &CVirtualMachineCommands::EFFECTAREAOFEFFECT, "COMMAND_EFFECTAREAOFEFFECT");
    Register(0x27b, &CVirtualMachineCommands::EFFECTVISUALEFFECT, "COMMAND_EFFECTVISUALEFFECT");
    Register(0x30c, &CVirtualMachineCommands::ADDITEMVFX, "COMMAND_ADDITEMVFX");
    Register(0x30d, &CVirtualMachineCommands::GETITEMVFXS, "COMMAND_GETITEMVFXS");
    Register(0x30e, &CVirtualMachineCommands::REMOVEITEMVFX, "COMMAND_REMOVEITEMVFX");
    Register(0x30f, &CVirtualMachineCommands::REMOVEALLITEMVFXS, "COMMAND_REMOVEALLITEMVFXS");
    Register(0x341, &CVirtualMachineCommands::EFFECTDAMAGE, "COMMAND_EFFECTDAMAGE");
    Register(0x342, &CVirtualMachineCommands::EFFECTIMPACT, "COMMAND_EFFECTIMPACT");
    Register(0x343, &CVirtualMachineCommands::EffectModifyProperty, "COMMAND_EFFECTMODIFYPROPERTY");
    Register(0x347, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETPHYSICSCONTROLLER");
    Register(0x34f, &CVirtualMachineCommands::EffectModifyProperty, "COMMAND_EFFECTMODIFYPROPERTYHOSTILE");
    Register(0x356, &CVirtualMachineCommands::ApplyOrRemoveEffectModifyProperty, "COMMAND_APPLYEFFECTMODIFYPROPERTY");
    Register(0x357, &CVirtualMachineCommands::ApplyOrRemoveEffectModifyProperty, "COMMAND_REMOVEEFFECTMODIFYPROPERTY");
    Register(0x287, &CVirtualMachineCommands::LOADCUTSCENE, "COMMAND_LOADCUTSCENE");
    Register(0x288, &CVirtualMachineCommands::PLAYCUTSCENE, "COMMAND_PLAYCUTSCENE");
    Register(0xad, &CVirtualMachineCommands::PLAYMOVIE, "COMMAND_PLAYMOVIE");
    Register(0x28c, &CVirtualMachineCommands::SETMAPPINSTATE, "COMMAND_SETMAPPINSTATE");
    Register(0x28d, &CVirtualMachineCommands::GETMAPPINSTATE, "COMMAND_GETMAPPINSTATE");
    Register(0x294, &CVirtualMachineCommands::GetPartyPlotFlag, "COMMAND_GETPARTYPLOTFLAG");
    Register(0x295, &CVirtualMachineCommands::SetPartyPlotFlag, "COMMAND_SETPARTYPLOTFLAG");
    Register(0x296, &CVirtualMachineCommands::GetPartyPlotFlag, "COMMAND_GETPARTYPLOTVAR");
    Register(0x297, &CVirtualMachineCommands::SetPartyPlotFlag, "COMMAND_SETPARTYPLOTVAR");
    Register(0x2e6, &CVirtualMachineCommands::GETPLOTRESREF, "COMMAND_GETPLOTRESREF");
    Register(0x355, &CVirtualMachineCommands::GETPLOTGUID, "COMMAND_GETPLOTGUID");
    Register(0x2e7, &CVirtualMachineCommands::GETPLOTFLAGNAME, "COMMAND_GETPLOTFLAGNAME");
    Register(0xb5, &CVirtualMachineCommands::GETPLOTREWARDID, "COMMAND_GETPLOTREWARDID");
    Register(0x2ee, &CVirtualMachineCommands::SETSTORYPLOT, "COMMAND_SETSTORYPLOT");
    Register(0x2ef, &CVirtualMachineCommands::SETPLOTGIVER, "COMMAND_SETPLOTGIVER");
    Register(0x17d, &CVirtualMachineCommands::GETPLOTSUMMARY, "COMMAND_GETPLOTSUMMARY");
    Register(0x298, 0, "COMMAND_GETPLOTENTRY2DA");
    Register(0x299, &CVirtualMachineCommands::GETPLOTNAME, "COMMAND_GETPLOTNAME");
    Register(0x29a, 0, "COMMAND_GETPLOTPRIORITY");
    Register(0x34e, &CVirtualMachineCommands::CLOSEQUESTGROUP, "COMMAND_CLOSEQUESTGROUP");
    Register(0x352, &CVirtualMachineCommands::REMOVEQUEST, "COMMAND_REMOVEQUEST");
    Register(0x2c4, &CVirtualMachineCommands::GETARRAYSIZE, "COMMAND_GETARRAYSIZE");
    Register(0x302, &CVirtualMachineCommands::DISPLAYPORTRAITMESSAGE, "COMMAND_DISPLAYPORTRAITMESSAGE");
    Register(0x2e8, &CVirtualMachineCommands::DISPLAYFLOATYMESSAGE, "COMMAND_DISPLAYFLOATYMESSAGE");
    Register(0x167, &CVirtualMachineCommands::SIGNALDAMAGE, "COMMAND_SIGNALDAMAGE");
    Register(0x2ea, &CVirtualMachineCommands::STARTCHARGEN, "COMMAND_STARTCHARGEN");
    Register(0x186, &CVirtualMachineCommands::PRELOADCHARGEN, "COMMAND_PRELOADCHARGEN");
    Register(0x2eb, &CVirtualMachineCommands::DISPLAYSTATUSMESSAGE, "COMMAND_DISPLAYSTATUSMESSAGE");
    Register(0x2ec, &CVirtualMachineCommands::SETQUICKSLOT, "COMMAND_SETQUICKSLOT");
    Register(0x14a, &CVirtualMachineCommands::GETQUICKSLOT, "COMMAND_GETQUICKSLOT");
    Register(0x148, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETQUICKSLOTBAR");
    Register(0x149, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_LOCKQUICKSLOTBAR");
    Register(0x2ed, &CVirtualMachineCommands::SHOWFLOATYICON, "COMMAND_SHOWFLOATYICON");
    Register(0x2f8, &CVirtualMachineCommands::SETCANLEVELUP, "COMMAND_SETCANLEVELUP");
    Register(0x279, &CVirtualMachineCommands::GETCANLEVELUP, "COMMAND_GETCANLEVELUP");
    Register(0x181, &CVirtualMachineCommands::SETAUTOLEVELUP, "COMMAND_SETAUTOLEVELUP");
    Register(0x180, &CVirtualMachineCommands::GETAUTOLEVELUP, "COMMAND_GETAUTOLEVELUP");
    Register(0x348, &CVirtualMachineCommands::GETMAXLEVEL, "COMMAND_GETMAXLEVEL");
    Register(0x14d, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_CLEARPROPERTIES");
    Register(0x30b, &CVirtualMachineCommands::OPENCHANTERSGUI, "COMMAND_OPENCHANTERSGUI");
    Register(0x314, &CVirtualMachineCommands::SHOWGENERALSCOREBOARDGUI, "COMMAND_SHOWGENERALSCOREBOARDGUI");
    Register(0x315, &CVirtualMachineCommands::SHOWCHAMPIONSHIPSCOREBOARDGUI, "COMMAND_SHOWCHAMPIONSHIPSCOREBOARDGUI");
    Register(0x316, &CVirtualMachineCommands::SHOWTOURNAMENTSCOREBOARDGUI, "COMMAND_SHOWTOURNAMENTSCOREBOARDGUI");
    Register(0x317, &CVirtualMachineCommands::ADDGENERALSCOREBOARDENTRY, "COMMAND_ADDGENERALSCOREBOARDENTRY");
    Register(0x318, &CVirtualMachineCommands::SETCHAMPIONSHIPSCOREBOARDENTRY, "COMMAND_SETCHAMPIONSHIPSCOREBOARDENTRY");
    Register(0x319, &CVirtualMachineCommands::SETTOURNAMENTSCOREBOARDENTRY, "COMMAND_SETTOURNAMENTSCOREBOARDENTRY");
    Register(0x31a, &CVirtualMachineCommands::SHOWPARTYPICKERGUI, "COMMAND_SHOWPARTYPICKERGUI");
    Register(0x137, &CVirtualMachineCommands::SETPARTYPICKERGUISTATUS, "COMMAND_SETPARTYPICKERGUISTATUS");
    Register(0x138, &CVirtualMachineCommands::GETPARTYPICKERGUISTATUS, "COMMAND_GETPARTYPICKERGUISTATUS");
    Register(0x136, &CVirtualMachineCommands::SHOWTUTORIAL, "COMMAND_SHOWTUTORIAL");
    Register(0x34a, &CVirtualMachineCommands::SETTRAININGMODE, "COMMAND_SETTRAININGMODE");
    Register(0x34b, &CVirtualMachineCommands::BEGINTRAININGSTEP, "COMMAND_BEGINTRAININGSTEP");
    Register(0x143, &CVirtualMachineCommands::SHOWPOPUP, "COMMAND_SHOWPOPUP");
    Register(0x163, &CVirtualMachineCommands::SHOWCRAFTINGGUI, "COMMAND_SHOWCRAFTINGGUI");
    Register(0x2d2, &CVirtualMachineCommands::SHOWSPECUNLOCKEDNOTIFICATION, "COMMAND_SHOWSPECUNLOCKEDNOTIFICATION");
    Register(0x2d3, &CVirtualMachineCommands::SHOWAREAUNLOCKEDNOTIFICATION, "COMMAND_SHOWAREAUNLOCKEDNOTIFICATION");
    Register(0x34c, &CVirtualMachineCommands::SETGAMECOMPLETIONPERCENTAGE, "COMMAND_SETGAMECOMPLETIONPERCENTAGE");
    Register(0x350, &CVirtualMachineCommands::HIGHLIGHTGUIELEMENT, "COMMAND_HIGHLIGHTGUIELEMENT");
    Register(0x35c, &CVirtualMachineCommands::REQUESTTARGET, "COMMAND_REQUESTTARGET");
    Register(800, &CVirtualMachineCommands::SETATMOSPHERE, "COMMAND_SETATMOSPHERE");
    Register(0x321, &CVirtualMachineCommands::SETATMOSPHERE_RGB, "COMMAND_SETATMOSPHERE_RGB");
    Register(0x322, &CVirtualMachineCommands::RESETATMOSPHERE, "COMMAND_RESETATMOSPHERE");
    Register(0x323, &CVirtualMachineCommands::FB_SETEFFECTRESOURCE, "COMMAND_FB_SETEFFECTRESOURCE");
    Register(0x324, &CVirtualMachineCommands::FB_SETEFFECTENABLED, "COMMAND_FB_SETEFFECTENABLED");
    Register(0x325, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETLOOKATENABLED");
    Register(0x2f6, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETSTEALTHENABLED");
    Register(0x2f7, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETSTEALTHENABLED");
    Register(0x329, &CVirtualMachineCommands::READINIENTRY, "COMMAND_READINIENTRY");
    Register(0x2b6, &CVirtualMachineCommands::GETPLATFORM, "COMMAND_GETPLATFORM");
    Register(0x273, &CVirtualMachineCommands::SETCHEATUSEDFLAG, "COMMAND_SETCHEATUSEDFLAG");
    Register(0x26b, &CVirtualMachineCommands::SHOWALLCODEXENTRIES, "COMMAND_SHOWALLCODEXENTRIES");
    Register(0x35e, &CVirtualMachineCommands::ISPACKAGELOADED, "COMMAND_ISPACKAGELOADED");
    Register(0x2fc, &CVirtualMachineCommands::SetObjectProperty, "COMMAND_SETCREATURECANBETRACKED");
    Register(0x2fd, &CVirtualMachineCommands::GetObjectProperty, "COMMAND_GETCREATURECANBETRACKED");
    Register(0x32a, &CVirtualMachineCommands::SETPLOTACTIONSET, "COMMAND_SETPLOTACTIONSET");
    Register(0x31b, &CVirtualMachineCommands::SETPLOTACTIONSENABLED, "COMMAND_SETPLOTACTIONSENABLED");
    Register(0x31c, &CVirtualMachineCommands::SETPLOTACTIONSTATE, "COMMAND_SETPLOTACTIONSTATE");
    Register(0x31d, &CVirtualMachineCommands::GETPLOTACTIONSTATE, "COMMAND_GETPLOTACTIONSTATE");
    Register(0x31e, &CVirtualMachineCommands::SETPLOTACTIONCOUNT, "COMMAND_SETPLOTACTIONCOUNT");
    Register(799, &CVirtualMachineCommands::GETPLOTACTIONCOUNT, "COMMAND_GETPLOTACTIONCOUNT");
    Register(0x35d, &CVirtualMachineCommands::SETPLOTACTIONCOOLDOWN, "COMMAND_SETPLOTACTIONCOOLDOWN");
    Register(0x152, &CVirtualMachineCommands::DEBUGSENDRAWINPUTEVENT, "COMMAND_DEBUGSENDRAWINPUTEVENT");
    Register(0x153, &CVirtualMachineCommands::DEBUGSETCURSORPOSITION, "COMMAND_DEBUGSETCURSORPOSITION");
    Register(0x155, &CVirtualMachineCommands::GETAUTOLEVELFOLLOWERS, "COMMAND_GETAUTOLEVELFOLLOWERS");
    Register(0x259, &CVirtualMachineCommands::GETSHOWSPECIALMOVEFLOATIES, "COMMAND_GETSHOWSPECIALMOVEFLOATIES");
    Register(0x156, &CVirtualMachineCommands::INITHEARTBEAT, "COMMAND_INITHEARTBEAT");
    Register(0x157, &CVirtualMachineCommands::ENDHEARTBEAT, "COMMAND_ENDHEARTBEAT");
    Register(0x27e, &CVirtualMachineCommands::UnlockAchievement, "COMMAND_UNLOCKACHIEVEMENT");
    Register(0x268, &CVirtualMachineCommands::UnlockAchievement, "COMMAND_UNLOCKACHIEVEMENTBYID");
    Register(0x275, &CVirtualMachineCommands::GetHasAchievement, "COMMAND_GETHASACHIEVEMENT");
    Register(0x25b, &CVirtualMachineCommands::GetHasAchievement, "COMMAND_GETHASACHIEVEMENTBYID");
    Register(0x26a, &CVirtualMachineCommands::GETACHIEVEMENTCOUNT, "COMMAND_GETACHIEVEMENTCOUNT");
    Register(0x269, &CVirtualMachineCommands::INCREMENTACHIEVEMENTCOUNT, "COMMAND_INCREMENTACHIEVEMENTCOUNT");
    Register(0x27f, &CVirtualMachineCommands::UPDATESTAT, "COMMAND_UPDATESTAT");
    Register(0x280, &CVirtualMachineCommands::GETSTAT, "COMMAND_GETSTAT");
    Register(0x276, &CVirtualMachineCommands::SENDTELEMTRY, "COMMAND_SENDTELEMTRY");
    Register(0x277, &CVirtualMachineCommands::UPLOADSCREENSHOT, "COMMAND_UPLOADSCREENSHOT");
    Register(0x345, &CVirtualMachineCommands::LOGSTORYEVENT, "COMMAND_LOGSTORYEVENT");
    Register(0x33c, &CVirtualMachineCommands::GETPRCENABLED, "COMMAND_GETPRCENABLED");
    Register(0x33f, &CVirtualMachineCommands::BUYDOWNLOAD, "COMMAND_BUYDOWNLOAD");
    Register(0x344, &CVirtualMachineCommands::ISPRCAVAILABLE, "COMMAND_ISPRCAVAILABLE");
    Register(0x354, &CVirtualMachineCommands::OPENJOURNALPRCTAB, "COMMAND_OPENJOURNALPRCTAB");
    Register(0x359, &CVirtualMachineCommands::ISPRC, "COMMAND_ISPRC");
}

MapWithDescriptor DAT_00c349b0((LocString()));
MapWithDescriptor DAT_00c349e8((LocString()));
MapWithDescriptor DAT_00c34a20((LocString()));
MapWithDescriptor DAT_00c34a58((LocString()));

// FUNCTION: 0x00AD0CF0 `dynamic initializer for 'DAT_00c349b0''
// FUNCTION: 0x00AD0D20 `dynamic initializer for 'DAT_00c349e8''
// FUNCTION: 0x00AD0D50 `dynamic initializer for 'DAT_00c34a20''
// FUNCTION: 0x00AD0D80 `dynamic initializer for 'DAT_00c34a58''
// FUNCTION: 0x00AD6D90 `AutoLevelUpMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6DA0 `OpenStoreMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6DB0 `ShowPartyPickerMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6DC0 `DisplayFloatyMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6DD0 `TakeScreenshotMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
// FUNCTION: 0x00AD6E20 `dynamic atexit destructor for 'DAT_00c349b0''
// FUNCTION: 0x00AD6E30 `dynamic atexit destructor for 'DAT_00c349e8''
// FUNCTION: 0x00AD6E40 `dynamic atexit destructor for 'DAT_00c34a20''
// FUNCTION: 0x00AD6E50 `dynamic atexit destructor for 'DAT_00c34a58''
