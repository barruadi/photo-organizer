#pragma once

#include "app/pch.h"

#include "stb_image.h"
#include <filesystem>
#include <string>
#include <optional>
#include <imgui.h>

namespace nui
{
    class PhotoView
    {
        private:
            int photoWidth;
            int photoHeight;
            int photoChannels;

            float drawWidth, drawHeight;

            std::optional<std::filesystem::path> mPath;

            GLuint imageTexture;

            std::string mFilename;

        public:
            PhotoView():
                imageTexture(0)
            {

            };

            void set_file(const std::optional<std::filesystem::path>& p)
            {
                mPath = p;
                imageTexture = load_texture();
            };

            std::string get_filename();

            std::optional<std::filesystem::path>& get_file();

            void render();

            GLuint load_texture();
    };
} // namespace nui
