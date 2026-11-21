// best attempt, score 11 (0 = match), Claude Haiku (subscription): Best score 11 (11 bytes differ, first at +0x6c), 16 daocheck runs (one of them a compile error). Structure matches: frame with push edi, cookie, EH state, same branches (je, jne, jbe x2), same calls in order, same epilogue and temp dtor. Register assignment is right (n in edi, owner in edx) when the left operand is a reference declared at the top of the n>0 block (variants e, x1). Remaining diff: the original computes the owner's +0x130 in place (add edx,0x130 after the owner-size jbe) and then lea ecx,[eax+0x160] for the left operand before push edx; mine hoists lea ecx above the owner-size cmp/jbe. Tried and worse (scores in brackets): candidate with src/owner/n order (21: register swap, sret in ecx); no locals with __thiscall-free members (181 bytes, no push edi); left ref declared at top of the block (11, same as best but the lea is hoisted); left ref declared before n (123); right as a pointer or reference local (15 and 22: separate lea into a register instead of add in place); left ref inside the owner block (11 but register swap back, 11); removing the n>0 wrapper (84: loses the jbe at +0x63); owner declared inside the n>0 block (158). A free-function std::operator+ cannot be declared: __thiscall is rejected on a non-member (C3865). Suspect: the callee 0x4C3360 std::operator+ has an LTCG convention (left operand in ecx, right and sret on the stack, ret 8), and the original caller's operand scheduling comes from the whole-program build, so the per-file member form cannot reproduce the exact lea/add order. Next step if retried: check whether the caller's argument order matches a /GL build of a free std::operator+ taking the left operand first, or leave as LTCG-class for the whole-program build.
namespace std {
class wstring {
public:
    char buf[0x14];
    unsigned int size_;
    int res_;
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wstring& right) const;
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void ApplyDeclaredTextures(const std::wstring& name);
};
}

extern std::wstring g_emptyString;

struct TextureOwner {
    int pad0[0x130 / 4];
    std::wstring text130;
};

struct TextureSource {
    int pad0[0x160 / 4];
    std::wstring text160;
};

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    int pad0[0x150 / 4];
    Graphics::MaterialObjectInstance* material150;
    TextureSource* source154;
    int pad1[(0x174 - 0x158) / 4];
    TextureOwner* owner174;
    void ApplyTextureVariant();
};
}

// FUNCTION: 0x0055AB10
void GraphicsStructures::ObjectNodeMesh::ApplyTextureVariant()
{
    if (material150 != 0) {
        TextureSource* src = source154;
        unsigned int n = src->text160.size_;
        TextureOwner* owner = owner174;
        if (n == 0) {
            material150->ApplyDeclaredTextures(g_emptyString);
            return;
        }
        if (n > 0) {
            if (owner->text130.size_ > 0) {
                const std::wstring& right = owner->text130;
                const std::wstring& left = src->text160;
                material150->ApplyDeclaredTextures(left + right);
            }
        }
    }
}
