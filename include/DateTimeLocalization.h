#pragma once
// DateTimeLocalization: free functions (no this, no vftable, no RTTI; all
// cdecl) that format dates, times and numbers from the localization GDA's
// columns. Signatures from the matched definitions
// (src/*/0x0061FBA0..0x006208D0).
#include "ECBase/ECString.h"

namespace DateTimeLocalization
{
bool ReadColumnForTag(const ECBase::ECString &tag, unsigned int columnHash,
                      ECBase::ECString *outString);                           // 0x0061FBA0
bool ReadColumn(unsigned int columnHash, ECBase::ECString *outString);        // 0x0061FCC0
void FormatElapsedTime(int seconds, ECBase::ECString *outString); // 0x0061FDB0
void ApplyDateTimeFormat(unsigned long long time,
                         ECBase::ECString *formatInOut); // 0x0061FFE0
bool FormatNumber(ECBase::ECString *number, ECBase::ECString *out,
                  int decimals);                                  // 0x00620680
void FormatDate(unsigned long long time, ECBase::ECString *outString);        // 0x006208A0
void FormatDateAndTime(unsigned long long time, ECBase::ECString *outString); // 0x006208D0
} // namespace DateTimeLocalization
