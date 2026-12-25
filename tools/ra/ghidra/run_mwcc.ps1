# Import mwccarm.exe (2.0/sp1p5) into a Ghidra project and export pseudo-C of every function to
# build/ra/mwcc_c/<va>.c plus strings.txt / callgraph.txt (used to study the register allocator).
# usage (repo root): powershell -ExecutionPolicy Bypass -File tools\ra\ghidra\run_mwcc.ps1
$ErrorActionPreference = "Stop"
$root = (Resolve-Path "$PSScriptRoot\..\..\..").Path
$main = (& git -C $root rev-parse --path-format=absolute --git-common-dir) | Split-Path -Parent
$ext = (Resolve-Path "$main\external").Path
$jdk = Get-ChildItem $ext -Directory -Filter "jdk-21*" | Select-Object -First 1
$ghidra = Get-ChildItem $ext -Directory -Filter "ghidra_11.2.1*" | Select-Object -First 1
$env:JAVA_HOME = $jdk.FullName
$env:PATH = "$($jdk.FullName)\bin;$env:PATH"

$proj = Join-Path $root "build\ra\ghidra"
$out = Join-Path $root "build\ra\mwcc_c"
foreach ($d in @($proj, $out)) { if (Test-Path $d) { Remove-Item -LiteralPath $d -Recurse -Force } }
New-Item -ItemType Directory -Force $proj | Out-Null
$exe = Join-Path $root "build\ra\mwccarm.exe"
Copy-Item (Join-Path $main "tools\mwccarm\2.0\sp1p5\mwccarm.exe") $exe

$log = Join-Path $root "build\ra\ghidra_export.log"
& "$($ghidra.FullName)\support\analyzeHeadless.bat" $proj mwcc `
    -import $exe `
    -scriptPath (Join-Path $root "tools\ra\ghidra") `
    -postScript ExportMwcc.java $out `
    -max-cpu $env:NUMBER_OF_PROCESSORS *> $log
Select-String -Path $log -Pattern "ExportMwcc:|ERROR " | ForEach-Object { $_.Line }
