#pragma once

namespace Core
{
class PointerArray
{
  public:
    void *data;
    unsigned int count;

    void Free() throw();
    void DeleteAllRaw(); // 0x007CAD90: deletes every element, then frees the array
    // Deletes each non-null element through its virtual destructor and clears its
    // slot (IAreaLayout::Clear).
    void DeleteAll(); // 0x005C8600
};
} // namespace Core
