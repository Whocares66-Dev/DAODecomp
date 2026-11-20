#include <memory>
namespace Fesl { class FeslDateTime { public: FeslDateTime(const FeslDateTime&); ~FeslDateTime(); char data[0x94]; }; }
namespace Online { struct DatedRecord { Fesl::FeslDateTime date; }; }
// FUNCTION: 0x00489D70 std::_Uninit_copy<Online::DatedRecord*>
template Online::DatedRecord* std::_Uninit_copy(Online::DatedRecord*, Online::DatedRecord*, Online::DatedRecord*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
