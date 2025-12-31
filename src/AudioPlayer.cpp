#define MINIAUDIO_IMPLEMENTATION
#include "AudioPlayer.h"
#include <iostream>
#include <cstring>

AudioPlayer::AudioPlayer() 
    : state_(PlayerState::STOPPED)
    , volume_(1.0f)
    , initialized_(false)
    , soundLoaded_(false) {
    
    // Initialize the audio engine
    ma_result result = ma_engine_init(NULL, &engine_);
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to initialize audio engine." << std::endl;
        initialized_ = false;
        return;
    }
    
    initialized_ = true;
    std::memset(&sound_, 0, sizeof(sound_));
}

AudioPlayer::~AudioPlayer() {
    stop();
    if (soundLoaded_) {
        ma_sound_uninit(&sound_);
    }
    if (initialized_) {
        ma_engine_uninit(&engine_);
    }
}

bool AudioPlayer::load(const std::string& filename) {
    if (!initialized_) {
        std::cerr << "Audio engine not initialized." << std::endl;
        return false;
    }

    // Uninitialize previous sound if loaded
    if (soundLoaded_) {
        ma_sound_uninit(&sound_);
        soundLoaded_ = false;
    }

    // Load the new sound
    ma_result result = ma_sound_init_from_file(&engine_, filename.c_str(), 
                                                MA_SOUND_FLAG_DECODE | MA_SOUND_FLAG_NO_PITCH | MA_SOUND_FLAG_NO_SPATIALIZATION,
                                                NULL, NULL, &sound_);
    
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to load audio file: " << filename << std::endl;
        return false;
    }

    soundLoaded_ = true;
    currentFile_ = filename;
    state_ = PlayerState::STOPPED;
    
    // Set initial volume
    ma_sound_set_volume(&sound_, volume_);
    
    return true;
}

bool AudioPlayer::play() {
    if (!soundLoaded_) {
        std::cerr << "No audio file loaded." << std::endl;
        return false;
    }

    if (state_ == PlayerState::PAUSED) {
        return resume();
    }

    // Start from beginning
    ma_sound_seek_to_pcm_frame(&sound_, 0);
    ma_result result = ma_sound_start(&sound_);
    
    if (result != MA_SUCCESS) {
        std::cerr << "Failed to play audio." << std::endl;
        return false;
    }

    state_ = PlayerState::PLAYING;
    return true;
}

bool AudioPlayer::pause() {
    if (!soundLoaded_ || state_ != PlayerState::PLAYING) {
        return false;
    }

    ma_result result = ma_sound_stop(&sound_);
    if (result != MA_SUCCESS) {
        return false;
    }

    state_ = PlayerState::PAUSED;
    return true;
}

bool AudioPlayer::stop() {
    if (!soundLoaded_) {
        return false;
    }

    ma_sound_stop(&sound_);
    ma_sound_seek_to_pcm_frame(&sound_, 0);
    state_ = PlayerState::STOPPED;
    return true;
}

bool AudioPlayer::resume() {
    if (!soundLoaded_ || state_ != PlayerState::PAUSED) {
        return false;
    }

    ma_result result = ma_sound_start(&sound_);
    if (result != MA_SUCCESS) {
        return false;
    }

    state_ = PlayerState::PLAYING;
    return true;
}

bool AudioPlayer::seek(float seconds) {
    if (!soundLoaded_) {
        return false;
    }

    ma_uint32 sampleRate;
    ma_sound_get_data_format(&sound_, NULL, NULL, &sampleRate, NULL, 0);
    
    ma_uint64 framePosition = static_cast<ma_uint64>(seconds * sampleRate);
    ma_result result = ma_sound_seek_to_pcm_frame(&sound_, framePosition);
    
    return result == MA_SUCCESS;
}

float AudioPlayer::getCurrentTime() const {
    if (!soundLoaded_) {
        return 0.0f;
    }

    ma_uint64 cursor;
    ma_sound_get_cursor_in_pcm_frames(&sound_, &cursor);
    
    ma_uint32 sampleRate;
    ma_sound_get_data_format(&sound_, NULL, NULL, &sampleRate, NULL, 0);
    
    return static_cast<float>(cursor) / sampleRate;
}

float AudioPlayer::getDuration() const {
    if (!soundLoaded_) {
        return 0.0f;
    }

    ma_uint64 length;
    ma_sound_get_length_in_pcm_frames(&sound_, &length);
    
    ma_uint32 sampleRate;
    ma_sound_get_data_format(&sound_, NULL, NULL, &sampleRate, NULL, 0);
    
    return static_cast<float>(length) / sampleRate;
}

void AudioPlayer::setVolume(float volume) {
    volume_ = volume < 0.0f ? 0.0f : (volume > 1.0f ? 1.0f : volume);
    
    if (soundLoaded_) {
        ma_sound_set_volume(&sound_, volume_);
    }
}

float AudioPlayer::getVolume() const {
    return volume_;
}
