import Cocoa
import SwiftUI

class AppDelegate: NSObject, NSApplicationDelegate {
    var audio: AudioViewModel?

    func application(_ application: NSApplication, openFile filename: String) -> Bool {
        guard let audio = audio else { return false }
        let url = URL(fileURLWithPath: filename)

        // Sandbox-safe access
        if url.startAccessingSecurityScopedResource() {
            audio.openFile(url: url)
            url.stopAccessingSecurityScopedResource()
            return true
        }
        print("Cannot access file: \(filename)")
        return false
    }
}

