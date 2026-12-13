// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxMatrix.h"
#include "gfx/GASMatrixCtorFunction.h"
#include "gfx/GFxPoint.h"

extern const GASNameFunction g_gasMatrixFunctionTable[];

// FUNCTION: 0x009C4B20 GASMatrixObject::GetMatrixAsValuesArray
GASMatrixObject::GASMatrixArray *GASMatrixObject::GetMatrixAsValuesArray(GASStringContext *sc,
                                                                         GASMatrixObject::GASMatrixArray *values)
{
    if (!GetConstMemberRaw(sc, "a", &(*values)[0]))
        (*values)[0] = 1;
    if (!GetConstMemberRaw(sc, "b", &(*values)[1]))
        (*values)[1] = 0;
    if (!GetConstMemberRaw(sc, "c", &(*values)[2]))
        (*values)[2] = 0;
    if (!GetConstMemberRaw(sc, "d", &(*values)[3]))
        (*values)[3] = 1;
    if (!GetConstMemberRaw(sc, "tx", &(*values)[4]))
        (*values)[4] = 0;
    if (!GetConstMemberRaw(sc, "ty", &(*values)[5]))
        (*values)[5] = 0;
    return values;
}

static inline void ReadMatrixElement(GASMatrixObject *object, GASEnvironment *env, GASValue &value, const char *name,
                                     Float &element, Float fallback)
{
    if (object->GetConstMemberRaw(env->GetSC(), name, &value))
        element = static_cast<Float>(value.ToNumber(env));
    else
        element = fallback;
}

// FUNCTION: 0x009C4CB0
GMatrix2D GASMatrixObject::GetMatrix(GASEnvironment *env)
{
    GMatrix2D m;
    GASValue value;
    ReadMatrixElement(this, env, value, "a", m.M_[0][0], 1.0f);
    ReadMatrixElement(this, env, value, "b", m.M_[1][0], 0.0f);
    ReadMatrixElement(this, env, value, "c", m.M_[0][1], 0.0f);
    ReadMatrixElement(this, env, value, "d", m.M_[1][1], 1.0f);
    ReadMatrixElement(this, env, value, "tx", m.M_[0][2], 0.0f);
    ReadMatrixElement(this, env, value, "ty", m.M_[1][2], 0.0f);
    return m;
}

// FUNCTION: 0x009C4DF0
void GASMatrixObject::SetMatrix(GASEnvironment *env, const GMatrix2D &m)
{
    GASStringContext *psc = env->GetSC();
    SetConstMemberRaw(psc, "a", GASValue(m.M_[0][0]));
    SetConstMemberRaw(psc, "b", GASValue(m.M_[1][0]));
    SetConstMemberRaw(psc, "c", GASValue(m.M_[0][1]));
    SetConstMemberRaw(psc, "d", GASValue(m.M_[1][1]));
    SetConstMemberRaw(psc, "tx", GASValue(m.M_[0][2]));
    SetConstMemberRaw(psc, "ty", GASValue(m.M_[1][2]));
}

// FUNCTION: 0x009C4F20
void GASMatrixObject::SetMatrixTwips(GASStringContext *psc, const GMatrix2D &m)
{
    SetConstMemberRaw(psc, "a", GASValue(m.M_[0][0]));
    SetConstMemberRaw(psc, "b", GASValue(m.M_[1][0]));
    SetConstMemberRaw(psc, "c", GASValue(m.M_[0][1]));
    SetConstMemberRaw(psc, "d", GASValue(m.M_[1][1]));
    SetConstMemberRaw(psc, "tx", GASValue(TwipsToPixels(GASNumber(m.M_[0][2]))));
    SetConstMemberRaw(psc, "ty", GASValue(TwipsToPixels(GASNumber(m.M_[1][2]))));
}

static inline bool GetMatrixReceiver(const GASFnCall &fn, GASMatrixObject *&receiver)
{
    if (!fn.CheckThisPtr(GASObjectInterface::Object_Matrix))
    {
        fn.ThisPtrError("Matrix", NULL, 0);
        return false;
    }
    receiver = static_cast<GASMatrixObject *>(fn.ThisPtr);
    return true;
}

