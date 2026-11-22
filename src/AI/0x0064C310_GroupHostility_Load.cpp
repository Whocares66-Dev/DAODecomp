// The shared BlockRef declaration omits these two nonvirtual list accessors.
// Supply their declarations without changing the verified class layout.
#define GetListCount() GetListCount(); \
    void GetStructListField(void* out, unsigned int id); \
    void GetStructListElement(void* out, unsigned int index)
#include "HostilityRow.h"
#undef GetListCount
namespace std {
template <class T>
class vector {
public:
    void push_back(T value);
};
}

void* operator new(unsigned int size);
inline void* operator new(unsigned int, void* p) { return p; }

class GroupHostility {
public:
    std::vector<void*>* hostility;
    void ClearHostility();
    void Load(void* saveReader);
};

// FUNCTION: 0x0064C310
void GroupHostility::Load(void* saveReader)
{
    if (*(int*)saveReader != 0) {
        Gff4::BlockRef local;
        ((Gff4::BlockRef*)saveReader)->GetStructListField(&local, 0x4042);
        if (local.a != 0) {
            std::vector<void*>* v = hostility;
            if (v != 0) {
                ClearHostility();
                unsigned int count = local.GetListCount();
                unsigned int index = 0;
                if (count > 0) {
                    do {
                        int elem[3];
                        local.GetStructListElement(elem, index);
                        if (elem[0] != 0) {
                            void* storage = ::operator new(sizeof(HostilityRow));
                            HostilityRow* row = storage ? new(storage) HostilityRow() : 0;
                            saveReader = row;
                            if (saveReader != 0) {
                                ((HostilityRow*)saveReader)->Load(elem);
                                v->push_back(&saveReader);
                            }
                        }
                        index = index + 1;
                    } while (index < count);
                }
            }
        }
    }
}
