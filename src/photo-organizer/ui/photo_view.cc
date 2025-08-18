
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
            std::cout << "Photo! " << std::endl;
            ImGui::Image((void*)(intptr_t)imageTexture, ImVec2(photoWidth, photoHeight));
        }

        ImGui::End();
    }

    GLuint PhotoView::load_texture()
    {
        unsigned char* data;
        if (mPath)
        {
            data = stbi_load(mPath->string().c_str(), &photoWidth, &photoHeight, &photoChannels, 0);
        }

        if (!data) return 0;

        GLuint textureID;
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);
        
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, photoWidth, photoHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        
        stbi_image_free(data);

        return textureID;
    }
} // namespace nui
