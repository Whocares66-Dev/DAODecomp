#pragma once

namespace Fesl
{

class TxnPacket;
struct CountryRecord;

// 0x00435EC0 uses this cursor to collect countryList records.
class CountryListReader
{
  public:
    CountryListReader *FUN_00421930(TxnPacket *fields); // 0x00421930
    bool FUN_00425C30(CountryRecord *record);                  // 0x00425C30

  private:
    TxnPacket *owner;
    int index;
    int count;
};

} // namespace Fesl
