#include "globals.h"

void dimColor(GLubyte r, GLubyte g, GLubyte b)
{
    float f = currentFade;
    if (f < 0.0f)
        f = 0.0f;
    if (f > 1.0f)
        f = 1.0f;
    float factor = 1.0f - (0.5f * f);
    glColor3ub((GLubyte)(r * factor), (GLubyte)(g * factor), (GLubyte)(b * factor));
}

void drawHeadlight(float startX, float startY, float length, float spread, bool pointingRight)
{
    if (currentFade < 0.05f)
        return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_POLYGON);
    glColor4ub(255, 255, 150, (GLubyte)(180 * currentFade));
    glVertex2f(startX, startY);
    glColor4ub(255, 255, 150, 0);
    if (pointingRight)
    {
        glVertex2f(startX + length, startY + spread);
        glVertex2f(startX + length, startY - spread);
    }
    else
    {
        glVertex2f(startX - length, startY + spread);
        glVertex2f(startX - length, startY - spread);
    }
    glEnd();
    glDisable(GL_BLEND);
}

void CircleGlow(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B)
{
    if (currentFade < 0.05f)
        return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_TRIANGLE_FAN);
    glColor4ub(R, G, B, (GLubyte)(180 * currentFade));
    glVertex2f(xl, yl);
    glColor4ub(R, G, B, 0);
    for (int i = 0; i <= 200; i++)
    {
        float angle = 2.0f * 3.1416f * float(i) / 200.0f;
        glVertex2f(xl + r * cos(angle), yl + r * sin(angle));
    }
    glEnd();
    glDisable(GL_BLEND);
}

void renderStationLamp(float x)
{
    glLineWidth(7);
    glBegin(GL_LINES);
    dimColor(54, 11, 0);
    glVertex2f(x, 25);
    glVertex2f(x, 130);
    glVertex2f(x - 5, 25);
    glVertex2f(x + 5, 25);
    glVertex2f(x, 125);
    glVertex2f(x + 15, 125);
    glVertex2f(x + 15, 120);
    glVertex2f(x + 15, 130);
    glEnd();
    CircleGlow(x + 15, 115, 60, 255, 255, 150);
    if (currentFade > 0.05f)
        Circle(x + 15, 115, 8, 255, 255, 150);
    else
        dimCircle(x + 15, 115, 5, 255, 245, 244);
    glBegin(GL_QUADS);
    dimColor(84, 91, 112);
    glVertex2f(x + 10, 120);
    glVertex2f(x + 20, 120);
    glVertex2f(x + 25, 115);
    glVertex2f(x + 5, 115);
    glEnd();
}

void renderStationLampLeft(float x)
{
    glLineWidth(7);
    glBegin(GL_LINES);
    dimColor(54, 11, 0);
    glVertex2f(x, 75);
    glVertex2f(x, 160);
    glVertex2f(x + 5, 75);
    glVertex2f(x - 5, 75);
    glVertex2f(x + 15, 155);
    glVertex2f(x, 155);
    glVertex2f(x + 15, 160);
    glVertex2f(x + 15, 150);
    glEnd();
    CircleGlow(x + 15, 145, 60, 255, 255, 150);
    if (currentFade > 0.05f)
        Circle(x + 15, 145, 8, 255, 255, 150);
    else
        dimCircle(x + 15, 145, 5, 255, 245, 244);
    glBegin(GL_QUADS);
    dimColor(84, 91, 112);
    glVertex2f(x + 20, 150);
    glVertex2f(x + 10, 150);
    glVertex2f(x + 5, 145);
    glVertex2f(x + 25, 145);
    glEnd();
}

void renderCityLamp(float x)
{
    glLineWidth(7.5);
    dimColor(71, 53, 49);
    glBegin(GL_LINES);
    glVertex2f(x, 180);
    glVertex2f(x, 250);
    glEnd();
    CircleGlow(x, 250, 70, 255, 255, 150);
    if (currentFade > 0.05f)
        Circle(x, 250, 10, 255, 255, 150);
    else
        dimCircle(x, 250, 5, 255, 255, 255);
}

