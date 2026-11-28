namespace NXU
{
// FUNCTION: 0x0089EDC0 NXU::EnumToString
const char *EnumToString(int value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        result = "NX_FFSG_EXCLUDE_GROUP";
        break;
    }
    return result;
}
} // namespace NXU
