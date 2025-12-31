#include "Playlist.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <iomanip>
#include <sstream>

void displayHelp() {
    std::cout << "\n========== Music Player Commands ==========" << std::endl;
    std::cout << "  add <filepath>     - Add a song to playlist" << std::endl;
    std::cout << "  remove <index>     - Remove song at index" << std::endl;
    std::cout << "  list               - Display playlist" << std::endl;
    std::cout << "  play [index]       - Play song at index (or current)" << std::endl;
    std::cout << "  pause              - Pause playback" << std::endl;
    std::cout << "  resume             - Resume playback" << std::endl;
    std::cout << "  stop               - Stop playback" << std::endl;
    std::cout << "  next               - Play next song" << std::endl;
    std::cout << "  prev               - Play previous song" << std::endl;
    std::cout << "  seek <seconds>     - Seek to position (in seconds)" << std::endl;
    std::cout << "  volume <0.0-1.0>   - Set volume (0.0 to 1.0)" << std::endl;
    std::cout << "  mode <0-2>         - Set play mode (0:Single, 1:Loop One, 2:Loop All)" << std::endl;
    std::cout << "  status             - Show current status" << std::endl;
    std::cout << "  clear              - Clear playlist" << std::endl;
    std::cout << "  help               - Show this help" << std::endl;
    std::cout << "  quit               - Exit player" << std::endl;
    std::cout << "===========================================" << std::endl << std::endl;
}

std::string formatTime(float seconds) {
    int minutes = static_cast<int>(seconds) / 60;
    int secs = static_cast<int>(seconds) % 60;
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << minutes << ":" 
       << std::setfill('0') << std::setw(2) << secs;
    return ss.str();
}

void displayStatus(Playlist& playlist) {
    AudioPlayer* player = playlist.getPlayer();
    
    std::cout << "\n========== Status ==========" << std::endl;
    
    if (playlist.getSize() == 0) {
        std::cout << "Playlist is empty." << std::endl;
        std::cout << "============================" << std::endl << std::endl;
        return;
    }
    
    std::cout << "Current: " << playlist.getCurrentSong() << std::endl;
    std::cout << "Index: " << playlist.getCurrentIndex() << " / " << (playlist.getSize() - 1) << std::endl;
    
    std::string stateStr;
    PlayerState state = player->getState();
    switch (state) {
        case PlayerState::PLAYING:
            stateStr = "Playing";
            break;
        case PlayerState::PAUSED:
            stateStr = "Paused";
            break;
        case PlayerState::STOPPED:
            stateStr = "Stopped";
            break;
    }
    
    std::cout << "State: " << stateStr << std::endl;
    std::cout << "Time: " << formatTime(player->getCurrentTime()) 
              << " / " << formatTime(player->getDuration()) << std::endl;
    std::cout << "Volume: " << static_cast<int>(player->getVolume() * 100) << "%" << std::endl;
    
    std::string modeStr;
    switch (playlist.getPlayMode()) {
        case PlayMode::SINGLE:
            modeStr = "Single";
            break;
        case PlayMode::LOOP_ONE:
            modeStr = "Loop One";
            break;
        case PlayMode::LOOP_ALL:
            modeStr = "Loop All";
            break;
    }
    std::cout << "Play Mode: " << modeStr << std::endl;
    std::cout << "============================" << std::endl << std::endl;
}

int main() {
    Playlist playlist;
    
    std::cout << "========================================" << std::endl;
    std::cout << "    Welcome to C++ Music Player!" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Type 'help' for available commands." << std::endl;
    
    displayHelp();
    
    std::string command;
    bool running = true;
    
    while (running) {
        std::cout << "> ";
        std::getline(std::cin, command);
        
        if (command.empty()) {
            continue;
        }
        
        std::istringstream iss(command);
        std::string cmd;
        iss >> cmd;
        
        if (cmd == "add") {
            std::string filepath;
            std::getline(iss >> std::ws, filepath);
            if (!filepath.empty()) {
                playlist.addSong(filepath);
            } else {
                std::cout << "Usage: add <filepath>" << std::endl;
            }
        }
        else if (cmd == "remove") {
            size_t index;
            if (iss >> index) {
                playlist.removeSong(index);
            } else {
                std::cout << "Usage: remove <index>" << std::endl;
            }
        }
        else if (cmd == "list") {
            playlist.displayPlaylist();
        }
        else if (cmd == "play") {
            size_t index;
            if (iss >> index) {
                if (playlist.playByIndex(index)) {
                    std::cout << "Playing song at index " << index << std::endl;
                }
            } else {
                if (playlist.playCurrentSong()) {
                    std::cout << "Playing current song" << std::endl;
                }
            }
        }
        else if (cmd == "pause") {
            if (playlist.getPlayer()->pause()) {
                std::cout << "Paused" << std::endl;
            } else {
                std::cout << "Cannot pause" << std::endl;
            }
        }
        else if (cmd == "resume") {
            if (playlist.getPlayer()->resume()) {
                std::cout << "Resumed" << std::endl;
            } else {
                std::cout << "Cannot resume" << std::endl;
            }
        }
        else if (cmd == "stop") {
            if (playlist.getPlayer()->stop()) {
                std::cout << "Stopped" << std::endl;
            } else {
                std::cout << "Cannot stop" << std::endl;
            }
        }
        else if (cmd == "next") {
            if (playlist.playNext()) {
                std::cout << "Playing next song" << std::endl;
            }
        }
        else if (cmd == "prev") {
            if (playlist.playPrevious()) {
                std::cout << "Playing previous song" << std::endl;
            }
        }
        else if (cmd == "seek") {
            float seconds;
            if (iss >> seconds) {
                if (playlist.getPlayer()->seek(seconds)) {
                    std::cout << "Seeked to " << formatTime(seconds) << std::endl;
                } else {
                    std::cout << "Cannot seek" << std::endl;
                }
            } else {
                std::cout << "Usage: seek <seconds>" << std::endl;
            }
        }
        else if (cmd == "volume") {
            float volume;
            if (iss >> volume) {
                playlist.getPlayer()->setVolume(volume);
                std::cout << "Volume set to " << static_cast<int>(volume * 100) << "%" << std::endl;
            } else {
                std::cout << "Usage: volume <0.0-1.0>" << std::endl;
            }
        }
        else if (cmd == "mode") {
            int mode;
            if (iss >> mode) {
                if (mode >= 0 && mode <= 2) {
                    playlist.setPlayMode(static_cast<PlayMode>(mode));
                } else {
                    std::cout << "Invalid mode. Use 0 (Single), 1 (Loop One), or 2 (Loop All)" << std::endl;
                }
            } else {
                std::cout << "Usage: mode <0-2>" << std::endl;
            }
        }
        else if (cmd == "status") {
            displayStatus(playlist);
        }
        else if (cmd == "clear") {
            playlist.clear();
        }
        else if (cmd == "help") {
            displayHelp();
        }
        else if (cmd == "quit" || cmd == "exit") {
            std::cout << "Goodbye!" << std::endl;
            running = false;
        }
        else {
            std::cout << "Unknown command. Type 'help' for available commands." << std::endl;
        }
    }
    
    return 0;
}
