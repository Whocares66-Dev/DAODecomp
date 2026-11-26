#include "ECFileAccess/JPGFileAccess.h"

struct ImageTextIterator {
    std::map<ECBase::ECString, ECBase::ECString>::const_iterator it;
    bool valid;
    __forceinline ImageTextIterator() : it() {}
};

static __forceinline bool BeginInfo(const ECFileAccess::ImageTextInfo* info, ImageTextIterator& iter)
{
    if (info->entries.size() != 0) {
        iter.it = info->entries.begin();
        iter.valid = true;
        return true;
    }
    return false;
}

static __forceinline const ECBase::ECString& GetKey(const ECFileAccess::ImageTextInfo* info, const ImageTextIterator& iter)
{
    return iter.valid ? iter.it->first : info->defaultKey;
}

static __forceinline const ECBase::ECString& GetValue(const ECFileAccess::ImageTextInfo* info, const ImageTextIterator& iter)
{
    return iter.valid ? iter.it->second : info->defaultValue;
}

static __forceinline void NextInfo(const ECFileAccess::ImageTextInfo* info, ImageTextIterator& iter)
{
    if (iter.valid) {
        ++iter.it;
        if (iter.it == info->entries.end())
            iter.valid = false;
    }
}

// FUNCTION: 0x004E2B70
void __stdcall ECFileAccess::JPGFileAccess::SerializeScreenshotInfo(const ImageTextInfo* info, ECBase::ECString* out)
{
    ImageTextIterator iter;
    *out = "";
    if (BeginInfo(info, iter)) {
        while (iter.valid) {
            const ECBase::ECString& value = GetValue(info, iter);
            if (value.length() != 0) {
                out->append(((GetKey(info, iter) + L"^") + value) + L"~");
            }
            NextInfo(info, iter);
        }
    }
}
