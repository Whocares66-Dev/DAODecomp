#pragma once

extern unsigned int g_inventoryFlags;

// Sets bits in the global inventory flags for the lifetime of the object.
class InventoryFlagsGuard
{
  public:
    InventoryFlagsGuard(unsigned int bits) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= bits;
    }
    ~InventoryFlagsGuard()
    {
        g_inventoryFlags = saved;
    }

  private:
    unsigned int saved;
};
