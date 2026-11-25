param([string]$src,[string]$flags="/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR",[string]$out="")
$M='C:\toolchains\msvc8'
$env:INCLUDE="$env:XINC;$M\VC\INCLUDE;$M\SDK\Include"
$env:LIB="$M\VC\LIB;$M\SDK\Lib"
$env:PATH="$M\VC\Bin;$M\SDK\Bin;$env:PATH"
if($out -eq ""){$out=[IO.Path]::ChangeExtension($src,".obj")}
$a=[IO.Path]::ChangeExtension($out,".asm")
& "$M\VC\Bin\cl.exe" /nologo /c /FAcs "/Fa$a" "/Fo$out" $flags.Split(' ') $src