// FUNCTION: 0x009C5070
void GASMatrixProto::ToString(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self)
    {
        GASMatrixObject::GASMatrixArray values;
        self->GetMatrixAsValuesArray(fn.Env->GetSC(), &values);

        GASString strings[] = {
            values[0].ToPrimitive(fn.Env).ToString(fn.Env, 6), values[1].ToPrimitive(fn.Env).ToString(fn.Env, 6),
            values[2].ToPrimitive(fn.Env).ToString(fn.Env, 6), values[3].ToPrimitive(fn.Env).ToString(fn.Env, 6),
            values[4].ToPrimitive(fn.Env).ToString(fn.Env, 6), values[5].ToPrimitive(fn.Env).ToString(fn.Env, 6)};
        GFxString text;
        text += "(a=";
        text += strings[0].ToCStr();
        text += ", b=";
        text += strings[1].ToCStr();
        text += ", c=";
        text += strings[2].ToCStr();
        text += ", d=";
        text += strings[3].ToCStr();
        text += ", tx=";
        text += strings[4].ToCStr();
        text += ", ty=";
        text += strings[5].ToCStr();
        text += ")";
        fn.Result->SetString(fn.Env->CreateString(text));
    }
}

// FUNCTION: 0x009C5380
void GASMatrixProto::Concat(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 0)
    {
        GASObject *other = fn.Arg(0).ToObject(fn.Env);
        if (other->GetObjectType() == Object_Matrix)
        {
            GMatrix2D matrix = self->GetMatrix(fn.Env);
            matrix.Append(static_cast<GASMatrixObject *>(other)->GetMatrix(fn.Env));
            self->SetMatrix(fn.Env, matrix);
        }
    }
}

// VC8 leaves calls to this helper out of line for the nested translation arguments in both box methods.
static inline Float MatrixArgument(const GASFnCall &fn, int index)
{
    return static_cast<Float>(fn.Arg(index).ToNumber(fn.Env));
}

// FUNCTION: 0x009C5430
void GASMatrixProto::CreateBox(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 1)
    {
        GMatrix2D matrix;
        const Float sx = MatrixArgument(fn, 0);
        const Float sy = MatrixArgument(fn, 1);
        Float angle = 0.0f, tx = 0.0f, ty = 0.0f;
        if (fn.NArgs > 2)
        {
            angle = MatrixArgument(fn, 2);
            if (fn.NArgs > 3)
            {
                tx = static_cast<Float>(fn.Arg(3).ToNumber(fn.Env));
                if (fn.NArgs > 4)
                    ty = static_cast<Float>(fn.Arg(4).ToNumber(fn.Env));
            }
        }
        matrix.AppendRotation(angle);
        matrix.AppendScaling(sx, sy);
        matrix.AppendTranslation(tx, ty);
        self->SetMatrix(fn.Env, matrix);
    }
}

// FUNCTION: 0x009C55F0
void GASMatrixProto::CreateGradientBox(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 1)
    {
        GMatrix2D matrix;
        Float width = MatrixArgument(fn, 0);
        Float height = MatrixArgument(fn, 1);
        Float angle = 0.0f, tx = width * 0.5f, ty = height * 0.5f;
        if (fn.NArgs > 2)
        {
            angle = MatrixArgument(fn, 2);
            if (fn.NArgs > 3)
            {
                tx += static_cast<Float>(fn.Arg(3).ToNumber(fn.Env));
                if (fn.NArgs > 4)
                    ty += static_cast<Float>(fn.Arg(4).ToNumber(fn.Env));
            }
        }
        width *= GASGradientBoxMagicNumber;
        height *= GASGradientBoxMagicNumber;
        matrix.AppendRotation(angle);
        matrix.AppendScaling(width, height);
        matrix.AppendTranslation(tx, ty);
        self->SetMatrix(fn.Env, matrix);
    }
}

// FUNCTION: 0x009C5800
void GASMatrixProto::Identity(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self)
    {
        GMatrix2D matrix;
        self->SetMatrix(fn.Env, matrix);
    }
}

// FUNCTION: 0x009C5860
void GASMatrixProto::Invert(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self)
    {
        self->SetMatrix(fn.Env, self->GetMatrix(fn.Env).Invert());
    }
}

