#include "Renderer/LightList.h"
#include "Renderer/LightGroup.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/ObjectNodePointLight.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;
template <> void std::vector<LightPointer>::push_back(const LightPointer &);

namespace Renderer {
template <class T>
static __forceinline T &AtOrEmpty(std::vector<T> &v, unsigned index) {
  if (index < v.size()) {
    return v[index];
  }
  return VectorAtOrEmpty<T>::s_default;
}
} // namespace Renderer

// FUNCTION: 0x00461EB0
bool __cdecl Renderer::LightList::LightBefore(const void *a, const void *b) {
  const GraphicsStructures::ObjectNodeLight *pa =
      static_cast<const GraphicsStructures::ObjectNodeLight *>(a);
  const GraphicsStructures::ObjectNodeLight *pb =
      static_cast<const GraphicsStructures::ObjectNodeLight *>(b);
  if (pa->priority == 1 && pb->priority == 0)
    return true;
  if (pa->priority != 0 || pb->priority != 1) {
    if (pa->version < pb->version)
      return true;
    if (pa->version <= pb->version && pa->score > pb->score)
      return true;
  }
  return false;
}

// FUNCTION: 0x00461F10
void Renderer::LightList::SetLimits(int count, bool (*before)(const void *,
                                                              const void *)) {
  capacity = count;
  comparator = reinterpret_cast<int>(before);
}

// FUNCTION: 0x00461F20
int __stdcall Renderer::LightList::AdvanceGroupFades(LightGroup &group,
                                                     bool atOnce) {
  return group.AdvanceFades(atOnce);
}

// FUNCTION: 0x004621D0
bool __cdecl Renderer::LightList::ScoreGreater(const void *a, const void *b) {
  const ObjectNodeLightReference *first =
      static_cast<LightPointer *>(const_cast<void *>(a))->Get();
  double score = reinterpret_cast<const GraphicsStructures::ObjectNodeLight *>(
                     first->unk18)
                     ->score;
  const ObjectNodeLightReference *second =
      static_cast<LightPointer *>(const_cast<void *>(b))->Get();
  if (reinterpret_cast<const GraphicsStructures::ObjectNodeLight *>(
          second->unk18)
          ->score < score)
    return true;
  return false;
}

// FUNCTION: 0x00462790
void Renderer::LightList::RefreshBrightness() {
  int count = references.InlineSize();
  int i = 0;
  if (count > 0) {
    do {
      LightPointer &entry = AtOrEmpty(references, i);
      if (entry.Get()->unk18)
        reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(
            entry.Get()->unk18)
            ->RefreshBrightness();
      ++i;
    } while (i < count);
  }
}

// FUNCTION: 0x004632D0
Renderer::LightList::~LightList() {
  score = 0;
  count = 0;
}

// FUNCTION: 0x00464A30
Renderer::LightList::LightList() : references(0) {}

// FUNCTION: 0x00464A50
void Renderer::LightList::Insert(
    GraphicsStructures::ObjectNodePointLight *light) {
  bool found = false;
  unsigned count = references.size();
  for (unsigned i = 0; i < count; ++i) {
    if (found)
      break;
    if (AtOrEmpty(references, i).Get()->unk18 == reinterpret_cast<int>(light))
      found = true;
  }
  if (!found) {
    ObjectNodeLightReference *node =
        new ObjectNodeLightReference(reinterpret_cast<int>(light));
    LightPointer reference(node);
    references.push_back(reference);
  }
}

// FUNCTION: 0x00464B50
void Renderer::LightList::Erase(int id) {
  unsigned count = references.size();
  for (unsigned i = 0; i < count; ++i) {
    if (AtOrEmpty(references, i).Get()->unk18 == id) {
      AtOrEmpty(references, i) = 0;
      references.RemoveAtSwap(i);
      return;
    }
  }
}
