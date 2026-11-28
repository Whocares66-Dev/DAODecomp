#ifndef INC_GFXSTRINGBUILTINS_H
#define INC_GFXSTRINGBUILTINS_H

#include "GFxASString.h"

class GASStringBuiltinManager;
class GASStringContext;

class GASGlobalContext;

enum GASBuiltinType
{
    GASBuiltin_empty_,
    GASBuiltin_Object,
    GASBuiltin_Array,
    GASBuiltin_String,
    GASBuiltin_Number,
    GASBuiltin_Boolean,
    GASBuiltin_MovieClip,
    GASBuiltin_Function,
    GASBuiltin_Sound,
    GASBuiltin_Button,
    GASBuiltin_TextField,
    GASBuiltin_Color,
    GASBuiltin_Transform,
    GASBuiltin_Matrix,
    GASBuiltin_Point,
    GASBuiltin_Rectangle,
    GASBuiltin_ColorTransform,
    GASBuiltin_Capabilities,
    GASBuiltin_Stage,
    GASBuiltin_AsBroadcaster,
    GASBuiltin_Date,
    GASBuiltin_Selection,
    GASBuiltin_IME,
    GASBuiltin_XML,
    GASBuiltin_XMLNode,
    GASBuiltin_Math,
    GASBuiltin_Key,
    GASBuiltin_Mouse,
    GASBuiltin_ExternalInterface,
    GASBuiltin_MovieClipLoader,
    GASBuiltin_BitmapData,
    GASBuiltin_LoadVars,
    GASBuiltin_TextFormat,
    GASBuiltin_StyleSheet,
    GASBuiltin_NetConnection,
    GASBuiltin_NetStream,
    GASBuiltin_Video,

    GASBuiltin_unknown_,
    GASBuiltin_badtype_,
    GASBuiltin_undefined_,

    GASBuiltin_dot_,
    GASBuiltin_dotdot_,

    GASBuiltin_undefined,
    GASBuiltin_null,
    GASBuiltin_true,
    GASBuiltin_false,

    GASBuiltin_string,
    GASBuiltin_number,
    GASBuiltin_boolean,
    GASBuiltin_movieclip,
    GASBuiltin_object,
    GASBuiltin_function,

    GASBuiltin_this,
    GASBuiltin_super,
    GASBuiltin__global,
    GASBuiltin__root,
    GASBuiltin__parent,

    GASBuiltin__level0,
    GASBuiltin__level0dot_,

    GASBuiltin_arguments,
    GASBuiltin_callee,
    GASBuiltin_caller,

    GASBuiltin_gfxExtensions,
    GASBuiltin_noInvisibleAdvance,

    GASBuiltin_NaN,
    GASBuiltin_Infinity,
    GASBuiltin_minusInfinity_,

    GASBuiltin_prototype,
    GASBuiltin___proto__,
    GASBuiltin_constructor,
    GASBuiltin___constructor__,

    GASBuiltin__listeners,
    GASBuiltin___resolve,

    GASBuiltin_typeFunction_,
    GASBuiltin_typeObject_,
    GASBuiltin_objectObject_,

    GASBuiltin_toString,
    GASBuiltin_valueOf,

    GASBuiltin_onSetFocus,
    GASBuiltin_onKillFocus,

    GASBuiltin_INVALID,
    GASBuiltin_onPress,
    GASBuiltin_onRelease,
    GASBuiltin_onReleaseOutside,
    GASBuiltin_onRollOver,
    GASBuiltin_onRollOut,
    GASBuiltin_onDragOver,
    GASBuiltin_onDragOut,
    GASBuiltin_akeyPressa_,
    GASBuiltin_ainitializea_,
    GASBuiltin_onLoad,
    GASBuiltin_onUnload,
    GASBuiltin_onEnterFrame,
    GASBuiltin_onMouseDown,
    GASBuiltin_onMouseUp,
    GASBuiltin_onMouseMove,
    GASBuiltin_onMouseWheel,
    GASBuiltin_onKeyDown,
    GASBuiltin_onKeyUp,
    GASBuiltin_onData,
    GASBuiltin_aconstructa_,

