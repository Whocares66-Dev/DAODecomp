// Candidate for 0x0052BF80 SpeedTree::SetAllocator. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

struct CSpeedTreeAllocator;

extern CSpeedTreeAllocator g_speedTreeAllocator;

class CSpeedTreeRT
{
  public:
    static void SetAllocator(CSpeedTreeAllocator *allocator);
};

// FUNCTION: 0x0052BF80
namespace SpeedTree
{
void SetAllocator()
{
    CSpeedTreeRT::SetAllocator(&g_speedTreeAllocator);
}
} // namespace SpeedTree
