#ifndef INC_GFXPLAYER_H
#define INC_GFXPLAYER_H

#include "GTypes.h"
#include "GRefCount.h"
#include "GFxRenderConfig.h"
#include "GRenderer.h"
#include "GFxEvent.h"
#include "GFxLoader.h"

#include <ctype.h>
#include <stdarg.h>

class GFxMovieDef;
class GFxMovie;
class GFxMovieView;

class GFile;
class GColor;
class GImageInfoBase;
class GFxLog;

class GFxMovieDef : public GFxResource, public GFxSharedState {
public:
  virtual UInt GetVersion() const = 0;
  virtual UInt GetLoadingFrame() const = 0;
  virtual Float GetWidth() const = 0;
  virtual Float GetHeight() const = 0;
  virtual UInt GetFrameCount() const = 0;
  virtual Float GetFrameRate() const = 0;

  virtual GRectF GetFrameRect() const = 0;

  virtual UInt GetSWFFlags() const = 0;

  virtual const char *GetFileURL() const = 0;

  virtual void WaitForLoadFinish() const = 0;

  virtual void WaitForFrame(UInt frame) const = 0;

  enum FileAttrFlags {
    FileAttr_UseNetwork = 0x0001,
    FileAttr_HasMetadata = 0x0010
  };

  virtual UInt GetFileAttributes() const = 0;

  virtual UInt GetMetadata(char *pbuff, UInt buffSize) const = 0;

  virtual const GFxExporterInfo *GetExporterInfo() const = 0;

  virtual GFxMovieView *CreateInstance(bool initFirstFrame = 1) = 0;

  struct ImportVisitor {
    virtual ~ImportVisitor() {}

    virtual void Visit(GFxMovieDef *pparentDef, GFxMovieDef *pimportDef,
                       const char *pimportedMovieFilename) = 0;
  };

  virtual void VisitImportedMovies(ImportVisitor *pvisitor) = 0;

  struct ResourceVisitor : public GFxFileConstants {
    virtual ~ResourceVisitor() {}

    virtual void Visit(GFxMovieDef *pmovieDef, GFxResource *presource,
                       GFxResourceId rid, const char *pexportName) = 0;
  };

  enum VisitResourceMask {
    ResVisit_NestedMovies = 0x8000,

    ResVisit_Fonts = 0x01,
    ResVisit_Bitmaps = 0x02,
    ResVisit_GradientImages = 0x04,
    ResVisit_EditTextFields = 0x08,

    ResVisit_AllLocalImages = (ResVisit_Bitmaps | ResVisit_GradientImages),
    ResVisit_AllImages =
        (ResVisit_Bitmaps | ResVisit_GradientImages | ResVisit_NestedMovies)
  };

  virtual void VisitResources(ResourceVisitor *pvisitor,
                              UInt visitMask = ResVisit_AllImages) = 0;

  virtual GFxResource *GetResource(const char *pexportName) const = 0;
};

class GFxImportVisitor : public GFxState,
                         public GFxMovieDef::ImportVisitor,
                         public GFxFileConstants {
public:
  GFxImportVisitor() : GFxState(State_ImportVisitor) {}
  virtual ~GFxImportVisitor() {}

  virtual void Visit(GFxMovieDef *pparentDef, GFxMovieDef *pimportDef,
                     const char *pimportedMovieFilename) = 0;
};

inline void GFxSharedState::SetImportVisitor(GFxImportVisitor *trArg) {
  SetState(GFxState::State_ImportVisitor, trArg);
}
inline GPtr<GFxImportVisitor> GFxSharedState::GetImportVisitor() const {
  return *(GFxImportVisitor *)GetStateAddRef(GFxState::State_ImportVisitor);
}

class GFxValue {
public:
  enum ValueType {
    VT_Undefined,
    VT_Null,
    VT_Boolean,
    VT_Number,
    VT_String,

    VT_StringW,

    VT_ConvertBit = 0x10,
    VT_ConvertBoolean = VT_ConvertBit | VT_Boolean,
    VT_ConvertNumber = VT_ConvertBit | VT_Number,
    VT_ConvertString = VT_ConvertBit | VT_String,
    VT_ConvertStringW = VT_ConvertBit | VT_StringW,
  };

  GFxValue() : Type(VT_Undefined) {}
  GFxValue(ValueType typeArg) : Type(typeArg) { Value.pString = 0; }
  GFxValue(Double vArg) : Type(VT_Number) { Value.NValue = vArg; }
  GFxValue(const char *psArg) : Type(VT_String) { Value.pString = psArg; }
  GFxValue(const wchar_t *psArg) : Type(VT_StringW) { Value.pStringW = psArg; }
  GFxValue(const GFxValue &srcArg) : Type(srcArg.Type) { Value = srcArg.Value; }

