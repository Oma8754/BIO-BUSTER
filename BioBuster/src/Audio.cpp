#include "Audio.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <mutex>
#include <thread>
#include <vector>

namespace bb {

namespace {
constexpr int SAMPLE_RATE = 22050;
constexpr int BUF_SAMPLES = 512;
constexpr int NUM_BUFS = 3;

enum class WaveType { Square, Saw, Noise, Triangle };

struct Voice {
    bool active = false;
    WaveType wave = WaveType::Square;
    float freqStart = 440.0f;
    float freqEnd = 220.0f;
    float duration = 0.1f;
    float elapsed = 0.0f;
    float phase = 0.0f;
    float volume = 0.25f;
};
} // namespace

struct Audio::Impl {
    HWAVEOUT hWaveOut = nullptr;
    WAVEHDR headers[NUM_BUFS]{};
    int16_t buffers[NUM_BUFS][BUF_SAMPLES]{};
    std::mutex mtx;
    std::vector<Voice> voices;
    std::atomic<bool> running{false};
    std::atomic<bool> muted{false};
    std::thread thread;
    bool initialized = false;

    void fillBuffer(int16_t* out, int count) {
        std::vector<Voice> localVoices;
        {
            std::lock_guard<std::mutex> lock(mtx);
            localVoices = voices;
            // Advance voices in shared state by count samples
            float dtBlock = static_cast<float>(count) / SAMPLE_RATE;
            for (auto& v : voices) {
                v.elapsed += dtBlock;
                if (v.elapsed >= v.duration) {
                    v.active = false;
                }
            }
            voices.erase(
                std::remove_if(voices.begin(), voices.end(), [](const Voice& v) { return !v.active; }),
                voices.end());
        }

        if (muted.load()) {
            std::fill(out, out + count, int16_t(0));
            return;
        }

        const float dt = 1.0f / SAMPLE_RATE;
        for (int i = 0; i < count; ++i) {
            float mix = 0.0f;
            for (auto& v : localVoices) {
                if (!v.active) continue;
                float t = v.elapsed / v.duration;
                if (t >= 1.0f) {
                    v.active = false;
                    continue;
                }
                float freq = v.freqStart + (v.freqEnd - v.freqStart) * t;
                float env = (1.0f - t);
                float sample = 0.0f;
                v.phase += freq * dt;
                if (v.phase >= 1.0f) v.phase -= std::floor(v.phase);

                switch (v.wave) {
                case WaveType::Square:
                    sample = (v.phase < 0.5f) ? 1.0f : -1.0f;
                    break;
                case WaveType::Saw:
                    sample = 2.0f * v.phase - 1.0f;
                    break;
                case WaveType::Triangle:
                    sample = 1.0f - 4.0f * std::fabs(v.phase - 0.5f);
                    break;
                case WaveType::Noise:
                    sample = (static_cast<float>(std::rand()) / RAND_MAX) * 2.0f - 1.0f;
                    break;
                }
                mix += sample * env * v.volume;
                v.elapsed += dt;
            }
            if (mix > 0.85f) mix = 0.85f;
            if (mix < -0.85f) mix = -0.85f;
            out[i] = static_cast<int16_t>(mix * 30000.0f);
        }

        // Write updated phases back for continuity? Simple short SFX work great even with phase continuity:
        // Copy phases back for still-active voices is optional; short <0.3s retro SFX sound crisp regardless,
        // wait: keeping phase continuity avoids clicks on longer sweeps like BossRoar!
        std::lock_guard<std::mutex> lock(mtx);
        for (size_t i = 0; i < voices.size() && i < localVoices.size(); ++i) {
            voices[i].phase = localVoices[i].phase;
        }
    }
};

Audio::Audio() : m_impl(new Impl()) {}

Audio::~Audio() {
    shutdown();
    delete m_impl;
    m_impl = nullptr;
}

bool Audio::init() {
    if (m_impl->initialized) return true;

    WAVEFORMATEX wfx{};
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = SAMPLE_RATE;
    wfx.wBitsPerSample = 16;
    wfx.nBlockAlign = 2;
    wfx.nAvgBytesPerSec = SAMPLE_RATE * 2;

    if (waveOutOpen(&m_impl->hWaveOut, WAVE_MAPPER, &wfx, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        m_impl->hWaveOut = nullptr;
        return false;
    }

    for (int i = 0; i < NUM_BUFS; ++i) {
        m_impl->headers[i].lpData = reinterpret_cast<LPSTR>(m_impl->buffers[i]);
        m_impl->headers[i].dwBufferLength = BUF_SAMPLES * sizeof(int16_t);
        waveOutPrepareHeader(m_impl->hWaveOut, &m_impl->headers[i], sizeof(WAVEHDR));
        m_impl->fillBuffer(m_impl->buffers[i], BUF_SAMPLES);
        waveOutWrite(m_impl->hWaveOut, &m_impl->headers[i], sizeof(WAVEHDR));
    }

    m_impl->running = true;
    m_impl->initialized = true;
    m_impl->thread = std::thread([this]() {
        while (m_impl->running.load()) {
            bool wrote = false;
            for (int i = 0; i < NUM_BUFS; ++i) {
                if (m_impl->headers[i].dwFlags & WHDR_DONE) {
                    m_impl->fillBuffer(m_impl->buffers[i], BUF_SAMPLES);
                    waveOutWrite(m_impl->hWaveOut, &m_impl->headers[i], sizeof(WAVEHDR));
                    wrote = true;
                }
            }
            if (!wrote) Sleep(5);
        }
    });
    return true;
}

void Audio::shutdown() {
    if (!m_impl || !m_impl->initialized) return;
    m_impl->running = false;
    if (m_impl->thread.joinable()) {
        m_impl->thread.join();
    }
    if (m_impl->hWaveOut) {
        waveOutReset(m_impl->hWaveOut);
        for (int i = 0; i < NUM_BUFS; ++i) {
            waveOutUnprepareHeader(m_impl->hWaveOut, &m_impl->headers[i], sizeof(WAVEHDR));
        }
        waveOutClose(m_impl->hWaveOut);
        m_impl->hWaveOut = nullptr;
    }
    m_impl->initialized = false;
}

void Audio::setMuted(bool muted) {
    if (m_impl) m_impl->muted = muted;
}

bool Audio::isMuted() const {
    return m_impl ? m_impl->muted.load() : true;
}

void Audio::play(SoundId id) {
    if (!m_impl || !m_impl->initialized || m_impl->muted.load()) return;
    std::lock_guard<std::mutex> lock(m_impl->mtx);
    if (m_impl->voices.size() > 16) return;

    auto addVoice = [&](WaveType w, float f0, float f1, float dur, float vol) {
        Voice v;
        v.active = true;
        v.wave = w;
        v.freqStart = f0;
        v.freqEnd = f1;
        v.duration = dur;
        v.volume = vol;
        m_impl->voices.push_back(v);
    };

    switch (id) {
    case SoundId::Shoot:
        addVoice(WaveType::Square, 920.0f, 320.0f, 0.09f, 0.18f);
        break;
    case SoundId::ChargeShoot:
        addVoice(WaveType::Saw, 680.0f, 160.0f, 0.22f, 0.28f);
        addVoice(WaveType::Noise, 400.0f, 120.0f, 0.14f, 0.15f);
        break;
    case SoundId::Jump:
        addVoice(WaveType::Square, 240.0f, 620.0f, 0.12f, 0.16f);
        break;
    case SoundId::Land:
        addVoice(WaveType::Triangle, 140.0f, 65.0f, 0.06f, 0.18f);
        break;
    case SoundId::EnemyHit:
        addVoice(WaveType::Noise, 520.0f, 180.0f, 0.07f, 0.20f);
        break;
    case SoundId::PlayerHurt:
        addVoice(WaveType::Saw, 310.0f, 95.0f, 0.24f, 0.26f);
        addVoice(WaveType::Noise, 220.0f, 80.0f, 0.18f, 0.18f);
        break;
    case SoundId::Explosion:
        addVoice(WaveType::Noise, 360.0f, 45.0f, 0.34f, 0.30f);
        addVoice(WaveType::Saw, 130.0f, 38.0f, 0.28f, 0.20f);
        break;
    case SoundId::Pickup:
        addVoice(WaveType::Square, 523.25f, 1046.5f, 0.16f, 0.18f);
        break;
    case SoundId::BossRoar:
        addVoice(WaveType::Saw, 180.0f, 55.0f, 0.55f, 0.32f);
        addVoice(WaveType::Noise, 250.0f, 70.0f, 0.45f, 0.18f);
        break;
    case SoundId::StageClear:
        addVoice(WaveType::Square, 523.25f, 659.25f, 0.20f, 0.20f);
        addVoice(WaveType::Triangle, 783.99f, 1046.5f, 0.45f, 0.22f);
        break;
    }
}

} // namespace bb
