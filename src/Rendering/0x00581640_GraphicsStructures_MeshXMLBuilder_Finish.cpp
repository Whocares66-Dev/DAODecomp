#include <stddef.h>
#include <string.h>
#include "GraphicsStructures/XMLBuilder.h"
void __cdecl _invalid_parameter_noinfo();
void* __cdecl operator_new(unsigned int);
void __cdecl operator_delete(void*);
namespace std {
class wstring { public: int pad[7]; wstring& operator=(const wstring&); };

template<class T> class vector { public:
 int allocator; T* first; T* last; T* limit;
 class iterator { public:
 const vector* owner; T* ptr;
 iterator(T* p, const vector* v) { if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo(); owner = v; ptr = p; }
 T& operator*() const { if (!owner) _invalid_parameter_noinfo(); if (!(ptr < owner->last)) _invalid_parameter_noinfo(); return *ptr; }
 T* operator->() const { return &**this; }
 iterator& operator++() { if (!owner) _invalid_parameter_noinfo(); if (!(ptr < owner->last)) _invalid_parameter_noinfo(); ++ptr; return *this; }
 bool operator==(const iterator& other) const { if (!(owner != 0 && owner == other.owner)) _invalid_parameter_noinfo(); return ptr == other.ptr; }
 bool operator!=(const iterator& other) const { return !(*this == other); }
 };
 iterator begin() { return iterator(first,this); }
 iterator end() { return iterator(last,this); }
 unsigned size() const { return first == 0 ? 0 : last-first; }
 unsigned capacity() const { return first == 0 ? 0 : limit-first; }
 bool empty() const { return size() == 0; }
 T& front() { return *begin(); }
 iterator insert(iterator, const T&);
 void push_back(T value, const T& slowValue) { if(size() < capacity()) { T* dest = last; *dest++ = value; last = dest; } else insert(end(),slowValue); }
};
}
namespace ECBase { class ECString { public: int pad[7]; ECString& operator=(const ECString&); }; }
namespace Graphics {
class GraphicsDriver { public:
virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
virtual void* CreateVertexBuffer(void*,int,int,int,bool,int); virtual void* CreateIndexBuffer(void*,int,int,int);
};
class Model { public: char pad0[8]; std::wstring name; int version; GraphicsDriver* driver; void* vertexBuffer; void* indexBuffer; int indexFormat; std::vector<unsigned int> chunks; };
}
namespace Stub { class Holder { public: Graphics::Model* GetDword_0x0(); }; }
namespace GraphicsStructures {
class MeshChunk { public: char pad0[0x24]; unsigned int stride; int unk28; int indexCount; char pad30[0x10]; int unk40; int vertexOffset; char pad48[8]; int indexOffset; };
class MeshChunkXMLBuilder { public: virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfC(); virtual MeshChunk* TakeMeshChunk(); char pad4[0x14]; MeshChunk* chunk; char pad1C[0x1c]; int indexFormat; char pad3C[0x10]; unsigned int indexCount; unsigned int vertexCount; int unk54; void* vertices; void* indices; char pad60[0x24]; bool flag; };
class MeshXMLBuilder : public XMLBuilder { public: std::wstring name; int version; Stub::Holder model; int pad2c; std::vector<MeshChunkXMLBuilder*> chunks; void Finish(); void WriteIndexFormat(); void WriteVertexAndIndexData(int,int,int,int,bool); };
}
// FUNCTION: 0x00581640
void GraphicsStructures::MeshXMLBuilder::Finish()
{
    model.GetDword_0x0()->name = name;
    model.GetDword_0x0()->version = version;
    unsigned int indexBytes, vertexBytes, indexOffset;
    indexBytes=0; vertexBytes=0; indexOffset=0;
    if (!chunks.empty()) {
        #pragma pack(push, 1)
        struct { unsigned int value; } finish;
        #pragma pack(pop)
        bool submitFlag;
        submitFlag = false;
        MeshChunkXMLBuilder* firstChunk = chunks.front();
        model.GetDword_0x0()->indexFormat = firstChunk->indexFormat;
        union { void* vertices; union { unsigned __int64 q; struct { unsigned low, high; } w; } n; } storage;
        std::vector<MeshChunkXMLBuilder*>::iterator it = chunks.begin();
        while (it != chunks.end()) {
            (*it)->chunk->unk40 = 0;
            (*it)->chunk->vertexOffset = vertexBytes;
            (*it)->chunk->indexOffset = indexOffset;

            storage.n.q = ((*it)->indexFormat == 0 ? 2u : 4u) * (*it)->indexCount;
            indexBytes += 16 + storage.n.w.low - (storage.n.w.low & 15);
            storage.n.q = (*it)->chunk->stride * (*it)->vertexCount;
            vertexBytes += 16 + storage.n.w.low - (storage.n.w.low & 15);
            indexOffset += (*it)->indexCount;
            submitFlag = (*it)->flag;
            ++it;
        }
        storage.vertices = operator_new(vertexBytes);
        memset(storage.vertices,0,vertexBytes);
        void* indices = 0;
        if (indexBytes > 0) { indices = operator_new(indexBytes); memset(indices,0,indexBytes); }
        std::vector<MeshChunkXMLBuilder*>::iterator it2 = chunks.begin();
        while (it2 != chunks.end()) {
            MeshChunkXMLBuilder* chunk = *it2;
            const unsigned vertexCount = chunk->vertexCount;
            MeshChunk* descriptor = chunk->chunk;
            const unsigned bytes = vertexCount * descriptor->stride;
            memcpy((char*)storage.vertices + descriptor->vertexOffset,chunk->vertices,bytes);
            if (chunk->chunk->indexCount > 0) {
                int size = 2 + 2 * (chunk->indexFormat != 0);
                memcpy((char*)indices + chunk->chunk->indexOffset * size,chunk->indices,chunk->indexCount * size);
            }
            unsigned int chunkValue = reinterpret_cast<unsigned>(chunk->TakeMeshChunk());
            finish.value = chunkValue;
            model.GetDword_0x0()->chunks.push_back(chunkValue, finish.value);
            ++it2;
        }
        WriteVertexAndIndexData((int)storage.vertices,(int)indices,vertexBytes,static_cast<const volatile unsigned&>(indexBytes),submitFlag);
        if (model.GetDword_0x0()->driver) {
            void* vb = model.GetDword_0x0()->driver->CreateVertexBuffer(storage.vertices,vertexBytes,2,1,submitFlag,0);
            model.GetDword_0x0()->vertexBuffer = vb;
            if (indexBytes > 0) {
                Graphics::GraphicsDriver* __restrict driver = model.GetDword_0x0()->driver;
                model.GetDword_0x0()->indexBuffer = driver->CreateIndexBuffer(indices,indexBytes,2,model.GetDword_0x0()->indexFormat);
            } else {
                model.GetDword_0x0()->indexBuffer = 0;
            }
        }
        operator_delete(storage.vertices); operator_delete(indices);
    }
    WriteIndexFormat();
}