    GASBuiltin_onLoadStart,
    GASBuiltin_onLoadError,
    GASBuiltin_onLoadProgress,
    GASBuiltin_onLoadInit,

    GASBuiltin_onSockClose,
    GASBuiltin_onSockConnect,
    GASBuiltin_onSockData,
    GASBuiltin_onSockXML,

    GASBuiltin_onXMLLoad,
    GASBuiltin_onXMLData,

    GASBuiltin_width,
    GASBuiltin_height,
    GASBuiltin_useHandCursor,

    GASBuiltin_x,
    GASBuiltin_y,
    GASBuiltin_xMin,
    GASBuiltin_xMax,
    GASBuiltin_yMin,
    GASBuiltin_yMax,
    GASBuiltin_hitArea,

    GASBuiltin_setCursorType,
    GASBuiltin_LEFT,
    GASBuiltin_RIGHT,
    GASBuiltin_MIDDLE,
    GASBuiltin_ARROW,
    GASBuiltin_HAND,
    GASBuiltin_IBEAM,

    GASBuiltin_0,
    GASBuiltin_1,
    GASBuiltin_2,
    GASBuiltin_3,
    GASBuiltin_4,
    GASBuiltin_5,
    GASBuiltin_6,
    GASBuiltin_7,
    GASBuiltin_rendererString,
    GASBuiltin_rendererFloat,

    GASBuiltin_length,
    GASBuiltinConst_Count_,

    GASBuiltinConst_DigitMax_ = GASBuiltin_7 - GASBuiltin_0
};

class GASStringBuiltinManager
{

    GASStringNodeHolder Builtins[GASBuiltinConst_Count_];
    GASStringManager StringManager;

    void InitBuiltins();
    void ReleaseBuiltins();

  public:
    GASStringBuiltinManager();
    ~GASStringBuiltinManager();

    const GASStringNodeHolder &GetBuiltinNodeHolder(GASBuiltinType btypeArg) const
    {
        return Builtins[btypeArg];
    }
    const GASString &GetBuiltin(GASBuiltinType btypeArg) const
    {
        return (const GASString &)GetBuiltinNodeHolder(btypeArg);
    }
    GASString CreateConstString(const char *strArg)
    {
        return StringManager.CreateConstString(strArg);
    }
    GASString CreateString(const char *strArg)
    {
        return StringManager.CreateString(strArg);
    }
    GASString CreateString(const wchar_t *wstrArg)
    {
        return StringManager.CreateString(wstrArg);
    }
    GASString CreateString(const char *strArg, size_t lengthArg)
    {
        return StringManager.CreateString(strArg, lengthArg);
    }
    GASString CreateString(const GFxString &strArg)
    {
        return StringManager.CreateString(strArg);
    }

    GASStringManager *GetStringManager()
    {
        return &StringManager;
    }

    static const char *GetBuiltinCStr(GASBuiltinType btype);
};

class GASStringContext
{
  public:
    GASStringContext(GASGlobalContext *contextArg = 0, UInt versionArg = 0)
    {
        pContext = contextArg;
        SWFVersion = (UByte)versionArg;
    }

    GASGlobalContext *pContext;
    UByte SWFVersion;

    inline void UpdateVersion(UInt versionArg)
    {
        SWFVersion = (UByte)versionArg;
    }
    inline UInt GetVersion() const
    {
        return (UInt)SWFVersion;
    }
    inline bool IsCaseSensitive() const
    {
        return SWFVersion > 6;
    }

    const GASString &GetBuiltin(GASBuiltinType btype) const;
    GASString CreateConstString(const char *pstr) const;
    GASString CreateString(const char *pstr) const;
    GASString CreateString(const wchar_t *pwstr) const;
    GASString CreateString(const char *pstr, size_t length) const;
    GASString CreateString(const GFxString &str) const;

    bool CompareConstString_CaseCheck(const GASString &pstr1, const char *pstr2);
    bool CompareConstString_CaseInsensitive(const GASString &pstr1, const char *pstr2);
};

#endif
