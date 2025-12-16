// AudioEngine.cpp
#include "AudioEngine.h"
#include <soundtouch/SoundTouch.h>      // Make sure header is in search path
#include <portaudio.h>
#include <sndfile.h>
#include <thread>
#include <vector>
#include <atomic>
#include <algorithm>
#include <iostream>

using namespace soundtouch;

constexpr int FRAMES_PER_BUFFER = 512;

// ----------------- AudioData -----------------
struct AudioData {
    SoundTouch soundTouch;
    std::vector<float> samples;
    std::atomic<float> tempo{1.0f};
    size_t position = 0;
    int channels = 2;
    std::atomic<bool> playing{false};

    AudioData() = default; // default constructor
};

// ----------------- Audio callback -----------------
static int audioCallback(
    const void*, void* outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo*,
    PaStreamCallbackFlags,
    void* userData
) {
    auto* data = static_cast<AudioData*>(userData);
    float* out = static_cast<float*>(outputBuffer);
    size_t framesNeeded = framesPerBuffer;
    size_t framesReceived = data->soundTouch.receiveSamples(out, framesNeeded);

    while (framesReceived < framesNeeded &&
           data->position < data->samples.size()) {

        data->soundTouch.setTempo(data->tempo.load());

        size_t framesLeft =
            (data->samples.size() - data->position) / data->channels;

        size_t framesToFeed = std::min<size_t>(4096, framesLeft);

        data->soundTouch.putSamples(
            &data->samples[data->position],
            framesToFeed
        );

        data->position += framesToFeed * data->channels;

        framesReceived +=
            data->soundTouch.receiveSamples(
                out + framesReceived * data->channels,
                framesNeeded - framesReceived
            );
    }

    if (framesReceived < framesNeeded) {
        std::fill(
            out + framesReceived * data->channels,
            out + framesNeeded * data->channels,
            0.0f
        );
        return paComplete;
    }

    return paContinue;
}

// ----------------- AudioEngineImpl -----------------
class AudioEngine::AudioEngineImpl {
public:
    AudioData data;
    PaStream* stream = nullptr;

    ~AudioEngineImpl() {
        // Stop and close stream safely
        if (stream) {
            Pa_StopStream(stream);
            Pa_CloseStream(stream);
            stream = nullptr;
        }
        Pa_Terminate();
    }
};

// ----------------- AudioEngine -----------------
AudioEngine::AudioEngine() {
    impl = new AudioEngineImpl();
    Pa_Initialize();
}

AudioEngine::~AudioEngine() {
    delete impl;
}

bool AudioEngine::loadFile(const std::string& path) {
    SF_INFO sfinfo;
    SNDFILE* file = sf_open(path.c_str(), SFM_READ, &sfinfo);
    if (!file) {
        std::cerr << "Failed to open file: " << path
                  << " (libsndfile cannot read MP3?)" << std::endl;
        return false;
    }
    std::cout << "Loaded file successfully: " << path << std::endl;

    impl->data.samples.resize(sfinfo.frames * sfinfo.channels);
    sf_readf_float(file, impl->data.samples.data(), sfinfo.frames);
    sf_close(file);

    impl->data.channels = sfinfo.channels;
    impl->data.soundTouch.setSampleRate(sfinfo.samplerate);
    impl->data.soundTouch.setChannels(sfinfo.channels);
    impl->data.position = 0;
    
    return true;
}

void AudioEngine::play() {
    if (impl->stream) return; // already playing
    impl->data.playing = true;

    Pa_OpenDefaultStream(
        &impl->stream,
        0,                      // no input
        impl->data.channels,    // stereo output
        paFloat32,              // 32-bit float
        44100,                  // sample rate
        FRAMES_PER_BUFFER,
        audioCallback,
        &impl->data
    );

    Pa_StartStream(impl->stream);
}

void AudioEngine::stop() {
    if (!impl->stream) return;
    Pa_StopStream(impl->stream);
    Pa_CloseStream(impl->stream);
    impl->stream = nullptr;
    impl->data.playing = false;
}

void AudioEngine::setTempo(float tempo) {
    impl->data.tempo = tempo;
}

float AudioEngine::progress() const {
    if (impl->data.samples.empty()) return 0.0f;
    return static_cast<float>(impl->data.position) /
           static_cast<float>(impl->data.samples.size());
}

void AudioEngine::seek(float normalized) {
    if (normalized < 0.0f) normalized = 0.0f;
    if (normalized > 1.0f) normalized = 1.0f;
    impl->data.position =
        static_cast<size_t>(normalized * impl->data.samples.size());
}
