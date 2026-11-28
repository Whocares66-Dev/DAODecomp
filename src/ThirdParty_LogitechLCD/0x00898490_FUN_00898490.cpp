#include <windows.h>
class CEzLcdPage
{
  public:
    void *GetObjectW(int);
    int FUN_00898490(int, int, int);
};
struct Size
{
    int width;
    int height;
};
typedef Size *(__thiscall *GetSizeFn)(void *);
typedef int(__thiscall *GetTypeFn)(void *);
typedef void(__thiscall *SetPositionFn)(void *, int, int);
// Checks an LCD object's position and sets it.
// FUNCTION: 0x00898490
int CEzLcdPage::FUN_00898490(int id, int x, int y)
{
    void *object = GetObjectW(id);
    Size size = *((GetSizeFn)(*(void ***)object)[8])(object);
    int type = ((GetTypeFn)(*(void ***)object)[23])(object);
    if ((type == 0 || type == 1 || type == 3) && (x < 0 || y < 0 || size.width + x > 160))
        MessageBoxW(0, L"ERROR: text or progress bar object is out of bounds", L"Logitech LCD", 0x30);
    ((SetPositionFn)(*(void ***)object)[3])(object, x, y);
    return 0;
}
