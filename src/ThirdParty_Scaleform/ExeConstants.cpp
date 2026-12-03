// Constants the exe keeps in .rdata, loaded from memory by their users: defined in a unit that does not use them.
extern const char *const PTR_DAT_00B499E4[3] = {"None", "Pixel", "LCD"};
extern const unsigned char DAT_00B4CC8C[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};
extern const unsigned short DAT_00B4F58C[6] = {0, 1, 2, 2, 1, 3};
extern const float DAT_00B55020 = 2000.0f;
extern const unsigned char DAT_00B55070[16] = {4, 5, 7, 8, 3, 0, 6, 0, 1, 2, 0, 0, 0, 0, 0, 0};
extern const unsigned long long DAT_00B50E74 = 0x8000000000000000ULL;
extern const unsigned long long DAT_00B50E7C = 0ULL;
extern const int DAT_00B53618[2][12] = {31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366};

#include "GFxFontPackParams.h"

const Float GFxFontPackParams::GlyphBoundBox = 1536.0f;
