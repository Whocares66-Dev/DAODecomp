#include <vector>
struct EightByteElement { int unk0, unk4; };
class Core {
public:
 std::vector<EightByteElement> values;
 template<class T> void GetVectorRange(T** begin, T** end);
};
// FUNCTION: 0x00548C40
template<class T> void Core::GetVectorRange(T** begin, T** end) {
 if (!values.empty()) { *begin = &values.front(); *end = &values.back() + 1; }
 else { *begin = 0; *end = 0; }
}
template void Core::GetVectorRange<EightByteElement>(EightByteElement**,EightByteElement**);
