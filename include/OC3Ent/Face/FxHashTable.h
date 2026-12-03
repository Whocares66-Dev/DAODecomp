#pragma once

namespace OC3Ent
{
namespace Face
{

class FxFaceGraphNode;

// Shared base for FaceFX's 2048-bucket string hash tables (FxFaceGraphNodeHash
// and FxCompiledFaceGraphHash, both 0x6010 bytes with identical bucket layout);
// its Clear() body at 0x00A1B690 is shared by both.
struct FxHashTable
{
    void Clear();                                        // 0x00A1B690
    bool Find(const char *text, FxFaceGraphNode *&node); // 0x00A1A920
};

} // namespace Face
} // namespace OC3Ent
