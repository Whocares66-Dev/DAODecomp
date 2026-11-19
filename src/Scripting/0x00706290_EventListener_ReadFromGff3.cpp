namespace std {
template <class T>
struct vector {
    vector(unsigned int count);
    void push_back(const T& v);
};
}

class CResGFF {
public:
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
};

class EventListener {
public:
    EventListener();
    int ReadFromGff3(void* resGff, unsigned int* structRef);
    int unk0;
    std::vector<int> unk4;
};

// FUNCTION: 0x00706290
int EventListener::ReadFromGff3(void* resGff, unsigned int* structRef)
{
    unsigned int structHandle;
    int objectId;
    int success;
    char list[20];
    CResGFF* gff = (CResGFF*)resGff;

    unk0 = gff->ReadFieldINT(structRef, "EventType", &success, 0);
    if (gff->GetList(list, structRef, "OjbectList") == 1) {
        unsigned int index = 0;
        unsigned int count = gff->GetListCount(list);
        while ((int)index < (int)count) {
            gff->GetListElement(&structHandle, list, index);
            objectId = gff->ReadFieldINT(&structHandle, "ObjectId", &success, 0);
            unk4.push_back(objectId);
            index = index + 1;
            count = gff->GetListCount(list);
        }
    }
    return 1;
}
