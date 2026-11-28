namespace OC3Ent
{
namespace Face
{

void *__cdecl FxAlloc(unsigned size);

class FxStream;

class FxArchive
{
  public:
    FxStream *stream;
    int mode;

    unsigned GetDword_0x10() const;
    FxArchive *FUN_00A0E2E0(void *);
    FxArchive *FUN_00A0E350(unsigned *);

    __forceinline bool IsSaving() const
    {
        return mode == 4 || mode == 2 || mode == 3;
    }
};

class FxObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxObject();
    virtual void vf0C(FxArchive *);
};

class FxNamedObject : public FxObject
{
  public:
    unsigned unk4;
};

class FxBone : public FxNamedObject
{
  public:
    float unk8[3];
    float unk14[4];
    float unk24[3];
};

struct Record
{
    unsigned unk0;
    FxBone bone;
};

void FUN_00A186E0(Record *);

template <class T> struct FxArrayBase
{
    T *data;
    unsigned capacity;
    unsigned count;

    __forceinline FxArrayBase(unsigned n, unsigned &savedCapacity, unsigned emptyCapacity)
    {
        const unsigned reserved = n ? n : emptyCapacity;
        savedCapacity = reserved;
        if (n == 0)
            static_cast<T *volatile &>(data) = 0;
        else
            static_cast<T *volatile &>(data) = static_cast<T *>(FxAlloc(n * sizeof(T)));
        capacity = reserved;
        count = 0;
    }

    ~FxArrayBase();
};

template <class T> struct FxArray : FxArrayBase<T>
{
    FxArchive *FUN_00A18AD0(FxArchive *);
};

// Serializes each bone entry's index and bone, replacing the array when
// loading.
// FUNCTION: 0x00A18AD0
template <> FxArchive *FxArray<Record>::FUN_00A18AD0(FxArchive *archive)
{
    union {
        unsigned version;
        unsigned index;
        unsigned capacity;
    } local;
    FxArchive *ar = archive;
    if (ar->GetDword_0x10() < 0x6a4 && (ar->mode == 0 || ar->mode == 1))
    {
        local.version = 0;
        ar->FUN_00A0E2E0(&local.version);
    }

    unsigned n = count;
    ar->FUN_00A0E350(&n);
    unsigned offset = 0;
    if (ar->IsSaving())
    {
        for (local.index = 0; local.index < n; ++local.index, offset += sizeof(Record))
        {
            Record *entry = reinterpret_cast<Record *>(reinterpret_cast<char *>(data) + offset);
            FxBone *bone = &entry->bone;
            FxArchive *stream = ar->FUN_00A0E350(&entry->unk0);
            bone->vf0C(stream);
        }
        return ar;
    }

    {
        FxArrayBase<Record> temp(n, local.capacity, offset);
        unsigned initial = temp.capacity;
        if (n > 0)
        {
            Record *entry = temp.data;
            for (unsigned i = 0; i < n; ++i, ++entry)
            {
                FUN_00A186E0(entry);
                FxArchive *stream = ar->FUN_00A0E350(&entry->unk0);
                entry->bone.vf0C(stream);
            }
            initial = local.capacity;
        }

        Record *oldData = data;
        static_cast<Record *volatile &>(data) = temp.data;
        static_cast<Record *volatile &>(temp.data) = oldData;
        unsigned oldValue = capacity;
        static_cast<unsigned volatile &>(capacity) = initial;
        static_cast<unsigned volatile &>(temp.capacity) = oldValue;
        oldValue = count;
        static_cast<unsigned volatile &>(temp.count) = oldValue;
        count = n;
    }
    return ar;
}

} // namespace Face
} // namespace OC3Ent
