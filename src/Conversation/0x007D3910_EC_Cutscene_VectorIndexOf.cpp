// Keep the verified header's std::wstring declaration separate from VC8's alias.
#define wstring VC8WString
#include <vector>
#include <algorithm>
#undef wstring
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
namespace EC { namespace Cutscene { namespace Actor {
bool operator==(const ClipRecord&, const ClipRecord&);
}
template<class T> class VectorIndexOf {
public:
 std::vector<T> records;
 int IndexOf(const T& record);
};
// FUNCTION: 0x007D3910
template<class T> int VectorIndexOf<T>::IndexOf(const T& record) {
 typename std::vector<T>::iterator it = std::find(records.begin(), records.end(), record);
 if (it == records.end()) return -1;
 return (int)(it - records.begin());
}
template class VectorIndexOf<Actor::ClipRecord>;
} }
