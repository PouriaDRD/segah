$ErrorActionPreference = 'Stop'
$root = Join-Path $PSScriptRoot '..'
$out = Join-Path $root 'build\secure-rc1'
$exe = Join-Path $out 'segah.exe'
$bytes = [IO.File]::ReadAllBytes($exe)
if ($bytes.Length -lt 256 -or [BitConverter]::ToUInt16($bytes,0) -ne 0x5A4D) { throw 'Invalid DOS header' }
$pe = [BitConverter]::ToInt32($bytes,0x3c)
if ($pe -lt 0 -or $pe -gt ($bytes.Length - 100)) { throw 'Invalid PE offset' }
if ([BitConverter]::ToUInt32($bytes,$pe) -ne 0x4550) { throw 'Invalid PE header' }
if ([BitConverter]::ToUInt16($bytes,$pe+4) -ne 0x8664) { throw 'Expected x64' }
$opt = $pe+24
if ([BitConverter]::ToUInt16($bytes,$opt) -ne 0x20b) { throw 'Expected PE32+' }
$flags = [BitConverter]::ToUInt16($bytes,$opt+0x46)
if (($flags -band 0x4160) -ne 0x4160) { throw 'Missing DEP, ASLR, high entropy VA or CFG' }
$hash = (Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash.ToLowerInvariant()
"$hash  segah.exe" | Set-Content -LiteralPath (Join-Path $out 'SHA256SUMS.txt') -Encoding ascii
Write-Host "SHA256: $hash"
