#include <map>
#include <string.h>
#include "ECBase/ECString.h"
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { void *unk0,*unk4,*unk8,*unkC,*unk10,*unk14; }; }}}}

namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {

// the parameters by name (the library's std::_Tree<std::_Tmap_traits<std::wstring,ParameterValue>> at +0), a name
// string and the default value
class ParameterSet {
public:
 std::map<ECBase::ECString, ParameterValue> map;
 ECBase::ECString name;
 ParameterValue value;
 ParameterSet(ParameterValue p);
};
// FUNCTION: 0x007D99B0
ParameterSet::ParameterSet(ParameterValue p)
{ void* fields[6] = {p.unk0,p.unk4,p.unk8,p.unkC,p.unk10,p.unk14}; char buffer[24]; memcpy(buffer,fields,24); memcpy(&value,buffer,24); }
}}}}
