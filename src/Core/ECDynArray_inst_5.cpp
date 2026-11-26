#include <vector>
#include <memory>
#include "GameModeController.h"
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#include <string>
#include <algorithm>

// From src/Core/0x00A2E710_ECBase_ECDynArray_DeleteAllAndClear.cpp
class RIMTree
{
public:
    ~RIMTree();
};
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<void*>
{
public:
    void DeleteAll(bool erase);
};
}
// FUNCTION: 0x00A2E710
void ECBase::ECDynArray<RIMTree*>::DeleteAll(bool erase)
{
    unsigned int count = (unsigned int)size();
    for (unsigned int i = 0; i < count; ++i) {
        RIMTree* p = (RIMTree*)(*this)[i];
        if (p != 0) {
            p->~RIMTree();
            ::operator delete(p);
        }
    }
    if (erase) {
        clear();
        std::vector<void*>().swap(*this);
    } else {
        resize(0, 0);
    }
}

// From src/GameModes/0x00641220_GameModeController_InsertRequest.cpp
namespace Gff4
{
}
void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00641220
void GameModeController::InsertRequest(const Gff4::StructReader& value, unsigned index)
{
    std::vector<Gff4::StructReader>* requests = (std::vector<Gff4::StructReader>*)this;
    if (index < requests->size()) {
        std::vector<Gff4::StructReader>::iterator where = requests->begin() + index;
        requests->insert(where, value);
    } else
        requests->push_back(value);
}

// From src/Resources/0x004C5B30_StringList_Contains.cpp
class StringList
{
public:
    std::vector<std::wstring> items;
    bool Contains(const std::wstring& str);
};

// FUNCTION: 0x004C5B30
bool StringList::Contains(const std::wstring& str)
{
    return std::find(items.begin(), items.end(), str) != items.end();
}

// From src/World/0x00601B10_CCModule_InsertVectorElementAt.cpp
class CCModule
{
public:
    struct TagIndexEntry {
        int unk0[34];
    };
    template <class T> void InsertVectorElementAt(const T& val, unsigned index);
};
// FUNCTION: 0x00601B10
template <class T> void CCModule::InsertVectorElementAt(const T& val, unsigned index)
{
    std::vector<T>* v = reinterpret_cast<std::vector<T>*>(this);
    if (index < v->size())
        v->insert(v->begin() + index, val);
    else
        v->push_back(val);
}
template void CCModule::InsertVectorElementAt<CCModule::TagIndexEntry>(const CCModule::TagIndexEntry&, unsigned);
