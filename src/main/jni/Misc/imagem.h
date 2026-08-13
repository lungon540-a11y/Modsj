#include "imagens/aimboticon.h"
#include "imagens/visualicon.h"
#include "imagens/logsicon.h"
#include "imagens/bombicon.h"
#include "stb_image.h"

struct TextureInfo {
    ImTextureID textureId;
    int x, y, w, h;
};

void DrawImage(int x, int y, int w, int h, ImTextureID Texture) {
    ImGui::GetForegroundDrawList()->AddImage(
        Texture,
        ImVec2(x, y),
        ImVec2(x + w, y + h)
    );
}

TextureInfo createTexture(char* ImagePath) {
    TextureInfo tex{};
    int w, h, n;

    stbi_uc* data = stbi_load(ImagePath, &w, &h, &n, 4);
    if (!data) return tex;

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    for (int i = 0; i < w * h; i++) {
        unsigned char* pixel = &data[i * 4];

        unsigned char r = pixel[0];
        unsigned char g = pixel[1];
        unsigned char b = pixel[2];

        if (r < 10 && g < 10 && b < 10) {
            pixel[3] = 0;
        } else {
            pixel[3] = 255;
        }
    }

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    tex.textureId = (ImTextureID)(intptr_t)texture;
    tex.w = w;
    tex.h = h;

    return tex;
}

TextureInfo CreateTexture(const unsigned char* buf, int len) {
    TextureInfo image{};

    unsigned char* image_data = stbi_load_from_memory(buf, len, &image.w, &image.h, NULL, 4);
    if (!image_data) {
        image.textureId = 0;
        return image;
    }

    GLuint image_texture;
    glGenTextures(1, &image_texture);
    glBindTexture(GL_TEXTURE_2D, image_texture);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif

    for (int i = 0; i < image.w * image.h; i++) {
        unsigned char* pixel = &image_data[i * 4];

        unsigned char r = pixel[0];
        unsigned char g = pixel[1];
        unsigned char b = pixel[2];

        if (r < 10 && g < 10 && b < 10) {
            pixel[3] = 0;
        } else {
            pixel[3] = 255;
        }
    }

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.w, image.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(image_data);

    image.textureId = (ImTextureID)(intptr_t)image_texture;
    return image;
}

TextureInfo aimbot_logo;
TextureInfo visual_logo;
TextureInfo logs_logo;
TextureInfo bomb_logo;

void InitTexture() {
    aimbot_logo = CreateTexture(aimboticon_data, aimboticon_size);
    visual_logo = CreateTexture(visualicon_data, visualicon_size);
    logs_logo = CreateTexture(logsicon_data, logsicon_size);
    bomb_logo = CreateTexture(bombicon_data, bombicon_size);
}
