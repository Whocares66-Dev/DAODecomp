#pragma once
// OC3Ent::Face::FxArchive: FaceFX's serialization archive. The archive registry
// frees 0x44 bytes per instance at 0x00A0FDB0.
//   +0x4 the mode: 0 and 1 load, 2, 3 and 4 save (FxName serialization
//   0x00A09630 saves for 2, 3 and 4;
//        FxActor::Serialize 0x00A0AD00 reads its old formats for 0 and 1).
// SerializeClassVersion (0x00A0F520) serializes a class's name and version and
// returns the version read (a word; callers push the class name string, then 0, 0).
// operator<<(unsigned int &) (0x00A0E350) serializes one dword.
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxName.h"

namespace OC3Ent
{
namespace Face
{
class FxName;
class FxRefString;
class FxArchiveStore;

// A legacy version word serialized from a zeroed dword (the array and key serializers).
union VersionSlot {
    unsigned int raw;
    unsigned short value;
};

class FxArchive
{
  public:
    FxArchive(FxArchiveStore *store, int mode, int byteOrder);         // 0x00A0DE30
    void SetProgressCallback(void (*callback)(float), float interval); // 0x00A0DE80
    ~FxArchive();                                                      // 0x00A0FDA0
    void DiscardObjects(bool reset);                                   // 0x00A0E8A0
    void Open();                                                       // 0x00A0F8E0
    void Close();                                                      // 0x00A0FD00
    FxObject *GetObject(unsigned int index);                           // 0x00A0E200
    unsigned int FindObject(const FxObject *object);                   // 0x00A0E220
    FxRefString **GetNameTableEntry(unsigned int index);               // 0x00A0E250
    unsigned int AddObject(FxObject *object, unsigned int index);      // 0x00A0E590
    unsigned short SerializeClassVersion(const char *className, unsigned int arg1,
                                         unsigned short arg2); // 0x00A0F520
    FxArchive &operator<<(unsigned int &value);                // 0x00A0E350
    // Finds a name's string in the name directory, appending it when absent;
    // returns its index (-1 for none).
    int AddName(const FxString *name); // 0x00A0F010

    __forceinline bool IsLoading() const
    {
        return mode == 0 || mode == 1;
    }
    __forceinline bool IsSaving() const
    {
        if (mode == 4)
            return true;
        if (mode == 2)
            return true;
        if (mode == 3)
            return true;
        return false;
    }

    unsigned int GetArchiveVersion() const;                   // 0x0041F050
    void SerializeBytes(void *buffer, unsigned int count);    // 0x00A08C00
    void SerializePODArray(void *buffer, unsigned int count); // 0x00A0C900
    void ByteSwap32Array(void *buffer, unsigned int count);   // 0x00A0C790
    FxArchive &operator<<(unsigned char &value);              // 0x00A0E270
    FxArchive &operator<<(unsigned short &value);             // 0x00A0E2E0
    FxArchive &operator<<(float &value);                      // 0x00A0E3C0

    class HeaderString
    {
      public:
        explicit HeaderString(const char *text); // 0x00A0DEA0
        __forceinline ~HeaderString()
        {
            if (data)
            {
                FxFree(data, size);
                data = 0;
                size = 0;
            }
        }

        __forceinline char *Release()
        {
            char *buffer = data;
            data = 0;
            return buffer;
        }

        char *data;
        unsigned int size;
    };

    FxArchiveStore *store;                  // +0x0
    int mode;                               // +0x4
    int byteOrder;                          // +0x8
    bool active;                            // +0xC
    unsigned int version;                   // +0x10
    char *licenseeName;                     // +0x14
    unsigned int licenseeNameLength;        // +0x18
    char *licenseeProjectName;              // +0x1C
    unsigned int licenseeProjectNameLength; // +0x20
    unsigned int licenseeVersion;                  // +0x24
    struct NameEntry
    {
        explicit NameEntry(const FxString &text); // 0x00A0E530
        explicit __forceinline NameEntry(const NameEntry *other) : text(other->text), name(other->name)
        {
        }

        NameEntry(const NameEntry &other); // 0x00A0E710
        NameEntry();                       // 0x00A0E4D0
        ~NameEntry();                      // 0x00A0E640
        FxString text;
        FxName name;
    };

    struct ClassVersion
    {
        ClassVersion() : name()
        {
        }
        __forceinline ClassVersion(const FxString &text, const unsigned short &classVersion)
            : name(text, FxString::CopyBuffer()), version(classVersion)
        {
        }
        ClassVersion(const ClassVersion &source) : name(source.name, FxString::CopyBuffer()), version(source.version)
        {
        }

        explicit __forceinline ClassVersion(const ClassVersion *source)
            : name(&source->name, FxArrayBase<char>::copyInline), version(source->version)
        {
        }

        FxString name;
        unsigned short version;
    };

    struct ClassVersions
    {
        ClassVersions();
        unsigned int NumUsedBuckets() const;                          // 0x00A0E1C0
        bool Find(const char *name, unsigned short &version);         // 0x00A0EA20
        bool Insert(const char *name, const unsigned short &version); // 0x00A0F0A0
        FxArchive &Serialize(FxArchive &archive);                     // 0x00A0F1E0
        void Clear();                                                 // 0x00A0F5C0
        ~ClassVersions();                                             // 0x00A0F6B0

        unsigned int count;
        unsigned int removed;
        unsigned int collisions;
        unsigned int hits;
        FxArray<ClassVersion> buckets[128];
    };

    struct NameDirectory
    {
        NameDirectory();                          // 0x00A0F720
        void CacheClassVersion(const char *name); // 0x00A0F490
        void InternNames();                       // 0x00A0E770

        FxArray<NameEntry> entries;
        unsigned int numObjects;
        ClassVersions versions;
    };

    struct Directory
    {
        Directory();
        ~Directory(); // 0x00A0F850  // 0x00A0F7F0
        struct ObjectReference
        {
            virtual void vf00();
            virtual void vf04(); // Called before clearing the fields in FxArchive::DiscardObjects.
            unsigned archive;    // +0x04
            unsigned position;   // +0x08
        };
        FxArray<FxObject *> objects;           // +0x00
        FxArray<ObjectReference *> references; // +0x0C
        NameDirectory names;                   // +0x18
    };
    Directory *directory;            // +0x28
    void (*progressCallback)(float); // +0x2C
    float progressInterval;          // +0x30
    int bytesProcessed;              // +0x34
    float totalBytes;                // +0x38
    float progress;                  // +0x3C
    float lastProgress;              // +0x40
};

typedef char FxArchive_size[sizeof(FxArchive) == 0x44 ? 1 : -1];

FxArchive &__cdecl operator<<(FxArchive &arc, FxName &name); // 0x00A09630

// An object serializes itself through its virtual Serialize
// (FxAnimSet::Serialize 0x00A0B640 calls slot 3 of its anim group with the
// archive the name's operator<< returned).
__forceinline FxArchive &operator<<(FxArchive &arc, FxObject &object)
{
    object.Serialize(arc);
    return arc;
}
} // namespace Face
} // namespace OC3Ent

// Free functions defined in FxArchive.cpp, declared here once for all users.
namespace OC3Ent
{
namespace Face
{
void FUN_00A0E830();
} // namespace Face
} // namespace OC3Ent

namespace OC3Ent
{
namespace Face
{
void FUN_00A0FE40();
} // namespace Face
} // namespace OC3Ent
