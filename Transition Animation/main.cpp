#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <cmath>
#include <ctime>

using namespace std;

// Variables from Scene 1
float _move_Cloud = 0.0f;
bool Day = true;
float _move_Train = 0.0f;
float angle = 0.0f;
bool mt = true;
bool rotation = true;
float _move_aircraft = 0.0f;
float speed_AC = 1.0f;

// Variables from Scene 2
float _move_cloud = 0.0f;
float _move_car_1 = 0.0f;
float _move_car_2 = 0.0f;
float _move_car_3 = 0.0f;
float _move_car_4 = 0.0f;
float _move_car_5 = 0.0f;
float _move_car_6 = 0.0f;
float _move_train = 0.0f;

// Pedestrian Animation Variables
float _move_Pedestrian = -350.0f;
float ped_leg_angle = 0.0f;
// Variables for the new Right-to-Left pedestrian
float _move_Pedestrian_RtoL = 400.0f; // Starting from the right
float ped_leg_angle_RtoL = 0.0f;       // Walk cycle leg angle
// Celestial Auto-Orbit & Time Manipulation
float celestial_angle = 0.0f;
bool fastForward = false; // Tracks if the mouse is held down to speed up time

float angle_Train = 0.0f;
float angleC1 = 0.0f;
float angleC2 = 0.0f;
float angleC3 = 0.0f;
float angleC4 = 0.0f;
float angleC5 = 0.0f;
float angleC6 = 0.0f;

bool moveTrain = true;
bool rotateWheel = true;

bool rotateC1 = true;
float speedC1 = 1.0f;
bool rotateC2 = true;
float speedC2 = 1.0f;
bool rotateC3 = true;
float speedC3 = 1.0f;
bool rotateC4 = true;
float speedC4 = 1.0f;
bool rotateC5 = true;
float speedC5 = 1.0f;
bool rotateC6 = true;
float speedC6 = 1.0f;

bool isDay = true;

// --- Smooth Fading Variables ---
float fadeS1 = 0.0f;      // 0 = Day, 1 = Night for Scene 1
float fadeS2 = 0.0f;      // 0 = Day, 1 = Night for Scene 2
float currentFade = 0.0f; // The global fade tracked during drawing

void Scene2();
void callScene2(int x) { glutDisplayFunc(Scene2); }

// --------------------------------------------------------
// Custom Lighting Dimmer
// --------------------------------------------------------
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

// --------------------------------------------------------
// Realistic Headlights
// --------------------------------------------------------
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

void drawSkyGradient()
{
    float f = currentFade;
    if (f < 0.0f)
        f = 0.0f;
    if (f > 1.0f)
        f = 1.0f;

    glBegin(GL_QUADS);
    GLubyte topR = (GLubyte)(30 - (25 * f));
    GLubyte topG = (GLubyte)(144 - (139 * f));
    GLubyte topB = (GLubyte)(255 - (235 * f));
    glColor3ub(topR, topG, topB);
    glVertex2f(-400, 400);
    glVertex2f(400, 400);

    GLubyte botR = (GLubyte)(176 - (136 * f));
    GLubyte botG = (GLubyte)(224 - (194 * f));
    GLubyte botB = (GLubyte)(230 - (170 * f));
    glColor3ub(botR, botG, botB);
    glVertex2f(400, -100);
    glVertex2f(-400, -100);
    glEnd();
}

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
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x + xl, y + yl);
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
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x + xl, y + yl);
    }
    glEnd();
}

// --------------------------------------------------------
// UPDATED: Multiple Pedestrians with unique Colors & Offset
// --------------------------------------------------------
void drawPedestrian(float x, float y, GLubyte r, GLubyte g, GLubyte b, float leg_offset)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    // Head
    dimColor(240, 200, 160);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 20; i++)
    {
        float A = (i * 2 * 3.1416f) / 20;
        glVertex2f(4 * cos(A), 25 + 4 * sin(A));
    }
    glEnd();
    // Body (Shirt Color)
    dimColor(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(-3, 10);
    glVertex2f(3, 10);
    glVertex2f(3, 21);
    glVertex2f(-3, 21);
    glEnd();
    // Legs (Animated with offset so they walk out of sync naturally)
    glLineWidth(3);
    glBegin(GL_LINES);
    dimColor(30, 30, 30);
    glVertex2f(0, 10);
    glVertex2f(5 * sin(ped_leg_angle + leg_offset), 0); // Leg 1
    glVertex2f(0, 10);
    glVertex2f(5 * sin(-(ped_leg_angle + leg_offset)), 0); // Leg 2
    glEnd();
    glPopMatrix();
}

// aircraft
void aircraft(float x, float y, float z)
{
    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    glBegin(GL_POLYGON);
    dimColor(36, 62, 112);
    glVertex2f(-525, 260);
    glVertex2f(-470, 260);
    glVertex2f(-457, 265);
    glVertex2f(-470, 273);
    glVertex2f(-520, 273);
    glEnd();

    glBegin(GL_QUADS);
    dimColor(87, 123, 179);
    glVertex2f(-510, 273);
    glVertex2f(-520, 283);
    glVertex2f(-510, 283);
    glVertex2f(-488, 273);
    glVertex2f(-485, 263);
    glVertex2f(-502, 263);
    glVertex2f(-518, 248);
    glVertex2f(-510, 248);
    glVertex2f(-537, 285);
    glVertex2f(-525, 260);
    glVertex2f(-520, 273);
    glVertex2f(-530, 285);
    glEnd();

    dimCircle(-485, 268, 2.5, 240, 242, 162);
    dimCircle(-492, 268, 2.5, 240, 242, 162);
    dimCircle(-500, 268, 2.5, 240, 242, 162);
    dimCircle(-508, 268, 2.5, 240, 242, 162);
    dimCircle(-515, 268, 2.5, 240, 242, 162);
    glPopMatrix();
}

// Sky Objects (Scene 1)
void cloud1()
{
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    dimCircle(-800, 310, 25, 255, 255, 255);
    dimCircle(-780, 310, 20, 255, 255, 255);
    dimCircle(-820, 310, 20, 255, 255, 255);
    glPopMatrix();
}
void cloud2()
{
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    dimCircle(-600, 310, 25, 255, 255, 255);
    dimCircle(-580, 310, 20, 255, 255, 255);
    dimCircle(-620, 310, 20, 255, 255, 255);
    glPopMatrix();
}
void cloud3()
{
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    dimCircle(-400, 310, 25, 255, 255, 255);
    dimCircle(-380, 310, 20, 255, 255, 255);
    dimCircle(-420, 310, 20, 255, 255, 255);
    glPopMatrix();
}
void cloud4()
{
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    dimCircle(-200, 310, 25, 255, 255, 255);
    dimCircle(-180, 310, 20, 255, 255, 255);
    dimCircle(-220, 310, 20, 255, 255, 255);
    glPopMatrix();
}
void cloud5()
{
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    dimCircle(0, 310, 25, 255, 255, 255);
    dimCircle(20, 310, 20, 255, 255, 255);
    dimCircle(-20, 310, 20, 255, 255, 255);
    glPopMatrix();
}
void cloud6()
{
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    dimCircle(200, 310, 25, 255, 255, 255);
    dimCircle(180, 310, 20, 255, 255, 255);
    dimCircle(220, 310, 20, 255, 255, 255);
    glPopMatrix();
}

// --------------------------------------------------------
// Dynamic Auto-Orbiting Sun & Moon
// --------------------------------------------------------
void Sun()
{
    float sx = -350.0f * cos(celestial_angle);
    float sy = 350.0f * sin(celestial_angle);
    if (sy > -50.0f)
        Circle(sx, sy, 40, 255, 220, 0);
}

void Moon()
{
    float mx = -350.0f * cos(celestial_angle - 3.14159f);
    float my = 350.0f * sin(celestial_angle - 3.14159f);
    if (my > -50.0f)
        Circle(mx, my, 35, 255, 255, 200);
}

