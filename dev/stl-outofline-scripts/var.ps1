param([string]$src="t1.cpp",[string]$fn='?Add@A@@QAEXH@Z')
$base="/O2 /Oy /GS /EHsc /Gy /GF /MT /GR"
$vars=@("/Ob1","/Ob0","/Ob2","/Ob1 /GL","/Ob2 /GL","/Ob1 /Os","/Ob1 /Ot","/Ob1 /Ox","/Ob1 /Oi-","/Ob1 /O1")
foreach($v in $vars){
  $f="$base $v"; if($v -match "/O1"){$f="/O1 /Oy /GS /EHsc /Gy /GF /MT /GR /Ob1"}
  $n=($v -replace '[ /-]','_')
  $o="v$n.obj"
  ./cc.ps1 $src $f $o | Out-Null
  $a=[IO.Path]::ChangeExtension($o,".asm")
  if(Test-Path $a){
    $txt=Get-Content $a -Raw
    $i=$txt.IndexOf("$fn PROC");
    $seg=$txt.Substring($i); $e=$seg.IndexOf("ENDP"); $seg=$seg.Substring(0,$e)
    $calls=([regex]::Matches($seg,'call\s+(\S+)') | % {$_.Groups[1].Value.Substring(0,[Math]::Min(22,$_.Groups[1].Value.Length))}) -join ' '
    "{0,-14} {1}" -f $v,$calls
  } else {"{0} compile failed" -f $v}
}
