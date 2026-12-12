#pragma once
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxString.h"

namespace OC3Ent
{
namespace Face
{

class FxFaceGraphNode;

struct FxCompiledHashEntry
{
    __forceinline FxCompiledHashEntry()
    {
    }
    __forceinline FxCompiledHashEntry(const FxString &k, const unsigned int &v)
        : key(k, FxString::CopyBuffer()), value(v)
    {
    }
    __forceinline FxCompiledHashEntry(const FxCompiledHashEntry &other)
        : key(other.key, FxString::CopyBuffer()), value(other.value)
    {
    }
    explicit __forceinline FxCompiledHashEntry(const FxCompiledHashEntry *other) : key(other->key), value(other->value)
    {
    }
    FxString key;
    unsigned int value;
};

struct FxCompiledHashBucket : FxArrayFields<FxCompiledHashEntry>
{
    explicit FxCompiledHashBucket(unsigned int = 0) // closure 0x00A09440
    {
        data = 0;
        capacity = 0;
        count = 0;
    }
    ~FxCompiledHashBucket();                                             // 0x00A09450
    __declspec(noalias) void PushBack(const FxCompiledHashEntry &entry); // 0x00A15D40
};

struct FxFaceGraphNodeHashEntry
{
    __forceinline FxFaceGraphNodeHashEntry()
    {
    }
    __forceinline FxFaceGraphNodeHashEntry(const FxString &s, FxFaceGraphNode *const &n)
        : name(s, FxString::CopyBuffer()), node(n)
    {
    }
    __forceinline FxFaceGraphNodeHashEntry(const FxFaceGraphNodeHashEntry &other)
        : name(other.name, FxString::CopyBuffer()), node(other.node)
    {
    }
    explicit __forceinline FxFaceGraphNodeHashEntry(const FxFaceGraphNodeHashEntry *other)
        : name(other->name), node(other->node)
    {
    }
    FxString name;
    FxFaceGraphNode *node;
};

template <> __declspec(noalias) void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry);

} // namespace Face
} // namespace OC3Ent
