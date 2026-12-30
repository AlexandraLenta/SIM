#include "Button.h"

bool Button::contains(int mx, int my) const {
    const float vx = mx * 512.f / glutGet(GLUT_WINDOW_WIDTH);
    const float vy = 512.f - my * 512.f / glutGet(GLUT_WINDOW_HEIGHT);
    return vx >= x && vx <= x + w && vy >= y && vy <= y + h;
}

void Button::draw() const {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT); // guarda el estado actual
    glDisable(GL_LIGHTING); // sin luz para botones
    glDisable(GL_DEPTH_TEST); // sin depth test, se dibuja encima de todo

    // background
    glMatrixMode(GL_PROJECTION); // se afecta la proyeccion, o sea, como se mapean las coordenadas en 
                                    // la pantalla, no donde estan las cosas en el mundo 3D
    
    glPushMatrix(); // guarda una copia de lo 3D
    glLoadIdentity(); // resetea la matriz

    glOrtho(0, 512, 0, 512, -5, 5); // view ortografico, entre 0 y 512 altura y anchura, depth entre -5 y 5
    
    // guardar y resetear para camara 
    glMatrixMode(GL_MODELVIEW); 
    glPushMatrix(); 
    glLoadIdentity();
    
    // retangulo azul
    glColor3f(0.2f, 0.3f, 0.6f);
    glRecti(x, y, x + w, y + h);

    // restaurar camera transform
    glPopMatrix();

    // restaurar perspectiva 3D
    glMatrixMode(GL_PROJECTION); 
    glPopMatrix();

    // seleccionar model view para el resto del programa
    glMatrixMode(GL_MODELVIEW);

    // label blanco
    glColor3f(1.f, 1.f, 1.f);
    Snippets::drawText(label, x + 20, y + h / 2 - 5);

    // restaurar luz, depth test, y color
    glPopAttrib();
}