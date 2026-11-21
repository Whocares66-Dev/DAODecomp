extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <d3d9.h>

void __cdecl _invalid_parameter_noinfo();

struct QNode {
    QNode* next;
    QNode* prev;
    unsigned int key;
    IDirect3DQuery9* value;
};

struct QueryHead {
    void* unk0;
    QNode* listHead;
    unsigned int count;
};

struct QIter {
    QueryHead* cont;
    QNode* ptr;
};

namespace D3DDriver {
struct D3DUmbraRenderer {
    virtual void FlushLines();
    void* device;
    IDirect3DVertexDeclaration9* vertexDeclaration;
    char pad0[4];
    QueryHead queries;
    char pad2[0x70 - 0x1c];

    void ReleaseResources(int a1);
};
}

// FUNCTION: 0x00877C30
void D3DDriver::D3DUmbraRenderer::ReleaseResources(int a1)
{
    QNode* endPtr;
    if (queries.count != 0) {
        QIter it;
        QIter last;
        it.cont = &queries;
        it.ptr = queries.listHead->next;
        do {
            if (it.cont == 0) {
                it.cont = 0;
                _invalid_parameter_noinfo();
            }
            if (it.ptr == it.cont->listHead) {
                _invalid_parameter_noinfo();
            }
            it.ptr->value->Release();

            if (it.ptr == it.cont->listHead) {
                _invalid_parameter_noinfo();
            }
            it.ptr = it.ptr->next;
            _ReadWriteBarrier(); last.cont = &queries;
            last.ptr = queries.listHead;
            _ReadWriteBarrier();
            if (it.cont != last.cont) {
                _invalid_parameter_noinfo();
            }
            if (it.ptr == last.ptr) {
                break;
            }
        } while (1);
    }
    vertexDeclaration->Release();
    vertexDeclaration = 0;
}



