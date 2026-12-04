#pragma once

namespace Fesl
{

class TxnPacket;
struct CountryRecord;

// 0x00435EC0 uses this cursor to collect countryList records.
class CountryListReader
{
  public:
    CountryListReader *Init(TxnPacket *fields); // 0x00421930
    bool ReadNext(CountryRecord *record);       // 0x00425C30
    void Reset()
    {
        index = 0;
    }

  private:
    TxnPacket *owner;
    int index;
    int count;
};

} // namespace Fesl
