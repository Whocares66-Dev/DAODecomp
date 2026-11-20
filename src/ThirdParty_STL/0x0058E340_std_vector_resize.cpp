namespace GraphicsStructures { struct AgeMapKey { AgeMapKey(); AgeMapKey(const AgeMapKey&); ~AgeMapKey(); int pad[8]; }; }
namespace std { template<class T> struct vector { void resize(unsigned int n, T v); }; }
namespace GraphicsStructures {
class AgeMap : public std::vector<AgeMapKey> { public: void Resize(unsigned int n); };
// FUNCTION: 0x0058E340
void AgeMap::Resize(unsigned int n) { resize(n, AgeMapKey()); }
}
