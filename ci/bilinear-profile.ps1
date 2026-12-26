# Runtime test: Bilinear Filter is stored per profile (WinGlass 1.3.1).
# Loads profiles with and without a "Bilinear" entry and checks the resulting setting
# (WinGlass writes the active state to HKCU\Software\WinGlass "Bilinear Filter").
# Then toggles the filter and saves the default profile, which must contain the new value.
param([string]$Exe)
$ErrorActionPreference = 'Continue'
Add-Type @"
using System; using System.Runtime.InteropServices;
public static class B {
  [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
}
"@
New-Item -ItemType Directory -Force out | Out-Null
$reg = 'HKCU:\Software\WinGlass'
New-Item -Path $reg -Force | Out-Null
$script:failed = 0

function Get-Bilinear { (Get-ItemProperty -Path $reg -Name 'Bilinear Filter' -ErrorAction SilentlyContinue).'Bilinear Filter' }

function Run-Case([string]$name, [string]$px, [string]$bilinearLine, [int]$expected) {
  # start from the opposite state so that a change is visible
  Set-ItemProperty -Path $reg -Name 'Bilinear Filter' -Value (1 - $expected) -Type DWord
  $lines = @('ProfileVersion "1.1"', "PixelSize `"$px`"")
  if ($bilinearLine) { $lines += $bilinearLine }
  $lines += @('ShaderCategory "general"', 'ShaderName "none"', 'CaptureWindow "SGTestPattern"')
  $lines | Set-Content -Encoding ascii bilinear-test.sgp
  $p = Start-Process $Exe -ArgumentList "`"$PWD\bilinear-test.sgp`"" -PassThru
  Start-Sleep 10
  $actual = Get-Bilinear
  $ok = ($actual -eq $expected)
  if (-not $ok) { $script:failed++ }
  "[bilinear] $name : expected $expected, got $actual -> $(if ($ok) { 'OK' } else { 'FAIL' })" | Tee-Object -Append out\result.txt
  return $p
}

# first start, nothing saved yet: the filter is on (WinGlass 1.6.2)
$default = Join-Path $env:LOCALAPPDATA 'WinGlassDefault.sgp'
Remove-Item $default -ErrorAction SilentlyContinue
Remove-ItemProperty -Path $reg -Name 'Bilinear Filter' -ErrorAction SilentlyContinue
Start-Process $Exe
Start-Sleep 10
$h = (Get-Process WinGlass -ErrorAction SilentlyContinue | Select-Object -First 1).MainWindowHandle
[B]::PostMessage($h, 0x111, [IntPtr]32919, [IntPtr]::Zero) | Out-Null   # Processing > Set as Default
Start-Sleep 3
$first = if (Test-Path $default) { Get-Content $default -Raw } else { '' }
$ok = $first -match 'Bilinear "1"'
if (-not $ok) { $script:failed++ }
"[bilinear] first start: on -> $(if ($ok) { 'OK' } else { 'FAIL' })" | Tee-Object -Append out\result.txt
Get-Process WinGlass -ErrorAction SilentlyContinue | Stop-Process -Force
Remove-Item $default -ErrorAction SilentlyContinue
Start-Sleep 2

Start-Process powershell -ArgumentList '-NoProfile','-ExecutionPolicy','Bypass','-File',"$PWD\ci\pattern.ps1"
Start-Sleep 8

$cases = @(
  @('old profile, Pixel Size 2 -> on',  '2',    '',             1),
  @('old profile, Pixel Size 1 -> off', '1',    '',             0),
  @('old profile, Pixel Size 4.65 -> on', '4.65', '',           1),
  @('Bilinear "0" at Pixel Size 2',     '2',    'Bilinear "0"', 0),
  @('Bilinear "1" at Pixel Size 1',     '1',    'Bilinear "1"', 1)
)
foreach ($c in $cases) {
  $p = Run-Case $c[0] $c[1] $c[2] $c[3]
  Get-Process WinGlass -ErrorAction SilentlyContinue | Stop-Process -Force
  Start-Sleep 2
}

# saving: load "Bilinear 0", switch the filter on via the menu, save as default profile
$p = Run-Case 'load before save' '2' 'Bilinear "0"' 0
$h = (Get-Process WinGlass -ErrorAction SilentlyContinue | Select-Object -First 1).MainWindowHandle
[B]::PostMessage($h, 0x111, [IntPtr]32942, [IntPtr]::Zero) | Out-Null   # Processing > Bilinear Filter
Start-Sleep 3
[B]::PostMessage($h, 0x111, [IntPtr]32919, [IntPtr]::Zero) | Out-Null   # Processing > Set as Default
Start-Sleep 3
$default = Join-Path $env:LOCALAPPDATA 'WinGlassDefault.sgp'
$saved = if (Test-Path $default) { Get-Content $default -Raw } else { '' }
$ok = $saved -match 'Bilinear "1"'
if (-not $ok) { $script:failed++ }
"[bilinear] saved profile contains Bilinear `"1`" -> $(if ($ok) { 'OK' } else { 'FAIL' })" | Tee-Object -Append out\result.txt
Get-Process WinGlass -ErrorAction SilentlyContinue | Stop-Process -Force
Get-Process powershell -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowTitle -eq "SGTestPattern" } | Stop-Process -Force
Start-Sleep 2
"[bilinear] failures: $script:failed" | Tee-Object -Append out\result.txt
