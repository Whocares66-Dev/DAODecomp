namespace std {
template <class T>
class vector {
public:
    void push_back(T value);
};
}

namespace Gff4 {
class BlockRef {
public:
    void GetStructListField(void* out, unsigned int id);
    unsigned int GetListCount();
    void GetStructListElement(void* out, unsigned int index);
    void* a;
    int b;
    int c;
};
}

void* operator_new(unsigned int size);

class HostilityRow {
public:
    HostilityRow() throw();
    void Load(void* saveStruct);
    int unk0;
    int unk4;
};

class AIMaster {
public:
    void ClearHostility();
};

class GroupHostility {
public:
    std::vector<void*>* hostility;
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
                ((AIMaster*)this)->ClearHostility();
                unsigned int count = local.GetListCount();
                unsigned int index = 0;
                if (count > 0) {
                    do {
                        int elem[3];
                        local.GetStructListElement(elem, index);
                        if (elem[0] != 0) {
                            HostilityRow* row = new HostilityRow();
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