  const GFxValue &operator=(const GFxValue &srcArg) {
    Type = srcArg.Type;
    Value = srcArg.Value;
    return *this;
  }

  inline ValueType GetType() const { return Type; }

  inline bool GetBool() const {
    GASSERT(Type == VT_Boolean);
    return Value.BValue;
  }
  inline Double GetNumber() const {
    GASSERT(Type == VT_Number);
    return Value.NValue;
  }
  inline const char *GetString() const {
    GASSERT(Type == VT_String);
    return Value.pString;
  }
  inline const wchar_t *GetStringW() const {
    GASSERT(Type == VT_StringW);
    return Value.pStringW;
  }

  inline void SetUndefined() { Type = VT_Undefined; }
  inline void SetNull() { Type = VT_Null; }
  inline void SetBoolean(bool vArg) {
    Type = VT_Boolean;
    Value.BValue = vArg;
  }
  inline void SetNumber(Double vArg) {
    Type = VT_Number;
    Value.NValue = vArg;
  }
  inline void SetString(const char *pArg) {
    Type = VT_String;
    Value.pString = pArg;
  }
  inline void SetStringW(const wchar_t *pArg) {
    Type = VT_StringW;
    Value.pStringW = pArg;
  }

  inline void SetConvertBoolean() { Type = VT_ConvertBoolean; }
  inline void SetConvertNumber() { Type = VT_ConvertNumber; }
  inline void SetConvertString() { Type = VT_ConvertString; }
  inline void SetConvertStringW() { Type = VT_ConvertStringW; }

protected:
  union ValueUnion {
    Double NValue;
    bool BValue;
    const char *pString;
    const wchar_t *pStringW;
  };

  ValueType Type;
  ValueUnion Value;
};

class GFxMovie : public GRefCountBase<GFxMovie> {
public:
  virtual GFxMovieDef *GetMovieDef() const = 0;

  GINLINE UInt GetFrameCount() const { return GetMovieDef()->GetFrameCount(); }
  GINLINE Float GetFrameRate() const { return GetMovieDef()->GetFrameRate(); }

  virtual UInt GetCurrentFrame() const = 0;
  virtual bool HasLooped() const = 0;

  virtual void GotoFrame(UInt frameNumber) = 0;

  virtual bool GotoLabeledFrame(const char *plabel, SInt offset = 0) = 0;

  enum PlayState { Playing, Stopped };

  virtual void SetPlayState(PlayState s) = 0;
  virtual PlayState GetPlayState() const = 0;

  virtual void SetVisible(bool visible) = 0;
  virtual bool GetVisible() const = 0;

  virtual bool IsAvailable(const char *ppathToVar) const = 0;

  enum SetVarType {
    SV_Normal,
    SV_Sticky,

    SV_Permanent

  };

  virtual bool SetVariable(const char *ppathToVar, const GFxValue &value,
                           SetVarType setType = SV_Sticky) = 0;

  virtual bool GetVariable(GFxValue *pval, const char *ppathToVar) const = 0;

  inline bool SetVariable(const char *ppathToVar, const char *pvalue,
                          SetVarType setType = SV_Sticky);

  inline bool SetVariable(const char *ppathToVar, const wchar_t *pvalue,
                          SetVarType setType = SV_Sticky);

  inline bool SetVariableDouble(const char *ppathToVar, Double value,
                                SetVarType setType = SV_Sticky);

  inline const char *GetVariable(const char *ppathToVar) const;
  inline const wchar_t *GetVariableStringW(const char *ppathToVar) const;

  inline Double GetVariableDouble(const char *ppathToVar) const;

  enum SetArrayType {
    SA_Int,
    SA_Double,
    SA_Float,
    SA_String,
    SA_StringW,
    SA_Value
  };

  virtual bool SetVariableArray(SetArrayType type, const char *ppathToVar,
                                UInt index, const void *pdata, UInt count,
                                SetVarType setType = SV_Sticky) = 0;

  virtual bool SetVariableArraySize(const char *ppathToVar, UInt count,
                                    SetVarType setType = SV_Sticky) = 0;

  virtual UInt GetVariableArraySize(const char *ppathToVar) = 0;

  virtual bool GetVariableArray(SetArrayType type, const char *ppathToVar,
                                UInt index, void *pdata, UInt count) = 0;

  inline bool SetVariableArray(const char *ppathToVar, UInt index,
                               const GFxValue *pdata, UInt count,
                               SetVarType setType = SV_Sticky);
  inline bool GetVariableArray(const char *ppathToVar, UInt index,
                               GFxValue *pdata, UInt count);

  virtual bool Invoke(const char *pmethodName, GFxValue *presult,
                      const GFxValue *pargs, UInt numArgs) = 0;
  virtual bool Invoke(const char *pmethodName, GFxValue *presult,
                      const char *pargFmt, ...) = 0;
  virtual bool InvokeArgs(const char *pmethodName, GFxValue *presult,
                          const char *pargFmt, va_list args) = 0;

