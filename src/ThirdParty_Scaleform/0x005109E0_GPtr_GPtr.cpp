class GFxMovieView {};
template<class T> class GPtr { public: ~GPtr(); T* pObject; };
// FUNCTION: 0x005109E0
GPtr<GFxMovieView>::~GPtr() {
    if (pObject) {
        void** vt = *(void***)((char*)pObject + 8);
        ((void (__fastcall*)(GFxMovieView*, int))vt[1])(pObject, 0);
    }
}
