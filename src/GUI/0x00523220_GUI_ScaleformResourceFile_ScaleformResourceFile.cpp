#define GFILE_OUT_OF_LINE
#include "GUI/ScaleformResourceFile.h"

namespace GUI {
typedef ECBase::ECString* (__thiscall *ReplaceExtensionProc)(
    const ScaleformResourceFile*, void*, const ECBase::ECString&, const ECBase::ECString&);
template<class T> struct FunctionType;
template<class T> struct FunctionType<T*> { typedef T type; };
extern FunctionType<ReplaceExtensionProc>::type ReplaceExtension;

class ExtensionResult {
public:
    __forceinline ExtensionResult(ECBase::ECString*& result, const ScaleformResourceFile* file,
                                  const ECBase::ECString& path, const ECBase::ECString& ext) {
        result = ReplaceExtension(file, storage, path, ext);
    }
    __forceinline ~ExtensionResult() {
        reinterpret_cast<ECBase::ECString*>(storage)->~ECString();
    }
private:
    ExtensionResult(const ExtensionResult&);
    ExtensionResult& operator=(const ExtensionResult&);

    union {
        unsigned alignment;
        unsigned char storage[sizeof(ECBase::ECString)];
    };
};
}

extern const unsigned DAT_00AF046C;

// FUNCTION: 0x00523220
GUI::ScaleformResourceFile::ScaleformResourceFile(const char* path)
    : name(path), begin(0), cursor(0)
{
    ECBase::ECString fileName(path);
    res = Resources::Find(&fileName, DAT_00AF046C);
    (void)(res.resource && fileName.Right(4) == L".swf");
    if (!res.resource) {
        if (fileName.Right(4) == L".swf") {
            ECBase::ECString* result;
            res = Resources::Find(
                (ExtensionResult(result, this, fileName, L".gfx"), result),
                DAT_00AF046C);
        }
    }
    if (res.resource) {
        const unsigned char* data = static_cast<const unsigned char*>(res.Data());
        begin = data;
        cursor = data;
    }
}
