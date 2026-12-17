#pragma once
#include <windows.h>

#include "ECBase/ECString.h"

#include "CVirtualMachineCmdImplementer.h"
class CVirtualMachineScript;

class __single_inheritance CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer
{
  public:
    typedef int (CClientVirtualMachineCommands::*CommandHandler)(int, int);
    CClientVirtualMachineCommands();
    virtual ~CClientVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int commandId, int parameterCount);
    virtual void ReportMessage(const ECBase::ECString *text);
    virtual void ReportError(ECBase::ECString * scriptName, int error);
    virtual void *CreateGameDefinedStructure(int type);
    virtual void DestroyGameDefinedStructure(int type, void *obj);
    virtual int CompareGameDefinedStructure(int type, void *a, void *b);
    virtual void *CopyGameDefinedStructure(int structureType, void *source);
    virtual int SaveGameDefinedStructure(int type, void *structure, CResGFF *gff, unsigned int *gffStruct)
    {
        return 0;
    }
    virtual int LoadGameDefinedStructure(int type, void **out, CResGFF *gff, unsigned int *gffStruct)
    {
        return 0;
    }
    virtual int WaitFor(CVirtualMachineScript * state, float seconds);
    virtual int WaitUntil(CVirtualMachineScript * state, int delay);
    virtual int GetWaitUntilTimeout();
    virtual void SetWaitUntilTimeout(int);
    virtual int GetWaitUntilDone();
    virtual ECBase::ECString GetGameDefinedStructureName(int type);
    virtual ECBase::ECString GetGameDefinedStructureDisplayName(int type);
    virtual void DescribeGameDefinedStructure(int type, void *structure, int *status, ECBase::ECString **outLabel,
                                              ECBase::ECString **outValue);
    virtual void DescribeObject(unsigned int objectId, int *status, ECBase::ECString **outLabel,
                                ECBase::ECString **outValue);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual void SendToDebugger(char *buffer, int length);
    virtual int ReceiveFromDebugger(char **buffer, int *length);
    virtual void vf64();
    void LogScriptOutput(ECBase::ECString * message, int logChannel);
    static int __stdcall PopCreaturePropertyValue(float *out);
    int AddCommand(int a, int paramCount);
    int CONSOLECOMMAND(int commandId, int argumentCount);
    int UNEQUIPITEM(int commandId, int argumentCount);
    int STRINGTOINT(int commandId, int argumentCount);
    int SETWAITTIMEOUT(int commandId, int argumentCount);
    int GETANIMATIONLENGTH(int commandId, int argumentCount);
    int GETANIMATIONEVENTTIME(int commandId, int argumentCount);
    int INTTOSTRING(int commandId, int argumentCount);
    int PRINTTOCONSOLE(int commandId, int argumentCount);
    int PROBE(int commandId, int argumentCount);
    int INTTOFLOAT(int commandId, int argumentCount);
    int FLOATTOINT(int commandId, int argumentCount);
    int SUBSTRING(int commandId, int argumentCount);
    int GETWAITUNTILRESULT(int commandId, int argumentCount);
    int RANDOM(int commandId, int argumentCount);
    int OBJECTTOSTRING(int commandId, int argumentCount);
    int FINDSUBSTRING(int commandId, int argumentCount);
    int STRINGUPPERCASE(int commandId, int argumentCount);
    int SENDTPMMESSAGE(int commandId, int argumentCount);
    int STRINGTOFLOAT(int commandId, int argumentCount);
    int COS(int commandId, int argumentCount);
    int SIN(int commandId, int argumentCount);
    int TAN(int commandId, int argumentCount);
    int ACOS(int commandId, int argumentCount);
    int ASIN(int commandId, int argumentCount);
    int ATAN(int commandId, int argumentCount);
    int GETHASACHIEVEMENTBYID(int commandId, int argumentCount);
    int SHUTDOWN(int commandId, int argumentCount);
    int PERFORMWALKTO(int commandId, int argumentCount);
    int VECTOR(int commandId, int argumentCount);
    int EQUIPITEM(int commandId, int argumentCount);
    int GETISOBJECTVALID(int commandId, int argumentCount);
    int GETOBJECTBYTAG(int commandId, int argumentCount);
    int GETDISTANCEBETWEENOBJECTS(int commandId, int argumentCount);
    int GETCURRENTANIMATION(int commandId, int argumentCount);
    int SETANIMATION(int commandId, int argumentCount);
    int PLAYFIREANDFORGETANIMATION(int commandId, int argumentCount);
    int PERFORMUSEOBJECT(int commandId, int argumentCount);
    int PRINTTOLOGWINDOW(int commandId, int argumentCount);
    int EXIT(int commandId, int argumentCount);
    int PERFORMATTACK(int commandId, int argumentCount);
    int PERFORMABILITY(int commandId, int argumentCount);
    int GETINTTOKEN(int commandId, int argumentCount);
    int GETFLOATTOKEN(int commandId, int argumentCount);
    int GETSTRINGTOKEN(int commandId, int argumentCount);
    int SETFLOATTOKEN(int commandId, int argumentCount);
    int SETINTTOKEN(int commandId, int argumentCount);
    int SETSTRINGTOKEN(int commandId, int argumentCount);
    int SENDDIALOGREPLY(int commandId, int argumentCount);
    int ISINDIALOG(int commandId, int argumentCount);
    int SETCOMBATSTATE(int commandId, int argumentCount);
    int GETCOMBATSTATE(int commandId, int argumentCount);
    int GETAREANAME(int commandId, int argumentCount);
    int VECTORTOSTRING(int commandId, int argumentCount);
    int GETSTRINGLENGTH(int commandId, int argumentCount);
    int GET2DARESOURCE(int commandId, int argumentCount);
    int GET2DASTRING(int commandId, int argumentCount);
    int GET2DAINT(int commandId, int argumentCount);
    int GET2DAFLOAT(int commandId, int argumentCount);
    int GET2DAROWS(int commandId, int argumentCount);
    int GET2DACOLUMNS(int commandId, int argumentCount);
    int GETARRAYSIZE(int commandId, int argumentCount);
    int GETISVISIBLE(int commandId, int argumentCount);
    int SQRT(int commandId, int argumentCount);
    int GETROOMID(int commandId, int argumentCount);
    int GETROOMVISIBILITY(int commandId, int argumentCount);
    int GETOBJECTTAG(int commandId, int argumentCount);
    int GETTIME(int commandId, int argumentCount);
    int GETISLEVELLOADED(int commandId, int argumentCount);
    int GETACTIVEWEAPONSET(int commandId, int argumentCount);
    int SWITCHWEAPONSET(int commandId, int argumentCount);
    int PERFORMLOOTOBJECT(int commandId, int argumentCount);
    int GUIPRINTHIERARCHY(int commandId, int argumentCount);
    int GUIFINDELEMENT(int commandId, int argumentCount);
    int GUICALLFUNCTION(int commandId, int argumentCount);
    int GETLOCALSTRING(int commandId, int argumentCount);
    int SETLOCALSTRING(int commandId, int argumentCount);
    int SETOBJECTACTIVE(int commandId, int argumentCount);
    int CLEARPERCEPTIONLIST(int commandId, int argumentCount);
    int GETM2DASTRING(int commandId, int argumentCount);
    int GETM2DAROWS(int commandId, int argumentCount);
    int GETM2DACOLUMNS(int commandId, int argumentCount);
    int GETPOSITION(int commandId, int argumentCount);
    int SETORIENTATION(int commandId, int argumentCount);
    int GETCURRENTSCRIPTNAME(int commandId, int argumentCount);
    int GETRESREF(int commandId, int argumentCount);
    int GETATTACKTARGET(int commandId, int argumentCount);
    int RANDOMFLOAT(int commandId, int argumentCount);
    int ISSTRINGEMPTY(int commandId, int argumentCount);
    int GETOBJECTACTIVE(int commandId, int argumentCount);
    int SETSTEALTHENABLED(int commandId, int argumentCount);
    int SETPLACEABLESTATE(int commandId, int argumentCount);
    int GETPLACEABLESTATE(int commandId, int argumentCount);
    int GETEFFECTID(int commandId, int argumentCount);
    int ISEFFECTVALID(int commandId, int argumentCount);
    int GETCREATUREGORELEVEL(int commandId, int argumentCount);
    int GETHERO(int commandId, int argumentCount);
    int ENGINE_SETIMMORTAL(int commandId, int argumentCount);
    int GETPLACEABLETREASURERANK(int commandId, int argumentCount);
    int GETOBJECTVISIBILITY(int commandId, int argumentCount);
    int GETVISUALEFFECTID(int commandId, int argumentCount);
    int SETTACTICENTRY(int commandId, int argumentCount);
    int SETPRIMARYCONTROLLED(int commandId, int argumentCount);
    int GETCREATUREBODYBAG(int commandId, int argumentCount);
    int GETOBJECTTYPE(int commandId, int argumentCount);
    int GETPLACEABLEBASETYPE(int commandId, int argumentCount);
    int GETBASEITEMTYPE(int commandId, int argumentCount);
    int GETCREATURETREASURECATEGORY(int commandId, int argumentCount);
    int GETPLACEABLETREASURECATEGORY(int commandId, int argumentCount);
    int GETCREATURERACIALTYPE(int commandId, int argumentCount);
    int ISCAMPAIGNLOADED(int commandId, int argumentCount);
    int GETITEMINEQUIPSLOT(int commandId, int argumentCount);
    int GETSELECTEDCHARACTER(int commandId, int argumentCount);
    int GETCONTROLLEDCHARACER(int commandId, int argumentCount);
    int PERFORMDIALOG(int commandId, int argumentCount);
    int GETISDEAD(int commandId, int argumentCount);
    int GETPARTYSIZE(int commandId, int argumentCount);
    int FLOATTOSTRING(int commandId, int argumentCount);
    int ISHOSTILETOPLAYER(int commandId, int argumentCount);
    int GETMODULE(int commandId, int argumentCount);
    int SETCREATUREPROPERTY(int commandId, int argumentCount);
    int SETOBJECTTAG(int commandId, int argumentCount);
    int CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount);
    int ADDABILITY(int commandId, int argumentCount);
    int GETREMAININGCOOLDOWN(int commandId, int argumentCount);
    int GETITEMMATERIALTYPE(int commandId, int argumentCount);
    int DOAREATRANSITION(int commandId, int argumentCount);
    int GETCREATURERANK(int commandId, int argumentCount);
    int GETMONEY(int commandId, int argumentCount);
    int FIREPROJECTILE(int commandId, int argumentCount);
    int GETITEMVALUE(int commandId, int argumentCount);
    int PRINTTOLOG(int commandId, int argumentCount);
    int PRINTTOLOGANDFLUSH(int commandId, int argumentCount); // folded into PRINTTOLOG 0x006D99F0
    int ASSERT(int commandId, int argumentCount);
    int GETCURRENTHEALTH(int commandId, int argumentCount);
    int GETARMOUR(int commandId, int argumentCount);
    int GETCREATUREPROPERTY(int commandId, int argumentCount);
    int GETCOMMANDQUEUESIZE(int commandId, int argumentCount);
    int SETNUMTACTICS(int commandId, int argumentCount);
    int INTRIGGER(int commandId, int argumentCount);
    int ISPERCEIVING(int commandId, int argumentCount);
    int COMMANDMOVETOOBJECT(int commandId, int argumentCount);
    int GETITEMSININVENTORY(int commandId, int argumentCount);
    int GETPERCEIVEDCREATURELIST(int commandId, int argumentCount);
    int GETPARTYLIST(int commandId, int argumentCount);
    int GETNEARESTOBJECTBYTAG(int commandId, int argumentCount);
    int GETOBJECTSINAREA(int commandId, int argumentCount);
    int GETEFFECTS(int commandId, int argumentCount);

    CommandHandler *commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};
