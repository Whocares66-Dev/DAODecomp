// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStringBuiltins.h"

const char *g_asBuiltinNames[GASBuiltinConst_Count_] = {
    "",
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
    "length",
};

// FUNCTION: 0x009B5C70
const char *GASStringBuiltinManager::GetBuiltinCStr(GASBuiltinType btype)
{
    return g_asBuiltinNames[btype];
}

// FUNCTION: 0x009B5C80
void GASStringBuiltinManager::InitBuiltins()
{
    for (unsigned i = 0; i < GASBuiltinConst_Count_; ++i)
    {
        GASString str(StringManager.CreateConstString(g_asBuiltinNames[i], gfc_strlen(g_asBuiltinNames[i]),
                                                      GASString::Flag_Builtin));
        Builtins[i].pNode = str.pNode;
        str.pNode->AddRef();
        str.pNode->ResolveLowercase_Impl();
    }
}

// FUNCTION: 0x009B5D00
void GASStringBuiltinManager::ReleaseBuiltins()
{
    for (unsigned i = 0; i < GASBuiltinConst_Count_; ++i)
    {
        Builtins[i].pNode->Release();
        Builtins[i].pNode = 0;
    }
}

// FUNCTION: 0x009B5D30
GASStringBuiltinManager::GASStringBuiltinManager()
{
    InitBuiltins();
}

// FUNCTION: 0x009B5D50
GASStringBuiltinManager::~GASStringBuiltinManager()
{
    ReleaseBuiltins();
}
