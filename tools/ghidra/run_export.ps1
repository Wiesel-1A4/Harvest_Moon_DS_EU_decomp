# Build a Ghidra project from the dsd config and export pseudo-C for every function
# to build/ghidra_c/<address>.c (used by tools/ghidra_c.py).
# usage (repo root): powershell -ExecutionPolicy Bypass -File tools\ghidra\run_export.ps1
$ErrorActionPreference = "Stop"
$root = (Resolve-Path "$PSScriptRoot\..\..").Path
$ext = (Resolve-Path "$root\external").Path
$jdk = Get-ChildItem $ext -Directory -Filter "jdk-21*" | Select-Object -First 1
$ghidra = Get-ChildItem $ext -Directory -Filter "ghidra_11.2.1*" | Select-Object -First 1
$env:JAVA_HOME = $jdk.FullName
$env:PATH = "$($jdk.FullName)\bin;$env:PATH"   # Ghidra's launcher picks the first java on PATH

$proj = Join-Path $root "build\ghidra"
$out = Join-Path $root "build\ghidra_c"
foreach ($d in @($proj, $out)) { if (Test-Path $d) { Remove-Item -LiteralPath $d -Recurse -Force } }
New-Item -ItemType Directory -Force $proj | Out-Null

$log = Join-Path $root "build\ghidra_export.log"
& "$($ghidra.FullName)\support\analyzeHeadless.bat" $proj hmds `
    -import (Join-Path $root "extract\eur\arm9\arm9.bin") `
    -loader BinaryLoader -loader-baseAddr 0x02000000 -processor ARM:LE:32:v5t -cspec default `
    -scriptPath (Join-Path $root "tools\ghidra") `
    -preScript DsdSetup.java (Join-Path $root "config\eur\arm9") (Join-Path $root "extract\eur\arm9") `
    -postScript ExportDecomp.java $out `
    -max-cpu $env:NUMBER_OF_PROCESSORS *> $log
Select-String -Path $log -Pattern "DsdSetup:|ExportDecomp:|ERROR " | ForEach-Object { $_.Line }
