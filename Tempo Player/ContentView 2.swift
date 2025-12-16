import SwiftUI
import UniformTypeIdentifiers

struct ContentView: View {
    @StateObject var audio = AudioViewModel()
    @State private var showPicker = false

    var body: some View {
        VStack(spacing: 20) {

            Slider(value: $audio.progress, onEditingChanged: { editing in
                if !editing {
                    audio.seek()
                }
            })

            VStack {
                Text("Tempo: \(audio.tempo, specifier: "%.2f")x")
                Slider(value: $audio.tempo, in: 0.5...2.0)
            }

            HStack {
                Button("Open File") { showPicker = true }
                Button("Play") { audio.play() }
                Button("Stop") { audio.stop() }
            }

            Text(audio.fileName)
        }
        .padding(30)
        .frame(width: 400)
        .fileImporter(
            isPresented: $showPicker,
            allowedContentTypes: [.mp3, .wav, .aiff, UTType(filenameExtension: "m4a")!]
        ) { result in
            switch result {
            case .success(let url):
                audio.openFile(url: url)
            case .failure(let error):
                print("File import failed: \(error)")
            }
        }

    }
}
