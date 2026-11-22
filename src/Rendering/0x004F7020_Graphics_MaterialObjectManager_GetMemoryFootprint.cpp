// Candidate for 0x004F7020 Graphics::MaterialObjectManager::GetMemoryFootprint.

#include "Graphics/IMemoryFootprint.h"

#include "Multithreading/Mutex.h"
extern int DAT_00c3092c;
void _invalid_parameter_noinfo();

namespace Graphics { class MaterialObject : public IMemoryFootprint {}; }
class RefHandle {
public:
    Graphics::MaterialObject* target;
    Graphics::MaterialObject* Get() const;
};

namespace std {
struct wstring {
    int unk00[5];
    unsigned length;
    unsigned capacity;
};
template<class K, class V> class _Tree_const_iterator;
template<class K, class V> class _Tree {
public:
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        K key;
        V value;
    };
    int pad0;
    Node* head;
    unsigned int size;
    __forceinline _Tree_const_iterator<K,V> end() {
        _Tree_const_iterator<K,V> result;
        result.container = this;
        result.node = head;
        return result;
    }
};
template<class K, class V> class _Tree_const_iterator {
public:
    _Tree<K, V>* container;
    typename _Tree<K, V>::Node* node;
    void _Inc();
};
}

typedef std::_Tree<std::wstring, RefHandle> MaterialTree;
struct MaterialIterator {
    std::_Tree_const_iterator<std::wstring, RefHandle> it;
    bool flag;
};


namespace Graphics {
class MaterialObjectManager : public IMemoryFootprint {
public:
    MaterialTree IMemoryFootprint_data;
    std::wstring unk10;
    RefHandle unk2C;
    int unk30;
    Multithreading::Mutex mutex;
    void GetMemoryFootprint(int* first, int* second);
};
}

// FUNCTION: 0x004F7020
void Graphics::MaterialObjectManager::GetMemoryFootprint(int* first, int* second)
{
    MaterialObjectManager* self;
    int tmp;
    int* out = first;
    MaterialTree* tree;
    MaterialIterator iter;
    *out = 0;
    *second = 0;
    *out += sizeof(*this);
    *out += DAT_00c3092c * 2;
    MaterialTree* owner = &IMemoryFootprint_data;
    self = this;
    iter.it.container = 0;
    iter.it.node = 0;
    if (owner->size != 0) {
        tree = owner;
        MaterialTree::Node* node = tree->head->left;
        bool cur = true;
        iter.it.container = owner;
        iter.it.node = node;
        iter.flag = cur;
        do {
            const std::wstring* key;
            if (cur) {
                if (!tree) _invalid_parameter_noinfo();
                if (node == tree->head) _invalid_parameter_noinfo();
                key = &node->key;
            } else key = &self->unk10;
            *out += key->length * sizeof(wchar_t);
            const RefHandle* handle;
            if (cur) {
                if (!tree) _invalid_parameter_noinfo();
                if (node == tree->head) _invalid_parameter_noinfo();
                handle = &node->value;
            } else handle = &self->unk2C;
            if (handle->target) {
                Graphics::MaterialObject* d = handle->Get();
                int objectBytes;
                d->GetMemoryFootprint(&objectBytes, &tmp);
                *out += objectBytes;
                *second += tmp;
            }
            if (!cur) break;
            iter.it._Inc();
            std::_Tree_const_iterator<std::wstring, RefHandle> end = self->IMemoryFootprint_data.end();
            tree = static_cast<MaterialTree* volatile&>(iter.it.container);
            if (!tree || tree != end.container) _invalid_parameter_noinfo();
            node = iter.it.node;
            if (node == end.node) return;
        } while (cur = static_cast<volatile bool&>(iter.flag));
    }
}
