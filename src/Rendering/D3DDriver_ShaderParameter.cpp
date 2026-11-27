#include "D3DDriver/ShaderParameter.h"

template <> ECBase::ECDynArray<unsigned char>::ECDynArray(unsigned int count);
template <>
ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int count);
template <> void std::vector<unsigned char>::_Tidy() throw();
template <> void std::vector<D3DDriver::ShaderMember>::_Tidy() throw();
template <> inline ECBase::ECDynArray<unsigned char>::~ECDynArray() {}
template <> inline ECBase::ECDynArray<D3DDriver::ShaderMember>::~ECDynArray() {}

template <>
std::string &std::string::assign(const std::string &, std::string::size_type,
                                 std::string::size_type);

// FUNCTION: 0x00871690
void *D3DDriver::ShaderParameter::PackData(unsigned param_1, unsigned param_2,
                                           unsigned *param_3) {
  static unsigned s_packBuffer[256 * 4];
  (volatile unsigned &)param_1 = param_1;
  *param_3 = 0;
  unsigned i = (1 < members.size());
  while (i < members.size()) {
    ShaderMember &e = *members.GetOrDefault(i);
    *param_3 += PackMember(s_packBuffer + *param_3 * 4,
                           reinterpret_cast<unsigned **>(&param_1), e.rows,
                           e.columns, e.elements, &param_2, e.f0);
    if (param_2 <= 0) {
      break;
    }
    ++i;
  }
  return s_packBuffer;
}

// FUNCTION: 0x00871CA0
D3DDriver::ShaderParameter::~ShaderParameter() {}

// FUNCTION: 0x00872D50
D3DDriver::ShaderParameter::ShaderParameter()
    : kind(0), registerIndex(0), registerCount(0), unk28(0), v2c(0),
      members(0) {}

// FUNCTION: 0x00872DD0
D3DDriver::ShaderParameter::ShaderParameter(const ShaderParameter &source)
    : v2c(0), members(0) {
  name.assign(source.name, 0, std::string::npos);
  kind = source.kind;
  registerIndex = source.registerIndex;
  registerCount = source.registerCount;
  unk28 = source.unk28;
  static_cast<std::vector<unsigned char> &>(v2c) = source.v2c;
  static_cast<std::vector<ShaderMember> &>(members) = source.members;
}
