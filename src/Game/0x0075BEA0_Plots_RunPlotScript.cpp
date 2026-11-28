class CCParty;
class CCCreature;
namespace std
{
class wstring
{
  public:
    int pad[7];
};
} // namespace std
namespace SmartData
{
class Attribute
{
  public:
    int pad0[3];
    int unkC;
    int Get();
};
} // namespace SmartData

class CDataArrays
{
  public:
    virtual ~CDataArrays();
    virtual bool Equals(const void *other);
    virtual bool NotEquals(unsigned int arg);
    void SetString(unsigned int index, const std::wstring *value);
    void SetInteger(unsigned int index, int value);
    void SetObject(unsigned int index, unsigned int value);
    int pad[7];
};

class CScriptEvent : public CDataArrays
{
  public:
    CScriptEvent();
    virtual ~CScriptEvent();
    int type;
    unsigned int creator;
    unsigned int target;
    std::wstring ownScript;
    void *resourceNames;
    void *attachedPointers;
};

class CCObject
{
  public:
    int pad0;
    SmartData::Attribute field_0x4;
    void RunScriptWithEvent(CScriptEvent *scriptEvent, const std::wstring &script);
};

class CCCreature : public CCObject
{
};

class CCPlayer
{
  public:
    char pad[0x58];
    CCParty *party;
    __forceinline CCParty *GetParty() const
    {
        return party;
    }
};

class CClientExoApp
{
  public:
    char pad0[0xd0];
    CCPlayer *player;
    __forceinline CCPlayer *GetPlayer() const
    {
        return player;
    }
    int GetControlledCreatureId();
    CCCreature *GetCreatureById(unsigned int id);
};

class CVirtualMachine
{
  public:
    int GetReturnInteger(int *outType, int *outValue);
};

extern CClientExoApp *g_clientExoApp;
extern CVirtualMachine *g_pVirtualMachine;

__forceinline CScriptEvent *CreatePlotEvent(int type, CCObject *object)
{
    CScriptEvent *event = new CScriptEvent;
    if (event)
    {
        event->type = type;
        event->creator = object->field_0x4.Get();
    }
    return event;
}

namespace Plots
{
bool __stdcall RunPlotScript(int eventType, const std::wstring &script, const std::wstring &templateResRef,
                             const std::wstring &plotGuid, int entryType, int flag, int ownerId, unsigned char newValue,
                             unsigned char oldValue);
}

// FUNCTION: 0x0075BEA0
bool __stdcall Plots::RunPlotScript(int eventType, const std::wstring &script, const std::wstring &templateResRef,
                                    const std::wstring &plotGuid, int entryType, int flag, int ownerId,
                                    unsigned char newValue, unsigned char oldValue)
{
    int result = -1;
    CCParty *party = g_clientExoApp->GetPlayer()->GetParty();
    if (party != 0)
    {
        int id = g_clientExoApp->GetControlledCreatureId();
        CCObject *obj = (CCObject *)g_clientExoApp->GetCreatureById(id);
        if (obj != 0)
        {
            CScriptEvent *ev = CreatePlotEvent(eventType, obj);
            if (ev != 0)
            {

                ev->SetString(0, &plotGuid);
                ev->SetString(1, &templateResRef);
                ev->SetInteger(1, flag);
                ev->SetInteger(2, newValue);
                ev->SetInteger(3, oldValue);
                ev->SetInteger(4, flag > 0x7f);
                ev->SetInteger(5, entryType);
                ev->SetObject(0, ownerId);
                obj->RunScriptWithEvent(ev, script);
                int outType;
                int value;
                if (g_pVirtualMachine->GetReturnInteger(&outType, &value) != 0)
                {
                    result = value;
                }
                delete ev;
            }
        }
    }
    bool r = result != 0;
    return r;
}
