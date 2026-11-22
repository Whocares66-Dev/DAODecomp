#include "Graphics/TextureParameterMap.h"

namespace Graphics {
    class TextureTreeAccess : public std::map<unsigned int, Multithreading::SynchSafePointer<int> > {
    public:
        using std::map<unsigned int, Multithreading::SynchSafePointer<int> >::_Myhead;
        using std::map<unsigned int, Multithreading::SynchSafePointer<int> >::_Mysize;
        using std::map<unsigned int, Multithreading::SynchSafePointer<int> >::_Erase;
    };
    class MaterialObjectInstance {
    public:
        int pad0[0x13];
        TextureParameterMap textureParameters;
        std::map<unsigned int, void*> vector4ArrayProviders;
        int padArray[2];
        std::map<unsigned int, void*> vector4Providers;
        int padVector[2];
        std::map<unsigned int, void*> floatProviders;
        int padFloat[2];
        std::map<unsigned int, void*> matrixProviders;
        int padMatrix[2];
        void ClearParameters();
    };
}

#pragma inline_depth(0)
// FUNCTION: 0x004F4A60
void Graphics::MaterialObjectInstance::ClearParameters()
{
    TextureTreeAccess* m = (TextureTreeAccess*)&this->textureParameters;
    m->_Erase(m->_Myhead->_Parent);
    m->_Myhead->_Parent = m->_Myhead;
    m->_Mysize = 0;
    m->_Myhead->_Left = m->_Myhead;
    m->_Myhead->_Right = m->_Myhead;
    this->vector4Providers.clear();
    this->vector4ArrayProviders.clear();
    this->floatProviders.clear();
    this->matrixProviders.clear();
}
