#include "ECBase/ECString.h"
// Candidate for 0x0069F7E0 StringPairEntry::operator=.



struct StringPairEntry {
    int kind;
    ECBase::ECString first;
    ECBase::ECString second;
    StringPairEntry& operator=(const StringPairEntry& source);
};

// FUNCTION: 0x0069F7E0
StringPairEntry& StringPairEntry::operator=(const StringPairEntry& source) {
    this->kind = source.kind;
    this->first = source.first;
    this->second = source.second;
    return *this;
}