  inline const char *Invoke(const char *pmethodName, const GFxValue *pargs,
                            UInt numArgs);
  inline const char *Invoke(const char *pmethodName, const char *pargFmt, ...);
  inline const char *InvokeArgs(const char *pmethodName, const char *pargFmt,
                                va_list args);

  static inline Float GetRenderPixelScale() { return 20.f; }
};

inline bool GFxMovie::SetVariable(const char *pathToVarArg,
                                  const char *valueArg, SetVarType setTypeArg) {
  GFxValue vVar(valueArg);
  return SetVariable(pathToVarArg, vVar, setTypeArg);
}
inline bool GFxMovie::SetVariable(const char *pathToVarArg,
                                  const wchar_t *valueArg,
                                  SetVarType setTypeArg) {
  GFxValue vVar(valueArg);
  return SetVariable(pathToVarArg, vVar, setTypeArg);
}
inline bool GFxMovie::SetVariableDouble(const char *pathToVarArg,
                                        Double valueArg,
                                        SetVarType setTypeArg) {
  GFxValue vVar(valueArg);
  return SetVariable(pathToVarArg, vVar, setTypeArg);
}
inline const char *GFxMovie::GetVariable(const char *pathToVarArg) const {
  GFxValue vVar(GFxValue::VT_ConvertString);
  GetVariable(&vVar, pathToVarArg);
  if (vVar.GetType() == GFxValue::VT_String)
    return vVar.GetString();
  return NULL;
}
inline const wchar_t *
GFxMovie::GetVariableStringW(const char *pathToVarArg) const {
  GFxValue vVar(GFxValue::VT_ConvertStringW);
  GetVariable(&vVar, pathToVarArg);
  if (vVar.GetType() == GFxValue::VT_StringW)
    return vVar.GetStringW();
  return NULL;
}
inline Double GFxMovie::GetVariableDouble(const char *pathToVarArg) const {
  GFxValue vVar(GFxValue::VT_ConvertNumber);
  GetVariable(&vVar, pathToVarArg);
  if (vVar.GetType() == GFxValue::VT_Number)
    return vVar.GetNumber();
  return 0.0;
}

inline bool GFxMovie::SetVariableArray(const char *pathToVarArg, UInt indexArg,
                                       const GFxValue *dataArg, UInt countArg,
                                       SetVarType setTypeArg) {
  return SetVariableArray(SA_Value, pathToVarArg, indexArg, dataArg, countArg,
                          setTypeArg);
}
inline bool GFxMovie::GetVariableArray(const char *pathToVarArg, UInt indexArg,
                                       GFxValue *dataArg, UInt countArg) {
  return GetVariableArray(SA_Value, pathToVarArg, indexArg, dataArg, countArg);
}

inline const char *GFxMovie::Invoke(const char *methodNameArg,
                                    const GFxValue *argsArg, UInt numArgsArg) {
  GFxValue vVar(GFxValue::VT_ConvertString);
  return Invoke(methodNameArg, &vVar, argsArg, numArgsArg) ? vVar.GetString()
                                                           : 0;
}
inline const char *GFxMovie::Invoke(const char *methodNameArg,
                                    const char *argFmtArg, ...) {
  GFxValue vVar(GFxValue::VT_ConvertString);
  va_list argsVar;
  va_start(argsVar, argFmtArg);
  bool resultVar = InvokeArgs(methodNameArg, &vVar, argFmtArg, argsVar);
  va_end(argsVar);
  return resultVar ? vVar.GetString() : 0;
}
inline const char *GFxMovie::InvokeArgs(const char *methodNameArg,
                                        const char *argFmtArg,
                                        va_list argsArg) {
  GFxValue vVar(GFxValue::VT_ConvertString);
  return InvokeArgs(methodNameArg, &vVar, argFmtArg, argsArg) ? vVar.GetString()
                                                              : 0;
}

class GFxExternalInterface : public GFxState {
public:
  GFxExternalInterface() : GFxState(State_ExternalInterface) {}

  virtual ~GFxExternalInterface() {}

  virtual void Callback(GFxMovieView *pmovieView, const char *methodName,
                        const GFxValue *args, UInt argCount) = 0;
};

inline void GFxSharedState::SetExternalInterface(GFxExternalInterface *pArg) {
  SetState(GFxState::State_ExternalInterface, pArg);
}
inline GPtr<GFxExternalInterface> GFxSharedState::GetExternalInterface() const {
  return *(GFxExternalInterface *)GetStateAddRef(
      GFxState::State_ExternalInterface);
}

