#include "CResGFF.h"
#include <string.h>
#include "Resources.h"
#include "Elem16.h"
#include <string>
#include "ECBase/ECString.h"
#include "LocString.h"
#include <windows.h>

inline Resources::~Resources()
{
    Release();
}

void operator delete(void *p) throw();

void *__cdecl memcpy(void *dst, const void *src, size_t count);

// One 12-byte record of the structs table or the fields table.
struct CResGFFEntry
{
    unsigned int type;
    int a;
    int b;
};

__forceinline unsigned int Count(unsigned int *handle, CResGFF *self, void **bytes)
{
    if (handle)
    {
        int *field = (int *)self->GetStructField(handle, self->FindFieldIndex(handle, (char *)handle + 4));
        if (field && *field == 15)
        {
            unsigned int *p = (unsigned int *)self->GetListIndicesPtr(field, (int *)bytes);
            if (p && (unsigned int)*bytes >= 4)
                return *p;
        }
    }
    return 0;
}

// From src/Resources/0x00689900_CResGFF_CResGFF.cpp
// FUNCTION: 0x00689900
CResGFF::CResGFF(void *source)
    : structGrowBy(((CResGFF *)source)->structGrowBy), fieldGrowBy(((CResGFF *)source)->fieldGrowBy),
      labelGrowBy(((CResGFF *)source)->labelGrowBy), fieldDataGrowBy(((CResGFF *)source)->fieldDataGrowBy),
      fieldIndicesGrowBy(((CResGFF *)source)->fieldIndicesGrowBy),
      listIndicesGrowBy(((CResGFF *)source)->listIndicesGrowBy), header(((CResGFF *)source)->header),
      structs(((CResGFF *)source)->structs), structCapacity(((CResGFF *)source)->structCapacity),
      fields(((CResGFF *)source)->fields), fieldCapacity(((CResGFF *)source)->fieldCapacity),
      labels(((CResGFF *)source)->labels), labelCapacity(((CResGFF *)source)->labelCapacity),
      fieldData(((CResGFF *)source)->fieldData), fieldDataCapacity(((CResGFF *)source)->fieldDataCapacity),
      fieldIndices(((CResGFF *)source)->fieldIndices), fieldIndicesCapacity(((CResGFF *)source)->fieldIndicesCapacity),
      fieldIndicesWasted(((CResGFF *)source)->fieldIndicesWasted), listIndices(((CResGFF *)source)->listIndices),
      listIndicesCapacity(((CResGFF *)source)->listIndicesCapacity),
      listIndicesWasted(((CResGFF *)source)->listIndicesWasted), fileType58(((CResGFF *)source)->fileType58),
      loaded(((CResGFF *)source)->loaded), dataInResource(((CResGFF *)source)->dataInResource),
      selfDemanded(((CResGFF *)source)->selfDemanded), ref68(((CResGFF *)source)->ref68),
      resourceAC(((CResGFF *)source)->resourceAC), replaceExistingFields(((CResGFF *)source)->replaceExistingFields)
{
}

#include "CResRef.h"
#include "dao_vc8_intrin.h"

#include "EngineServices.h"
#include "ECLog.h"
#include "ECFileAccess/Aliases.h"

extern const unsigned int DAT_00AF046C;

// 0x00C1CBB4 (the address library: a constructor-local static of CResGFF::CResGFF)
const char *CResGFF::s_versionString = "V3.2";
