import os
import sys
import tarfile
import zipfile

src, dst = sys.argv[1], sys.argv[2]
os.makedirs(dst, exist_ok=False)
if src.endswith(".zip"):
    z = zipfile.ZipFile(src)
    for n in z.namelist():
        p = os.path.realpath(os.path.join(dst, n))
        assert p.startswith(os.path.realpath(dst)), n
    z.extractall(dst)
else:
    with tarfile.open(src) as t:
        t.extractall(dst, filter="data")
