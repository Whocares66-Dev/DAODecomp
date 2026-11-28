#include <string.h>

namespace D3DDriver
{
class D3DDeviceStateBlock
{
  public:
    D3DDeviceStateBlock()
    {
    }
    void Reset();
};
} // namespace D3DDriver

// FUNCTION: 0x0086E490
void D3DDriver::D3DDeviceStateBlock::Reset()
{
    *(int *)this = 0;
    memset((char *)this + 0x4, 0, 0x40);
    memset((char *)this + 0x44, 0, 0x1000);
    memset((char *)this + 0x1044, 0, 0x100);
    *(int *)((char *)this + 0x1144) = 0;
    memset((char *)this + 0x1148, 0, 0x40);
    memset((char *)this + 0x1188, 0, 0xe00);
    memset((char *)this + 0x1f88, 0, 0x100);
    memset((char *)this + 0x2088, 0, 0x348);
    memset((char *)this + 0x23d0, 0, 0x40);
    memset((char *)this + 0x2410, 0, 0x840);
    memset((char *)this + 0x2c50, 0, 0x380);
    *(int *)((char *)this + 0x2fd0) = 0;
    memset((char *)this + 0x3094, 0, 0x40);
    *(int *)((char *)this + 0x30d4) = 0;
}
