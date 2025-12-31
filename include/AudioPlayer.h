#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include "miniaudio.h"
#include <string>
#include <memory>
#include <atomic>

enum class PlayMode {
    SINGLE,      // 单曲播放
    LOOP_ONE,    // 单曲循环
    LOOP_ALL     // 列表循环
};

enum class PlayerState {
    STOPPED,
    PLAYING,
    PAUSED
};

class AudioPlayer {
public:
    AudioPlayer();
    ~AudioPlayer();

    // 播放控制
    bool load(const std::string& filename);
    bool play();
    bool pause();
    bool stop();
    bool resume();

    // 进度控制
    bool seek(float seconds);
    float getCurrentTime() const;
    float getDuration() const;

    // 音量控制 (0.0 - 1.0)
    void setVolume(float volume);
    float getVolume() const;

    // 状态查询
    PlayerState getState() const { return state_; }
    bool isPlaying() const { return state_ == PlayerState::PLAYING; }
    bool isPaused() const { return state_ == PlayerState::PAUSED; }
    bool isStopped() const { return state_ == PlayerState::STOPPED; }

    // 获取当前文件名
    std::string getCurrentFile() const { return currentFile_; }

private:
    ma_engine engine_;
    ma_sound sound_;
    
    std::atomic<PlayerState> state_;
    std::string currentFile_;
    float volume_;
    bool initialized_;
    bool soundLoaded_;
};

#endif // AUDIOPLAYER_H
