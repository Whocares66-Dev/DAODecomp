#include "ECBase/ECString.h"
namespace std {
template<> basic_string<unsigned short>::basic_string(const basic_string<unsigned short>&);
template<> basic_string<unsigned short>::~basic_string();
template<> basic_string<unsigned short>& basic_string<unsigned short>::operator=(const basic_string<unsigned short>&);
template<> basic_string<unsigned short>& basic_string<unsigned short>::append(const basic_string<unsigned short>&);
}
namespace GUI {
// FUNCTION: 0x00523170
std::basic_string<unsigned short> __stdcall ReplaceExtension(const ECBase::ECString& path, const ECBase::ECString& ext) {
    std::basic_string<unsigned short> result(reinterpret_cast<const std::basic_string<unsigned short>&>(path));
    result = reinterpret_cast<const std::basic_string<unsigned short>&>(reinterpret_cast<ECBase::ECString&>(result).Left(result.length() - 4));
    result.append(reinterpret_cast<const std::basic_string<unsigned short>&>(ext));
    return result;
}
}
