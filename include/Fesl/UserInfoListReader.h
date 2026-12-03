#pragma once

namespace Fesl
{

class TxnPacket;
struct UserInfoRecord;

// 0x004438B0 uses this object to read the userInfo list.
class UserInfoListReader
{
  public:
    __forceinline unsigned GetCount() const
    {
        return count;
    }
    bool FUN_00425C60(unsigned index, UserInfoRecord *out);     // 0x00425C60
    UserInfoListReader *FUN_00421D00(TxnPacket *fields); // 0x00421D00

  private:
    int count;
    TxnPacket *owner;
};

} // namespace Fesl
