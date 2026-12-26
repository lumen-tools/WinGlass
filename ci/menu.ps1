param([string]$Exe)
Add-Type @"
using System; using System.Runtime.InteropServices; using System.Text;
public static class M {
  [DllImport("user32.dll")] public static extern IntPtr GetMenu(IntPtr h);
  [DllImport("user32.dll")] public static extern IntPtr GetSubMenu(IntPtr m, int p);
  [DllImport("user32.dll")] public static extern uint GetMenuState(IntPtr m, uint id, uint f);
  [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern int GetMenuString(IntPtr m, uint id, StringBuilder s, int n, uint f);
  [DllImport("user32.dll")] public static extern int GetMenuItemCount(IntPtr m);
  [DllImport("user32.dll")] public static extern bool SendMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
}
"@
New-Item -ItemType Directory -Force out | Out-Null
# Recent profiles: two files, one of them does not exist, the other is deleted while WinGlass runs
$recentKey = 'HKCU:\Software\WinGlass\Recent'
New-Item -Path $recentKey -Force | Out-Null
$there = "$PWD\recent-there.sgp"; 'ProfileVersion "1.1"' | Set-Content -Encoding ascii $there
Set-ItemProperty -Path $recentKey -Name '0' -Value "$PWD\recent-missing.sgp"
Set-ItemProperty -Path $recentKey -Name '1' -Value $there
$p = Start-Process $Exe -PassThru
Start-Sleep 10
$h = (Get-Process -Id $p.Id).MainWindowHandle
$prog = [M]::GetSubMenu([M]::GetMenu($h), 0)
for ($i = 0; $i -lt [M]::GetMenuItemCount($prog); $i++) {
  $sb = New-Object System.Text.StringBuilder 100
  [M]::GetMenuString($prog, $i, $sb, 100, 0x400) | Out-Null
  "[menu] $i '$($sb.ToString())' popup=$([M]::GetSubMenu($prog, $i) -ne [IntPtr]::Zero)" | Tee-Object -Append out\result.txt
}
$adv = [M]::GetSubMenu($prog, 12)
foreach ($id in 32909, 32942, 32912) {
  $menu = if ($id -eq 32909) { $adv } else { $prog }
  $s0 = [M]::GetMenuState($menu, $id, 0) -band 8
  [M]::SendMessage($h, 0x111, [IntPtr]$id, [IntPtr]::Zero) | Out-Null
  $s1 = [M]::GetMenuState($menu, $id, 0) -band 8
  [M]::SendMessage($h, 0x111, [IntPtr]$id, [IntPtr]::Zero) | Out-Null
  $s2 = [M]::GetMenuState($menu, $id, 0) -band 8
  "[menu] toggle $id : $s0 -> $s1 -> $s2" | Tee-Object -Append out\result.txt
}
[M]::SendMessage($h, 0x111, [IntPtr]32943, [IntPtr]4650) | Out-Null
Start-Sleep 2
"[menu] title after custom 4.65: $((Get-Process -Id $p.Id).MainWindowTitle)" | Tee-Object -Append out\result.txt
$recent = [M]::GetSubMenu($prog, 16)
$sb = New-Object System.Text.StringBuilder 300
$before = [M]::GetMenuItemCount($recent); [M]::GetMenuString($recent, 0, $sb, 300, 0x400) | Out-Null
Remove-Item $there
[M]::SendMessage($h, 0x117, $recent, [IntPtr]::Zero) | Out-Null   # the submenu opens
$after = [M]::GetMenuItemCount($recent)
$ok = $before -eq 1 -and $sb.ToString() -eq $there -and $after -eq 0
"[menu] recent profiles: $before shown ('$($sb.ToString())'), $after after deleting it -> $(if ($ok) { 'OK' } else { 'FAIL' })" | Tee-Object -Append out\result.txt
Remove-Item $recentKey -Recurse -ErrorAction SilentlyContinue
# Bilinear Filter is greyed out at Pixel Size 1 (its check mark stays) and available above it (WinGlass 1.6.2)
function Get-Grayed([int]$command, [int]$value) {
  [M]::SendMessage($h, 0x111, [IntPtr]$command, [IntPtr]$value) | Out-Null
  [M]::SendMessage($h, 0x117, $prog, [IntPtr]::Zero) | Out-Null   # the Processing menu opens
  ([M]::GetMenuState($prog, 32942, 0) -band 3) -ne 0
}
$check = [M]::GetMenuState($prog, 32942, 0) -band 8
$one = Get-Grayed 1024 0; $kept = ([M]::GetMenuState($prog, 32942, 0) -band 8) -eq $check
$custom = Get-Grayed 32943 4650; $again = Get-Grayed 1024 0; $two = Get-Grayed 1025 0
$ok = $one -and $kept -and -not $custom -and $again -and -not $two
"[menu] Bilinear Filter greyed out at x1: $one, check mark kept: $kept, at x4.65: $custom, at x1 again: $again, at x2: $two -> $(if ($ok) { 'OK' } else { 'FAIL' })" | Tee-Object -Append out\result.txt
Stop-Process -Id $p.Id -Force
Start-Sleep 2
