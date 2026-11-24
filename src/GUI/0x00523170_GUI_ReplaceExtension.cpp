#include "ECBase/ECString.h"
namespace GUI {
// FUNCTION: 0x00523170
ECBase::ECString __stdcall ReplaceExtension(const ECBase::ECString& path, const ECBase::ECString& ext) {
    ECBase::ECString result(path);
    result = result.Left(result.length() - 4);
    result.append(ext);
    return result;
}
}
