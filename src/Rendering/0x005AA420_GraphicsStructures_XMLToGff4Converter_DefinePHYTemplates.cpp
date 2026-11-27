#include "GraphicsStructures/XMLToGff4Converter.h"
#include "Gff4/Template.h"

__forceinline void Add(Gff4::Template& t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

// FUNCTION: 0x005AA420
void GraphicsStructures::XMLToGff4Converter::DefinePHYTemplates(Gff4::FlatFile* flatFile)
{
    {
        Gff4::Template t(0x6a687073);
        t.AddField(0x17ca, 10);
        t.AddField(0x17cb, 8);
        t.AddField(0x17cc, 10);
        t.AddField(0x17cd, 10);
        t.AddField(0x17ce, 10);
        t.AddField(0x17cf, 10);
        t.AddField(0x17d0, 10);
        t.AddField(0x17d1, 10);
        t.AddField(0x17d2, 4);
        t.AddField(0x17d3, 4);
        tmplPhySpherical = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a766572);
        t.AddField(0x17d4, 10);
        t.AddField(0x17d5, 10);
        t.AddField(0x17d6, 8);
        t.AddField(0x17d7, 8);
        t.AddField(0x17d8, 4);
        t.AddField(0x17d9, 10);
        t.AddField(0x17da, 8);
        t.AddField(0x17db, 8);
        t.AddField(0x17dc, 0);
        t.AddField(0x17dd, 4);
        tmplPhyRevolute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a796c70);
        t.AddField(0x17e2, 10);
        t.AddField(0x17e3, 10);
        t.AddField(0x17e4, 8);
        t.AddField(0x17e5, 8);
        t.AddField(0x17e6, 8);
        t.AddField(0x17e7, 8);
        t.AddField(0x17e8, 8);
        t.AddField(0x17e9, 0);
        t.AddField(0x17ea, 4);
        tmplPhyPulley = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a737270);
        tmplPhyPrismaticSpring = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a706970);
        tmplPhyPrismatic = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a647866);
        tmplPhyFixed = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a747364);
        t.AddField(0x17de, 8);
        t.AddField(0x17df, 8);
        t.AddField(0x17e0, 10);
        t.AddField(0x17e1, 4);
        tmplPhyDistance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x206a3664);
        t.AddField(0x17eb, 4);
        t.AddField(0x17ec, 4);
        t.AddField(0x17ed, 4);
        t.AddField(0x17ee, 4);
        t.AddField(0x17ef, 4);
        t.AddField(0x17f0, 4);
        t.AddField(0x17f1, 0xc);
        t.AddField(0x17f2, 0xc);
        t.AddField(0x17f3, 0xc);
        t.AddField(0x17f4, 0xc);
        t.AddField(0x17f5, 0xc);
        t.AddField(0x17f6, 0xd);
        t.AddField(0x17f7, 4);
        t.AddField(0x17f8, 8);
        t.AddField(0x17f9, 8);
        t.AddField(0x17fa, 8);
        t.AddField(0x17fc, 4);
        t.AddField(0x17f8, 8);
        t.AddField(0x17fd, 8);
        t.AddField(0x17fe, 8);
        t.AddField(0x17ff, 4);
        t.AddField(0x1800, 8);
        t.AddField(0x1801, 8);
        t.AddField(0x1802, 8);
        t.AddField(0x1803, 4);
        t.AddField(0x1804, 8);
        t.AddField(0x1805, 8);
        t.AddField(0x1806, 8);
        t.AddField(0x1807, 4);
        t.AddField(0x1808, 8);
        t.AddField(0x1809, 8);
        t.AddField(0x180a, 8);
        t.AddField(0x180b, 4);
        t.AddField(0x180c, 8);
        t.AddField(0x180d, 8);
        t.AddField(0x180e, 8);
        t.AddField(0x180f, 10);
        t.AddField(0x1810, 10);
        t.AddField(0x1811, 10);
        t.AddField(0x1812, 8);
        t.AddField(0x1813, 8);
        t.AddField(0x1814, 8);
        t.AddField(0x1815, 4);
        t.AddField(0x1816, 4);
        tmplPhyJointD6 = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a6c7963);
        tmplPhyCylinder = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20746e6a);
        t.AddField(0x17be, 0xe);
        t.AddField(0x17bf, 4);
        t.AddField(0x17c1, 10);
        t.AddField(0x17c2, 10);
        t.AddField(0x17c3, 10);
        t.AddField(0x17c4, 10);
        t.AddField(0x17c5, 10);
        t.AddField(0x17c6, 10);
        t.AddField(0x17c7, 8);
        t.AddField(0x17c8, 8);
        t.AddField(0x17c9, 0);
        Add(t, 0x17c0, 0x2000ffff);
        tmplPhyJoint = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73787663);
        Add(t, 0x17bd, 0x80000000);
        tmplPhyConvex = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7368736d);
        t.AddField(0x17ba, 4);
        t.AddField(0x17bb, 4);
        t.AddField(0x17bc, 8);
        Add(t, 0x17bd, 0x80000000);
        tmplPhyMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73687073);
        t.AddField(0x17b8, 8);
        tmplPhySphere = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73706163);
        t.AddField(0x17b8, 8);
        t.AddField(0x17b9, 8);
        tmplPhyCapsule = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73786f62);
        t.AddField(0x17b7, 10);
        tmplPhyBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616873);
        t.AddField(0x17aa, 4);
        t.AddField(0x1861, 0xe);
        t.AddField(0x17ab, 0xe);
        t.AddField(0x17ac, 0xd);
        t.AddField(0x17ad, 0xc);
        t.AddField(0x1865, 4);
        t.AddField(0x1860, 8);
        t.AddField(0x17af, 0);
        t.AddField(0x17b0, 0);
        t.AddField(0x17b1, 0);
        t.AddField(0x17b2, 0);
        t.AddField(0x17b3, 0);
        t.AddField(0x17b4, 0);
        t.AddField(0x17b5, 0);
        t.AddField(0x1822, 0);
        t.AddField(0x1823, 0);
        t.AddField(0x17b6, 0);
        t.AddField(0x18a1, 0);
        t.AddField(0x1885, 0);
        t.AddField(0x1897, 0);
        t.AddField(0x1864, 0);
        t.AddField(0x186c, 0);
        Add(t, 0x1b56, 0x2000ffff);
        Add(t, 6999, 0xa000ffff);
        tmplPhyShape = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a626f63);
        t.AddField(0x17a8, 8);
        t.AddField(0x17a9, 4);
        t.AddField(0x1865, 4);
        Add(t, 6999, 0xa000ffff);
        tmplPhyCollisionObject = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e);
        t.AddField(6000, 0xe);
        t.AddField(0x18ba, 0);
        Add(t, 6999, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d);
        t.AddField(6000, 0xe);
        Add(t, 6999, 0xa000ffff);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x686c646d);
        t.AddField(6000, 0xe);
        Add(t, 6999, 0xa000ffff);
        flatFile->SetRootTemplate(&t);
    }
}