void St_Building_2()
{
    glBegin(GL_QUADS);
    dimColor(242, 228, 184);
    glVertex2f(98, 160);
    glVertex2f(98, 110);
    glVertex2f(-98, 110);
    glVertex2f(-98, 160);
    dimColor(130, 75, 1);
    glVertex2f(110, 160);
    glVertex2f(-110, 160);
    glVertex2f(-100, 195);
    glVertex2f(100, 195);
    glEnd();

    dimCircle(0, 220, 13, 240, 240, 240);
    dimCircle(0, 220, 15, 130, 75, 1);
    time_t t = time(0);
    struct tm *now = localtime(&t);
    float sec_angle = now->tm_sec * 6.0f, min_angle = now->tm_min * 6.0f + (now->tm_sec / 10.0f), hour_angle = (now->tm_hour % 12) * 30.0f + (now->tm_min / 2.0f);

    glPushMatrix();
    glTranslatef(0, 220, 0);
    glRotatef(-hour_angle, 0, 0, 1);
    glLineWidth(4);
    dimColor(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(0, 6);
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, 220, 0);
    glRotatef(-min_angle, 0, 0, 1);
    glLineWidth(2);
    dimColor(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(0, 9);
    glEnd();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, 220, 0);
    glRotatef(-sec_angle, 0, 0, 1);
    glLineWidth(1);
    glColor3ub(255, 0, 0);
    glBegin(GL_LINES);
    glVertex2f(0, 0);
    glVertex2f(0, 11);
    glEnd();
    glPopMatrix();

    glBegin(GL_QUADS);
    dimColor(242, 228, 184);
    glVertex2f(-55, 185);
    glVertex2f(-55, 170);
    glVertex2f(55, 170);
    glVertex2f(55, 185);
    glEnd();
    glBegin(GL_QUADS);
    dimColor(130, 75, 1);
    glVertex2f(-20, 110);
    glVertex2f(20, 110);
    glVertex2f(20, 140);
    glVertex2f(-20, 140);
    glEnd();
    dimCircle(0, 140, 20, 130, 75, 1);
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'x':
    case 'X':
        mt = !mt;
        break;
    case 'N':
    case 'n':
        rotation = !rotation;
        break;
    case 'O':
        speed_AC += 0.5;
        if (speed_AC > 10.0f)
            speed_AC = 10.0f;
        break;
    case 'o':
        speed_AC -= 0.5;
        if (speed_AC < 0.0f)
            speed_AC = 0.0f;
        break;
    case 't':
    case 'T':
        moveTrain = !moveTrain;
        break;
    case '8':
        rotateWheel = !rotateWheel;
        break;
    case 'Y':
        speedC1 += 0.5f;
        if (speedC1 > 10.0f)
            speedC1 = 10.0f;
        break;
    case 'y':
        speedC1 -= 0.5f;
        if (speedC1 < 0.0f)
            speedC1 = 0.0f;
        break;
    case '2':
        rotateC1 = !rotateC1;
        break;
    case 'R':
        speedC2 += 0.5f;
        if (speedC2 > 10.0f)
            speedC2 = 10.0f;
        break;
    case 'r':
        speedC2 -= 0.5f;
        if (speedC2 < 0.0f)
            speedC2 = 0.0f;
        break;
    case '1':
        rotateC2 = !rotateC2;
        break;
    case 'B':
        speedC3 += 0.5f;
        if (speedC3 > 10.0f)
            speedC3 = 10.0f;
        break;
    case 'b':
        speedC3 -= 0.5f;
        if (speedC3 < 0.0f)
            speedC3 = 0.0f;
        break;
    case '3':
        rotateC3 = !rotateC3;
        break;
    case 'P':
        speedC4 += 0.5f;
        if (speedC4 > 10.0f)
            speedC4 = 10.0f;
        break;
    case 'p':
        speedC4 -= 0.5f;
        if (speedC4 < 0.0f)
            speedC4 = 0.0f;
        break;
    case '4':
        rotateC4 = !rotateC4;
        break;
    case 'W':
        speedC5 += 0.5f;
        if (speedC5 > 10.0f)
            speedC5 = 10.0f;
        break;
    case 'w':
        speedC5 -= 0.5f;
        if (speedC5 < 0.0f)
            speedC5 = 0.0f;
        break;
    case '5':
        rotateC5 = !rotateC5;
        break;
    case 'C':
        speedC6 += 0.5f;
        if (speedC6 > 10.0f)
            speedC6 = 10.0f;
        break;
    case 'c':
        speedC6 -= 0.5f;
        if (speedC6 < 0.0f)
            speedC6 = 0.0f;
        break;
    case '6':
        rotateC6 = !rotateC6;
        break;
    case 'G':
    case 'g':
        glutDisplayFunc(Scene1);
        break;
    case 'H':
    case 'h':
        glutDisplayFunc(Scene2);
        break;
    case 27:
        exit(0);
        break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN)
    {
        fastForward = true;
    }
    else if (state == GLUT_UP)
    {
        fastForward = false;
    }
}