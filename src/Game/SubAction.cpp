#include "../../include/SubAction.h"
// Isolate legacy declarations that conflict with the Template header's STL.
#define vector RootedFileVector
#define TypeWord RootedFileTypeWord
#include "Gff4/RootedFile.h"
#undef TypeWord
#undef vector
#include <vector>
// The verified vector specialization omits its nonthrowing cleanup declaration.
#define end end; void _Tidy() throw(); ~vector() { _Tidy(); }
#include "Gff4/Template.h"
#undef end

inline Gff4::Template::Template(unsigned int id) : unkC(unkC), fields((memset(this, 0, 16), 0))
{
    templateId = id;
}

// Both field words occupy one stack word; retain construction of the save
// format's TypeWord while selecting the verified AddField declaration.
typedef void (Gff4::Template::*SaveAdder)(unsigned int, Gff4::RootedFileTypeWord);
__forceinline SaveAdder SaveFieldAdder()
{
    typedef void (Gff4::Template::*HeaderAdder)(unsigned int, Gff4::FieldType);
    HeaderAdder add = &Gff4::Template::AddField;
    return reinterpret_cast<SaveAdder>(add);
}

__forceinline void AddSaveField(Gff4::Template& t, unsigned int id, unsigned int word)
{
    (t.*SaveFieldAdder())(id, Gff4::RootedFileTypeWord(word));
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
    AddSaveField(t, 0x415b, 4);
    AddSaveField(t, 0x415c, 0);
    AddSaveField(t, 0x415d, 0);
    AddSaveField(t, 0x415e, 5);
    AddSaveField(t, 0x415f, 5);
    AddSaveField(t, 0x4160, 5);
    AddSaveField(t, 0x4161, 5);
    AddSaveField(t, 0x4162, CDataArrays::DefineSaveStruct(builder) | 0x40000000);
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
