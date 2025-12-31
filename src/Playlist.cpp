#include "Playlist.h"
#include <iostream>
#include <algorithm>
#include <filesystem>

namespace fs = std::filesystem;

Playlist::Playlist() 
    : currentIndex_(0)
    , playMode_(PlayMode::LOOP_ALL)
    , player_(std::make_unique<AudioPlayer>()) {
}

Playlist::~Playlist() {
}

void Playlist::addSong(const std::string& filepath) {
    // Check if file exists
    if (!fs::exists(filepath)) {
        std::cerr << "File does not exist: " << filepath << std::endl;
        return;
    }
    
    songs_.push_back(filepath);
    std::cout << "Added: " << filepath << std::endl;
}

void Playlist::removeSong(size_t index) {
    if (index >= songs_.size()) {
        std::cerr << "Invalid index: " << index << std::endl;
        return;
    }
    
    songs_.erase(songs_.begin() + index);
    
    // Adjust current index if necessary
    if (currentIndex_ >= songs_.size() && !songs_.empty()) {
        currentIndex_ = songs_.size() - 1;
    }
    
    std::cout << "Removed song at index: " << index << std::endl;
}

void Playlist::clear() {
    songs_.clear();
    currentIndex_ = 0;
    player_->stop();
    std::cout << "Playlist cleared." << std::endl;
}

bool Playlist::playByIndex(size_t index) {
    if (index >= songs_.size()) {
        std::cerr << "Invalid index: " << index << std::endl;
        return false;
    }
    
    currentIndex_ = index;
    if (player_->load(songs_[currentIndex_])) {
        return player_->play();
    }
    
    return false;
}

bool Playlist::playNext() {
    if (songs_.empty()) {
        std::cerr << "Playlist is empty." << std::endl;
        return false;
    }
    
    size_t nextIndex = getNextIndex();
    return playByIndex(nextIndex);
}

bool Playlist::playPrevious() {
    if (songs_.empty()) {
        std::cerr << "Playlist is empty." << std::endl;
        return false;
    }
    
    size_t prevIndex = getPreviousIndex();
    return playByIndex(prevIndex);
}

bool Playlist::playCurrentSong() {
    if (songs_.empty()) {
        std::cerr << "Playlist is empty." << std::endl;
        return false;
    }
    
    return playByIndex(currentIndex_);
}

void Playlist::setPlayMode(PlayMode mode) {
    playMode_ = mode;
    
    std::string modeName;
    switch (mode) {
        case PlayMode::SINGLE:
            modeName = "Single";
            break;
        case PlayMode::LOOP_ONE:
            modeName = "Loop One";
            break;
        case PlayMode::LOOP_ALL:
            modeName = "Loop All";
            break;
    }
    
    std::cout << "Play mode set to: " << modeName << std::endl;
}

std::string Playlist::getSongAt(size_t index) const {
    if (index >= songs_.size()) {
        return "";
    }
    return songs_[index];
}

std::string Playlist::getCurrentSong() const {
    if (songs_.empty()) {
        return "";
    }
    return songs_[currentIndex_];
}

void Playlist::displayPlaylist() const {
    if (songs_.empty()) {
        std::cout << "Playlist is empty." << std::endl;
        return;
    }
    
    std::cout << "\n========== Playlist ==========" << std::endl;
    for (size_t i = 0; i < songs_.size(); ++i) {
        std::string marker = (i == currentIndex_) ? " -> " : "    ";
        fs::path p(songs_[i]);
        std::cout << marker << "[" << i << "] " << p.filename().string() << std::endl;
    }
    std::cout << "=============================" << std::endl;
    
    std::string modeName;
    switch (playMode_) {
        case PlayMode::SINGLE:
            modeName = "Single";
            break;
        case PlayMode::LOOP_ONE:
            modeName = "Loop One";
            break;
        case PlayMode::LOOP_ALL:
            modeName = "Loop All";
            break;
    }
    std::cout << "Play Mode: " << modeName << std::endl;
    std::cout << "=============================" << std::endl << std::endl;
}

size_t Playlist::getNextIndex() const {
    if (songs_.empty()) {
        return 0;
    }
    
    switch (playMode_) {
        case PlayMode::SINGLE:
            return currentIndex_;
        
        case PlayMode::LOOP_ONE:
            return currentIndex_;
        
        case PlayMode::LOOP_ALL:
            return (currentIndex_ + 1) % songs_.size();
        
        default:
            return currentIndex_;
    }
}

size_t Playlist::getPreviousIndex() const {
    if (songs_.empty()) {
        return 0;
    }
    
    switch (playMode_) {
        case PlayMode::SINGLE:
        case PlayMode::LOOP_ONE:
            return currentIndex_;
        
        case PlayMode::LOOP_ALL:
            return (currentIndex_ == 0) ? songs_.size() - 1 : currentIndex_ - 1;
        
        default:
            return currentIndex_;
    }
}