class GFxMovieView : public GFxMovie, public GFxSharedState {
protected:
  friend class GFxCharacter;

public:
  virtual void SetViewport(const GViewport &viewDesc) = 0;
  virtual void GetViewport(GViewport *pviewDesc) const = 0;

  GINLINE void SetViewport(SInt bufw, SInt bufh, SInt left, SInt top, SInt w,
                           SInt h, UInt flags = 0) {
    GViewport desc(bufw, bufh, left, top, w, h, flags);
    SetViewport(desc);
  }

  enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder };
  virtual void SetViewScaleMode(ScaleModeType) = 0;
  virtual ScaleModeType GetViewScaleMode() const = 0;
  enum AlignType {
    Align_Center,
    Align_TopCenter,
    Align_BottomCenter,
    Align_CenterLeft,
    Align_CenterRight,
    Align_TopLeft,
    Align_TopRight,
    Align_BottomLeft,
    Align_BottomRight
  };
  virtual void SetViewAlignment(AlignType) = 0;
  virtual AlignType GetViewAlignment() const = 0;

  // The slots below are GFxMovieRoot::vftable 0x00B4CA6C +0x68..+0xC4
  // (slots 26..49): GetVisibleFrameRect 0x0095B0E0, GetSafeRect 0x0095B140
  // (copies the rect at +0x98), SetSafeRect 0x0095B170, Restart 0x0095B200,
  // Advance 0x00959590, Display 0x009525C0, SetBackgroundColor 0x0095B020,
  // SetBackgroundAlpha 0x0095B1C0, GetBackgroundAlpha 0x0095B030,
  // SetNoInvisibleAdvanceFlag 0x0095B080 (stores its bool at +0x9CB),
  // ClearNoInvisibleAdvanceFlag 0x0095B090 (calls the slot before with false),
  // IsNoInvisibleAdvanceFlagSet 0x0095B0A0, HandleEvent 0x009503F0,
  // GetMouseState 0x009507D0 (mouse index, x, y, buttons; ret 0x10),
  // NotifyMouseState 0x009506F0 (float x, float y, buttons, mouse index; ret
  // 0x10), HitTest 0x00950870 (float x, float y, type),
  // SetExternalInterfaceRetVal 0x0094EA90, GetUserData 0x0095B050, SetUserData
  // 0x0095B060, AttachDisplayCallback 0x0094D680, IsMovieFocused 0x0095B070,
  // GetDirtyFlag 0x0094D930, SetMouseCursorCount 0x0095AFC0 (clamps to 4,
  // stores +0x9B8), GetMouseCursorCount 0x0095AFE0. No slot for an
  // EnableMouseSupport.
  virtual GRectF GetVisibleFrameRect() const = 0;

  virtual GRectF GetSafeRect() const = 0;
  virtual void SetSafeRect(const GRectF &rect) = 0;

  virtual void Restart() = 0;

  virtual Float Advance(Float deltaT, UInt frameCatchUpCount = 2) = 0;

  virtual void Display() = 0;

  virtual void SetBackgroundColor(const GColor BgColor) = 0;

  virtual void SetBackgroundAlpha(Float alpha) = 0;
  virtual Float GetBackgroundAlpha() const = 0;

  virtual void SetNoInvisibleAdvanceFlag(bool f) = 0;
  virtual void ClearNoInvisibleAdvanceFlag() = 0;
  virtual bool IsNoInvisibleAdvanceFlagSet() const = 0;

  enum HE_ReturnValueType {
    HE_NotHandled = 0,
    HE_Handled = 1,
    HE_NoDefaultAction = 2,
    HE_Completed = (HE_Handled | HE_NoDefaultAction)
  };
  virtual UInt HandleEvent(const GFxEvent &event) = 0;

  virtual void GetMouseState(UInt mouseIndex, Float *x, Float *y,
                             UInt *buttons) = 0;

  virtual void NotifyMouseState(Float x, Float y, UInt buttons,
                                UInt mouseIndex = 0) = 0;

  enum HitTestType {
    HitTest_Bounds = 0,
    HitTest_Shapes = 1,
    HitTest_ButtonEvents = 2,
    HitTest_ShapesNoInvisible = 3
  };

  virtual bool HitTest(Float x, Float y,
                       HitTestType testCond = HitTest_Shapes) = 0;

  virtual void SetExternalInterfaceRetVal(const GFxValue &) = 0;

  virtual void *GetUserData() const = 0;
  virtual void SetUserData(void *) = 0;

  virtual bool AttachDisplayCallback(const char *ppathToObject,
                                     void(GCDECL *callback)(void *puser),
                                     void *puser) = 0;

  virtual bool IsMovieFocused() const = 0;

  virtual bool GetDirtyFlag(bool doReset = true) = 0;

  virtual void SetMouseCursorCount(UInt n) = 0;
  virtual UInt GetMouseCursorCount() const = 0;
};

#endif
