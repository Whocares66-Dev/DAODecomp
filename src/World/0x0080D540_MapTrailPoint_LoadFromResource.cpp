namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    int ReadDword(void* field, unsigned int* out);
};
}

class MapTrailPoint {
public:
    MapTrailPoint();
    virtual ~MapTrailPoint();
    float x;
    float y;
    void LoadFromResource(void* resourceStruct);
};

// FUNCTION: 0x0080D540
void MapTrailPoint::LoadFromResource(void* resourceStruct) {
    Gff4::StructReader* reader = (Gff4::StructReader*)resourceStruct;
    unsigned int local14 = 0;
    int buf[4];
    void* field = reader->GetTemplateView(buf)->FindFieldById(0x5dd2);
    int v = reader->ReadDword(field, &local14);
    x = (float)v;

    unsigned int local28 = 0;
    field = reader->GetTemplateView(buf)->FindFieldById(0x5dd3);
    v = reader->ReadDword(field, &local28);
    y = (float)v;
}
