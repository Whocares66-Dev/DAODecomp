#pragma once
// Gff4::FlatFile: the flat GFF4 writer (the address library's Gff4::FlatFile),
// 0xAC bytes. Built by its constructor 0x00A2C3C0 and torn down by its
// destructor 0x0056CE50:
//   +0x00 head, +0x1C templates   the GFF4 header words and the template array,
//   laid out as Gff4::File's 0x2C bytes;
//                                 its members call File's members on themselves
//                                 (AllocStruct 0x00A2BD90 calls
//                                 File::GetTemplateView 0x004D9D50 and
//                                 File::GetStructAlignment 0x004D96A0 with
//                                 this), and File's members call its
//                                 MakeSortedStruct (File::SetRootTemplate
//                                 0x004DE780)
//   +0x2C data        the struct and array data being written (AppendData
//   0x00A2B800 grows it) +0x3C alignment   the largest alignment appended so
//   far (AppendData; 1 after the constructor) +0x40 refs        offset -> type
//   word of every block appended, an ECHashMap (Find 0x008170B0 in
//   GetRefAtOffset
//                     0x00A2AEB0); the constructor builds the hash_map
//                     0x00A2B6A0, then zeroes the default key and value at
//                     +0x68 / +0x6C; every Append* inserts {offset, type word}
//                     through 0x00827140
//   +0x70 image       the built image (BuildImage 0x00A2BF50, Reset 0x00A2C240)
//   +0x80 strings     string -> offset of the strings already written
//   (AddString 0x0056B220), a WStringMap built by
//                     0x004F6EB0 and destroyed by 0x00461370
// The constructor stores the header words after building every member
// (0x00A2C47E), so the first 0x2C bytes are not built by File::File 0x004DEE40.
#include <hash_map>
#include <string>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "Gff4/File.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "WStringMap.h"

namespace Gff4
{
class FlatRef;
struct FlatListRef;
struct FlatBlockRef;

class FlatFile : public File
{
  public:
    typedef ECBase::ECHashMap<unsigned int, unsigned int, ECBase::ECHashParams<unsigned int> > RefMap;

    FlatFile(unsigned int fileType, unsigned int fileVersion); // 0x00A2C3C0
    ~FlatFile();                                               // 0x0056CE50

    // the reference is built in the caller's buffer and its address returned
    // (callers keep the returned pointer: MeshBuilderXML2::EndElement 0x00580D60)
    FlatRef *GetRootRef(FlatRef *out);                            // 0x00A2A410
    FlatBlockRef GetBlockRef(unsigned offset);                    // 0x00A2A5E0
    struct FieldAlignmentGreater
    {
        explicit FieldAlignmentGreater(FlatFile *file) : file(file)
        {
        }
        bool operator()(const Field &a, const Field &b) const
        {
            return file->FieldAlignmentGreater(a, b);
        }
        FlatFile *file;
    };
    typedef struct FieldAlignmentGreater FieldAlignmentOrder;
    bool FieldAlignmentGreater(const Field &a, const Field &b);           // 0x00A2A630
    FlatRef *GetRefAtOffset(FlatRef *out, unsigned int offset);           // 0x00A2AEB0
    FlatListRef *GetOffsetFirstRefAt(void *__restrict out, unsigned int offset); // 0x00A2AEE0
    Template MakeAlignedStruct(Template def);                             // 0x00A2BB00
    unsigned int AppendData(unsigned int size, unsigned int alignment, const void *data, bool hasCount,
                            int count); // 0x00A2B800
    unsigned int AllocStruct(unsigned int templateIndex,
                             const void *data); // 0x00A2BD90
    unsigned int AllocStructArray(unsigned int templateIndex, int count,
                                  const void *data); // 0x00A2BE00
    int AddDwordArray(unsigned int typeId, unsigned int count,
                      void *data);                    // 0x00A2BE90
    int AddCountedBlock(int count, const void *data); // 0x00A2BEF0
    void BuildImage(unsigned int platform, unsigned char **outData,
                    int *outSize);                                        // 0x00A2BF50
    int Reset(const Template &root);                                      // 0x00A2C240
    unsigned int SetRootTemplate(Template *tmpl);                         // 0x0056AE80
    unsigned int AppendArray(unsigned int count, const void *data);       // 0x0056B160
    int AddBlob16(unsigned int count, const void *src);                   // 0x0056B1C0
    inline __declspec(noinline) int AddString(const wchar_t *const *name) // 0x0056B220
    {
        const wchar_t *s = *name;
        if (s == 0 || *s == L'\0')
        {
            return -1;
        }
        ECBase::ECString key(s);
        unsigned int result;
        if (strings.Contains(key))
        {
            unsigned int *v = &strings.GetOrDefault(key);
            return *v;
        }
        const wchar_t *data = *name;
        unsigned int r = AppendData(2, 2, data, true, wcslen(data) + 1);
        unsigned int value = r;
        refs.insert(RefMap::value_type(r, 0xE));
        strings.Insert(key, value);
        result = r;
        return result;
    }
    int AddSortedTemplate(const Template *def);                             // 0x0056F010
    inline __declspec(noinline) int AddAlignedTemplate(const Template *def) // 0x0056F0D0
    {
        return AddSortedTemplate(&(const Template &)MakeAlignedStruct(*def));
    }
    unsigned int AppendByteArray(unsigned int count,
                                 const void *src);                             // 0x00580260
    int AppendUIntArray(unsigned int count, unsigned int *data);               // 0x0059D440
    int AppendUShortArray(unsigned int count, const void *src);                // 0x0059D4A0
    int AppendVector4Array(unsigned int count, const void *src);               // 0x0059D500
    int CreateStringList(unsigned int count, const ECBase::ECString *strings); // 0x0059DCD0
    // The library's GraphicsStructures::CreateStringList: __thiscall on the file
    // (ReadXMLModelHierarchy 0x0059DE20 loads ecx = FlatRef::file).
    unsigned int CreateStringList(unsigned int count, void *strings); // 0x0059DCD0
    unsigned int WriteUIntList(unsigned int count, void *data);       // 0x007BAE90
    Template *GetTemplate(unsigned int index)
    {
        return templates.At(index);
    }

    ECBase::ECDynArray<unsigned char> data;  // +0x2C
    unsigned int alignment;                  // +0x3C
    RefMap refs;                             // +0x40
    ECBase::ECDynArray<unsigned char> image; // +0x70
    WStringMap<unsigned int> strings;        // +0x80
};
} // namespace Gff4
