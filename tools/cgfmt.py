import sys
import subprocess

sys.path.insert(0, "tools")
import lint

cf = lint.find_clang_format()
for p in sys.argv[1:]:
    subprocess.run([cf, "-i", "--style=file", p], check=True)
print("formatted", len(sys.argv) - 1)
