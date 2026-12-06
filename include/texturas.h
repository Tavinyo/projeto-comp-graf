#pragma once

// gera textura procedural 64x64 com ruido pros materiais do krampus
GLuint makeProceduralTex(unsigned char rBase, unsigned char gBase, unsigned char bBase,
                         unsigned char rVar,  unsigned char gVar,  unsigned char bVar,
                         int seed) {
    const int W = 64, H = 64;
    std::vector<unsigned char> img(W * H * 3);
    unsigned int rng = (unsigned int)seed * 1664525u + 1013904223u;

    auto clampByte = [](int v) -> unsigned char {
        if (v < 0) return 0;
        if (v > 255) return 255;
        return (unsigned char)v;
    };

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            rng = rng * 1664525u + 1013904223u;
            float t = ((int)((rng >> 24) & 0xFF) - 128) / 128.0f;

            int idx = (y * W + x) * 3;
            img[idx + 0] = clampByte((int)rBase + (int)(t * rVar));
            img[idx + 1] = clampByte((int)gBase + (int)(t * gVar));
            img[idx + 2] = clampByte((int)bBase + (int)(t * bVar));
        }
    }

    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, W, H, 0, GL_RGB, GL_UNSIGNED_BYTE, img.data());
    return id;
}

// carrega imagem png/jpg via stb_image e sobe pro opengl
GLuint loadTexture(const char* filename) {
    stbi_set_flip_vertically_on_load(true);

    int width = 0, height = 0, channels = 0;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);
    if (!data) {
        fprintf(stderr, "nao consegui abrir a textura: %s\n", filename);
        return 0;
    }

    GLenum format = GL_RGB;
    if (channels == 4)      format = GL_RGBA;
    else if (channels == 1) format = GL_LUMINANCE;

    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    return texID;
}