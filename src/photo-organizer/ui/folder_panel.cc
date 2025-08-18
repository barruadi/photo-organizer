#include "app/pch.h"
#include "ui/folder_panel.hh"

namespace nui
{
    void FolderPanel::render(nui::PhotoView* mPhotoView)
    {
        ImGui::Begin("Folder Panel");

        // Choose folder source
        if (ImGui::Button("Choose Source"))
        {
            mSrcDialog.Open();
        }
        
        // Choose folder destinations
        if (ImGui::Button("Add destination"))
        {
            mDstDialog.Open();
        }

        for (int i = 0; i < mFolderDestination.size(); i++) 
        {
            ImGui::PushID(i);
            ImGui::Text("[%d] %s", i + 1, mFolderDestination[i].string().c_str());
            ImGui::PopID();
        }

        // buttons
        int row = 0;
        for (int i = 0; i < mFolderDestination.size(); i++)
        {
            ImGui::PushID(100 + i);
            if (row % 3 != 0) ImGui::SameLine();

            if (ImGui::Button(mFolderDestination[i].filename().string().c_str(), ImVec2(0, 32)))
            {
                std::string err;
                auto src = mFiles[mCurrentIndex].path;
                std::cout << mFolderDestination[i] << src << std::endl;

                if (move_file(src, mFolderDestination[i], &err))
                {
                    scan();
                }
                else
                {
                    ImGui::OpenPopup("Move error");
                }
            }
            ImGui::PopID();
            row++;
        }
        
        // File Browser
        mSrcDialog.Display();
        if (mSrcDialog.HasSelected())
        {
            auto folderpath  = mSrcDialog.GetSelected().string();
            set_source(folderpath);
            
            // std::cout << "Selected: " << folderpath << std::endl;
            scan();
            std::cout << "Selected: " << mFiles[mCurrentIndex].path << std::endl;
            mPhotoLoadCallBack(mFiles[mCurrentIndex].path);
            
            mSrcDialog.ClearSelected();
        }

        mDstDialog.Display();
        if (mDstDialog.HasSelected())
        {
            mFolderDestination.push_back(mDstDialog.GetSelected().string());
            mDstDialog.ClearSelected();
        }


        ImGui::End();
    }

    void FolderPanel::scan()
    {
        mFiles.clear();
        if (mFolderSource.empty()) return;

        auto addEntry = [&](const std::filesystem::directory_entry& de)
        {
            if (de.is_regular_file())
            {
                folderItem it;
                it.path = de.path();
                std::error_code ec{};
                it.file_size = std::filesystem::file_size(de.path(), ec);
                if (!ec)
                {
                    auto ft = std::filesystem::last_write_time(de.path(), ec);
                    if (!ec)
                    {
                        if (auto t = to_time_t(ft)) it.last_write = *t;
                    }
                }
                mFiles.push_back(std::move(it));
            }
        };

        for (auto& de : std::filesystem::directory_iterator(mFolderSource))
        {
            if (de.is_directory()) continue;
            addEntry(de);
        }

        std::sort(mFiles.begin(), mFiles.end(),
            [](const folderItem& a, const folderItem& b)
            {
                return a.path.filename() < b.path.filename();
            });

        mCurrentIndex = mFiles.empty() ? -1 : std::min(mCurrentIndex, (int)mFiles.size() - 1);
        if (mCurrentIndex < 0 && !mFiles.empty())
        {
            mCurrentIndex = 0;
        }
    }

    bool FolderPanel::move_file(std::filesystem::path& from, std::filesystem::path& to, std::string* err)
    {
        try
        {
            std::error_code ec;
            std::filesystem::path target = to / from.filename();
            std::filesystem::copy_file(from, target, ec);
            if (ec) return false;
            std::filesystem::remove(from, ec);
            if (ec) return false;
            return true;
        }
        catch (const std::exception& ex)
        {
            return false;
        }
    }

    std::optional<std::time_t> FolderPanel::to_time_t(const std::filesystem::file_time_type& ftime)
    {
        auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>
            (ftime - std::filesystem::file_time_type::clock::now() + std::chrono::system_clock::now());
        return std::chrono::system_clock::to_time_t(sctp);
    }
} // namespace nui
