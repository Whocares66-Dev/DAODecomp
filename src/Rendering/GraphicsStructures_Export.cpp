#include "ECBase/ECString.h"
#include "Math/Vector4f.h"

namespace GraphicsStructures
{

// FUNCTION: 0x0055D770
int __cdecl GetExportValueId(ECBase::ECString *name)
{
    if (name->EqualsNoCase(L"Rotation") == true)
        return 0;
    if (name->EqualsNoCase(L"Translation") == true)
        return 1;
    if (name->EqualsNoCase(L"Scale") == true)
        return 27;
    if (name->EqualsNoCase(L"GOBRotation") == true)
        return 4;
    if (name->EqualsNoCase(L"GOBTranslation") == true)
        return 5;
    if (name->EqualsNoCase(L"GOBScale") == true)
        return 26;
    if (name->EqualsNoCase(L"MinBBox") == true)
        return 2;
    if (name->EqualsNoCase(L"MaxBBox") == true)
        return 3;
    if (name->EqualsNoCase(L"Life") == true)
        return 6;
    if (name->EqualsNoCase(L"LifeRange") == true)
        return 7;
    if (name->EqualsNoCase(L"Birthrate") == true)
        return 8;
    if (name->EqualsNoCase(L"BirthrateRange") == true)
        return 9;
    if (name->EqualsNoCase(L"InitialSpeed") == true)
        return 10;
    if (name->EqualsNoCase(L"InitialSpeedRange") == true)
        return 11;
    if (name->EqualsNoCase(L"Acceleration") == true)
        return 12;
    if (name->EqualsNoCase(L"GravityMultiplier") == true)
        return 13;
    if (name->EqualsNoCase(L"InitialRotationSpeed") == true)
        return 14;
    if (name->EqualsNoCase(L"InitialRotationSpeedRange") == true)
        return 15;
    if (name->EqualsNoCase(L"RotationalAcceleration") == true)
        return 31;
    if (name->EqualsNoCase(L"SpawnSpreadX") == true)
        return 16;
    if (name->EqualsNoCase(L"SpawnSpreadY") == true)
        return 17;
    if (name->EqualsNoCase(L"MovementSpreadX") == true)
        return 18;
    if (name->EqualsNoCase(L"MovementSpreadY") == true)
        return 19;
    if (name->EqualsNoCase(L"InvMovementSpreadUpdateDelay") == true)
        return 20;
    if (name->EqualsNoCase(L"ScaleRange") == true)
        return 21;
    if (name->EqualsNoCase(L"TargetAttraction") == true)
        return 22;
    if (name->EqualsNoCase(L"TargetRadius") == true)
        return 23;
    if (name->EqualsNoCase(L"AgeMapColorMultiplier") == true)
        return 28;
    if (name->EqualsNoCase(L"AgeMapScaleXMultiplier") == true)
        return 29;
    if (name->EqualsNoCase(L"AgeMapScaleYMultiplier") == true)
        return 30;
    if (name->EqualsNoCase(L"WorldAxisAcceleration") == true)
        return 32;
    if (name->EqualsNoCase(L"Color") == true)
        return 24;
    if (name->EqualsNoCase(L"Radius") == true)
        return 25;
    if (name->EqualsNoCase(L"RemoteMaterialTintColor") == true)
        return 33;
    if (name->EqualsNoCase(L"RemoteMaterialFresnelFalloff") == true)
        return 34;
    if (name->EqualsNoCase(L"RemoteMaterialAlpha") == true)
        return 35;
    if (name->EqualsNoCase(L"MaterialColor"))
        return 36;
    return name->EqualsNoCase(L"SplatColorMultiplier") ? 37 : -1;
}

// FUNCTION: 0x0055F340
const Math::Vector4f *__cdecl GetZeroVector4()
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero;
}

} // namespace GraphicsStructures
