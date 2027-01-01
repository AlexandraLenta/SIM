#define STB_IMAGE_IMPLEMENTATION   // in ONE .cpp only
#include "stb_image.h"
#include "Image.h"

bool Image::load(const char* path) {
    int w, h, channels;
    unsigned char* data = stbi_load(path, &w, &h, &channels, 4);   // force RGBA
    if (!data) return false;

    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(data);
    return true;
}

void Image::draw(float x, float y, float w, float h) const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING); // no light
    glDisable(GL_DEPTH_TEST); // in front always
    glEnable(GL_TEXTURE_2D); // its a 2D texture
    glEnable(GL_BLEND); // PNG transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // blending based on alpha

    // save matrix
    glMatrixMode(GL_PROJECTION); 
    glPushMatrix(); 
    glLoadIdentity();
    
    // orthographical perspective because its a flat image
    glOrtho(0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT), 0, -1, 1);

    // save matrix
    glMatrixMode(GL_MODELVIEW); 
    glPushMatrix(); 
    glLoadIdentity();

    // bind the texture
    glBindTexture(GL_TEXTURE_2D, tex);
    glColor3f(1.f, 1.f, 1.f); // no tint
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + w, y);
    glTexCoord2f(1, 1); glVertex2f(x + w, y + h);
    glTexCoord2f(0, 1); glVertex2f(x, y + h);
    glEnd();

    // restore
    glPopMatrix();

    glMatrixMode(GL_PROJECTION); 
    
    // restore
    glPopMatrix();
    
    // leave as we found it
    glMatrixMode(GL_MODELVIEW);

    // restore
    glPopAttrib();
}

void Image::release() {
  if (tex) glDeleteTextures(1, &tex); tex = 0;
}

void Image::drawFit() const {
    const float W = static_cast<float>(glutGet(GLUT_WINDOW_WIDTH));
    const float H = static_cast<float>(glutGet(GLUT_WINDOW_HEIGHT));
    const float sx = W / imgW, sy = H / imgH;
    const float s = sx < sy ? sx : sy;
    draw((W - imgW * s) / 2, (H - imgH * s) / 2, imgW * s, imgH * s);
}