#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct GValue
{
    int type;
    int pad;
    double number;
};
struct RefData;
struct GInterface
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c(const char *, GValue *, int);
};
struct GRef
{
    int a, b;
    LONG refs;
};
struct RefData
{
    GRef *p;
};
struct RCPtr
{
    int *p;
    void FUN_0090F6E0(const char *);
    void FUN_0090F880(const RefData &);
    void FUN_0090F970(const char *);
};
struct GData
{
    GInterface *iface;
    char pad[0x10];
    RefData name;
    char pad18[8];
    RCPtr text;
};
int **__fastcall FUN_0090F280(int **);
struct RefArg
{
    RefData *p;
};
bool __fastcall FUN_0094E4C0(int *, RefArg);
namespace _anon_2DF6E4B4
{
class LangBarLoader
{
    char pad[0x38];
    GData *data;

  public:
    void FUN_009AEFD0(int, int, const char *, int);
};
} // namespace _anon_2DF6E4B4
// Reports a language bar load error and updates the script state.
// FUNCTION: 0x009AEFD0
void _anon_2DF6E4B4::LangBarLoader::FUN_009AEFD0(int a, int b, const char *message, int d)
{
    data->text.FUN_0090F6E0("Error in loading language bar from ");
    data->text.FUN_0090F880(data->name);
    if (data->iface)
    {
        RefData ref;
        FUN_0090F280((int **)&ref);
        RefArg arg = {&ref};
        FUN_0094E4C0((int *)data->iface, arg);
        data->text.FUN_0090F970(" at ");
        data->text.FUN_0090F880(ref);
        GValue value;
        value.number = -1.0;
        value.type = 3;
        data->iface->f2c("_global.gfx_ime_lang_bar_state", &value, 1);
        GRef *saved = ref.p;
        if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0)
            GMemory::Free(saved);
    }
    data->text.FUN_0090F970(": ");
    data->text.FUN_0090F970(message);
}
