#pragma once

#include <string>
#include <vector>
#include <filesystem>
#include <random>
#include "Common/types.h"

struct Track
{
    std::string track_name = "";
    std::string track_artist = "";
    std::string apic = "";
    std::filesystem::path path_to_track = "";
};

namespace Core{
    class Playlist
    {
        u64 current_track = 0;
        std::mt19937 gen;
        void fitString(std::string& string);

        public:
            std::vector<Track> track_queue;//ПЕРЕДЕЛАТЬ ПОД ПРИВАТНОЕ ПОЛЕ

            Playlist() : gen(std::random_device{}()){};
            void fillQueue(const std::string& entry = "music");
            void printQueue();
            void setCurrentTrack(const int& position);
            void nextTrack(const int& position);
            int setRandomTrack();
            u64 currentIndex();
            std::filesystem::path selectTrack();
            const struct Track* getCurrentTrack();
            bool empty();
    };
}
