struct FeslTagFields {
    int Find(const char* tag);
};
extern const char* DAT_00BF1484;
namespace DirtySDK { int TagFieldGetNumber(int field, int defaultValue); }
// FUNCTION: 0x00425250
int __stdcall FUN_00425250(const char* fields)
{
    int field = ((FeslTagFields*)fields)->Find(DAT_00BF1484);
    if (field != 0)
        return DirtySDK::TagFieldGetNumber(field, 0);
    return 0;
}
