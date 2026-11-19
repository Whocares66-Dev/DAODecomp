// Candidate for 0x0046ED30 Renderer::SubmissionGroup::DeleteAll. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
    template<class T> class ECDynArray {
    public:
        void DeleteAll(bool deleteElements);
    };
}

namespace Renderer {
    class SubmissionGroup {
    public:
        void DeleteClasses(bool deleteElements);
        void DeleteAll();
        int pad0[4];
        ECBase::ECDynArray<void*> items;
    };
}

// FUNCTION: 0x0046ED30
void Renderer::SubmissionGroup::DeleteAll()
{
    DeleteClasses(true);
    items.DeleteAll(true);
}
