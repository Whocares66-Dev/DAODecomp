#include <vector>
class Core {
public:
 std::vector<int> values;
 template<class T> void GetVectorRange(T** a, T** b);
};
// FUNCTION: 0x005D2480
template<class T> void Core::GetVectorRange(T** a, T** b) {
 if (!values.empty()) { *a = &values.front(); *b = &values.back() + 1; }
 else { *a = 0; *b = 0; }
}
template void Core::GetVectorRange<int>(int**,int**);
