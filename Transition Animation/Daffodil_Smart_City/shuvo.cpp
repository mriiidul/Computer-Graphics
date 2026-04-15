#include "globals.h"

void drawSkyGradient()
{
    float f = currentFade;
    if (f < 0.0f)
        f = 0.0f;
    if (f > 1.0f)
        f = 1.0f;

    glBegin(GL_QUADS);
    GLubyte topR = (GLubyte)(30 - (25 * f)), topG = (GLubyte)(144 - (139 * f)), topB = (GLubyte)(255 - (235 * f));
    glColor3ub(topR, topG, topB);
    glVertex2f(-400, 400);
    glVertex2f(400, 400);
    GLubyte botR = (GLubyte)(176 - (136 * f)), botG = (GLubyte)(224 - (194 * f)), botB = (GLubyte)(230 - (170 * f));
    glColor3ub(botR, botG, botB);
    glVertex2f(400, -100);
    glVertex2f(-400, -100);
    glEnd();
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