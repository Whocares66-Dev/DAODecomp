#include <vector>
#include <string>
namespace D3DDriver { struct ShaderConstant { std::string text; int unk1C[4]; }; }
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(unsigned int n); }; }
// FUNCTION: 0x00873160
ECBase::ECDynArray<D3DDriver::ShaderConstant>::ECDynArray(unsigned int n) { if (n > 0) resize(n, D3DDriver::ShaderConstant()); }