void stars()
{
    if (currentFade < 0.1f)
        return;

    float timeVal = glutGet(GLUT_ELAPSED_TIME) * 0.003f;
    GLubyte s1 = (GLubyte)((sin(timeVal) + 1.0) * 127 * currentFade);
    GLubyte s2 = (GLubyte)((sin(timeVal + 2.0) + 1.0) * 127 * currentFade);
    GLubyte s3 = (GLubyte)((sin(timeVal + 4.0) + 1.0) * 127 * currentFade);

    Circle(-200, 280, 3, s1, s1, s1);
    Circle(0, 320, 2, s2, s2, s2);
    Circle(100, 270, 2, s3, s3, s3);
    Circle(-50, 250, 2, s1, s1, s1);
    Circle(-280, 330, 1.5, s2, s2, s2);
    Circle(-150, 335, 1.5, s3, s3, s3);
    Circle(220, 335, 1.5, s1, s1, s1);
    Circle(-340, 345, 1.5, s2, s2, s2);
}

// Sky Objects (Scene 2)
void sun()
{
    float sx = -350.0f * cos(celestial_angle);
    float sy = 350.0f * sin(celestial_angle);
    if (sy > -50.0f)
        Circle(sx, sy, 20, 240, 210, 38);
}

void moon()
{
    float mx = -350.0f * cos(celestial_angle - 3.14159f);
    float my = 350.0f * sin(celestial_angle - 3.14159f);
    if (my > -50.0f)
        Circle(mx, my, 20, 255, 255, 200);
}

void cloud_1()
{
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    dimCircle(-400.0f, 330.0f, 10.0f, 255, 255, 255);
    dimCircle(-410.0f, 330.0f, 8.0f, 255, 255, 255);
    dimCircle(-390.0f, 330.0f, 8.0f, 255, 255, 255);
    glPopMatrix();
}
void cloud_2()
{
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    dimCircle(-150.0f, 330.0f, 10.0f, 255, 255, 255);
    dimCircle(-160.0f, 330.0f, 8.0f, 255, 255, 255);
    dimCircle(-140.0f, 330.0f, 8.0f, 255, 255, 255);
    glPopMatrix();
}
void cloud_3()
{
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    dimCircle(100.0f, 338.0f, 8.0f, 255, 255, 255);
    dimCircle(110.0f, 338.0f, 8.0f, 255, 255, 255);
    dimCircle(90.0f, 338.0f, 10.0f, 255, 255, 255);
    glPopMatrix();
}
void cloud_4()
{
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    dimCircle(350.0f, 335.0f, 8.0f, 255, 255, 255);
    dimCircle(360.0f, 335.0f, 8.0f, 255, 255, 255);
    dimCircle(340.0f, 335.0f, 10.0f, 255, 255, 255);
    glPopMatrix();
}
void cloud_5()
{
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    dimCircle(600.0f, 335.0f, 8.0f, 255, 255, 255);
    dimCircle(610.0f, 335.0f, 8.0f, 255, 255, 255);
    dimCircle(590.0f, 335.0f, 10.0f, 255, 255, 255);
    glPopMatrix();
}

void mountain()
{
    glLineWidth(7.5);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        dimColor(85, 145, 45);
        float A = (i * 2 * 3.1416) / 200;
        glVertex2f((800 * cos(A)) - 200, (800 * sin(A)) - 600);
    }
    glEnd();

    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        dimColor(125, 195, 80);
        float A = (i * 2 * 3.1416) / 200;
        glVertex2f((700 * cos(A)) + 240, (700 * sin(A)) - 530);
    }
    glEnd();
}

void building1()
{
    glBegin(GL_QUADS);
    dimColor(247, 240, 222);
    glVertex2f(-130, 220);
    glVertex2f(-160, 220);
    glVertex2f(-160, 140);
    glVertex2f(-130, 140);
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(110, 181, 163);
    glVertex2f(-135, 215);
    glVertex2f(-155, 215);
    glVertex2f(-135, 205);
    glVertex2f(-155, 205);
    glVertex2f(-135, 195);
    glVertex2f(-155, 195);
    glVertex2f(-135, 185);
    glVertex2f(-155, 185);
    glVertex2f(-135, 175);
    glVertex2f(-155, 175);
    glVertex2f(-135, 165);
    glVertex2f(-155, 165);
    glEnd();
}

void building2()
{
    glBegin(GL_QUADS);
    dimColor(247, 240, 222);
    glVertex2f(-120, 240);
    glVertex2f(-120, 140);
    glVertex2f(-70, 140);
    glVertex2f(-70, 240);
    glEnd();
    glBegin(GL_QUADS);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(110, 181, 163);
    glVertex2f(-105, 235);
    glVertex2f(-115, 235);
    glVertex2f(-115, 225);
    glVertex2f(-105, 225);
    glVertex2f(-85, 235);
    glVertex2f(-75, 235);
    glVertex2f(-75, 225);
    glVertex2f(-85, 225);
    glVertex2f(-105, 220);
    glVertex2f(-115, 220);
    glVertex2f(-115, 210);
    glVertex2f(-105, 210);
    glVertex2f(-85, 220);
    glVertex2f(-85, 210);
    glVertex2f(-75, 210);
    glVertex2f(-75, 220);
    glVertex2f(-115, 200);
    glVertex2f(-105, 200);
    glVertex2f(-105, 190);
    glVertex2f(-115, 190);
    glVertex2f(-85, 200);
    glVertex2f(-85, 190);
    glVertex2f(-75, 190);
    glVertex2f(-75, 200);
    glVertex2f(-115, 185);
    glVertex2f(-105, 185);
    glVertex2f(-105, 175);
    glVertex2f(-115, 175);
    glVertex2f(-85, 185);
    glVertex2f(-85, 175);
    glVertex2f(-75, 175);
    glVertex2f(-75, 185);
    glEnd();
    glBegin(GL_QUADS);
    dimColor(200, 100, 100);
    glVertex2f(-100, 235);
    glVertex2f(-90, 235);
    glVertex2f(-90, 140);
    glVertex2f(-100, 140);
    glEnd();
}

void building3()
{
    glBegin(GL_QUADS);
    dimColor(247, 240, 222);
    glVertex2f(-70, 140);
    glVertex2f(-70, 220);
    glVertex2f(0, 220);
    glVertex2f(0, 140);
    glEnd();
    glLineWidth(15);
    glBegin(GL_LINES);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(110, 181, 163);
    glVertex2f(-55, 200);
    glVertex2f(-55, 215);
    glVertex2f(-35, 215);
    glVertex2f(-35, 200);
    glVertex2f(-15, 215);
    glVertex2f(-15, 200);
    glVertex2f(-55, 190);
    glVertex2f(-55, 175);
    glVertex2f(-35, 190);
    glVertex2f(-35, 175);
    glVertex2f(-15, 190);
    glVertex2f(-15, 175);
    glEnd();
}

void building4()
{
    glBegin(GL_QUADS);
    dimColor(247, 240, 222);
    glVertex2f(60, 240);
    glVertex2f(120, 240);
    glVertex2f(120, 140);
    glVertex2f(60, 140);
    glEnd();
    glLineWidth(15);
    glBegin(GL_LINES);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(110, 181, 163);
    glVertex2f(70, 230);
    glVertex2f(110, 230);
    glVertex2f(70, 210);
    glVertex2f(110, 210);
    glVertex2f(70, 190);
    glVertex2f(110, 190);
    glVertex2f(70, 170);
    glVertex2f(110, 170);
    glEnd();
}

void building5()
{
    glBegin(GL_QUADS);
    dimColor(247, 240, 222);
    glVertex2f(130, 220);
    glVertex2f(180, 220);
    glVertex2f(180, 140);
    glVertex2f(130, 140);
    glEnd();
    glLineWidth(20);
    glBegin(GL_LINES);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(110, 181, 163);
    glVertex2f(140, 205);
    glVertex2f(150, 205);
    glVertex2f(140, 185);
    glVertex2f(150, 185);
    glVertex2f(140, 165);
    glVertex2f(150, 165);
    glVertex2f(170, 205);
    glVertex2f(160, 205);
    glVertex2f(160, 185);
    glVertex2f(170, 185);
    glVertex2f(170, 165);
    glVertex2f(160, 165);
    glEnd();
}

