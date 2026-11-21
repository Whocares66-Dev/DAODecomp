#include <map>
#include <string>
class RIMTree { public: ~RIMTree(); };
namespace std {
template<> class map<wstring,RIMTree*> : public _Tree<_Tmap_traits<wstring,RIMTree*,less<wstring>,allocator<pair<const wstring,RIMTree*> >,false> > {
public:
 void DeleteAllValues();
};
}
// FUNCTION: 0x00A58D90
void std::map<std::wstring,RIMTree*>::DeleteAllValues() {
 for (iterator it = begin(); it != end(); ++it) {
  delete it->second;
 }
 clear();
}
