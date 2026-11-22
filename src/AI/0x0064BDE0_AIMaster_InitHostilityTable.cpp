#include <new>
#include "HostilityRow.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void push_back(const T& value);
    int pad[4];
};
}

void* operator_new(unsigned int size);



class AIMaster {
public:
    void* InitHostilityTable();
    std::vector<void*>* hostilityTable;
};

// FUNCTION: 0x0064BDE0
void* AIMaster::InitHostilityTable()
{
    hostilityTable = new std::vector<void*>(0);
    HostilityRow* row = static_cast<HostilityRow*>(::operator new(sizeof(HostilityRow)));
    row = row ? &row->HostilityRow::HostilityRow() : 0;
    row->unk0 = 0;
    hostilityTable->push_back(row);
    return this;
}
