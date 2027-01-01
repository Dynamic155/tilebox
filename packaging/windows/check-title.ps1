# Opens the demo and asks Windows what each part of the title bar does when clicked.
param([string]$Program)
$ErrorActionPreference = 'Stop'
Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class Win {
    [StructLayout(LayoutKind.Sequential)] public struct Rect { public int L, T, R, B; }
    [StructLayout(LayoutKind.Sequential)] public struct Pt { public int X, Y; }
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out Rect r);
    [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref Pt p);
    [DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
    public static int Hit(IntPtr h, int x, int y) {
        Pt p = new Pt { X = x, Y = y };
        ClientToScreen(h, ref p);
        return (int)SendMessage(h, 0x84, IntPtr.Zero, (IntPtr)((p.Y << 16) | (p.X & 0xFFFF)));
    }
}
'@
$app = Start-Process $Program '--demo', '--no-discovery' -PassThru -RedirectStandardError title-errors.txt
try {
    for ($i = 0; $i -lt 40; $i++) { Start-Sleep -Milliseconds 500; $app.Refresh(); if ($app.HasExited) { throw 'BloodBox stopped' }; if ($app.MainWindowHandle -ne 0) { break } }
    Start-Sleep -Seconds 4
    $app.Refresh()
    $h = $app.MainWindowHandle
    if ($h -eq 0) { throw 'BloodBox opened no window' }
    $r = New-Object Win+Rect
    [void][Win]::GetClientRect($h, [ref]$r)
    Write-Host "Window '$($app.MainWindowTitle)', $($r.R) by $($r.B)"
    Write-Host "Lower in the title bar: $([Win]::Hit($h, 60, 42)), in the workspace bar: $([Win]::Hit($h, 60, 60))"
    # 1 is the app itself, 2 drags the window, 8, 9 and 20 are minimize, maximize and close.
    $want = @(
        @('logo', 60, 24, 2), @('session tab', 180, 24, 1), @('new session', 310, 24, 1), @('empty space', 360, 24, 2),
        @('search', ($r.R - 200), 24, 1), @('minimize', ($r.R - 115), 15, 8), @('maximize', ($r.R - 70), 15, 9), @('close', ($r.R - 20), 15, 20),
        @('workspace tab', 260, 72, 1)
    )
    $bad = 0
    foreach ($w in $want) {
        $got = [Win]::Hit($h, $w[1], $w[2])
        $ok = $got -eq $w[3]
        if (!$ok) { $bad++ }
        Write-Host ("{0,-14} at {1},{2}: {3} {4}" -f $w[0], $w[1], $w[2], $got, $(if ($ok) { 'ok' } else { "expected $($w[3])" }))
    }
    if ($bad) { throw "$bad parts of the title bar are wrong" }
} finally {
    if (!$app.HasExited) { $app.Kill(); $app.WaitForExit() }
    Write-Host 'Messages from BloodBox:'
    Get-Content title-errors.txt, title-debug.txt, loop-debug.txt -ErrorAction SilentlyContinue | Write-Host
}