// FUNCTION: 0x009C5900
void GASMatrixProto::Rotate(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 0)
    {
        const Float angle = MatrixArgument(fn, 0);
        GMatrix2D matrix = self->GetMatrix(fn.Env);
        matrix.AppendRotation(angle);
        self->SetMatrix(fn.Env, matrix);
    }
}

// FUNCTION: 0x009C59F0
void GASMatrixProto::Scale(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 1)
    {
        const Float sx = MatrixArgument(fn, 0);
        const Float sy = MatrixArgument(fn, 1);
        GMatrix2D matrix = self->GetMatrix(fn.Env);
        matrix.AppendScaling(sx, sy);
        self->SetMatrix(fn.Env, matrix);
    }
}

// FUNCTION: 0x009C5AE0
void GASMatrixProto::Translate(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 1)
    {
        const Float tx = MatrixArgument(fn, 0);
        const Float ty = MatrixArgument(fn, 1);
        GMatrix2D matrix = self->GetMatrix(fn.Env);
        matrix.AppendTranslation(tx, ty);
        self->SetMatrix(fn.Env, matrix);
    }
}

// FUNCTION: 0x009C5B90
void GASMatrixProto::TransformPoint(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 0)
    {
        GASObject *object = fn.Arg(0).ToObject(fn.Env);
        if (object && object->GetObjectType() == Object_Point)
        {
            GMatrix2D matrix = self->GetMatrix(fn.Env);
            GASValue input[GFxPoint_NumProperties];
            static_cast<GASPointObject *>(object)->GetProperties(fn.Env->GetSC(), input);
            GPtr<GASPointObject> result(new GASPointObject(fn.Env), GPtr<GASPointObject>::Adopt);
            GASValue output[GFxPoint_NumProperties];

            GASValue x(matrix.M_[0][0]);
            x.Mul(fn.Env, input[GFxPoint_X]);
            GASValue y(matrix.M_[0][1]);
            y.Mul(fn.Env, input[GFxPoint_Y]);
            output[GFxPoint_X] = GASValue(matrix.M_[0][2]);
            output[GFxPoint_X].Add(fn.Env, x);
            output[GFxPoint_X].Add(fn.Env, y);

            x = GASValue(matrix.M_[1][0]);
            x.Mul(fn.Env, input[GFxPoint_X]);
            y = GASValue(matrix.M_[1][1]);
            y.Mul(fn.Env, input[GFxPoint_Y]);
            output[GFxPoint_Y] = GASValue(matrix.M_[1][2]);
            output[GFxPoint_Y].Add(fn.Env, x);
            output[GFxPoint_Y].Add(fn.Env, y);
            result->SetProperties(fn.Env->GetSC(), output);
            fn.Result->SetAsObject(result.GetPtr());
        }
    }
}

// FUNCTION: 0x009C5E60
void GASMatrixProto::DeltaTransformPoint(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (self && fn.NArgs > 0)
    {
        GASObject *object = fn.Arg(0).ToObject(fn.Env);
        if (object && object->GetObjectType() == Object_Point)
        {
            GMatrix2D matrix = self->GetMatrix(fn.Env);
            GASValue input[GFxPoint_NumProperties];
            static_cast<GASPointObject *>(object)->GetProperties(fn.Env->GetSC(), input);
            GPtr<GASPointObject> result(new GASPointObject(fn.Env), GPtr<GASPointObject>::Adopt);
            GASValue output[GFxPoint_NumProperties];

            GASValue x(matrix.M_[0][0]);
            x.Mul(fn.Env, input[GFxPoint_X]);
            output[GFxPoint_X] = GASValue(matrix.M_[0][1]);
            output[GFxPoint_X].Mul(fn.Env, input[GFxPoint_Y]);
            output[GFxPoint_X].Add(fn.Env, x);

            x = GASValue(matrix.M_[1][0]);
            x.Mul(fn.Env, input[GFxPoint_X]);
            output[GFxPoint_Y] = GASValue(matrix.M_[1][1]);
            output[GFxPoint_Y].Mul(fn.Env, input[GFxPoint_Y]);
            output[GFxPoint_Y].Add(fn.Env, x);
            result->SetProperties(fn.Env->GetSC(), output);
            fn.Result->SetAsObject(result.GetPtr());
        }
    }
}

