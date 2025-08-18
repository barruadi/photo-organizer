
#define STB_IMAGE_IMPLEMENTATION
#include "ui/photo_view.hh"

namespace nui
{
    std::string PhotoView::get_filename()
    {
        if (mPath) 
        {
            mFilename = mPath->filename().string();
            return mFilename;
        }
        return "";
    }

    void PhotoView::render()
    {
        ImGui::Begin("PhotoView");

        if (imageTexture)
        {
            ImVec2 availableScreen = ImGui::GetContentRegionAvail();
            float scale = std::min(
                availableScreen.x / static_cast<float>(photoWidth),
                availableScreen.y / static_cast<float>(photoHeight)
            );

            drawWidth = static_cast<float>(photoWidth * scale);
            drawHeight = static_cast<float>(photoHeight * scale);


            ImGui::Image((void*)(intptr_t)imageTexture, ImVec2(drawWidth, drawHeight));
        }

        ImGui::End();
    }

    GLuint PhotoView::load_texture()
    {
        if (!mPath || mPath->empty()) return 0;

        if (imageTexture != 0)
        {
            glDeleteTextures(1, &imageTexture);
            imageTexture = 0;
        }

        stbi_set_flip_vertically_on_load(false);

        unsigned char* data = stbi_load(mPath->string().c_str(), &photoWidth, &photoHeight, &photoChannels, 0);

        if (!data)
        {
            photoWidth = photoHeight = photoChannels = 0;
            return 0;
        }

        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, photoWidth, photoHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        
        glBindTexture(GL_TEXTURE_2D, 0);
        stbi_image_free(data);

        return textureID;
    }
} // namespace nui
