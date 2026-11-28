// Candidate for 0x0089E0F0 NXU::EnumToString. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace NXU
{
// FUNCTION: 0x0089E0F0 NXU::EnumToString
const char *EnumToString(int value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_SWEPT_SHAPE";
        break;
    }
    return result;
}
} // namespace NXU
