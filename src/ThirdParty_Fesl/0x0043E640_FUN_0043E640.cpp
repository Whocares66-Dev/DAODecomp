#include "Stub.h"
struct Context
{
    int unk0;
    char unk4[0x74];
    int unk78;
};
struct Reader
{
    Stub *object;
    int position;
    bool FUN_004223B0(void *, int, unsigned *);
};
namespace Fesl
{
class FeslDateTime
{
  public:
    int unk0[25];
    int unk64;
    int pad68[4];
    FeslDateTime *FUN_0043C3A0(const FeslDateTime &);
    void FUN_00439BC0();
};
} // namespace Fesl
class FeslObject
{
  public:
    void FUN_0043D000(void *);
};
class Container
{
  public:
    Fesl::FeslDateTime *FUN_00437BF0(int);
};
class FeslLookup
{
  public:
    Container *FUN_00439C00(const char *);
};
class FeslContainer
{
  public:
    void FUN_00437E20(void (*)(), Context *, int);
};
class Service
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual FeslObject *Get();
};
extern Service *DAT_00C1D9E4;
extern bool __fastcall FUN_004371B0(Context *);
extern int FUN_0041E7B0(int, int, int);
extern void FUN_00437B80();
struct ResultService
{
    int FUN_00437650(unsigned);
};
// Reads a response and updates the pending achievement callback.
// FUNCTION: 0x0043E640
void __fastcall FUN_0043E640(Context *self, void *, Stub *arg, int unused)
{
    unsigned status = arg->GetDword_0x20();
    Reader reader;
    reader.position = 0;
    reader.object = arg;
    Fesl::FeslDateTime date;
    int buffer[8];
    do
    {
        if (status)
            goto error;
    } while (reader.FUN_004223B0(buffer, 32, &status));
    int result;
    if (!status)
    {
        if (FUN_004371B0(self))
        {
            FeslLookup *lookup = (FeslLookup *)DAT_00C1D9E4->Get();
            Container *c = lookup->FUN_00439C00(self->unk4);
            if (c)
            {
                Fesl::FeslDateTime *value = c->FUN_00437BF0(self->unk78);
                if (value)
                {
                    date.FUN_0043C3A0(*value);
                    date.unk64 = 0;
                    DAT_00C1D9E4->Get()->FUN_0043D000(&date);
                    date.FUN_00439BC0();
                }
            }
        }
        FUN_0041E7B0(0x41434849, 0x45564e44, 0);
        --self->unk78;
        ResultService *rs = (ResultService *)DAT_00C1D9E4->Get();
        result = rs->FUN_00437650(0);
    }
    else
    {
    error:
        unsigned code = arg->GetDword_0x20();
        ResultService *rs = (ResultService *)DAT_00C1D9E4->Get();
        result = rs->FUN_00437650(code);
    }
    FeslObject *obj = DAT_00C1D9E4->Get();
    ((FeslContainer *)((char *)obj + 0xa0))->FUN_00437E20(FUN_00437B80, self, result);
}
