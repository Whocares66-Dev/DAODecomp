// Candidate for 0x0064C100 GroupHostility::LoadMasterlist.

#include "HostilityRow.h"  // verified class header (tools/adopt.py)
namespace std {
template <class T>
class vector {
public:
    void push_back(const T& value);
};
}

class CResGFF {
public:
    int GetRootStruct(unsigned int* structHandle);
    int GetList(void* outList, unsigned int* structHandle, const char* label);
    int GetListCount(void* list);
    void GetListElement(unsigned int* outStruct, void* list, int index);
    unsigned int ReadFieldDWORD(void* structRef, const char* label, int* success, unsigned int defaultValue);
};

void* operator_new(unsigned int size);
void* operator new(unsigned int size);
inline void* operator new(unsigned int, void* p) { return p; }

class GroupHostility {
public:
    std::vector<HostilityRow*>* hostility;
    void ClearHostility();
    int LoadMasterlist(void* dataSource);
};

// FUNCTION: 0x0064C100
int GroupHostility::LoadMasterlist(void* dataSource)
{
    CResGFF* src = (CResGFF*)dataSource;
    unsigned int elem;
    int i;
    std::vector<HostilityRow*>* v = hostility;
    int ok;
    int count;
    unsigned int root;
    HostilityRow* row;
    int list1[5];
    src->GetRootStruct(&root);
    if (src->GetList(list1, &root, "GroupMasterlist") != 0) {
        ClearHostility();
        count = src->GetListCount(list1);
        i = 0;
        if (count > 0) {
            do {
                void* storage = operator new(sizeof(HostilityRow));
                HostilityRow* made = storage ? new (storage) HostilityRow() : 0;
                row = made;
                src->GetListElement(&elem, list1, i);
                made->unk0 = src->ReadFieldDWORD(&elem, "GroupID", &ok, 0);
                v->push_back(row);
                char list2[20];
                if (src->GetList(list2, &elem, "GroupList") != 0) {
                    int n2 = src->GetListCount(list2);
                    int j = 0;
                    if (n2 > 0) {
                        do {
                            src->GetListElement(&elem, list2, j);
                            unsigned int g = src->ReadFieldDWORD(&elem, "GroupHostile", &ok, 0);
                            made->AddHostileGroup(g);
                            j = j + 1;
                        } while (j < n2);
                    }
                }
                i = i + 1;
            } while (i < count);
        }
    }
    return 1;
}


