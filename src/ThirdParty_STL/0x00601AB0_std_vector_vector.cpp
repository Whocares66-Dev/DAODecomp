#include <vector>
namespace CCModule { struct TagIndexEntry { int d[34]; bool operator==(const TagIndexEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TagIndexEntry& o) const { return d[0] < o.d[0]; } }; }
struct Guard { Guard() {} ~Guard(); };
namespace ECBase { template<class T> class ECDynArray { public: ECDynArray(unsigned int); std::vector<T> entries; }; }
// FUNCTION: 0x00601AB0
template<class T> ECBase::ECDynArray<T>::ECDynArray(unsigned int count) { if (count > 0) entries.resize(count); }
template ECBase::ECDynArray<CCModule::TagIndexEntry>::ECDynArray(unsigned int);

