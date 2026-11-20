#include <hash_map>
#include <string>
#include <vector>
namespace Math { struct Vector4f { float x, y, z, w; }; }
typedef stdext::hash_map<std::wstring, std::vector<Math::Vector4f> > Map;
// FUNCTION: 0x0056CB20 stdext::hash_map::~hash_map
void destroy(Map* p) { p->~Map(); }
