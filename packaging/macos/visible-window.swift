// CGWindowList uses window-server geometry, not screen capture pixels or
// Accessibility permission. A live Dock process alone never passes this test.
import AppKit
import CoreGraphics
import Foundation

guard CommandLine.arguments.count == 2 else {
    fputs("Usage: visible-window PID\n", stderr)
    exit(2)
}
guard let pid = Int32(CommandLine.arguments[1]) else { exit(2) }

for _ in 0..<60 {
    let list = CGWindowListCopyWindowInfo([.optionOnScreenOnly, .excludeDesktopElements], kCGNullWindowID) as? [[String: Any]] ?? []
    for item in list {
        guard (item[kCGWindowOwnerPID as String] as? NSNumber)?.int32Value == pid,
              (item[kCGWindowLayer as String] as? NSNumber)?.intValue == 0,
              let raw = item[kCGWindowBounds as String] as? [String: Any],
              let width = raw["Width"] as? NSNumber,
              let height = raw["Height"] as? NSNumber,
              width.doubleValue >= 500, height.doubleValue >= 350 else { continue }
        print("Visible BloodBox window for PID \(pid): \(width.intValue) × \(height.intValue)")
        exit(0)
    }
    Thread.sleep(forTimeInterval: 0.5)
}
fputs("No visible BloodBox window for PID \(pid) after 30 seconds.\n", stderr)
exit(1)
