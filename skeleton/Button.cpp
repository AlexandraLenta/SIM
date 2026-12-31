#include "Button.h"

Button::Button(float x, float y, float w, float h, std::string labl, physx::PxVec3 baseColor, physx::PxVec3 hoverColor, physx::PxVec3 textColor)
    : cx(x), cy(y), w(w), h(h), label(labl), _baseColor(baseColor), _hoverColor(hoverColor), _textColor(textColor)
{

}

bool Button::contains(int mx, int my) const {
    const Rect r = rect();
    return mx >= r.x && mx <= r.x + r.w && my >= r.y && my <= r.y + r.h;
}

void Button::draw(bool hover) const {
    const Rect r = rect();

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT); // save attributes
    glDisable(GL_LIGHTING); // no light
    glDisable(GL_DEPTH_TEST); // no depth

    glMatrixMode(GL_PROJECTION); // save projection matrix and change to identity (reset)
    glPushMatrix(); 
    glLoadIdentity();
    

    // orthographical perspective
    glOrtho(0, glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT), 0, -1, 1);
    
    // save model view matrix & reset it
    glMatrixMode(GL_MODELVIEW); 
    glPushMatrix(); 
    glLoadIdentity();

    // diferent colors if hovering or not
    if (hover) 
        glColor3f(_hoverColor.x, _hoverColor.y, _hoverColor.z);
    else       
        glColor3f(_baseColor.x, _baseColor.y, _baseColor.z);
    
    // draw rect
    glRectf(r.x, r.y, r.x + r.w, r.y + r.h);

    // center the label, with letters 40% of the button's height
    const float fontHeight = 100.f;
    const float narrow = 0.7f; // narrow letters because otherwise its too loud

    float textWidth = 0.f;
    for (char c : label) textWidth += glutStrokeWidth(GLUT_STROKE_ROMAN, c);

    float scale = 0.4f * r.h / fontHeight;  // fit the height
    const float maxWidth = 0.8f * r.w;  // leave 10% margin on each side
    if (textWidth * scale * narrow > maxWidth)
        scale = maxWidth / (textWidth * narrow); // shrink if too long

    glColor3f(_textColor.x, _textColor.y, _textColor.z);
    glTranslatef(r.x + (r.w - textWidth * scale * narrow) / 2,
        r.y + r.h / 2 + fontHeight * scale / 2, 0.f);
    glScalef(scale * narrow, -scale, 1.f);

    for (char c : label) glutStrokeCharacter(GLUT_STROKE_ROMAN, c);

    // recover matrixes
    glPopMatrix();
    
    glMatrixMode(GL_PROJECTION); 
    
    glPopMatrix();
    
    glMatrixMode(GL_MODELVIEW);
    
    glPopAttrib();
}