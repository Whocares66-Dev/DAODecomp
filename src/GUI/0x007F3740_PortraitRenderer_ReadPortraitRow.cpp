// Candidate for 0x007F3740 PortraitRenderer::ReadPortraitRow.

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    bool operator!=(ECString* other);
};
}

namespace std { class wstring; }
class String : public ECBase::ECString {
public:
    std::wstring ToLowerAscii();
};

namespace std {
class wstring : public ECBase::ECString {
public:
    wstring();
    char pad[28];
    ~wstring();
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int vfunction6();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual bool GetStringByRowIndex(int row, unsigned int id, std::wstring* out);
    virtual void GetFloatByRowIndex(int row, unsigned int id, float* out);
    virtual void GetIntByRowIndex(int row, unsigned int id, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;
extern int g_TagPlayer;

namespace SmartData {
class Sink {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(float v);
};
class AttrTarget {
public:
    char pad0[0x6c];
    Sink sink;
    char pad1[0xC];
    float value7C;
};
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    AttrTarget* Get();
};
}

class CCCreature {
public:
    char pad[0xb8];
    String unkB8;
    char pad1[0xC67];
};

class PortraitRenderer {
public:
    char pad0[0x20];
    CCCreature creature;
    CCCreature* sourceCreature;
    unsigned char setUp;
    int cameraRow;
    std::wstring textureName;
    void ReadPortraitRow();
};

// FUNCTION: 0x007F3740
void PortraitRenderer::ReadPortraitRow()
{
    char buffer[4];
    int ival = 1;
    float fval = 0.0f;
    int i = ival;
    buffer[0] = 0;
    String* tag = &sourceCreature->unkB8;
    if (tag->operator!=((ECBase::ECString*)&g_TagPlayer))
    {
        C2DASource* table = g_rules->gdaStore->FindTable(7);
        if (table != 0)
        {
            std::wstring name;
            int count = table->vfunction6();
            i = 1;
            if (1 < count)
            {
                do
                {
                    if (table->GetStringByRowIndex(i, 0x88578372, &name) == 1)
                    {
                        String* sourceTag = &sourceCreature->unkB8;
                        if (((String*)&name)->ToLowerAscii() == sourceTag->ToLowerAscii())
                        {
                            cameraRow = i;
                            break;
                        }
                    }
                    ++i;
                } while (i < count);
            }
            table->GetIntByRowIndex(cameraRow, 0xc9210008, &ival);
            table->GetFloatByRowIndex(cameraRow, 0x39950924, &fval);
        }
    }
    ((SmartData::Attribute*)((char*)sourceCreature + 0x598))->Get()->sink.vf54((float)ival);
    ((SmartData::Attribute*)((char*)sourceCreature + 0x598))->Get()->value7C = fval;
    ((SmartData::Attribute*)((char*)sourceCreature + 0x598))->vf24();
}


