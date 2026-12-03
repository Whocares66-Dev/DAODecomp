#ifndef INC_GFXDATE_H
#define INC_GFXDATE_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

#ifndef GFC_NO_FXPLAYER_AS_DATE

class GASDate;
class GASDateProto;
class GASDateCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASDate : public GASObject
{
  protected:
    SInt64 Date;
    SInt Time;
    SInt Year;
    SInt JDate;

    SInt64 LDate;
    SInt LTime;
    SInt LYear;
    SInt LJDate;

    SInt LocalOffset;

    void commonInit(GASEnvironment *penv);

    void UpdateLocal();
    void UpdateGMT();

    friend class GASDateProto;
    friend class GASDateCtorFunction;

  public:
    GASDate(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
    }
    GASDate(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }
    GASDate(GASEnvironment *penv);
    GASDate(GASEnvironment *penv, SInt64 val);

    const char *GetTextValue(GASEnvironment * = 0) const;
    ObjectType GetObjectType() const
    {
        return Object_Date;
    }

    void SetDate(SInt64 utc);

    static bool __fastcall IsLeapYear(SInt y);   // 0x009C0C00
    static SInt __fastcall DaysFromYear(SInt y); // 0x009C0C50
};

class GASDateProto : public GASPrototype<GASDate>
{
  public:
    GASDateProto(GASStringContext *psc, GASObject *pprototype,
                 const GASFunctionRef &constructor); // 0x009C3580

    static void getDate(const GASFnCall &fn);         // 0x009C10D0
    static void getDay(const GASFnCall &fn);          // 0x009C1220
    static void getFullYear(const GASFnCall &fn);     // 0x009C1570
    static void getHours(const GASFnCall &fn);        // 0x009C1310
    static void getMilliseconds(const GASFnCall &fn); // 0x009C1490
    static void getMinutes(const GASFnCall &fn);      // 0x009C1390
    static void getMonth(const GASFnCall &fn);        // 0x009C0FD0
    static void getSeconds(const GASFnCall &fn);      // 0x009C1410
    // The registration table uses this body at 0x009C12B0 for both getTime and
    // valueOf.
    static void DateGetTime(const GASFnCall &fn);
    static void getTimezoneOffset(const GASFnCall &fn); // 0x009C0F50
    static void getYear(const GASFnCall &fn);           // 0x009C1500

    static void setDate(const GASFnCall &fn);         // 0x009C1870
    static void setFullYear(const GASFnCall &fn);     // 0x009C16A0
    static void setHours(const GASFnCall &fn);        // 0x009C1A00
    static void setMilliseconds(const GASFnCall &fn); // 0x009C1BD0
    static void setMinutes(const GASFnCall &fn);      // 0x009C1A90
    static void setMonth(const GASFnCall &fn);        // 0x009C1760
    static void setSeconds(const GASFnCall &fn);      // 0x009C1B30
    static void DateSetTime(const GASFnCall &fn);
    static void DateSetYear(const GASFnCall &fn);

    static void getUTCDate(const GASFnCall &fn);         // 0x009C1D50
    static void getUTCDay(const GASFnCall &fn);          // 0x009C1EA0
    static void getUTCFullYear(const GASFnCall &fn);     // 0x009C2190
    static void getUTCHours(const GASFnCall &fn);        // 0x009C1F30
    static void getUTCMilliseconds(const GASFnCall &fn); // 0x009C20B0
    static void getUTCMinutes(const GASFnCall &fn);      // 0x009C1FB0
    static void getUTCMonth(const GASFnCall &fn);        // 0x009C1C50
    static void getUTCSeconds(const GASFnCall &fn);      // 0x009C2030
    static void getUTCYear(const GASFnCall &fn);         // 0x009C2120

    static void setUTCDate(const GASFnCall &fn);         // 0x009C24B0
    static void setUTCFullYear(const GASFnCall &fn);     // 0x009C22C0
    static void setUTCHours(const GASFnCall &fn);        // 0x009C25E0
    static void setUTCMilliseconds(const GASFnCall &fn); // 0x009C27B0
    static void setUTCMinutes(const GASFnCall &fn);      // 0x009C2670
    static void setUTCMonth(const GASFnCall &fn);        // 0x009C2380
    static void setUTCSeconds(const GASFnCall &fn);      // 0x009C2710
    static void setUTCYear(const GASFnCall &fn);         // 0x009C21F0

    static void toString(const GASFnCall &fn); // 0x009C2830
    static void DateValueOf(const GASFnCall &fn);
};

class GASDateCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

    static void DateUTC(const GASFnCall &fn);

  public:
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009C3670
    static GASFunctionRef Register(GASGlobalContext *gc);           // 0x009C36A0
    GASDateCtorFunction(GASStringContext *psc);

    static void GlobalCtor(const GASFnCall &fn);
};

#endif
#endif
