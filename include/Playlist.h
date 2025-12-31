#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <vector>
#include <string>
#include <memory>
#include "AudioPlayer.h"

class Playlist {
public:
    Playlist();
    ~Playlist();

    // 播放列表管理
    void addSong(const std::string& filepath);
    void removeSong(size_t index);
    void clear();
    
    // 播放控制
    bool playByIndex(size_t index);
    bool playNext();
    bool playPrevious();
    bool playCurrentSong();
    
    // 播放模式
    void setPlayMode(PlayMode mode);
    PlayMode getPlayMode() const { return playMode_; }
    
    // 查询接口
    size_t getCurrentIndex() const { return currentIndex_; }
    size_t getSize() const { return songs_.size(); }
    std::string getSongAt(size_t index) const;
    std::string getCurrentSong() const;
    
    // 获取播放器实例
    AudioPlayer* getPlayer() { return player_.get(); }
    
    // 显示播放列表
    void displayPlaylist() const;

private:
    std::vector<std::string> songs_;
    size_t currentIndex_;
    PlayMode playMode_;
    std::unique_ptr<AudioPlayer> player_;
    
    // 辅助函数
    size_t getNextIndex() const;
    size_t getPreviousIndex() const;
};

#endif // PLAYLIST_H
