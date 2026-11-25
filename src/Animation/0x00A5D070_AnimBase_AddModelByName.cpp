#include "AnimModelLods.h"
#include "AnimBase.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00A5D070
bool AnimBase::AddModelByName(ECBase::ECString* name, int flag)
{
    // The startup initializer 0x00AD4B20 constructs L"M1" in this storage; 0x00AD4B40 copies its size to the length.
    __declspec(align(4)) static unsigned char s_m1Suffix[sizeof(ECBase::ECString)];
    static int s_m1SuffixLength;

    Graphics::IBaseObject* model = modelLods->currentModel;
    if (model) {
        if (((ECBase::ECString&)name->Right(s_m1SuffixLength)) == *reinterpret_cast<ECBase::ECString*>(s_m1Suffix)) {
            bool result = true;
            for (int i = 1; ; ++i) {
                int n = name->size() - s_m1SuffixLength + 1; ECBase::ECString s = name->Left(n);
                s.append((long)i);
                Graphics::IRenderableNode* p = modelLods->currentModel->FindRenderableNodeByName(&s);
                if (!p) break;
                result &= SetTintMaskColors(p, (void*)flag);
            }
            return result;
        }
        Graphics::IRenderableNode* p = modelLods->currentModel->FindRenderableNodeByName(name);
        if (p) return SetTintMaskColors(p, (void*)flag);
    }
    return false;
}
