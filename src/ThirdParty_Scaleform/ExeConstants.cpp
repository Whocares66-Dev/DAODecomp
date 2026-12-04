#include "GFxFontPackParams.h"
#include "GFxState.h"
// Constants the exe keeps in .rdata, loaded from memory by their users: defined in a unit that does not use them.
extern const char *const g_gfxTagLoaderNames[3] = {"None", "Pixel", "LCD"};
extern const unsigned char g_gfxEdgeTypeBits[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};
extern const unsigned short g_gfxTextAlignTable[6] = {0, 1, 2, 2, 1, 3};
extern const float DAT_00B55020 = 2000.0f;
extern const unsigned char g_gfxFontStyleMap[16] = {4, 5, 7, 8, 3, 0, 6, 0, 1, 2, 0, 0, 0, 0, 0, 0};
extern const unsigned long long g_gasNumberPosInfBits = 0x8000000000000000ULL;
extern const unsigned long long g_gasNumberNegZeroBits = 0ULL;
extern const int g_gasDateDaysPerMonth[2][12] = {31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365,
                                                 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366};
extern const double g_gfxDefaultScale = -1.0;
extern const float g_gfxDefaultCurveError = 100.0f;
extern const float g_gfxDefaultStrokerAAWidth = 1.2f;
extern const GFxState::StateType g_gfxDisplayStateTypes[5] = {
    GFxState::State_RenderConfig, GFxState::State_GradientParams,
    GFxState::State_ImageCreator, GFxState::State_FontCacheManager,
    GFxState::State_Log,
};

const Float GFxFontPackParams::GlyphBoundBox = 1536.0f;
