#include "OnlineFeatures.h"
#include "Fesl/FeslUnknown_0041F960.h"

// FUNCTION: 0x00477EB0
void OnlineFeatures::FormatFeslResultError(void *response, int)
{
    const Fesl::FeslUnknown_0041F960 *result = static_cast<const Fesl::FeslUnknown_0041F960 *>(response);
    if (result->HasError())
    {
        ECBase::ECString error = GetFeslErrorText(result->GetStatus(), 0, 0);
    }
}
