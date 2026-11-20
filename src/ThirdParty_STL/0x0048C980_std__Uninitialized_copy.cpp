#include <vector>
namespace Fesl { struct FeslDateTime { int unk0[4]; }; }
namespace Online { struct DatedRecord : Fesl::FeslDateTime { int unk10[24]; DatedRecord(); DatedRecord(const DatedRecord&); ~DatedRecord(); }; }
// FUNCTION: 0x0048C980 std::vector<Online::DatedRecord>::_Ucopy
template class std::vector<Online::DatedRecord>;
