#include <vector>
#include <hash_map>
#include <d3d9.h>
namespace std {
template<> vector<unsigned int>::vector(unsigned int count);
template<> void vector<unsigned int>::_Tidy() throw();
template<> vector<unsigned int>::iterator vector<unsigned int>::insert(iterator, const unsigned int&);

template<> __forceinline void vector<unsigned int>::push_back(const unsigned int& key)
{
    if (size() < capacity())
        _Mylast = _Ufill(_Mylast, 1, key);
    else
        insert(end(), key);
}
}

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count = 0) : std::vector<T>(count) {}

    __forceinline T& At(unsigned int index) {
        return index < this->size() ? std::vector<T>::operator[](index) : s_default;
    }

    static T s_default;
};

template<class K, class V> class ECHashMap : public stdext::hash_map<K, V> {
public:
    struct Position {
        iterator current;
        bool valid;
    };

    __forceinline void First(Position& p) {
        if (empty()) {
            p.valid = false;
        } else {
            p.current = begin();
            p.valid = true;
        }
    }

    __forceinline const K& GetKey(const Position& p) const {
        return p.valid ? p.current->first : defaultKey;
    }

    __forceinline void Advance(Position& p) {
        if (p.valid) {
            ++p.current;
            if (p.current == end())
                p.valid = false;
        }
    }

    K defaultKey;
    V defaultValue;
};
}
namespace Renderer {
class IUmbraRenderer {
public:
    virtual ~IUmbraRenderer();
    virtual bool CreateQuery(unsigned int key) = 0;
};
}
namespace D3DDriver {
class D3DUmbraRenderer : public Renderer::IUmbraRenderer {
public:
    virtual ~D3DUmbraRenderer();
    virtual bool CreateQuery(unsigned int);
    IDirect3DDevice9* device;
    IDirect3DVertexDeclaration9* vertexDeclaration;
    ECBase::ECHashMap<unsigned int, void*> queries;
    void CreatePositionVertexDeclaration();
    void RecreateQueries(int unused);
};
}
// FUNCTION: 0x008787F0
void D3DDriver::D3DUmbraRenderer::RecreateQueries(int unused)
{
    ECBase::ECDynArray<unsigned int> keys;
    ECBase::ECHashMap<unsigned int, void*>::Position position;
    queries.First(position);
    while (position.valid) {
        keys.push_back(queries.GetKey(position));
        queries.Advance(position);
    }
    for (unsigned int i = 0; i < keys.size(); ++i)
        CreateQuery(keys.At(i));
    CreatePositionVertexDeclaration();
}
