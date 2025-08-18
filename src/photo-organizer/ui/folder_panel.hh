#pragma once

#include "imgui.h"
#include "ui/photo_view.hh"
#include <ImFileBrowser.h>
#include <iostream>

namespace nui
{
    struct folderItem
    {
        /* data cache */
        std::filesystem::path path;
        std::uintmax_t file_size{};
        std::time_t last_write{};
    };
    
    class FolderPanel
    {
        private:
            // dialogs
            ImGui::FileBrowser mSrcDialog;
            ImGui::FileBrowser mDstDialog;

            std::filesystem::path mFolderSource;
            
            std::vector<std::filesystem::path> mFolderDestination;
            std::vector<folderItem> mFiles;

            int mCurrentIndex{-1};

            nui::PhotoView mPhotoView;
            std::function<void(const std::string&)> mPhotoLoadCallBack;

        public:
            FolderPanel():
                mSrcDialog(ImGuiFileBrowserFlags_SelectDirectory),
                mDstDialog(ImGuiFileBrowserFlags_SelectDirectory)
            {
                mSrcDialog.SetTitle("Pick source");
                mDstDialog.SetTitle("Pick destination");
            };

            void render(nui::PhotoView* mPhotoView);

            void scan();

            void set_source(const std::filesystem::path& p)
            {
                mFolderSource = p;
                scan();
            };

            void set_photo_callback(const std::function<void(const std::string&)>& callback)
            {
                mPhotoLoadCallBack = callback;
            }

            static bool move_file(std::filesystem::path& from, std::filesystem::path& to, std::string* err);

            static std::optional<std::time_t> to_time_t(const std::filesystem::file_time_type& ftime);
    };
} // namespace nui