void St_Building_1()
{
    glBegin(GL_QUADS);
    dimColor(242, 228, 184);
    glVertex2f(-55, 200);
    glVertex2f(55, 200);
    glVertex2f(55, 110);
    glVertex2f(-55, 110);
    glEnd();
    glBegin(GL_TRIANGLES);
    dimColor(242, 228, 184);
    glVertex2f(60, 200);
    glVertex2f(-60, 200);
    glVertex2f(0, 245);
    glEnd();
    glLineWidth(10);
    glBegin(GL_LINES);
    dimColor(130, 75, 1);
    glVertex2f(60, 200);
    glVertex2f(-60, 200);
    glEnd();
    glLineWidth(15);
    glBegin(GL_LINES);
    glVertex2f(0, 245);
    glVertex2f(60, 200);
    glVertex2f(0, 245);
    glVertex2f(-60, 200);
    glEnd();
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
    float sec_angle = now->tm_sec * 6.0f;
    float min_angle = now->tm_min * 6.0f + (now->tm_sec / 10.0f);
    float hour_angle = (now->tm_hour % 12) * 30.0f + (now->tm_min / 2.0f);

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

void St_Building_3()
{
    glBegin(GL_QUADS);
    dimColor(242, 228, 184);
    glVertex2f(110, 155);
    glVertex2f(110, 110);
    glVertex2f(190, 110);
    glVertex2f(190, 155);
    dimColor(130, 75, 1);
    glVertex2f(100, 155);
    glVertex2f(110, 185);
    glVertex2f(190, 185);
    glVertex2f(200, 155);
    dimColor(130, 75, 1);
    glVertex2f(138, 140);
    glVertex2f(162, 140);
    glVertex2f(162, 110);
    glVertex2f(138, 110);
    glEnd();
    dimCircle(150, 140, 12, 130, 75, 1);
}

void St_Building_4()
{
    glBegin(GL_QUADS);
    dimColor(242, 228, 184);
    glVertex2f(-205, 110);
    glVertex2f(-205, 155);
    glVertex2f(-120, 155);
    glVertex2f(-120, 110);
    dimColor(130, 75, 1);
    glVertex2f(-215, 155);
    glVertex2f(-110, 155);
    glVertex2f(-125, 185);
    glVertex2f(-200, 185);
    dimColor(130, 75, 1);
    glVertex2f(-175, 140);
    glVertex2f(-175, 110);
    glVertex2f(-150, 110);
    glVertex2f(-150, 140);
    glEnd();
    dimCircle(-162.5, 140, 12, 130, 75, 1);
}

void tree1()
{
    glLineWidth(15);
    glBegin(GL_LINES);
    dimColor(103, 40, 31);
    glVertex2f(-300, 220);
    glVertex2f(-300, 100);
    glEnd();
    dimCircle(-300, 225, 40, 76, 128, 1);
    dimCircle(-320, 200, 35, 88, 144, 19);
    dimCircle(-275, 200, 35, 88, 144, 19);
}

void tree2()
{
    glLineWidth(15);
    glBegin(GL_LINES);
    dimColor(103, 40, 31);
    glVertex2f(320, 220);
    glVertex2f(320, 100);
    glEnd();
    dimCircle(320, 240, 40, 76, 128, 1);
    dimCircle(350, 210, 35, 88, 144, 19);
    dimCircle(300, 210, 35, 88, 144, 19);
}

void Wheel_Structure(float xl2, float yl2, float r1, float L, GLubyte R, GLubyte G, GLubyte B, float WheelAngle)
{
    glPushMatrix();
    glTranslatef(xl2, yl2, 0.0f);
    glRotatef(WheelAngle, 0.0f, 0.0f, 1.0f);
    dimColor(R, G, B);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++)
    {
        float A = (i * 2 * 3.1416f) / 200;
        glVertex2f(r1 * cos(A), r1 * sin(A));
    }
    glEnd();
    glLineWidth(2.5f);
    dimColor(255, 255, 255);
    glBegin(GL_LINES);
    for (int i = 0; i < 6; i++)
    {
        float A = (i * 2 * 3.1416f) / 6;
        glVertex2f(0, 0);
        glVertex2f(r1 * cos(A) * L, r1 * sin(A) * L);
    }
    glEnd();
    glPopMatrix();
}

