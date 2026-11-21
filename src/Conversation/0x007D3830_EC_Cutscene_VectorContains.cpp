#include <vector>
#include <algorithm>
namespace EC { namespace Cutscene {
template<class T> int __fastcall VectorContains(std::vector<T>* v, void*, const T* value);
template<> int __fastcall VectorContains<float>(std::vector<float>* v, void*, const float* value);
} }
// FUNCTION: 0x007D3830
template<> int __fastcall EC::Cutscene::VectorContains<float>(std::vector<float>* v, void*, const float* value)
{
    return std::find(v->begin(), v->end(), *value) != v->end();
}
