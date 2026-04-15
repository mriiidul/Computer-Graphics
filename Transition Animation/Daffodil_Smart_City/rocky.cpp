#include "globals.h"

void renderText(float x, float y, const char *text)
{
    glRasterPos2f(x, y);
    for (const char *c = text; *c != '\0'; c++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

void Circle(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B)
{
    glColor3ub(R, G, B);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        float A = 2.0f * 3.1416f * float(i) / 200;
        glVertex2f(r * cos(A) + xl, r * sin(A) + yl);
    }
    glEnd();
}

void dimCircle(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B)
{
    dimColor(R, G, B);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        float A = 2.0f * 3.1416f * float(i) / 200;
        glVertex2f(r * cos(A) + xl, r * sin(A) + yl);
    }
    glEnd();
}

void inIt()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-350.0f, 350.0f, 0.0f, 350.0f);
    glMatrixMode(GL_MODELVIEW);
}