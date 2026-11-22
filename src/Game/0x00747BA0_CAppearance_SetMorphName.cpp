#include "ECBase/ECString.h"
namespace std {
template<> basic_string<unsigned short>::size_type basic_string<unsigned short>::find(unsigned short, size_type) const;
template<> basic_string<unsigned short>& basic_string<unsigned short>::operator=(const basic_string<unsigned short>&);
}
typedef std::basic_string<unsigned short> MorphString;
class CAppearance {
public:
    char pad0[0x1C8];
    std::wstring headMorphName;
    void SetMorphName(const ECBase::ECString* name);
};
// FUNCTION: 0x00747BA0
void CAppearance::SetMorphName(const ECBase::ECString* name)
{
    int pos = reinterpret_cast<const MorphString*>(name)->find(L'.', 0);
    reinterpret_cast<MorphString&>(headMorphName) = pos <= 0 ? reinterpret_cast<const MorphString&>(*name) : reinterpret_cast<const MorphString&>(const_cast<ECBase::ECString*>(name)->Left(pos));
}
