#include <vector>
// Keep the verified layout declarations separate from the VC8 templates.
#define wstring AddInRecordHeaderWstring
#define vector AddInRecordHeaderVector
#include "AddInRecord.h"
#undef vector
#undef wstring
// FUNCTION: 0x005F7D20 std::vector<AddInRecord>::_Ufill
template AddInRecord* std::vector<AddInRecord>::_Ufill(AddInRecord*, unsigned int, const AddInRecord&);
