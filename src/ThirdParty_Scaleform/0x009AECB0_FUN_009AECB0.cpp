#include <windows.h>
namespace GMemory
{
void __stdcall Free(void *);
}
struct RefData
{
    int a, b;
    volatile LONG refs;
};
int **__fastcall FUN_0090F280(int **);
struct RefOutput
{
    RefData **ptr;
};
bool __fastcall FUN_0094E4C0(int *, RefOutput);
struct RCPtr
{
    int value;
    void FUN_0090F6E0(const char *);
    void FUN_0090F880(void *);
    void FUN_0090F970(const char *);
};
struct Value
{
    int type;
    int pad;
    double number;
};
struct Movie
{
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
    virtual void SetVariable(const char *, Value *, int);
};
struct Data
{
    Movie *movie;
    char pad[12];
    RCPtr path;
    char pad14[8];
    RCPtr message;
};
namespace _anon_2DF6E4B4
{
struct StatusWindowLoader
{
    char pad[0x38];
    Data *data;
    void FUN_009AECB0(int, int, const char *, int);
};
} // namespace _anon_2DF6E4B4
// Reports an error while loading the status window.
// FUNCTION: 0x009AECB0
void _anon_2DF6E4B4::StatusWindowLoader::FUN_009AECB0(int a, int b, const char *text, int d)
{
    data->message.FUN_0090F6E0("Error in loading status window from ");
    data->message.FUN_0090F880(&data->path);
    if (data->movie)
    {
        RefData *ref;
        FUN_0090F280((int **)&ref);
        RefOutput output = {&ref};
        FUN_0094E4C0((int *)data->movie, output);
        data->message.FUN_0090F970(" at ");
        data->message.FUN_0090F880(&ref);
        Value value;
        value.number = -1.0;
        value.type = 3;
        data->movie->SetVariable("_global.gfx_ime_status_window_state", &value, 1);
        RefData *saved = ref;
        if (InterlockedExchangeAdd(&saved->refs, -1) - 1 == 0)
            GMemory::Free(saved);
    }
    data->message.FUN_0090F970(": ");
    data->message.FUN_0090F970(text);
}
