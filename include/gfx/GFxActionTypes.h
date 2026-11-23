#ifndef INC_GFXACTIONTYPES_H
#define INC_GFXACTIONTYPES_H

#include "GRefCount.h"
#include "GFunctions.h"
#include "GTLTypes.h"
#include "GFxASString.h"
#include "GFxEvent.h"

#include "GFxLog.h"
#include "GFxStringBuiltins.h"

#include <stdio.h>

#if !defined(GFC_OS_SYMBIAN) && !defined(GFC_CC_RENESAS) && !defined(GFC_OS_PS2)
#include <wchar.h>
#endif

struct GASNameFunction;
struct GASNameNumber;
class GFxEventId;
class GASWithStackEntry;
class GASActionBuffer;

class GASValue;
class GASObject;
class GASFnCall;
class GASActionBuffer;
class GASObjectInterface;
class GFxStream;
class GASEnvironment;

class GASString;
class GASStringContext;
enum GASBuiltinType;

class GFxASCharacter;

typedef GTL::garray<GASValue> GASValueArray;

#ifdef GFC_NO_DOUBLE
typedef Float GASNumber;

typedef GASNumber GASNumberValue;

#define GFX_ASNUMBER_ZERO 0.0f

#else

typedef Double GASNumber;

typedef GASNumber GASNumberValue;

#define GFX_ASNUMBER_ZERO 0.0

#endif

typedef void (*GASCFunctionPtr)(const GASFnCall& fn);

struct GASNameFunction
{
    const char* Name;
    GASCFunctionPtr Function;
};

struct GASNameNumber
{
    const char* Name;
    int Number;
};

class Bool3W
{
    enum
    {
        Undefined, True, False
    };
    UByte Value;
    public:
    inline Bool3W() : Value(Undefined) {}
    inline Bool3W(bool vArg) : Value(UByte((vArg)?True:False)) {}
    inline Bool3W(const Bool3W& vArg): Value(vArg.Value) {}

    inline Bool3W& operator=(const Bool3W& oArg)
    {
        Value = oArg.Value;
        return *this;
    }
    inline Bool3W& operator=(bool oArg)
    {
        Value = UByte((oArg) ? True : False);
        return *this;
    }
    inline bool operator==(const Bool3W& oArg) const
    {
        return (Value == Undefined || oArg.Value == Undefined) ? false : Value == oArg.Value;
    }
    inline bool operator==(bool oArg) const
    {
        return (Value == Undefined) ? false : Value == ((oArg) ? True : False);
    }
    inline bool operator!=(const Bool3W& oArg) const
    {
        return (Value == Undefined || oArg.Value == Undefined) ? false : Value != oArg.Value;
    }
    inline bool operator!=(bool oArg) const
    {
        return (Value == Undefined) ? false : Value != ((oArg) ? True : False);
    }
    inline bool IsDefined() const { return Value != Undefined; }
    inline bool IsTrue() const { return Value == True; }
    inline bool IsFalse() const { return Value == False; }
};

class GFxEventId
{
    public:

    enum IdCode
    {
        Event_Invalid,

        Event_Load = 0x00001,
        Event_EnterFrame = 0x00002,
        Event_Unload = 0x00004,
        Event_MouseMove = 0x00008,
        Event_MouseDown = 0x00010,
        Event_MouseUp = 0x00020,
        Event_KeyDown = 0x00040,
        Event_KeyUp = 0x00080,
        Event_Data = 0x00100,
        Event_Initialize = 0x00200,

        Event_Press = 0x00400,
        Event_Release = 0x00800,
        Event_ReleaseOutside = 0x01000,
        Event_RollOver = 0x02000,
        Event_RollOut = 0x04000,
        Event_DragOver = 0x08000,
        Event_DragOut = 0x10000,
        Event_KeyPress = 0x20000,
        Event_ButtonEventsMask = 0x3FC00,

        Event_Construct = 0x40000,

        Event_LastCombined = Event_Construct,
        Event_NextAfterCombined = (Event_LastCombined << 1),

        Event_LoadStart = Event_NextAfterCombined,
        Event_LoadError,
        Event_LoadProgress,
        Event_LoadInit,

        Event_SockClose,
        Event_SockConnect,
        Event_SockData,
        Event_SockXML,

