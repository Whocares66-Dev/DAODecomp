#include <istream>

// 0x004D29F0: an engine overload with no standard counterpart for wchar_t
// streams (it reads an int and stores its low byte); the address library names
// it std::operator>>(std::basic_istream<wchar_t>&, unsigned char&).
namespace std {
wistream &operator>>(wistream &stream, unsigned char &out);
}

namespace GraphicsStructures {
void *__stdcall ReadByteFromStream(std::wistream &stream, unsigned char &out);
}

// FUNCTION: 0x005B3E30
void *__stdcall GraphicsStructures::ReadByteFromStream(std::wistream &stream,
                                                       unsigned char &out) {
  return &(stream >> out);
}
