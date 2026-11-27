// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxColorTransform.h"

// FUNCTION: 0x009C83F0
void GASColorTransformProto::Concat(const GASFnCall &fn) {
  if (fn.NArgs > 0) {
    GASObject *object = fn.Arg(0).ToObject(fn.Env);
    if (object) {
      CHECK_THIS_PTR(fn, ColorTransform, "ColorTransform");
      GASColorTransformObject *target =
          static_cast<GASColorTransformObject *>(fn.ThisPtr);
      if (object->GetObjectType() == Object_ColorTransform)
        target->ColorTransform.Concatenate(
            static_cast<GASColorTransformObject *>(object)->ColorTransform);
      else {
        GASValue properties[GFxColorTransform_NumProperties];
        GFxObject_GetColorTransformProperties(fn.Env, object, properties);
        GASColorTransform transform;
        transform.M_[0][0] =
            Float(properties[GFxColorTransform_RedMultiplier].ToNumber(fn.Env));
        transform.M_[1][0] = Float(
            properties[GFxColorTransform_GreenMultiplier].ToNumber(fn.Env));
        transform.M_[2][0] = Float(
            properties[GFxColorTransform_BlueMultiplier].ToNumber(fn.Env));
        transform.M_[3][0] = Float(
            properties[GFxColorTransform_AlphaMultiplier].ToNumber(fn.Env));
        transform.M_[0][1] =
            Float(properties[GFxColorTransform_RedOffset].ToNumber(fn.Env));
        transform.M_[1][1] =
            Float(properties[GFxColorTransform_GreenOffset].ToNumber(fn.Env));
        transform.M_[2][1] =
            Float(properties[GFxColorTransform_BlueOffset].ToNumber(fn.Env));
        transform.M_[3][1] =
            Float(properties[GFxColorTransform_AlphaOffset].ToNumber(fn.Env));
        target->ColorTransform.Concatenate(transform);
      }
    }
  }
}

// FUNCTION: 0x009C8570
void GASColorTransformProto::ToString(const GASFnCall &fn) {
  CHECK_THIS_PTR(fn, ColorTransform, "ColorTransform");
  const GASColorTransform &transform =
      static_cast<GASColorTransformObject *>(fn.ThisPtr)->ColorTransform;
  GASString values[] = {GASValue(transform.M_[0][0]).ToString(fn.Env, 6),
                        GASValue(transform.M_[1][0]).ToString(fn.Env, 6),
                        GASValue(transform.M_[2][0]).ToString(fn.Env, 6),
                        GASValue(transform.M_[3][0]).ToString(fn.Env, 6),
                        GASValue(transform.M_[0][1]).ToString(fn.Env, 6),
                        GASValue(transform.M_[1][1]).ToString(fn.Env, 6),
                        GASValue(transform.M_[2][1]).ToString(fn.Env, 6),
                        GASValue(transform.M_[3][1]).ToString(fn.Env, 6)};
  GFxString result;
  result += "(redMultiplier=";
  result += values[0].ToCStr();
  result += ", greenMultiplier=";
  result += values[1].ToCStr();
  result += ", blueMultiplier=";
  result += values[2].ToCStr();
  result += ", alphaMultiplier=";
  result += values[3].ToCStr();
  result += ", redOffset=";
  result += values[4].ToCStr();
  result += ", greenOffset=";
  result += values[5].ToCStr();
  result += ", blueOffset=";
  result += values[6].ToCStr();
  result += ", alphaOffset=";
  result += values[7].ToCStr();
  result += ")";
  fn.Result->SetString(fn.Env->CreateString(result));
}
