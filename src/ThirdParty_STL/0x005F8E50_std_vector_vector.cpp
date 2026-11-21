#include <vector>
struct AddInXmlEntry {
 int pad[177];
 AddInXmlEntry();
 AddInXmlEntry(const AddInXmlEntry&);
 ~AddInXmlEntry();
};
namespace std {
template<> void vector<AddInXmlEntry>::resize(unsigned int, AddInXmlEntry);
}
namespace ECBase {
// The adjacent AddInsManager::AddInEntry constructor at 0x005F40B0
// proves this empty-vector-then-resize ECDynArray wrapper shape.
template<class T> class ECDynArray : public std::vector<T> {
public:
 ECDynArray(unsigned int count);
};
// FUNCTION: 0x005F8E50
template<> ECDynArray<AddInXmlEntry>::ECDynArray(unsigned int count) {
 if (count > 0)
  resize(count, AddInXmlEntry());
}
}