        Event_XMLLoad,
        Event_XMLData,

        Event_End,
        Event_COUNT = 20 + (Event_End - Event_NextAfterCombined)
    };

    UInt32 Id;
    UInt32 WcharCode;
    short KeyCode;
    UByte AsciiCode;
    GFxSpecialKeysState SpecialKeysState;

    GFxEventId() : Id(Event_Invalid), WcharCode(0), KeyCode(GFxKey::VoidSymbol),AsciiCode(0) {}

    GFxEventId(UInt32 idArg, short cArg = GFxKey::VoidSymbol, UByte asciiArg = 0, UInt32 wcharCodeArg = 0)
    : Id(idArg), WcharCode(wcharCodeArg), KeyCode(cArg), AsciiCode(asciiArg)
    {

    }

    GINLINE bool IsButtonEvent() const
    { return (Id & Event_ButtonEventsMask) != 0; }

    GINLINE bool IsKeyEvent() const
    { return (Id & Event_KeyDown) || (Id & Event_KeyUp); }

    bool operator==(const GFxEventId& idArg) const
    {
        return Id == idArg.Id && (!(Id & Event_KeyPress) || (KeyCode == idArg.KeyCode));
    }

    GASString GetFunctionName(GASStringContext *psc) const;
    GASBuiltinType GetFunctionNameBuiltinType() const;

    int ConvertToButtonKeyCode () const;

    size_t HashCode() const
    {
        size_t hashVar = WcharCode;
        if (Id & Event_KeyPress)
        hashVar ^= KeyCode;
        return hashVar;
    }

    UInt GetEventsCount() const { return GBitsUtil::Cardinality(Id); }
};

struct GFxEventIdHashFunctor
{
    size_t operator()(const GFxEventId& dataArg) const
    {
        return dataArg.HashCode();
    }
};

class GASWithStackEntry
{
    protected:
    GPtr<GRefCountBaseImpl> pObjectOrChar;
    bool IsObject;

    public:
    int BlockEndPc;

    GASWithStackEntry()
    {
        BlockEndPc = 0;
        IsObject = 0;
    }

    GASWithStackEntry(GASObject* pobj, int end);
    GASWithStackEntry(GFxASCharacter* pcharacter, int end);

    GASObject* GetObject() const;
    GFxASCharacter* GetCharacter() const;
    GASObjectInterface* GetObjectInterface() const;
};

class GASActionBufferData : public GRefCountBase<GASActionBufferData>
{
    public:
    GASActionBufferData()
    {

        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    ~GASActionBufferData()
    {
    }

    void Read(GFxStream* in);

    bool IsNull() const { return Buffer.size() < 1 || Buffer[0] == 0; }
    UInt GetLength() const { return (UInt)Buffer.size(); }
    const UByte* GetBufferPtr() const { return (IsNull()) ? NULL : (const UByte*)&Buffer[0]; }

    GFxString& GetFileName () {return FileName;}

    private:

    GTL::garray<UByte> Buffer;
    GFxString FileName;
};

class GASActionBuffer : public GRefCountBase<GASActionBuffer>
{

    GPtr<GASActionBufferData> pBufferData;

    GTL::garray_cc<GASString> Dictionary;
    int DeclDictProcessedAt;

    public:
    GASActionBuffer(GASStringContext *scArg, GASActionBufferData *bufferDataArg) :
    pBufferData(bufferDataArg), Dictionary(scArg->GetBuiltin(GASBuiltin_empty_)),
    DeclDictProcessedAt(-1)
    { }

    enum ExecuteType
    {
        Exec_Unknown = 0,
        Exec_Function = 1,
        Exec_Function2 = 2,
        Exec_Event = 3

    };

    void Execute(GASEnvironment* env);
    void Execute(GASEnvironment* env,
    int startPc, int execBytes,
    GASValue* retval,
    const GTL::garray<GASWithStackEntry>& initialWithStack,
    ExecuteType execType);

    void ProcessDeclDict(GASStringContext *psc, UInt StartPc, UInt StopPc, class GFxActionLogger &logger);

    bool IsNull() const { return pBufferData->IsNull(); }
    UInt GetLength() const { return pBufferData->GetLength(); }
    const UByte* GetBufferPtr() const { return pBufferData->GetBufferPtr(); }
};

#endif
