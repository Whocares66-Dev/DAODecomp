#include "../../include/SubAction.h"

namespace std {
template<class T> struct vector {
    int pad[4];
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
struct Hdr {
    unsigned int id;
    int a, b, c;
    Hdr() { memset(this, 0, 16); }
};
}

namespace Gff4 {
class Template {
public:
    Hdr h;
    std::vector<void*> fields;
    Template(unsigned int i) : fields(0) { h.id = i; }
    void AddField(unsigned int id, TypeWord typeWord);
    void AddField(unsigned int id, unsigned int tw) { AddField(id, TypeWord(tw)); }
};
}

namespace Gff4 {
class RootedFile { public: int AddTemplate(void* templateByValue); };
}

// From src/Game/0x00742120_SubAction_SubAction.cpp
// FUNCTION: 0x00742120
SubAction::SubAction()
{
    type = 0;
    uninterruptible = 0;
    savedField415D = 0;
    elapsedMs = 0;
    savedField415F = 0;
    durationMs = 0;
    startDelayMs = 0;
    data = 0;
}

// From src/Game/0x00742140_SubAction_FreeData.cpp
// FUNCTION: 0x00742140
void SubAction::FreeData()
{
    if (data) {
        delete data;
        data = 0;
    }
}

// From src/Game/0x00742160_SubAction_GetProgress.cpp
// FUNCTION: 0x00742160
float SubAction::GetProgress()
{
    float result = 1.0f;
    if (durationMs > 0) {
        result = (float)elapsedMs / (float)durationMs;
    }
    return result;
}

// From src/Game/0x00743C70_SubAction_Write.cpp
// FUNCTION: 0x00743C70
void SubAction::Write(Gff4::BlockRef* structRef)
{
    int local_10 = type;
    structRef->SetUInt32(0x415b, &local_10);
    unsigned char b = uninterruptible;
    structRef->SetUInt8(0x415c, &b);
    b = (unsigned char)savedField415D;
    structRef->SetUInt8(0x415d, &b);
    structRef->SetInt32(0x415e, &elapsedMs);
    structRef->SetInt32(0x415f, &savedField415F);
    structRef->SetInt32(0x4160, &durationMs);
    structRef->SetInt32(0x4161, &startDelayMs);
    int buf[3];
    structRef->GetStructField(buf, 0x4162);
    if (data != 0) {
        bool bl;
        int flag = 0;
        if (type == 0xe || type == 0xf || type == 4 || type == 0x34) {
            bl = true;
            flag = data->GetFlag(0);
            data->SetFlag(0, 0);
        } else {
            bl = false;
        }
        data->WriteToSave(0, 0, buf);
        if (bl) {
            data->SetFlag(0, flag);
        }
    }
}

// From src/Game/0x00746620_SubAction_BuildSaveTemplate.cpp
// FUNCTION: 0x00746620
int __cdecl SubAction::BuildSaveTemplate(void* builder)
{
    Gff4::Template t(0x31434153);
    t.AddField(0x415b, 4);
    t.AddField(0x415c, 0);
    t.AddField(0x415d, 0);
    t.AddField(0x415e, 5);
    t.AddField(0x415f, 5);
    t.AddField(0x4160, 5);
    t.AddField(0x4161, 5);
    t.AddField(0x4162, CDataArrays::DefineSaveStruct(builder) | 0x40000000);
    return ((Gff4::RootedFile*)builder)->AddTemplate(&t);
}

// From src/Game/0x007A1AE0_SubAction_RemainingMs.cpp
// FUNCTION: 0x007A1AE0
int __stdcall SubAction::RemainingMs(SubAction* self)
{
    if (self != 0 && self->durationMs > 0) {
        return self->durationMs - self->elapsedMs;
    }
    return 0;
}
