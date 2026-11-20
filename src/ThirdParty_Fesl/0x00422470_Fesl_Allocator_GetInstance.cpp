namespace Fesl {
struct Allocator { static int GetInstance(); };
}
extern int DAT_00c1d9e0;
int FID_conflict__wprintf(const char* fmt, ...);

// FUNCTION: 0x00422470
int Fesl::Allocator::GetInstance()
{
    if (DAT_00c1d9e0 == 0) {
        FID_conflict__wprintf("no FESL allocator defined\n");
    }
    return DAT_00c1d9e0;
}
