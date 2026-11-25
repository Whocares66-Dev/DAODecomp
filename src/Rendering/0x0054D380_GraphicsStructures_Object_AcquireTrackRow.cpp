#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ExportValue.h"
#include "Animation/ModelAnimationTree.h"

// out of line in the exe: 0x005AE960 (4-byte elements), 0x0054C880 (8-byte)
template<> void std::vector<void*>::resize(size_type newSize);
template<> void std::vector<unsigned __int64>::resize(size_type newSize);

// FUNCTION: 0x0054D380
void GraphicsStructures::Object::AcquireTrackRow(Animation::ModelAnimationTree* tree, void* entry)
{
    unsigned int count = exportValues.InlineSize();
    if (count != 0) {
        void* key = 0;
        unsigned int idx = unk19C.IndexOf(key);
        if (idx == (unsigned int)-1) {
            idx = unk19C.InlineSize();
            unk19C.resize(unk19C.InlineSize() + 1);
            unk18C.resize(unk18C.InlineSize() + count);
        }
        unk19C[idx] = (void*)1;  // the row is in use (the static default is the library's ECDynArray<int>::s_default 0x00C2A8D4)
        idx *= count;
        tree->BindClip(entry, &exportValues, &unk18C[idx]);
        static_cast<Animation::ModelAnimationTree::Entry*>(entry)->clipId = (unsigned short)idx;
    }
}