// FUNCTION: 0x009C6500 GASMatrixCtorFunction::CreateNewObject
GASObject *GASMatrixCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASMatrixObject(env);
}

// FUNCTION: 0x009C60B0
GASMatrixObject::GASMatrixObject(GASEnvironment *penv) : GASObject()
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_Matrix));
    GMatrix2D identity;
    SetMatrix(penv, identity);
}

// FUNCTION: 0x009C6130
void GASMatrixProto::Clone(const GASFnCall &fn)
{
    GASMatrixObject *self;
    if (!GetMatrixReceiver(fn, self))
        return;
    if (!self)
    {
        fn.Result->SetUndefined();
        return;
    }

    GPtr<GASMatrixObject> result(new GASMatrixObject(fn.Env), GPtr<GASMatrixObject>::Adopt);
    result->SetMatrix(fn.Env, self->GetMatrix(fn.Env));
    fn.Result->SetAsObject(result.GetPtr());
}

// FUNCTION: 0x009C61F0
void GASMatrixProto::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASMatrixObject> object;
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == Object_Matrix && !fn.ThisPtr->IsBuiltinPrototype())
        object = static_cast<GASMatrixObject *>(fn.ThisPtr);
    else
        object.AdoptPtr(new GASMatrixObject(fn.Env));
    fn.Result->SetAsObject(object);
    if (fn.NArgs > 0)
    {
        GASStringContext *context = fn.Env->GetSC();
        object->SetConstMemberRaw(context, "a", fn.Arg(0));
        if (fn.NArgs > 1)
        {
            object->SetConstMemberRaw(context, "b", fn.Arg(1));
            if (fn.NArgs > 2)
            {
                object->SetConstMemberRaw(context, "c", fn.Arg(2));
                if (fn.NArgs > 3)
                {
                    object->SetConstMemberRaw(context, "d", fn.Arg(3));
                    if (fn.NArgs > 4)
                    {
                        object->SetConstMemberRaw(context, "tx", fn.Arg(4));
                        if (fn.NArgs > 5)
                            object->SetConstMemberRaw(context, "ty", fn.Arg(5));
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x009C6350 GASPrototype<GASMatrixObject,GASEnvironment>::GASPrototype

// FUNCTION: 0x009C6450 GASPrototype<GASMatrixObject,GASEnvironment>::~GASPrototype

// FUNCTION: 0x009C6530
GASMatrixProto::GASMatrixProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASMatrixObject>(psc, prototype, constructor)
{
    InitFunctionMembers(psc, g_gasMatrixFunctionTable, prototype);
}

// FUNCTION: 0x009C6570 GASMatrixCtorFunction::Register
GASFunctionRef GASMatrixCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASMatrixCtorFunction(&sc));
    GPtr<GASObject> proto(new GASMatrixProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor), GPtr<GASObject>::Adopt);
    gc->SetPrototype(GASBuiltin_Matrix, proto);
    gc->FlashGeomPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Matrix), GASValue(ctor));
    return ctor;
}

const GASNameFunction g_gasMatrixFunctionTable[] = {{"toString", &GASMatrixProto::ToString},
                                                    {"valueOf", &GASMatrixProto::ToString},
                                                    {"clone", &GASMatrixProto::Clone},
                                                    {"concat", &GASMatrixProto::Concat},
                                                    {"createBox", &GASMatrixProto::CreateBox},
                                                    {"createGradientBox", &GASMatrixProto::CreateGradientBox},
                                                    {"deltaTransformPoint", &GASMatrixProto::DeltaTransformPoint},
                                                    {"identity", &GASMatrixProto::Identity},
                                                    {"invert", &GASMatrixProto::Invert},
                                                    {"rotate", &GASMatrixProto::Rotate},
                                                    {"scale", &GASMatrixProto::Scale},
                                                    {"transformPoint", &GASMatrixProto::TransformPoint},
                                                    {"translate", &GASMatrixProto::Translate},
                                                    {0, 0}};
