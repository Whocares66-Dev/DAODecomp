#include "VC8VectorAccess.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include <windows.h>
#include "ECBase/ECString.h"





class ScriptBackend {
public:
    int pad0[0x48 / 4];
    std::vector<ECBase::ECString>* events;
    void ForScript_SetEventResource(unsigned int index, ECBase::ECString* value);
};

// FUNCTION: 0x0069CF90
void ScriptBackend::ForScript_SetEventResource(unsigned int index, ECBase::ECString* value)
{
    if (events == 0) {
        events = new std::vector<ECBase::ECString>(0);
    }
    std::vector<ECBase::ECString>* vec = events;
    if (vec != 0) {
        unsigned int count = VC8VectorFirst(*(vec)) == 0 ? 0 : (unsigned int)(((int)VC8VectorLast(*(vec)) - (int)VC8VectorFirst(*(vec))) / 0x1c);
        if (index >= count) {
            vec->resize(index + 1);
        }
        ECBase::ECString* s = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(events)->GetOrDefault(index);
        *s = *value;
    }
}
