#pragma once
// Resource extensions have a separate array specialization. DirectorySource::Scan
// appends child names at 0x0040AB40, while TypeList::AddUnique calls 0x004CF5E0.
// Both elements are 0x1C bytes, but the type array has its own default at 0x00C2BE34.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

namespace ECResMan
{
struct ResourceType : public ECBase::ECString
{
    using ECBase::ECString::operator=;
};

class TypeList : public ECBase::ECDynArray<ResourceType>
{
  public:
    explicit TypeList(unsigned int count);          // 0x004E69F0
    unsigned int AddUnique(ECBase::ECString *type); // 0x004D0060
};
} // namespace ECResMan
