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
    FxString key;
    unsigned int value;
};

struct FxCompiledHashBucket
{
    FxCompiledHashEntry *data;
    unsigned int capacity;
    unsigned int count;

    explicit FxCompiledHashBucket(unsigned int = 0) : data(0), capacity(0), count(0) // closure 0x00A09440
    {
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
    FxString name;
    FxFaceGraphNode *node;
};

template <> __declspec(noalias) void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry);

} // namespace Face
} // namespace OC3Ent
