#ifndef INC_GFXSGMLELEMENTDESC_H
#define INC_GFXSGMLELEMENTDESC_H

#include "GFxStyledText.h"

enum GFxHTMLElementsEnum
{
    GFxHTML_A,
    GFxHTML_B,
    GFxHTML_BR,
    GFxHTML_FONT,
    GFxHTML_I,
    GFxHTML_IMG,
    GFxHTML_LI,
    GFxHTML_P,
    GFxHTML_SPAN,
    GFxHTML_TAB,
    GFxHTML_TEXTFORMAT,
    GFxHTML_U,

    GFxHTML_ALIGN,
    GFxHTML_ALPHA,
    GFxHTML_BASELINE,
    GFxHTML_BLOCKINDENT,
    GFxHTML_CLASS,
    GFxHTML_COLOR,
    GFxHTML_FACE,
    GFxHTML_HEIGHT,
    GFxHTML_HREF,
    GFxHTML_HSPACE,
    GFxHTML_ID,
    GFxHTML_INDENT,
    GFxHTML_KERNING,
    GFxHTML_LEADING,
    GFxHTML_LEFTMARGIN,
    GFxHTML_LETTERSPACING,
    GFxHTML_RIGHTMARGIN,
    GFxHTML_SRC,
    GFxHTML_SIZE,
    GFxHTML_TARGET,
    GFxHTML_TABSTOPS,
    GFxHTML_VSPACE,
    GFxHTML_WIDTH,

    GFxHTML_LEFT,
    GFxHTML_RIGHT,
    GFxHTML_CENTER,
    GFxHTML_JUSTIFY
};

struct GFxSGMLElementDesc
{
    const char *ElemName;
    GFxHTMLElementsEnum ElemId;
    bool ReqEndElement;
    bool EmptyElement;

    template <class Char> struct Comparable
    {
        const Char *Str;
        UPInt Size;

        Comparable(const Char *p, UPInt sz) : Str(p), Size(sz)
        {
        }
    };

    template <class Char> struct Comparator
    {
        int Compare(const GFxSGMLElementDesc &p1, const Comparable<Char> &p2) const
        {
            return -GFxSGMLCharIter<Char>::StrCompare(p2.Str, p1.ElemName, p2.Size);
        }
    };
    template <class Char>
    static const GFxSGMLElementDesc *FindElem(const Char *lookForElemName, UPInt nameSize,
                                              const GFxSGMLElementDesc *ptable, int tableSize)
    {
        static Comparator<Char> cmp;
        Comparable<Char> e(lookForElemName, nameSize);
        SPInt i = GTL::find_index_in_sorted_primitive_array(ptable, tableSize, e, cmp);
        if (i != -1)
        {
            return &ptable[i];
        }
        return NULL;
    }
};

template <class Char> struct GFxSGMLStackElemDesc
{
    const Char *pElemName;
    UPInt ElemNameSize;
    const GFxSGMLElementDesc *pElemDesc;
    UPInt StartPos;
    GFxTextFormat TextFmt;
    GFxTextParagraphFormat ParaFmt;

    GFxSGMLStackElemDesc() : pElemName(NULL), ElemNameSize(0), pElemDesc(NULL)
    {
    }
    GFxSGMLStackElemDesc(const Char *pname, UPInt sz, const GFxSGMLElementDesc *pelemDesc, UPInt startPos)
        : pElemName(pname), ElemNameSize(sz), pElemDesc(pelemDesc), StartPos(startPos)
    {
    }
};

#endif
