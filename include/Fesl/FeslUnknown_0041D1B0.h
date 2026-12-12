#pragma once
// Base of EndpointAddress (0x00AE19D0) and TagFieldReader (0x00AE1A28).
// Its three-slot vftable at 0x00AE5558 folds with the unrelated AwardResultMap base.

namespace Fesl
{

class TagArchive;

class Serializable
{
  public:
    Serializable()
    {
    }
    virtual ~Serializable()
    {
    } // slot 0, 0x00436EF0 (scalar deleting; body
      // 0x0041D1B0)
    virtual int Serialize(TagArchive *archive) = 0;   // slot 1, _purecall
    virtual int Deserialize(TagArchive *archive) = 0; // slot 2, _purecall
};

} // namespace Fesl
