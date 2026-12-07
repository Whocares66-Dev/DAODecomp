#pragma once
// Gff4::File: a GFF4 file's header and templates, 0x2C bytes (structs.csv;
// RootedFile::AddTemplate 0x004DF2F0 pushes 0x2C before operator new and copies
// a File as 7 dwords plus the template array).
//   +0x00 head       seven header words; File::File 0x004DEE40 zeroes them and
//   sets 'GFF ', 'V4.0', 'PC  ' +0x1C templates  ECDynArray<Template>, built by
//   its count constructor 0x004DECD0 and given a default template
// The flat writer's class (Gff4::FlatFile, include/Gff4/FlatRef.h) starts with
// the same 0x2C bytes; the library's Gff4::File:: names at
// 0x00A2B720..0x00A2C3C0 are that class's members (they use +0x2C..+0x80), not
// this one's.
#include <algorithm>
#include "ECBase/ECDynArray.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "Gff4/Block.h"

// out of line in the exe: the template array's assignment
// (RootedFile::CommitRootBlock 0x004DEB60 calls it)
namespace Gff4
{
class TemplateView;
struct FileHeader
{
    void SetPlatform(int value);                       // 0x0041CD70 (folded Stub::SetDword_0x8)
    void SetFileTypeAndVersion(int type, int version); // 0x00899700 (folded with CLCDBase::SetOrigin(POINT))

    unsigned int magic;       // +0x00 'GFF '
    unsigned int version;     // +0x04 'V4.0'
    unsigned int platform;    // +0x08 'PC  '
    unsigned int fileType;    // +0x0C
    unsigned int fileVersion; // +0x10
    unsigned int structCount; // +0x14
    unsigned int dataOffset;  // +0x18
};

class File
{
  public:
    // the field order BuildTemplate 0x004DDE40 sorts by (std::_Sort<Gff4::Field
    // *,int,Gff4::File::FieldLess> 0x004DDA50)
    struct FieldLess
    {
        File *file;
        FieldLess(File *f) : file(f)
        {
        }
        bool operator()(const Field &a, const Field &b);
    };
    typedef struct FieldLess FieldOrder; // the member function FieldLess below hides the type's name
  protected:
    // FlatFile initializes these members before building the output buffers.
    struct EmptyHeader
    {
    };
    explicit __forceinline File(EmptyHeader) : head(), templates(0)
    {
    }

  public:
    File(); // 0x004DEE40
    // ~File is implicit: RootedFile::~RootedFile 0x004DF490 inlines it (destroys
    // templates through 0x004DDC20); 0x004DDC70 is its out-of-line copy, emitted
    // where a caller did not inline it.
    int DefineRootTemplate(void *templateByValue); // 0x004DEA20
    int AddTemplate(void *templateByValue);        // 0x004DF230
    void Reset();                                  // 0x004DEF00
    bool ConvertValue(File *srcFile, Block *src, unsigned srcOffset, TypeWord srcType, File *dstFile, Block *dst,
                      unsigned dstOffset, TypeWord dstType);                                 // 0x004DCF00
    bool StructTypesMatch(File *srcFile, TypeWord srcType, File *dstFile, TypeWord dstType); // 0x004D9E70
    bool TranslateStructType(File *srcFile, TypeWord srcType, File *dstFile, unsigned *out); // 0x004DA870
    bool ConvertToType(Block *block, File *ctx, TypeWord typeWord, File *pending,
                       Block **out); // 0x004DCB70
    Block *NewBlock(File *ctx, TypeWord typeWord, unsigned int count,
                    void *data);                             // 0x004DA9B0
    bool ReadTemplates(const void *data, unsigned int size); // 0x004DEF20
    bool ReadBlockFromImage(const void *data, unsigned int size, unsigned int zero, TypeWord id,
                            Block **out); // 0x004DD320
    bool ReadValueFromImage(const void *data, unsigned int size, Block *block, unsigned int offset,
                            TypeWord typeWord); // 0x004DD520
    // the signatures each member's own matched file compiles to
    unsigned int GetStructAlignment(TemplateView *view); // 0x004D96A0
    TemplateView *GetTemplateView(TemplateView *out,
                                  unsigned int index);   // 0x004D9D50
    void SetFileTypeAndVersion(int type, int version);   // 0x004D9820
    void SetPlatform(int platform);                      // 0x004D9830
    unsigned int GetTypeAlignment(TypeWord typeWord);    // 0x004DA5C0
    unsigned int GetTypeSize(TypeWord typeWord);         // 0x004DA630
    int FindTemplateByLabel(unsigned int label);         // 0x004DA6B0
    int FindTemplate(unsigned int label);                // 0x004DAAE0
    unsigned int GetTypeAlignmentFwd(TypeWord typeWord); // 0x004DAAF0
    unsigned int GetTypeSizeFwd(TypeWord typeWord);      // 0x004DAB10
    TemplateView *GetTemplateViewRef(TemplateView *out,
                                     unsigned int index); // 0x004D9F10
    bool FieldLess(const Field &a, const Field &b);       // 0x004DAB30
    bool WriteBlock(Block *block, unsigned int offset, unsigned char *dest,
                    unsigned int capacity); // 0x004DADD0
    unsigned int ComputeHeaderSize();       // 0x004DA210
    bool WriteHeader(void *out);            // 0x004DA480
    bool GetTypeLayout(File *file, TypeWord typeWord, unsigned int count, unsigned int offset, unsigned int *outSize,
                       unsigned int *outPadded,
                       unsigned int *outAlign); // 0x004DA8E0
    bool AssignBlockOffsets(Block *block, unsigned int *outStart,
                            unsigned int *outEnd); // 0x004DAF10
    bool GetTypeLayoutFwd(TypeWord typeWord, unsigned int count, unsigned int offset, unsigned int *outSize,
                          unsigned int *outPadded,
                          unsigned int *outAlign); // 0x004DB0B0
    Block *NewBlockFwd(TypeWord typeWord, unsigned int count,
                       void *data);         // 0x004DB0E0
    bool IsBlockSizeValid(Block *block);    // 0x004DB100
    Template BuildTemplate(Template value); // 0x004DDE40
    // never reads this; File's own members (SetRootTemplate,
    // ExpandStructTemplates, AddBuiltTemplate) and FlatFile's call it.
    // Inline in File.h so File.cpp instantiates std::_Sort<Field*, LabelLess> (0x004D9700..0x004DAB90)
    // and FlatFile.cpp emits the COMDAT (0x00A2B720).
    inline Template MakeSortedStruct(Template def) // 0x00A2B720
    {
        std::sort(def.fields.begin(), def.fields.end(), Field::LabelLess);
        if (!def.structSize)
            def.structSize = 1;
        return def;
    }
    bool ExpandStructTemplates(unsigned int templateIndex); // 0x004DE0D0
    int SetRootTemplate(void *templateByValue);             // 0x004DE780
    int AddBuiltTemplate(const Template *templateByValue);  // 0x004DF060
    void *NewInt32Value(const int *value);                  // 0x007025B0
    void *NewFloatValue(const float *value);                // 0x007025E0
    void *NewUInt32Value(const unsigned int *value);        // 0x007028A0

    FileHeader head;                        // +0x00
    ECBase::ECDynArray<Template> templates; // +0x1C
};
typedef char File_size_check[sizeof(File) == 0x2C ? 1 : -1];
} // namespace Gff4
