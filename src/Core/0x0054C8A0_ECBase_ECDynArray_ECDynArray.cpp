#include "GraphicsStructures/ExportValue.h" // verified class header (tools/adopt.py)
// The original call passes the 48-byte value on the stack. MSVC cannot
// pass the verified, 16-byte-aligned ExportValue type by value.
struct ExportValueArgument
{
    int storage[sizeof(GraphicsStructures::ExportValue) / sizeof(int)];
    ExportValueArgument()
    {
        reinterpret_cast<GraphicsStructures::ExportValue *>(storage)->valueType = 4;
    }
};

struct Guard
{
    Guard()
    {
    }
    ~Guard();
};

namespace ECBase
{
class ECDynArray
{
  public:
    ECDynArray(unsigned int count);
    void FUN_0054B0E0(unsigned int count, ExportValueArgument v);
    int pad0;
    GraphicsStructures::ExportValue *first;
    GraphicsStructures::ExportValue *last;
    GraphicsStructures::ExportValue *end;
    Guard guard;
};
} // namespace ECBase

// FUNCTION: 0x0054C8A0
ECBase::ECDynArray::ECDynArray(unsigned int count) : first(0), last(0), end(0)
{
    if (count > 0)
    {
        ExportValueArgument v;
        FUN_0054B0E0(count, v);
    }
}
