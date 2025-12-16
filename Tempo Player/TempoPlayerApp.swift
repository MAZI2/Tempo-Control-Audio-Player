import SwiftUI

@main
struct TempoPlayerApp: App {
    @NSApplicationDelegateAdaptor(AppDelegate.self) var appDelegate
    @StateObject private var audio = AudioViewModel()

    var body: some Scene {
        WindowGroup {
            ContentView(audio: audio)
                .onAppear {
                    appDelegate.audio = audio
                }
        }
    }
}

