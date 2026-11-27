#include "GraphicsStructures/DependencyList.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

inline Resources::~Resources() { Release(); }

extern const unsigned int DAT_00AF046C;

template <>
DependencyEntry &stdext::hash_map<const wchar_t *, DependencyEntry,
                                  ECBase::ECHashParams<const wchar_t *> >::
operator[](const wchar_t *const &key);

template <> void std::vector<Resources>::push_back(const Resources &value);

struct ListScratch : Gff4::ListReader {
  ListScratch() {
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    unkC = -1;
  }
  ListScratch(void *img, unsigned int size, unsigned int elem, char *data) {
    unk0 = (unsigned int)data;
    unk4 = (unsigned int)img;
    unk8 = size;
    unkC = elem;
  }
};

static __forceinline ListScratch ReadList(Gff4::StructReader &reader,
                                          Gff4::Field *field) {
  if (field) {
    int offset = field->unk08;
    char *ptr = reader.dataPtr;
    int off = *(int *)(ptr + offset);
    if (off != -1) {
      unsigned int elem = static_cast<unsigned short>(field->typeWord);
      char *data =
          (char *)reader.image + *(int *)((char *)reader.image + 0x18) + off;
      return ListScratch(reader.image, reader.imageSize, elem, data);
    }
  }
  return ListScratch();
}

typedef Gff4::TemplateView (Gff4::StructReader::*TemplateViewByValue)();

static __forceinline void SetDependencyEntry(DependencyEntry *__restrict dst,
                                             const char *data,
                                             unsigned int offset) {
  dst->data = data;
  dst->offset = offset;
}

// FUNCTION: 0x005796A0
GraphicsStructures::DependencyList::DependencyList() {}

// FUNCTION: 0x005AC3D0
bool GraphicsStructures::DependencyList::Load(const void *name) {
  Resources resource = Resources::Find(const_cast<void *>(name), DAT_00AF046C);
  unsigned int i = 0;
  if (resource.resource == 0)
    return false;
  {
    unsigned __int64 imageStorage;
    Gff4::ImageView &img = (Gff4::ImageView &)imageStorage;
    int size = resource.Size();
    img.unk0 = (unsigned int)resource.Data();
    img.unk4 = size;
    Gff4::StructReader root;
    img.GetRootStructReader(&root);
    Gff4::Field *f =
        (Gff4::Field *)(root.*reinterpret_cast<TemplateViewByValue>(
                                  &Gff4::StructReader::GetTemplateView))()
            .FindFieldById(0x61a8);
    ListScratch list = ReadList(root, f);
    unsigned int count = list.first ? *(unsigned int *)list.first : 0;
    _ReadWriteBarrier();
    if (count > 0) {
      const wchar_t *defaultKey = 0;
      do {
        Gff4::StructReader elemStorage = list.GetStructElement(i);
        Gff4::StructReader &elem = (Gff4::StructReader &)elemStorage;
        Gff4::Field *f2 =
            (Gff4::Field *)(elem.*reinterpret_cast<TemplateViewByValue>(
                                      &Gff4::StructReader::GetTemplateView))()
                .FindFieldById(0x61a9);
        const wchar_t *key =
            (const wchar_t *)elem.ReadStringPtr(f2, &defaultKey);
        Gff4::Field *f3 =
            (Gff4::Field *)(elem.*reinterpret_cast<TemplateViewByValue>(
                                      &Gff4::StructReader::GetTemplateView))()
                .FindFieldById(0x61aa);
        struct Pair {
          const char *data;
          unsigned int offset;
        } pair;
        elem.MakeListReader(&pair, f3);
        DependencyEntry *__restrict e = &dependencies[key];
        i = i + 1;
        SetDependencyEntry(e, pair.data, pair.offset);
      } while (i < count);
    }
    resources.push_back(resource);
  }
  return false;
}
