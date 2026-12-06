// Pure Bucket B SmartData cluster 0x0053CC40..0x0053CC40 (1 fns, span 0x0).
#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "SmartData/ExternalStorage.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x0053CC40
template <>
inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                                   SmartData::ExternalStorage>::Get() const
{
    return value;
}

void EmitSmartDataGraphicsAttr(void *p)
{
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>
            EmitAttrT_49;
        static_cast<EmitAttrT_49 *>(p)->EmitAttrT_49::Get();
    }
}
