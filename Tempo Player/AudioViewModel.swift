import Foundation
import Combine

class AudioViewModel: ObservableObject {
    private let bridge = AudioBridge()

    @Published var tempo: Float = 1.0 {
        didSet { bridge.setTempo(tempo) }
    }

    @Published var progress: Float = 0.0
    @Published var fileName: String = "No file loaded"
    @Published var showPicker: Bool = false

    private var timer: Timer?

    init() {
        // Update progress 20x/sec
        timer = Timer.scheduledTimer(withTimeInterval: 0.05, repeats: true) { _ in
            DispatchQueue.main.async {
                self.progress = self.bridge.progress()
            }
        }
    }

    func play() { bridge.play() }
    func stop() { bridge.stop() }

    func openFile(url: URL) {
        fileName = url.lastPathComponent
        var success = false
        if url.startAccessingSecurityScopedResource() {
            success = bridge.loadFile(url.path)
            url.stopAccessingSecurityScopedResource()
        } else {
            print("Failed to access file: \(url)")
        }
        print("Loaded file? \(success)")
        if success { play() }
    }



    func seek() { bridge.seek(progress) }
}
