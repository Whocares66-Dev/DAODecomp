class GFxResource { public: void Release(); };
class GFxMovieDef : public GFxResource {};
template<class T> class GPtr { public: ~GPtr(); T* pObject; };
// FUNCTION: 0x00510A00
GPtr<GFxMovieDef>::~GPtr() { if (pObject) pObject->Release(); }
