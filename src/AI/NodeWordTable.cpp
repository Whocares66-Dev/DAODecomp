#include "Pathfinding/NodeWordTable.h"
#include <string.h>

#include <stddef.h>
namespace
{
typedef Pathfinding::NodeWordTable StdLayoutClass0;
typedef char StdOffset0_words[offsetof(StdLayoutClass0, words) == 0x0 ? 1 : -1];
typedef char StdOffset0_blocks[offsetof(StdLayoutClass0, blocks) == 0xC ? 1 : -1];
typedef char StdOffset0_gridWidthWords[offsetof(StdLayoutClass0, gridWidthWords) == 0x1C ? 1 : -1];
typedef char StdOffset0_unk20[offsetof(StdLayoutClass0, unk20) == 0x20 ? 1 : -1];
} // namespace

// From src/AI/0x00A53640_Pathfinding_NodeWordTable_SetGridWidth.cpp
// FUNCTION: 0x00A53640
void Pathfinding::NodeWordTable::SetGridWidth(int width)
{
    gridWidthWords = (unsigned int)(width + 0xf) >> 4;
}

// From src/AI/0x00A53650_Pathfinding_NodeWordTable_BlockIndex.cpp
// FUNCTION: 0x00A53650
int Pathfinding::NodeWordTable::BlockIndex(unsigned int node)
{
    return (int)(((node >> 4) & 0xfff) * gridWidthWords + (node >> 0x14));
}

// From src/AI/0x00A53670_Pathfinding_NodeWordTable_CellInBlock.cpp
// FUNCTION: 0x00A53670
int Pathfinding::NodeWordTable::CellInBlock(unsigned int node)
{
    return (int)(((node >> 0x10) & 0xf) + (node & 0xf) * 0x10);
}

// From src/AI/0x00A53F90_Pathfinding_NodeWordTable_NodeWordTable.cpp
// FUNCTION: 0x00A53F90
Pathfinding::NodeWordTable::NodeWordTable()
{
    gridWidthWords = 0;
    unk20 = 0;
}

// From src/AI/0x00A540F0_Pathfinding_NodeWordTable_NodeWordTable.cpp
// FUNCTION: 0x00A540F0
Pathfinding::NodeWordTable::~NodeWordTable()
{
    blocks.resize(0);
}

// From src/AI/0x00A541C0_Pathfinding_NodeWordTable_Clear.cpp
// FUNCTION: 0x00A541C0
void Pathfinding::NodeWordTable::Clear()
{
    words.clear();
    blocks.resize(blocks.size() < 10 ? blocks.size() : 10, std::vector<unsigned int>());
    unsigned int n = blocks.size();
    while (n > 0)
    {
        unsigned int len = blocks[n - 1].size();
        memset(&blocks[n - 1][0], 0, len * 4);
        --n;
    }
    unk20 = 0;
}

// From src/AI/0x00A54320_Pathfinding_NodeWordTable_ReadNodeWord.cpp
// FUNCTION: 0x00A54320
void Pathfinding::NodeWordTable::ReadNodeWord(unsigned int node, unsigned int *out)
{
    unsigned int key = BlockIndex(node);
    std::map<unsigned int, int>::iterator it = words.find(key);
    if (it != words.end())
    {
        std::vector<unsigned int> &b = blocks[it->second];
        *out = b[CellInBlock(node)];
        return;
    }
    if (unk20 < blocks.size())
    {
        unsigned int orig = node;
        node = BlockIndex(orig);
        words[node] = unk20;
        std::vector<unsigned int> &b = blocks[unk20];
        *out = b[CellInBlock(orig)];
        ++unk20;
        return;
    }
    ++unk20;
    key = BlockIndex(node);
    words[key] = blocks.size();
    blocks.resize(blocks.size() + 1);
    std::vector<unsigned int> &newBlock = blocks[blocks.size() - 1];
    unsigned int zero;
    memset(&zero, 0, sizeof zero);
    newBlock.resize(0x100, zero);
    std::vector<unsigned int> &b = blocks[blocks.size() - 1];
    *out = b[CellInBlock(node)];
}

// From src/AI/0x00A54590_Pathfinding_NodeWordTable_NodeWordRef.cpp
// FUNCTION: 0x00A54590
unsigned int &Pathfinding::NodeWordTable::NodeWordRef(unsigned int node)
{
    unsigned int key = BlockIndex(node);
    std::map<unsigned int, int>::iterator it = words.find(key);
    if (it != words.end())
    {
        std::vector<unsigned int> &b = blocks[it->second];
        return b[CellInBlock(node)];
    }
    if (unk20 < blocks.size())
    {
        unsigned int orig = node;
        unsigned int u = ++unk20;
        node = BlockIndex(orig);
        words[node] = u - 1;
        std::vector<unsigned int> &b = blocks[unk20 - 1];
        return b[CellInBlock(orig)];
    }
    ++unk20;
    key = BlockIndex(node);
    words[key] = blocks.size();
    blocks.resize(blocks.size() + 1);
    std::vector<unsigned int> &newBlock = blocks[blocks.size() - 1];
    unsigned int zero;
    memset(&zero, 0, sizeof zero);
    newBlock.resize(0x100, zero);
    std::vector<unsigned int> &b = blocks[blocks.size() - 1];
    return b[CellInBlock(node)];
}

// From src/AI/0x00A547F0_Pathfinding_NodeWordTable_WriteNodeWord.cpp
// FUNCTION: 0x00A547F0
void Pathfinding::NodeWordTable::WriteNodeWord(unsigned node, unsigned *value)
{
    unsigned v;
    std::map<unsigned, int>::iterator it = words.find(BlockIndex(node));
    if (it != words.end())
    {
        v = *value;
        blocks[it->second][CellInBlock(node)] = v;
        return;
    }
    if (unk20 < blocks.size())
    {
        ++unk20;
        words[BlockIndex(node)] = unk20 - 1;
        unsigned v = *value;
        blocks[unk20 - 1][CellInBlock(node)] = v;
        return;
    }
    ++unk20;
    {
        unsigned key = BlockIndex(node);
        words[key] = blocks.size();
    }
    unsigned n = blocks.size();
    blocks.resize(n + 1);
    std::vector<unsigned> &newBlock = blocks[blocks.size() - 1];
    unsigned zero;
    memset(&zero, 0, sizeof zero);
    newBlock.resize(256, zero);
    v = *value;
    blocks[blocks.size() - 1][CellInBlock(node)] = v;
}
