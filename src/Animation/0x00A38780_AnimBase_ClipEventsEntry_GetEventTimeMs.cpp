namespace Gff4 {
class TemplateView {
public:
    int pad0[4];
    void* GetFieldByIndex(int index);
};

class StructReader {
public:
    void* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    void* dataPtr;
    TemplateView GetTemplateView();
    int ReadDword(void* field, unsigned int* value);
    double ReadDouble(void* field, double* default_);
};

class ListReader {
public:
    unsigned int GetCount();
    StructReader GetStructElement(unsigned int index);
};
}

namespace AnimBase {
class ClipEventsEntry {
public:
    char pad0[0x34];
    unsigned char valid;
    int GetEventTimeMs(int eventId);
};
}

// FUNCTION: 0x00A38780
int AnimBase::ClipEventsEntry::GetEventTimeMs(int eventId)
{
    union {
        double d;
        unsigned int u[2];
    } local_38;
    Gff4::StructReader local_30;

    local_30.image = 0;
    local_30.imageSize = 0;
    local_30.dataPtr = 0;
    if (valid != 0) {
        unsigned int i = 0;
        Gff4::ListReader* list = (Gff4::ListReader*)this;
        unsigned int count = list->GetCount();
        if (count > 0) {
            local_38.u[0] = 0;
            do {
                local_30 = list->GetStructElement(i);
                void* field = local_30.GetTemplateView().GetFieldByIndex(1);
                int id = local_30.ReadDword(field, &local_38.u[0]);
                if (id == eventId) {
                    local_38.d = 0.0;
                    field = local_30.GetTemplateView().GetFieldByIndex(0);
                    return (int)(local_30.ReadDouble(field, &local_38.d) * 1000.0);
                }
                i = i + 1;
                count = list->GetCount();
            } while (i < count);
        }
    }
    return -1;
}
