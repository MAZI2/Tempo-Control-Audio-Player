#pragma once
#include <string>

class AudioEngine {
public:
    AudioEngine();
    ~AudioEngine();

    bool loadFile(const std::string& path);
    void play();
    void stop();
    void setTempo(float tempo);
    float progress() const;
    void seek(float normalized);

private:
    class AudioEngineImpl;  // forward declaration
    AudioEngineImpl* impl;   // pImpl pointer
};
