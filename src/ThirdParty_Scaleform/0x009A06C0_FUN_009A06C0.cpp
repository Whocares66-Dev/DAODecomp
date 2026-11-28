#include <string.h>

class Holder
{
  public:
    int pad0[4];
    int *data;
    void Release();
    void FUN_009A0690(int count);
    void FUN_009A06C0(int *values);
};

// FUNCTION: 0x009A06C0
void Holder::FUN_009A06C0(int *values)
{
    if (values != 0)
    {
        int count = values[0];
        if (data == 0 || *data != count)
        {
            FUN_009A0690(count);
        }
        memcpy(data + 1, values + 1, count * 4);
        return;
    }
    Release();
}
