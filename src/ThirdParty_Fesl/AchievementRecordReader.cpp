// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementRecordReader.h"

namespace Fesl
{
// FUNCTION: 0x0041CCF0
AchievementRecordReader::AchievementRecordReader(TxnPacket *owner) : owner(owner), index(0)
{
}
} // namespace Fesl
