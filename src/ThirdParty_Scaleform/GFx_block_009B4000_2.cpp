#include "gfx/GArray.h"
#include "gfx/GMemory.h"
#include <windows.h>
#include <string.h>

struct Buffer
{
    unsigned size;
    int unk4;
    long refs;
    int data[1];
};
int **__fastcall FUN_0090F280(int **);
struct Array
{
    Buffer *p;
    void FUN_0090F450(unsigned);
};
struct RefObj
{
    char pad[12];
    volatile int refs;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    char pad[3];
    RefObj *object;
    void FUN_00983360();
};
struct Span
{
    int *data;
    unsigned count;
};
struct Pool
{
    RefObj *FUN_009803E0(Span);
};
struct Context
{
    char pad[0x78];
    struct Inner *inner;
};
struct Inner
{
    char pad[0x23c];
    Pool pool;
};
struct State
{
    char *FUN_00983430(unsigned);
    char pad[4];
    Value *value;
    char pad8[0x10];
    Context *context;
    int count;
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
struct Number
{
    double FUN_00983A20(Context *);
};
__forceinline RefObj *Build(Inner *inner, Buffer *buffer, unsigned count)
{
    Span span;
    span.count = count & 0x7fffffff;
    span.data = buffer->data;
    return inner->pool.FUN_009803E0(span);
}
// Converts the arguments to integers and stores the resulting object.

template <class T, class E> class GASPrototype
{
  public:
    GASPrototype(int *, int *, int *);
    int pad[3];
};
class GASStringObject;
class GASEnvironment;
extern int DAT_00C1A8C0;
class GASStringProto : public GASPrototype<GASStringObject, GASEnvironment>
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASStringProto(int *, int *, int *);
    void FUN_009AC430(int *, int *, int *);
};

struct Entry
{
    char pad[12];
    int refs;
    void FUN_009808A0();
    void FUN_009802B0();
};
struct Table
{
    Entry *FUN_00980310(const char *, unsigned, unsigned);
};
const char *PTR_DAT_00C1A930[139] = {"",
                                     "Object",
                                     "Array",
                                     "String",
                                     "Number",
                                     "Boolean",
                                     "MovieClip",
                                     "Function",
                                     "Sound",
                                     "Button",
                                     "TextField",
                                     "Color",
                                     "Transform",
                                     "Matrix",
                                     "Point",
                                     "Rectangle",
                                     "ColorTransform",
                                     "capabilities",
                                     "Stage",
                                     "AsBroadcaster",
                                     "Date",
                                     "Selection",
                                     "IME",
                                     "XML",
                                     "XMLNode",
                                     "Math",
                                     "Key",
                                     "Mouse",
                                     "ExternalInterface",
                                     "MovieClipLoader",
                                     "BitmapData",
                                     "LoadVars",
                                     "TextFormat",
                                     "StyleSheet",
                                     "NetConnection",
                                     "NetStream",
                                     "Video",
                                     "<unknown>",
                                     "<bad type>",
                                     "<undefined>",
                                     ".",
                                     "..",
                                     "undefined",
                                     "null",
                                     "true",
                                     "false",
                                     "string",
                                     "number",
                                     "boolean",
                                     "movieclip",
                                     "object",
                                     "function",
                                     "this",
                                     "super",
                                     "_global",
                                     "_root",
                                     "_parent",
                                     "_level0",
                                     "_level0.",
                                     "arguments",
                                     "callee",
                                     "caller",
                                     "gfxExtensions",
                                     "noInvisibleAdvance",
                                     "NaN",
                                     "Infinity",
                                     "-Infinity",
                                     "prototype",
                                     "__proto__",
                                     "constructor",
                                     "__constructor__",
                                     "_listeners",
                                     "__resolve",
                                     "[type Function]",
                                     "[type Object]",
                                     "[object Object]",
                                     "toString",
                                     "valueOf",
                                     "onSetFocus",
                                     "onKillFocus",
                                     "INVALID",
                                     "onPress",
                                     "onRelease",
                                     "onReleaseOutside",
                                     "onRollOver",
                                     "onRollOut",
                                     "onDragOver",
                                     "onDragOut",
                                     "@keyPress@",
                                     "@initialize@",
                                     "onLoad",
                                     "onUnload",
                                     "onEnterFrame",
                                     "onMouseDown",
                                     "onMouseUp",
                                     "onMouseMove",
                                     "onMouseWheel",
                                     "onKeyDown",
                                     "onKeyUp",
                                     "onData",
                                     "onConstruct",
                                     "onLoadStart",
                                     "onLoadError",
                                     "onLoadProgress",
                                     "onLoadInit",
                                     "onSockClose",
                                     "onSockConnect",
                                     "onSockData",
                                     "onSockXML",
                                     "onXMLLoad",
                                     "onXMLData",
                                     "width",
                                     "height",
                                     "useHandCursor",
                                     "x",
                                     "y",
                                     "xMin",
                                     "xMax",
                                     "yMin",
                                     "yMax",
                                     "hitArea",
                                     "setCursorType",
                                     "LEFT",
                                     "RIGHT",
                                     "MIDDLE",
                                     "ARROW",
                                     "HAND",
                                     "IBEAM",
                                     "0",
                                     "1",
                                     "2",
                                     "3",
                                     "4",
                                     "5",
                                     "6",
                                     "7",
                                     "rendererString",
                                     "rendererFloat",
                                     "length"};
// Replaces each string in the table with a reference-counted entry.

struct RefCounted
{
    int pad[17];
    int refCount;
    char *FUN_009B5F30(int *value, int *delimiter);
};
// Holds a RefCounted for the duration of a call; released by FUN_009B5D80 (no
// destructor, so no EH frame).
struct FUN_009B5D70
{
    RefCounted *value;
    FUN_009B5D70(RefCounted *p);
};
__declspec(noinline) void __fastcall FUN_009B5D80(FUN_009B5D70 *value)
{
    --value->value->refCount;
}
bool __fastcall FUN_009B6520(int param_1);
extern int DAT_00AE32F0;
extern char DAT_00ADFF52;
struct GASArrayObject
{
    char *vfunction2(int *param);
};

struct SourceArray
{
    int pad0[13];
    unsigned int *data;
    unsigned int size;
};
class FUN_009B6870_Class
{
  public:
    int pad0[13];
    GArrayDataBase<unsigned int> array;
    void CopyFrom(const SourceArray &source);
};
// Copies the source array into this array after resizing it.

// From src/ThirdParty_Scaleform/0x009B5C80_FUN_009B5C80.cpp
// FUNCTION: 0x009B5C80
void __fastcall FUN_009B5C80(Entry **entries)
{
    ptrdiff_t offset = (char *)entries - (char *)PTR_DAT_00C1A930;
    Table *table = (Table *)(entries + 139);
    unsigned i = 0;
    do
    {
        const char *s = *(const char **)((char *)PTR_DAT_00C1A930 + i);
        Entry *e = table->FUN_00980310(s, strlen(s), 0x80000000);
        ++e->refs;
        *(Entry **)((char *)PTR_DAT_00C1A930 + i + offset) = e;
        ++e->refs;
        e->FUN_009808A0();
        if (--e->refs == 0)
            e->FUN_009802B0();
        i += 4;
    } while (i < 0x22c);
}