void Train(float trainX, float trainY, float wheeltAngle)
{
    glPushMatrix();
    glTranslatef(trainX, trainY, 0.0f);

    glBegin(GL_QUADS);
    dimColor(168, 35, 24);
    glVertex2f(420, 155);
    glVertex2f(420, 110);
    glVertex2f(460, 110);
    glVertex2f(460, 155);
    glVertex2f(420, 140);
    glVertex2f(395, 140);
    glVertex2f(395, 110);
    glVertex2f(420, 110);
    glVertex2f(360, 115);
    glVertex2f(360, 135);
    glVertex2f(390, 135);
    glVertex2f(390, 115);

    dimColor(79, 2, 0);
    glVertex2f(420, 130);
    glVertex2f(420, 105);
    glVertex2f(460, 105);
    glVertex2f(460, 130);

    dimColor(51, 24, 23);
    glVertex2f(390, 135);
    glVertex2f(390, 115);
    glVertex2f(395, 110);
    glVertex2f(395, 140);

    dimColor(168, 35, 24);
    glVertex2f(475, 150);
    glVertex2f(610, 150);
    glVertex2f(610, 105);
    glVertex2f(475, 105);
    glVertex2f(620, 150);
    glVertex2f(755, 150);
    glVertex2f(755, 105);
    glVertex2f(620, 105);
    glVertex2f(765, 150);
    glVertex2f(900, 150);
    glVertex2f(900, 105);
    glVertex2f(765, 105);
    glEnd();

    drawHeadlight(360, 125, 250, 60, false);

    glLineWidth(6.0f);
    glBegin(GL_LINES);
    dimColor(51, 24, 23);
    glVertex2f(417, 158);
    glVertex2f(463, 158);
    glVertex2f(360, 115);
    glVertex2f(360, 135);
    glEnd();

    glLineWidth(15);
    glBegin(GL_LINES);
    glVertex2f(375, 135);
    glVertex2f(375, 155);
    glVertex2f(405, 140);
    glVertex2f(405, 167);
    glEnd();

    glLineWidth(20);
    glBegin(GL_LINES);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(84, 175, 227); // Windows

    glVertex2f(433, 130);
    glVertex2f(433, 150);
    glVertex2f(450, 130);
    glVertex2f(450, 150);
    glVertex2f(504, 138);
    glVertex2f(504, 125);
    glVertex2f(520, 138);
    glVertex2f(520, 125);
    glVertex2f(536, 138);
    glVertex2f(536, 125);
    glVertex2f(552, 138);
    glVertex2f(552, 125);
    glVertex2f(568, 138);
    glVertex2f(568, 125);
    glVertex2f(584, 138);
    glVertex2f(584, 125);
    glVertex2f(652, 138);
    glVertex2f(652, 125);
    glVertex2f(668, 138);
    glVertex2f(668, 125);
    glVertex2f(684, 138);
    glVertex2f(684, 125);
    glVertex2f(700, 138);
    glVertex2f(700, 125);
    glVertex2f(716, 138);
    glVertex2f(716, 125);
    glVertex2f(732, 138);
    glVertex2f(732, 125);
    glVertex2f(794, 138);
    glVertex2f(794, 125);
    glVertex2f(810, 138);
    glVertex2f(810, 125);
    glVertex2f(826, 138);
    glVertex2f(826, 125);
    glVertex2f(842, 138);
    glVertex2f(842, 125);
    glVertex2f(858, 138);
    glVertex2f(858, 125);
    glVertex2f(874, 138);
    glVertex2f(874, 125);
    glEnd();

    glLineWidth(15);
    glBegin(GL_LINES);
    dimColor(51, 24, 23);
    glVertex2f(420, 105);
    glVertex2f(900, 105);
    glEnd();

    Wheel_Structure(454, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(425, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(495, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(593, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(546, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(692, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(644, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(740, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(834, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(786, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    Wheel_Structure(884, 105, 10, 0.8, 0, 0, 0, wheeltAngle);
    glPopMatrix();
}

void trainLine()
{
    glBegin(GL_QUADS);
    dimColor(186, 161, 97);
    glVertex2f(-350, 110);
    glVertex2f(-350, 95);
    glVertex2f(350, 95);
    glVertex2f(350, 110);
    glEnd();

    glLineWidth(10);
    glBegin(GL_LINES);
    dimColor(79, 62, 15);
    glVertex2f(-300, 95);
    glVertex2f(350, 95);
    glVertex2f(-350, 110);
    glVertex2f(350, 110);

    for (int i = -320; i <= 340; i += 20)
    {
        glVertex2f(i, 95);
        glVertex2f(i + 20, 110);
    }
    glEnd();
}

void Grass()
{
    dimCircle(-89, 100, 11, 76, 128, 1);
    dimCircle(-108, 102, 14, 88, 144, 19);
    dimCircle(-127, 100, 12, 88, 144, 19);
    dimCircle(-173, 106, 15, 76, 128, 1);
    dimCircle(-155, 100, 18, 88, 144, 19);
    dimCircle(-191, 100, 10, 88, 144, 19);
    dimCircle(57, 104, 16, 76, 128, 1);
    dimCircle(112, 101, 20, 88, 144, 19);
    dimCircle(176, 102, 12, 88, 144, 19);
    dimCircle(141, 100, 15, 76, 128, 1);
    dimCircle(83, 101, 15, 88, 144, 19);
    dimCircle(165, 94, 15, 88, 144, 19);
    dimCircle(36, 101, 11, 76, 128, 1);
    dimCircle(260, 100, 12, 88, 144, 19);
    dimCircle(278, 103, 14, 88, 144, 19);
    dimCircle(294, 98, 10, 76, 128, 1);
    dimCircle(340, 100, 15, 88, 144, 19);
    dimCircle(321, 96, 12, 88, 144, 19);
    dimCircle(-340, 99, 18, 76, 128, 1);
    dimCircle(-315, 97, 12, 88, 144, 19);
    dimCircle(-265, 102, 14, 88, 144, 19);
    dimCircle(-294, 96, 17, 76, 128, 1);
    dimCircle(-250, 16, 17, 76, 128, 1);
}

void ground()
{
    glBegin(GL_QUADS);
    dimColor(164, 191, 50);
    glVertex2f(-350, 0);
    glVertex2f(350, 0);
    dimColor(215, 226, 98);
    glVertex2f(350, 95);
    glVertex2f(-350, 95);
    dimColor(194, 189, 188);
    glVertex2f(-75, 95);
    glVertex2f(75, 95);
    glVertex2f(150, 0);
    glVertex2f(-150, 0);
    glEnd();

    glLineWidth(10);
    glBegin(GL_LINES);
    dimColor(120, 66, 4);
    glVertex2f(-75, 95);
    glVertex2f(-150, 0);
    glVertex2f(75, 95);
    glVertex2f(150, 0);
    glEnd();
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
    {
        Circle(x + 15, 115, 8, 255, 255, 150);
    }
    else
    {
        dimCircle(x + 15, 115, 5, 255, 245, 244);
    }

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
    {
        Circle(x + 15, 145, 8, 255, 255, 150);
    }
    else
    {
        dimCircle(x + 15, 145, 5, 255, 245, 244);
    }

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
    {
        Circle(x, 250, 10, 255, 255, 150);
    }
    else
    {
        dimCircle(x, 250, 5, 255, 255, 255);
    }
}

void Tree1()
{
    glLineWidth(10.5f);
    glBegin(GL_LINES);
    dimColor(117, 68, 55);
    glVertex2f(320, 220);
    glVertex2f(320, 260);
    glEnd();

    dimCircle(320, 290, 22, 30, 150, 70);
    dimCircle(305, 250, 20, 30, 150, 70);
    dimCircle(335, 250, 20, 30, 150, 70);
    dimCircle(310, 270, 22, 39, 171, 82);
    dimCircle(330, 270, 22, 39, 171, 82);
}

void Building_1()
{
    glBegin(GL_QUADS);
    dimColor(97, 106, 120);
    glVertex2f(-320, 200);
    glVertex2f(-320, 280);
    glVertex2f(-260, 280);
    glVertex2f(-260, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(-310, 270);
    glVertex2f(-305, 270);
    glVertex2f(-305, 260);
    glVertex2f(-310, 260);
    glVertex2f(-295, 270);
    glVertex2f(-290, 270);
    glVertex2f(-290, 260);
    glVertex2f(-295, 260);
    glVertex2f(-280, 270);
    glVertex2f(-275, 270);
    glVertex2f(-275, 260);
    glVertex2f(-280, 260);
    glVertex2f(-310, 250);
    glVertex2f(-305, 250);
    glVertex2f(-305, 240);
    glVertex2f(-310, 240);
    glVertex2f(-310, 230);
    glVertex2f(-305, 230);
    glVertex2f(-305, 220);
    glVertex2f(-310, 220);
    glVertex2f(-295, 250);
    glVertex2f(-290, 250);
    glVertex2f(-290, 240);
    glVertex2f(-295, 240);
    glVertex2f(-295, 230);
    glVertex2f(-290, 230);
    glVertex2f(-290, 220);
    glVertex2f(-295, 220);
    glVertex2f(-280, 250);
    glVertex2f(-275, 250);
    glVertex2f(-275, 240);
    glVertex2f(-280, 240);
    glVertex2f(-280, 230);
    glVertex2f(-275, 230);
    glVertex2f(-275, 220);
    glVertex2f(-280, 220);
    glEnd();
}

void Building_2()
{
    glBegin(GL_QUADS);
    dimColor(91, 98, 110);
    glVertex2f(-260, 300);
    glVertex2f(-170, 300);
    glVertex2f(-170, 200);
    glVertex2f(-260, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(-250, 290);
    glVertex2f(-245, 290);
    glVertex2f(-245, 270);
    glVertex2f(-250, 270);
    glVertex2f(-250, 250);
    glVertex2f(-245, 250);
    glVertex2f(-245, 230);
    glVertex2f(-250, 230);
    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);

    glVertex2f(-235, 290);
    glVertex2f(-230, 290);
    glVertex2f(-230, 270);
    glVertex2f(-235, 270);
    glVertex2f(-235, 250);
    glVertex2f(-230, 250);
    glVertex2f(-230, 230);
    glVertex2f(-235, 230);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);

    glVertex2f(-220, 290);
    glVertex2f(-215, 290);
    glVertex2f(-215, 270);
    glVertex2f(-220, 270);
    glVertex2f(-220, 250);
    glVertex2f(-215, 250);
    glVertex2f(-215, 230);
    glVertex2f(-220, 230);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);

    glVertex2f(-200, 290);
    glVertex2f(-185, 290);
    glVertex2f(-185, 230);
    glVertex2f(-200, 230);
    glEnd();
}

void Building_3()
{
    glBegin(GL_QUADS);
    dimColor(97, 106, 120);
    glVertex2f(-160, 200);
    glVertex2f(-160, 280);
    glVertex2f(-100, 280);
    glVertex2f(-100, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(-150, 265);
    glVertex2f(-145, 265);
    glVertex2f(-145, 255);
    glVertex2f(-150, 255);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(-150, 245);
    glVertex2f(-145, 245);
    glVertex2f(-145, 235);
    glVertex2f(-150, 235);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(-150, 225);
    glVertex2f(-145, 225);
    glVertex2f(-145, 215);
    glVertex2f(-150, 215);
    glVertex2f(-115, 265);
    glVertex2f(-110, 265);
    glVertex2f(-110, 255);
    glVertex2f(-115, 255);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(-115, 245);
    glVertex2f(-110, 245);
    glVertex2f(-110, 235);
    glVertex2f(-115, 235);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(-115, 225);
    glVertex2f(-110, 225);
    glVertex2f(-110, 215);
    glVertex2f(-115, 215);
    glEnd();
}

void Building_4()
{
    glBegin(GL_QUADS);
    dimColor(91, 98, 110);
    glVertex2f(-100, 200);
    glVertex2f(-100, 310);
    glVertex2f(-20, 310);
    glVertex2f(-20, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(-92, 290);
    glVertex2f(-86, 290);
    glVertex2f(-86, 282);
    glVertex2f(-92, 282);
    glVertex2f(-92, 256);
    glVertex2f(-86, 256);
    glVertex2f(-86, 248);
    glVertex2f(-92, 248);
    glVertex2f(-92, 226);
    glVertex2f(-86, 226);
    glVertex2f(-86, 218);
    glVertex2f(-92, 218);
    glVertex2f(-36, 290);
    glVertex2f(-30, 290);
    glVertex2f(-30, 282);
    glVertex2f(-36, 282);
    glVertex2f(-36, 256);
    glVertex2f(-30, 256);
    glVertex2f(-30, 248);
    glVertex2f(-36, 248);
    glVertex2f(-36, 226);
    glVertex2f(-30, 226);
    glVertex2f(-30, 218);
    glVertex2f(-36, 218);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(-65, 290);
    glVertex2f(-55, 290);
    glVertex2f(-55, 275);
    glVertex2f(-65, 275);
    glVertex2f(-65, 260);
    glVertex2f(-55, 260);
    glVertex2f(-55, 245);
    glVertex2f(-65, 245);
    glVertex2f(-65, 230);
    glVertex2f(-55, 230);
    glVertex2f(-55, 215);
    glVertex2f(-65, 215);
    glEnd();
}

void Building_5()
{
    glBegin(GL_QUADS);
    dimColor(97, 106, 120);
    glVertex2f(-20, 200);
    glVertex2f(-20, 260);
    glVertex2f(40, 260);
    glVertex2f(40, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(-10, 250);
    glVertex2f(0, 250);
    glVertex2f(0, 240);
    glVertex2f(-10, 240);
    glVertex2f(20, 250);
    glVertex2f(30, 250);
    glVertex2f(30, 240);
    glVertex2f(20, 240);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(-10, 220);
    glVertex2f(0, 220);
    glVertex2f(0, 210);
    glVertex2f(-10, 210);
    glVertex2f(20, 220);
    glVertex2f(30, 220);
    glVertex2f(30, 210);
    glVertex2f(20, 210);
    glEnd();
}

void Building_6()
{
    glBegin(GL_QUADS);
    dimColor(97, 106, 120);
    glVertex2f(40, 200);
    glVertex2f(40, 300);
    glVertex2f(100, 300);
    glVertex2f(100, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(65, 290);
    glVertex2f(75, 290);
    glVertex2f(75, 270);
    glVertex2f(65, 270);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(65, 255);
    glVertex2f(75, 255);
    glVertex2f(75, 235);
    glVertex2f(65, 235);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(65, 220);
    glVertex2f(75, 220);
    glVertex2f(75, 200);
    glVertex2f(65, 200);
    glEnd();
}

void Building_7()
{
    glBegin(GL_QUADS);
    dimColor(91, 98, 110);
    glVertex2f(100, 200);
    glVertex2f(100, 320);
    glVertex2f(180, 320);
    glVertex2f(180, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(110, 310);
    glVertex2f(120, 310);
    glVertex2f(120, 290);
    glVertex2f(110, 290);
    glVertex2f(164, 310);
    glVertex2f(174, 310);
    glVertex2f(174, 290);
    glVertex2f(164, 290);
    glVertex2f(110, 270);
    glVertex2f(120, 270);
    glVertex2f(120, 250);
    glVertex2f(110, 250);
    glVertex2f(164, 270);
    glVertex2f(174, 270);
    glVertex2f(174, 250);
    glVertex2f(164, 250);
    glVertex2f(110, 230);
    glVertex2f(120, 230);
    glVertex2f(120, 210);
    glVertex2f(110, 210);
    glVertex2f(164, 230);
    glVertex2f(174, 230);
    glVertex2f(174, 210);
    glVertex2f(164, 210);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(135, 310);
    glVertex2f(150, 310);
    glVertex2f(150, 280);
    glVertex2f(135, 280);
    glVertex2f(135, 260);
    glVertex2f(150, 260);
    glVertex2f(150, 230);
    glVertex2f(135, 230);
    glEnd();
}

void Building_8()
{
    glBegin(GL_QUADS);
    dimColor(97, 106, 120);
    glVertex2f(180, 200);
    glVertex2f(180, 300);
    glVertex2f(260, 300);
    glVertex2f(260, 200);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(121, 155, 252);
    glVertex2f(190, 280);
    glVertex2f(200, 280);
    glVertex2f(200, 260);
    glVertex2f(190, 260);
    glVertex2f(240, 280);
    glVertex2f(250, 280);
    glVertex2f(250, 260);
    glVertex2f(240, 260);

    if (currentFade > 0.5f)
        glColor3ub(255, 235, 150);
    else
        dimColor(171, 194, 204);
    glVertex2f(190, 240);
    glVertex2f(200, 240);
    glVertex2f(200, 220);
    glVertex2f(190, 220);
    glVertex2f(240, 240);
    glVertex2f(250, 240);
    glVertex2f(250, 220);
    glVertex2f(240, 220);
    glEnd();
}

void car1(float carX, float carY, float wheelAngle)
{
    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(carX, carY, 0.0f);
    dimColor(255, 165, 0);
    glBegin(GL_QUADS);
    glVertex2f(-325, 120);
    glVertex2f(-310, 125);
    glVertex2f(-270, 125);
    glVertex2f(-255, 120);
    glVertex2f(-325, 110);
    glVertex2f(-325, 120);
    glVertex2f(-255, 120);
    glVertex2f(-255, 110);
    dimColor(0, 0, 0);
    glVertex2f(-310, 125);
    glVertex2f(-305, 135);
    glVertex2f(-275, 135);
    glVertex2f(-270, 125);
    glEnd();

    dimColor(255, 165, 0);
    glBegin(GL_LINES);
    glVertex2f(-290, 135);
    glVertex2f(-290, 125);
    glVertex2f(-305, 135);
    glVertex2f(-275, 135);
    glVertex2f(-310, 125);
    glVertex2f(-305, 135);
    glVertex2f(-275, 135);
    glVertex2f(-270, 125);
    glEnd();

    drawHeadlight(-255, 115, 150, 40, true);

    dimColor(0, 0, 0);
    Wheel_Structure(-310, 110, 7, 0.5, 0, 0, 0, wheelAngle);
    Wheel_Structure(-275, 110, 7, 0.5, 0, 0, 0, wheelAngle);
    glPopMatrix();
}

void car2(float car2X, float car2Y, float wheel2Angle)
{
    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(car2X, car2Y, 0.0f);
    dimColor(245, 39, 39);
    glBegin(GL_QUADS);
    glVertex2f(-115, 130);
    glVertex2f(-115, 140);
    glVertex2f(-40, 140);
    glVertex2f(-40, 130);
    glVertex2f(-115, 140);
    glVertex2f(-105, 145);
    glVertex2f(-55, 145);
    glVertex2f(-40, 140);
    dimColor(0, 0, 0);
    glVertex2f(-105, 145);
    glVertex2f(-95, 155);
    glVertex2f(-65, 155);
    glVertex2f(-55, 145);
    glEnd();

    dimColor(245, 39, 39);
    glBegin(GL_LINES);
    glVertex2f(-105, 145);
    glVertex2f(-95, 155);
    glVertex2f(-95, 155);
    glVertex2f(-65, 155);
    glVertex2f(-65, 155);
    glVertex2f(-55, 145);
    glVertex2f(-80, 155);
    glVertex2f(-80, 145);
    glEnd();

    drawHeadlight(-40, 135, 150, 40, true);

    dimColor(0, 0, 0);
    Wheel_Structure(-100, 130, 7, 0.5, 0, 0, 0, wheel2Angle);
    Wheel_Structure(-60, 130, 7, 0.5, 0, 0, 0, wheel2Angle);
    glPopMatrix();
}

void car3(float car3X, float car3Y, float wheel3Angle)
{
    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(car3X, car3Y, 0.0f);
    dimColor(49, 82, 204);
    glBegin(GL_QUADS);
    glVertex2f(-455, 135);
    glVertex2f(-455, 145);
    glVertex2f(-375, 145);
    glVertex2f(-375, 135);
    glVertex2f(-455, 145);
    glVertex2f(-440, 150);
    glVertex2f(-390, 150);
    glVertex2f(-375, 145);
    dimColor(0, 0, 0);
    glVertex2f(-440, 150);
    glVertex2f(-430, 160);
    glVertex2f(-405, 160);
    glVertex2f(-390, 150);
    glEnd();

    dimColor(49, 82, 204);
    glBegin(GL_LINES);
    glVertex2f(-440, 150);
    glVertex2f(-430, 160);
    glVertex2f(-430, 160);
    glVertex2f(-405, 160);
    glVertex2f(-405, 160);
    glVertex2f(-390, 150);
    glVertex2f(-416, 160);
    glVertex2f(-416, 150);
    glEnd();

    drawHeadlight(-375, 140, 150, 40, true);

    dimColor(0, 0, 0);
    Wheel_Structure(-440, 135, 7, 0.5, 0, 0, 0, wheel3Angle);
    Wheel_Structure(-390, 135, 7, 0.5, 0, 0, 0, wheel3Angle);
    glPopMatrix();
}

void car4(float car4X, float car4Y, float wheel4Angle)
{
    glPushMatrix();
    glLineWidth(4.0);
    glTranslatef(car4X, car4Y, 0.0f);
    dimColor(150, 3, 161);
    glBegin(GL_QUADS);
    glVertex2f(145, 40);
    glVertex2f(140, 50);
    glVertex2f(230, 55);
    glVertex2f(230, 40);
    glVertex2f(140, 50);
    glVertex2f(165, 55);
    glVertex2f(210, 55);
    glVertex2f(230, 55);
    dimColor(0, 0, 0);
    glVertex2f(165, 55);
    glVertex2f(175, 65);
    glVertex2f(200, 65);
    glVertex2f(210, 55);
    glEnd();

    dimColor(49, 82, 204);
    glBegin(GL_LINES);
    glVertex2f(165, 55);
    glVertex2f(175, 65);
    glVertex2f(175, 65);
    glVertex2f(200, 65);
    glVertex2f(200, 65);
    glVertex2f(210, 55);
    glEnd();

    drawHeadlight(140, 45, 150, 40, false);

    dimColor(0, 0, 0);
    Wheel_Structure(170, 40, 7, 0.5, 0, 0, 0, wheel4Angle);
    Wheel_Structure(210, 40, 7, 0.5, 0, 0, 0, wheel4Angle);
    glPopMatrix();
}

void car5(float car5X, float car5Y, float wheel5Angle)
{
    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(car5X, car5Y, 0.0f);
    dimColor(211, 227, 227);
    glBegin(GL_QUADS);
    glVertex2f(-170, 12);
    glVertex2f(-170, 60);
    glVertex2f(-50, 60);
    glVertex2f(-50, 12);
    dimColor(0, 0, 0);
    glVertex2f(-140, 10);
    glVertex2f(-140, 40);
    glVertex2f(-130, 40);
    glVertex2f(-130, 10);
    glVertex2f(-170, 25);
    glVertex2f(-170, 40);
    glVertex2f(-140, 40);
    glVertex2f(-140, 25);
    glVertex2f(-170, 25);
    glVertex2f(-160, 40);
    glVertex2f(-140, 40);
    glVertex2f(-140, 25);
    glVertex2f(-127, 25);
    glVertex2f(-127, 40);
    glVertex2f(-55, 40);
    glVertex2f(-55, 25);
    glEnd();

    dimColor(211, 227, 227);
    glBegin(GL_LINES);
    glVertex2f(-127, 40);
    glVertex2f(-127, 25);
    glVertex2f(-110, 40);
    glVertex2f(-110, 25);
    glVertex2f(-90, 40);
    glVertex2f(-90, 25);
    glVertex2f(-72, 40);
    glVertex2f(-72, 25);
    glVertex2f(-55, 40);
    glVertex2f(-55, 25);
    glVertex2f(-170, 40);
    glVertex2f(-170, 25);
    glVertex2f(-140, 40);
    glVertex2f(-140, 25);
    glEnd();

    drawHeadlight(-170, 30, 150, 40, false);

    dimColor(0, 0, 0);
    Wheel_Structure(-155, 11, 9, 0.5, 0, 0, 0, wheel5Angle);
    Wheel_Structure(-92, 12, 9, 0.5, 0, 0, 0, wheel5Angle);
    glPopMatrix();
}

void car6(float car6X, float car6Y, float wheel6Angle)
{
    glPushMatrix();
    glLineWidth(4.0);
    glTranslatef(car6X, car6Y, 0.0f);
    dimColor(18, 15, 79);
    glBegin(GL_QUADS);
    glVertex2f(450, 40);
    glVertex2f(450, 50);
    glVertex2f(570, 50);
    glVertex2f(570, 40);
    glVertex2f(450, 50);
    glVertex2f(467, 55);
    glVertex2f(555, 55);
    glVertex2f(570, 50);
    dimColor(0, 0, 0);
    glVertex2f(467, 55);
    glVertex2f(480, 70);
    glVertex2f(540, 70);
    glVertex2f(555, 55);
    // Police Light
    glColor3ub(22, 68, 219);
    glVertex2f(495, 70);
    glVertex2f(495, 75);
    glVertex2f(510, 75);
    glVertex2f(510, 70);
    glColor3ub(247, 57, 12);
    glVertex2f(510, 70);
    glVertex2f(510, 75);
    glVertex2f(525, 75);
    glVertex2f(525, 70);
    glEnd();

    dimColor(255, 255, 255);
    glBegin(GL_LINES);
    glVertex2f(467, 55);
    glVertex2f(480, 70);
    glVertex2f(480, 70);
    glVertex2f(540, 70);
    glVertex2f(540, 70);
    glVertex2f(555, 55);
    glVertex2f(510, 70);
    glVertex2f(510, 55);
    glVertex2f(467, 55);
    glVertex2f(555, 55);
    glEnd();

    drawHeadlight(450, 45, 150, 40, false);

    dimColor(0, 0, 0);
    Wheel_Structure(480, 40, 9, 0.5, 0, 0, 0, wheel6Angle);
    Wheel_Structure(545, 40, 9, 0.5, 0, 0, 0, wheel6Angle);
    glPopMatrix();
}

void trainS2(float trainX, float trainY, float wheeltAngle)
{
    glPushMatrix();
    glTranslatef(trainX, trainY, 0.0f);
    dimColor(168, 35, 24);
    glBegin(GL_QUADS);
    glVertex2f(352, 175);
    glVertex2f(352, 205);
    glVertex2f(650, 205);
    glVertex2f(650, 175);
    glVertex2f(655, 175);
    glVertex2f(655, 205);
    glVertex2f(880, 205);
    glVertex2f(880, 175);
    dimColor(0, 0, 0);
    glVertex2f(366, 186);
    glVertex2f(366, 192);
    glVertex2f(372, 192);
    glVertex2f(372, 186);
    glVertex2f(376, 186);
    glVertex2f(376, 192);
    glVertex2f(382, 192);
    glVertex2f(382, 186);
    glVertex2f(400, 186);
    glVertex2f(400, 192);
    glVertex2f(406, 192);
    glVertex2f(406, 186);
    glVertex2f(410, 186);
    glVertex2f(410, 192);
    glVertex2f(416, 192);
    glVertex2f(416, 186);
    glVertex2f(420, 186);
    glVertex2f(420, 192);
    glVertex2f(426, 192);
    glVertex2f(426, 186);
    glVertex2f(430, 186);
    glVertex2f(430, 192);
    glVertex2f(436, 192);
    glVertex2f(436, 186);
    glVertex2f(454, 186);
    glVertex2f(454, 192);
    glVertex2f(526, 192);
    glVertex2f(526, 186);
    glVertex2f(545, 186);
    glVertex2f(545, 192);
    glVertex2f(596, 192);
    glVertex2f(596, 186);
    glVertex2f(387, 175);
    glVertex2f(387, 190);
    glVertex2f(396, 190);
    glVertex2f(396, 175);
    glVertex2f(440, 175);
    glVertex2f(440, 190);
    glVertex2f(450, 190);
    glVertex2f(450, 175);
    glVertex2f(530, 175);
    glVertex2f(530, 190);
    glVertex2f(540, 190);
    glVertex2f(540, 175);
    glVertex2f(600, 175);
    glVertex2f(600, 190);
    glVertex2f(610, 190);
    glVertex2f(610, 175);
    glVertex2f(380, 205);
    glVertex2f(380, 210);
    glVertex2f(390, 210);
    glVertex2f(390, 205);
    glVertex2f(460, 205);
    glVertex2f(460, 210);
    glVertex2f(470, 210);
    glVertex2f(470, 205);
    glVertex2f(540, 205);
    glVertex2f(540, 210);
    glVertex2f(550, 210);
    glVertex2f(550, 205);
    glVertex2f(620, 205);
    glVertex2f(620, 210);
    glVertex2f(630, 210);
    glVertex2f(630, 205);
    glVertex2f(665, 186);
    glVertex2f(665, 192);
    glVertex2f(728, 192);
    glVertex2f(728, 186);
    glVertex2f(735, 175);
    glVertex2f(735, 190);
    glVertex2f(745, 190);
    glVertex2f(745, 175);
    glVertex2f(755, 186);
    glVertex2f(755, 192);
    glVertex2f(860, 192);
    glVertex2f(860, 186);
    glEnd();

    drawHeadlight(352, 190, 300, 60, false);

    dimColor(0, 0, 0);
    glLineWidth(6.0f);
    glBegin(GL_LINES);
    glVertex2f(355, 175);
    glVertex2f(880, 175);
    glEnd();

    Wheel_Structure(360, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(375, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(410, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(430, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(460, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(485, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(510, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(560, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(580, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(640, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(680, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(700, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(820, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(840, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(780, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    Wheel_Structure(800, 175, 4, 1.0, 0, 0, 0, wheeltAngle);
    glPopMatrix();
}

void rail_track()
{
    glBegin(GL_LINES);
    dimColor(69, 62, 15);
    for (int x1 = -350; x1 <= 341; x1 += 10)
    {
        glVertex2f(x1, 171);
        glVertex2f(x1 + 5, 179);
    }
    glVertex2f(-350, 180);
    glVertex2f(350, 180);
    glVertex2f(-350, 170);
    glVertex2f(350, 170);
    glEnd();
}
void road()
{
    glBegin(GL_QUADS);
    dimColor(55, 63, 66);
    glVertex2f(-350, 170);
    glVertex2f(-350, 0);
    glVertex2f(350, 0);
    glVertex2f(350, 170);
    glEnd();
}
void lane_marks()
{
    glBegin(GL_QUADS);
    dimColor(255, 255, 255);
    glVertex2f(-317, 85);
    glVertex2f(-267, 85);
    glVertex2f(-270, 82);
    glVertex2f(-320, 82);
    glVertex2f(-181, 85);
    glVertex2f(-133, 85);
    glVertex2f(-136, 82);
    glVertex2f(-184, 82);
    glVertex2f(-53, 85);
    glVertex2f(-4, 85);
    glVertex2f(-8, 82);
    glVertex2f(-56, 82);
    glVertex2f(78, 85);
    glVertex2f(128, 85);
    glVertex2f(124, 82);
    glVertex2f(74, 82);
    glVertex2f(208, 85);
    glVertex2f(258, 85);
    glVertex2f(254, 82);
    glVertex2f(204, 82);
    glEnd();
}
void grass()
{
    glBegin(GL_QUADS);
    dimColor(80, 200, 90);
    glVertex2f(-350, 180);
    glVertex2f(-350, 220);
    glVertex2f(350, 220);
    glVertex2f(350, 180);
    glEnd();
}
void railCross()
{
    glBegin(GL_QUADS);
    dimColor(186, 161, 97);
    glVertex2f(-350, 180);
    glVertex2f(350, 180);
    glVertex2f(350, 170);
    glVertex2f(-350, 170);
    glEnd();
}

// --------------------------------------------------------
// Fade Update Logic
// --------------------------------------------------------
void update_fades(int value)
{
    if (!Day && fadeS1 < 1.0f)
        fadeS1 += 0.02f;
    if (Day && fadeS1 > 0.0f)
        fadeS1 -= 0.02f;

    if (!isDay && fadeS2 < 1.0f)
        fadeS2 += 0.02f;
    if (isDay && fadeS2 > 0.0f)
        fadeS2 -= 0.02f;

    if (fadeS1 > 1.0f)
        fadeS1 = 1.0f;
    if (fadeS1 < 0.0f)
        fadeS1 = 0.0f;
    if (fadeS2 > 1.0f)
        fadeS2 = 1.0f;
    if (fadeS2 < 0.0f)
        fadeS2 = 0.0f;

    glutPostRedisplay();
    glutTimerFunc(30, update_fades, 0);
}

// --------------------------------------------------------
// Object Updates
// --------------------------------------------------------
void update_Clouds(int value)
{
    _move_cloud += 0.5f;
    // CHANGE THIS LINE: Perfect math tile shift instead of a hard reset
    if (_move_cloud >= 250.0f) _move_cloud -= 250.0f; 
    
    glutPostRedisplay();
    glutTimerFunc(20, update_Clouds, 0);
}

void update_car_1(int value)
{
    _move_car_1 += speedC1;
    if (_move_car_1 > 1050.0f)
        _move_car_1 = -350.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_car_1, 0);
}
void update_car_2(int value)
{
    _move_car_2 += speedC2;
    if (_move_car_2 > 1050.0f)
        _move_car_2 = -350.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_car_2, 0);
}
void update_car_3(int value)
{
    _move_car_3 += speedC3;
    if (_move_car_3 > 1050.0f)
        _move_car_3 = -350.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_car_3, 0);
}
void update_car_4(int value)
{
    _move_car_4 -= speedC4;
    if (_move_car_4 < -1050.0f)
        _move_car_4 = 750.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_car_4, 0);
}
void update_car_5(int value)
{
    _move_car_5 -= speedC5;
    if (_move_car_5 < -1050.0f)
        _move_car_5 = 750.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_car_5, 0);
}
void update_car_6(int value)
{
    _move_car_6 -= speedC6;
    if (_move_car_6 < -1050.0f)
        _move_car_6 = 750.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_car_6, 0);
}
void update_train(int value)
{
    if (moveTrain)
    {
        _move_train -= 1.8f;
        if (_move_train < -1250.0f)
            _move_train = 750.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_train, 0);
}

void update_pedestrian(int value)
{
    _move_Pedestrian += 0.8f;
    // CHANGE THIS LINE: Wait until fully off-screen (450) and wrap smoothly (-900)
    if (_move_Pedestrian >= 450.0f) _move_Pedestrian -= 900.0f;
    
    ped_leg_angle += 0.15f;
    glutPostRedisplay();
    glutTimerFunc(20, update_pedestrian, 0);
}

// --------------------------------------------------------
// THE "NEW PHYSICS": Auto-Celestial Orbit & Time Fast-Forward
// --------------------------------------------------------

void update_celestial(int value)
{
    // Slower normal speed, significantly faster when mouse is held
    float speed = fastForward ? 0.025f : 0.0015f;
    celestial_angle += speed;

    if (celestial_angle >= 6.28318f)
        celestial_angle -= 6.28318f;

    // Automatically trigger Night when Sun goes below horizon
    if (celestial_angle < 3.14159f)
    {
        Day = true;
        isDay = true;
    }
    else
    {
        Day = false;
        isDay = false;
    }

    glutPostRedisplay();
    glutTimerFunc(30, update_celestial, 0);
}

void update_angle_c1(int value)
{
    if (rotateC1)
    {
        angleC1 -= (speedC1 / 7.0f) * 57.295f;
        if (angleC1 <= -360.0f)
            angleC1 += 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c1, 0);
}

void update_angle_c2(int value)
{
    if (rotateC2)
    {
        angleC2 -= (speedC2 / 7.0f) * 57.295f;
        if (angleC2 <= -360.0f)
            angleC2 += 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c2, 0);
}

void update_angle_c3(int value)
{
    if (rotateC3)
    {
        angleC3 -= (speedC3 / 7.0f) * 57.295f;
        if (angleC3 <= -360.0f)
            angleC3 += 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c3, 0);
}

void update_angle_c4(int value)
{
    if (rotateC4)
    {
        angleC4 += (speedC4 / 7.0f) * 57.295f;
        if (angleC4 >= 360.0f)
            angleC4 -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c4, 0);
}

void update_angle_c5(int value)
{
    if (rotateC5)
    {
        angleC5 += (speedC5 / 9.0f) * 57.295f;
        if (angleC5 >= 360.0f)
            angleC5 -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c5, 0);
}

void update_angle_c6(int value)
{
    if (rotateC6)
    {
        angleC6 += (speedC6 / 9.0f) * 57.295f;
        if (angleC6 >= 360.0f)
            angleC6 -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c6, 0);
}

void update_angle_train(int value)
{
    if (rotateWheel && moveTrain)
    {
        angle_Train += (1.8f / 10.0f) * 57.295f;
        if (angle_Train >= 360.0f)
            angle_Train -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_train, 0);
}

void update_angle_wheel(int value)
{
    if (rotation && mt)
    {
        angle += (1.8f / 10.0f) * 57.295f;
        if (angle >= 360.0f)
            angle -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_wheel, 0);
}

// Fixed Mouse Event: Hold click down to fast-forward time!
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

//  Displays
void Scene1()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glClear(GL_COLOR_BUFFER_BIT);

    currentFade = fadeS1;

    drawSkyGradient();
    Sun();
    Moon();
    stars();

    cloud1();
    cloud2();
    cloud3();
    cloud4();
    cloud5();
    cloud6();

    mountain();
    trainLine();
    aircraft(_move_aircraft, 0, 0);

    building1();
    building2();
    building3();
    building4();
    building5();
    St_Building_1();
    St_Building_2();
    St_Building_3();
    St_Building_4();

    Train(_move_Train, 0, angle);
    tree1();
    tree2();
    Grass();
    ground();

    renderStationLampLeft(-85);
    renderStationLampLeft(-125);
    renderStationLamp(85);
    renderStationLamp(125);

    if (currentFade > 0.5f)
        glColor3ub(255, 255, 255);
    else
        glColor3ub(0, 0, 0);
    renderText(-35, 174, "Daffodil Smart City");
    glutSwapBuffers();
    glutTimerFunc(250000, callScene2, 0);
}

void Scene2()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glClear(GL_COLOR_BUFFER_BIT);

    currentFade = fadeS2;

    drawSkyGradient();
    sun();
    moon();
    stars();

    cloud_1();
    cloud_2();
    cloud_3();
    cloud_4();
    cloud_5();

    glLineWidth(7.5);
    road();
    lane_marks();
    railCross();
    rail_track();
    grass();

    Building_1();
    Building_2();
    Building_3();
    Building_4();
    Building_5();
    Building_6();
    Building_7();
    Building_8();

    Tree1();
    // --- DRAWING LOGIC WITH CORRECT LAYERING ---

    // 1. Far Background (Clouds, Buildings, stars, etc. are already drawn)

    // 2. ALL Pedestrians (Behind lamp posts, behind train)
    // This ordering makes them walk ON the grass.

    // Calculate and draw the 3 original left-to-right pedestrians
    // Use wider boundaries (450 and 900) so they fully exit the screen before teleporting
    float px1 = _move_Pedestrian;
    float px2 = _move_Pedestrian + 300.0f;
    if (px2 > 450.0f) px2 -= 900.0f;
    float px3 = _move_Pedestrian + 600.0f;
    if (px3 > 450.0f) px3 -= 900.0f;

    drawPedestrian(px1, 185.0f, 50, 50, 200, 0.0f); // Blue shirt
    drawPedestrian(px2, 195.0f, 200, 50, 50, 1.5f); // Red shirt
    drawPedestrian(px3, 190.0f, 50, 200, 50, 3.0f); // Green shirt

    // Draw the new Right-to-Left pedestrian (a black silhouette)
    float px4 = _move_Pedestrian_RtoL;
    drawPedestrian(px4, 192.0f, 0, 0, 0, ped_leg_angle_RtoL); // Black silhouette

    // 3. Lamp Posts (Drawn over pedestrians, making them appear behind)
    renderCityLamp(310);
    renderCityLamp(0);
    renderCityLamp(-335);

    // 4. Train and Cars (Far foreground layer, drawn over everything)
    trainS2(_move_train, 1, angle_Train);

    car3(_move_car_3, 10, angleC3);
    car2(_move_car_2, 7, angleC2);
    car1(_move_car_1, 5, angleC1);
    car4(_move_car_4, 5, angleC4);
    car6(_move_car_6, -4, angleC6);
    car5(_move_car_5, -4, angleC5);

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        // Scene1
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

        // Scene 2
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

void update_cloud(int value)
{
    _move_Cloud += 0.2f;
    
    // CHANGE THIS: Perfect math tile shift for Scene 1 (Wrap at 200)
    if (_move_Cloud >= 200.0f)
        _move_Cloud -= 200.0f;
        
    glutPostRedisplay();
    glutTimerFunc(20, update_cloud, 0);
}

void update_aircraft(int value)
{
    _move_aircraft += speed_AC;
    if (_move_aircraft >= 1050.0f)
        _move_aircraft = -350.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_aircraft, 0);
}

void update_Train(int value)
{
    if (mt)
    {
        _move_Train -= 1.8f;
        if (_move_Train < -1400)
            _move_Train = 350;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_Train, 0);
}

void inIt()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-350.0f, 350.0f, 0.0f, 350.0f);
    glMatrixMode(GL_MODELVIEW);
}
// Logic for the new Right-to-Left pedestrian
void update_pedestrian_RtoL(int value)
{
    _move_Pedestrian_RtoL -= .8f; // Walking from right (positive) to left (negative)
    // Seamless looping check: if it goes past the far left edge, warp back to far right.
    if (_move_Pedestrian_RtoL <= -450.0f) _move_Pedestrian_RtoL += 900.0f;
    
    // Leg walk cycle
    ped_leg_angle_RtoL += 0.15f; // A bit faster walk
    glutPostRedisplay();
    glutTimerFunc(20, update_pedestrian_RtoL, 0); // Reset timer
}
int main(int argc, char **argv)
{
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600); // Expanded for better desktop viewing
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Daffodil Smart City - Final Architecture");
    inIt();

    glutDisplayFunc(Scene1);

    // Start original animation timers
  
    

    // Automation Timers
    glutTimerFunc(30, update_fades, 0);
    glutTimerFunc(30, update_celestial, 0); 
    glutTimerFunc(20, update_pedestrian_RtoL, 0); 
    
    glutTimerFunc(20, update_cloud, 0);
    glutTimerFunc(20, update_Train, 0);
    glutTimerFunc(20, update_angle_wheel, 0);
    glutTimerFunc(20, update_aircraft, 0); // Keep only ONE of these!

    glutTimerFunc(20, update_Clouds, 0);
    glutTimerFunc(20, update_car_1, 0);
    glutTimerFunc(20, update_car_2, 0);
    glutTimerFunc(20, update_car_3, 0);
    glutTimerFunc(20, update_car_4, 0);
    glutTimerFunc(20, update_car_5, 0);
    glutTimerFunc(20, update_car_6, 0);
    glutTimerFunc(20, update_train, 0);
    glutTimerFunc(20, update_angle_train, 0);

    glutTimerFunc(20, update_angle_c1, 0);
    glutTimerFunc(20, update_angle_c2, 0);
    glutTimerFunc(20, update_angle_c3, 0);
    glutTimerFunc(20, update_angle_c4, 0);
    glutTimerFunc(20, update_angle_c5, 0);
    glutTimerFunc(20, update_angle_c6, 0);

    // Timer for the pedestrian animation
    glutTimerFunc(20, update_pedestrian, 0);

    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}
