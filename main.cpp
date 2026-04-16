#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <cmath>
using namespace std;

// Variables from Scene 1
float _move_Cloud = 0.0f;
bool Day = true;
float _move_Train=0.0f;
float angle = 0.0f;
bool mt = true;
bool rotation = true;
float _move_aircraft=0.0f;
float speed_AC= 1.0f;


// Variables from Scene 2

float _move_cloud=0.0f;

float _move_car_1=0.0f;
float _move_car_2=0.0f;
float _move_car_3=0.0f;
float _move_car_4=0.0f;
float _move_car_5=0.0f;
float _move_car_6=0.0f;
float _move_train=0.0f;

float angle_Train=0.0f;

float angleC1=0.0f;
float angleC2=0.0f;
float angleC3=0.0f;
float angleC4=0.0f;
float angleC5=0.0f;
float angleC6=0.0f;

bool moveTrain=true;
bool rotateWheel=true;

bool rotateC1=true;
float speedC1=1.0f;

bool rotateC2=true;
float speedC2=1.0f;

bool rotateC3=true;
float speedC3=1.0f;

bool rotateC4=true;
float speedC4=1.0f;

bool rotateC5=true;
float speedC5=1.0f;

bool rotateC6=true;
float speedC6=1.0f;

bool isDay=false;

void Scene2();
void callScene2(int x)
{
    glutDisplayFunc(Scene2);
}
// Functions From Scene1

void renderText(float x, float y, const char* text) {
    glRasterPos2f(x, y);  // Set the position to start drawing text
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);  // Render each character
    }
}

void Circle(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B) {
    glColor3ub(R, G, B);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float A = 2.0f * 3.1416f * float(i) / 200;
        float x = r * cos(A);
        float y = r * sin(A);
        glVertex2f(x + xl, y + yl);
    }
    glEnd();
}

void circle_cloud(float al, float bl, float rad, GLubyte R, GLubyte G, GLubyte B) {
    glColor3ub(R, G, B);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
        float A = 2.0f * 3.1416f * float(i) / 200;
        float x = rad * cos(A);
        float y = rad * sin(A);
        glVertex2f(x + al, y + bl);
    }
    glEnd();
}
//aircraft
void aircraft(float x,float y, float z){

    glPushMatrix();
    glTranslatef( x, y, 0.0f);

    glBegin(GL_POLYGON);
    glColor3ub(36, 62, 112);
     glVertex2f(-525,260);
     glVertex2f(-470,260);
    glVertex2f(-457,265);
    glVertex2f(-470,273);
    glVertex2f(-520,273);
    glEnd();


    glBegin(GL_QUADS);
    glColor3ub(87, 123, 179);

    glVertex2f(-510,273);
    glVertex2f(-520,283);
    glVertex2f(-510,283);
    glVertex2f(-488,273);


    glVertex2f(-485,263);
    glVertex2f(-502,263);
    glVertex2f(-518,248);
    glVertex2f(-510,248);

    glVertex2f(-537,285);
    glVertex2f(-525,260);
    glVertex2f(-520,273);
    glVertex2f(-530,285);

    glEnd();

    Circle(-485,268, 2.5, 240, 242, 162);
    Circle(-492, 268, 2.5, 240, 242, 162);
    Circle(-500, 268, 2.5, 240, 242, 162);
    Circle(-508, 268, 2.5, 240, 242, 162);
    Circle(-515, 268, 2.5, 240, 242, 162);

    glPopMatrix();
}

void cloud1() { //B4
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    circle_cloud(-800, 310, 25, 255, 255, 255);
    circle_cloud(-780, 310, 20, 255, 255, 255);
    circle_cloud(-820, 310, 20, 255, 255, 255);
    glPopMatrix();
}

void cloud2() { //B5
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    circle_cloud(-600, 310, 25, 255, 255, 255);
    circle_cloud(-580, 310, 20, 255, 255, 255);
    circle_cloud(-620, 310, 20, 255, 255, 255);
    glPopMatrix();
}

void cloud3() { //B6
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    circle_cloud(-400, 310, 25, 255, 255, 255);
    circle_cloud(-380, 310, 20, 255, 255, 255);
    circle_cloud(-420, 310, 20, 255, 255, 255);
    glPopMatrix();
}

void cloud4() { //B7
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    circle_cloud(-200, 310, 25, 255, 255, 255);
    circle_cloud(-180, 310, 20, 255, 255, 255);
    circle_cloud(-220, 310, 20, 255, 255, 255);
    glPopMatrix();
}

void cloud5() { //B8
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    circle_cloud(0, 310, 25, 255, 255, 255);
    circle_cloud(20, 310, 20, 255, 255, 255);
    circle_cloud(-20, 310, 20, 255, 255, 255);
    glPopMatrix();
}

void cloud6() { //B9
    glPushMatrix();
    glTranslatef(_move_Cloud, 0.0f, 0.0f);
    circle_cloud(200, 310, 25, 255, 255, 255);
    circle_cloud(180, 310, 20, 255, 255, 255);
    circle_cloud(220, 310, 20, 255, 255, 255);
    glPopMatrix();
}

void Sun(){ //B1

    Circle(250, 300, 40, 255, 255, 0);

}

void Moon(){ //B2

 Circle(250, 300, 35, 255, 255, 200);

}

void stars(){ //B3

    Circle(-200, 280, 3, 255, 255, 255);
    Circle(0, 320, 2, 255, 255, 255);
    Circle(100, 270, 2, 255, 255, 255);
    Circle(-50, 250, 2, 255, 255, 255);

}
//  Scene Backgrounds
void DayScene() { //F4
    glClearColor(0.50f, 0.88f, 0.93f, 1.0f); // light blue sky
    glClear(GL_COLOR_BUFFER_BIT);

    // Sun
    Sun();

    // Clouds
    cloud1();
    cloud2();
    cloud3();
    cloud4();
    cloud5();
    cloud6();
}

void NightScene() { //F5
    glClearColor(0.0f, 0.0f, 0.2f, 1.0f); // dark blue night sky
    glClear(GL_COLOR_BUFFER_BIT);

    // Moon
   Moon();



    // Stars

    stars();

    cloud1();
    cloud2();
    cloud3();
    cloud4();
    cloud5();
    cloud6();

}

//mountain
void mountain(){ //B10

//mountain 1
	glLineWidth(7.5);
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(112, 171, 58);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=800;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x-200,y-600 );
        }

	glEnd();

//mountain 2
	glLineWidth(7.5);
	glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(166, 227, 107);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=700;
            float x = r * cos(A);
            float y = r * sin(A);
            glVertex2f(x+240,y-530 );
        }

	glEnd();

}
//background buildings
void building1(){ //B11

//B1

    glBegin(GL_QUADS);
	glColor3ub(247, 240, 222);

    glVertex2f(-130,220);
	glVertex2f(-160,220);
    glVertex2f(-160,140);
	glVertex2f(-130,140);

	glEnd();

//B1-Windows

  glLineWidth(10);
  glBegin(GL_LINES);
  glColor3ub(110, 181, 163);

    glVertex2f(-135,215);
	glVertex2f(-155,215);

    glVertex2f(-135,205);
	glVertex2f(-155,205);

	glVertex2f(-135,195);
	glVertex2f(-155,195);

    glVertex2f(-135,185);
	glVertex2f(-155,185);

	glVertex2f(-135,175);
	glVertex2f(-155,175);

	glVertex2f(-135,165);
	glVertex2f(-155,165);

 glEnd();

}

void building2(){ //B12


	//B2

    glBegin(GL_QUADS);
	glColor3ub(247, 240, 222);

    glVertex2f(-120,240);
	glVertex2f(-120,140);
    glVertex2f(-70,140);
	glVertex2f(-70,240);

	glEnd();
	//B2-windows

    glBegin(GL_QUADS);
	glColor3ub(110, 181, 163);
	glVertex2f(-105,235);
	glVertex2f(-115,235);
    glVertex2f(-115,225);
	glVertex2f(-105,225);

	glVertex2f(-85,235);
	glVertex2f(-75,235);
    glVertex2f(-75,225);
	glVertex2f(-85,225);

	glVertex2f(-105,220);
	glVertex2f(-115,220);
    glVertex2f(-115,210);
	glVertex2f(-105,210);

	glVertex2f(-85,220);
	glVertex2f(-85,210);
    glVertex2f(-75,210);
	glVertex2f(-75,220);

	glVertex2f(-115,200);
	glVertex2f(-105,200);
    glVertex2f(-105,190);
	glVertex2f(-115,190);

	glVertex2f(-85,200);
	glVertex2f(-85,190);
    glVertex2f(-75,190);
	glVertex2f(-75,200);

	glVertex2f(-115,185);
	glVertex2f(-105,185);
    glVertex2f(-105,175);
	glVertex2f(-115,175);

	glVertex2f(-85,185);
	glVertex2f(-85,175);
    glVertex2f(-75,175);
	glVertex2f(-75,185);

	glEnd();

	 glBegin(GL_QUADS);
	glColor3ub(200, 100, 100);

    glVertex2f(-100,235);
	glVertex2f(-90,235);
    glVertex2f(-90,140);
	glVertex2f(-100,140);

	glEnd();

}

void building3(){ //B13

//B3

    glBegin(GL_QUADS);
	glColor3ub(247, 240, 222);

    glVertex2f(-70,140);
    glVertex2f(-70,220);
	glVertex2f(0,220);
    glVertex2f(0,140);


	glEnd();

	//B3-windows

	glLineWidth(15);
  glBegin(GL_LINES);
  glColor3ub(110, 181, 163);

    glVertex2f(-55,200);
	glVertex2f(-55,215);

    glVertex2f(-35,215);
	glVertex2f(-35,200);

	glVertex2f(-15,215);
	glVertex2f(-15,200);

    glVertex2f(-55,190);
	glVertex2f(-55,175);

	glVertex2f(-35,190);
	glVertex2f(-35,175);

	glVertex2f(-15,190);
	glVertex2f(-15,175);

 glEnd();

}

void building4(){ //B14

//B4

    glBegin(GL_QUADS);
	glColor3ub(247, 240, 222);

    glVertex2f(60,240);
    glVertex2f(120,240);
	glVertex2f(120,140);
    glVertex2f(60,140);


	glEnd();

	//B4-windows

	glLineWidth(15);
  glBegin(GL_LINES);
  glColor3ub(110, 181, 163);

    glVertex2f(70,230);
	glVertex2f(110,230);

    glVertex2f(70,210);
	glVertex2f(110,210);

	glVertex2f(70,190);
	glVertex2f(110,190);

    glVertex2f(70,170);
	glVertex2f(110,170);



 glEnd();


}

void building5(){//B15

//B5

    glBegin(GL_QUADS);
	glColor3ub(247, 240, 222);

    glVertex2f(130,220);
    glVertex2f(180,220);
	glVertex2f(180,140);
    glVertex2f(130,140);


	glEnd();

	//B5-windows

	glLineWidth(20);
  glBegin(GL_LINES);
  glColor3ub(110, 181, 163);

    glVertex2f(140,205);
	glVertex2f(150,205);

    glVertex2f(140,185);
	glVertex2f(150,185);

	glVertex2f(140,165);
	glVertex2f(150,165);


    glVertex2f(170,205);
	glVertex2f(160,205);

    glVertex2f(160,185);
	glVertex2f(170,185);

	glVertex2f(170,165);
	glVertex2f(160,165);


 glEnd();

}

//station buildings
void St_Building_1(){ //B16

     glBegin(GL_QUADS);

     //B1

	glColor3ub(242, 228, 184);
    glVertex2f(-55,200);
	glVertex2f(55,200);
    glVertex2f(55,110);
	glVertex2f(-55,110);
glEnd();
	//R1

	glBegin(GL_TRIANGLES);

	glColor3ub(242, 228, 184);
    glVertex2f(60,200);
	glVertex2f(-60,200);
    glVertex2f(0,245);

 glEnd();


  glLineWidth(10);
 glBegin(GL_LINES);

	glColor3ub(130, 75, 1);
    glVertex2f(60,200);
	glVertex2f(-60,200);
	glEnd();

	glLineWidth(15);
	glBegin(GL_LINES);
    glVertex2f(0,245);
    glVertex2f(60,200);

    glVertex2f(0,245);
    glVertex2f(-60,200);

 glEnd();

}

void St_Building_2(){ //B17

    glBegin(GL_QUADS);
      //B2

	  glColor3ub(242, 228, 184);
    glVertex2f(98,160);
	glVertex2f(98,110);
    glVertex2f(-98,110);
	glVertex2f(-98,160);


    //R2

	glColor3ub(130, 75, 1);
    glVertex2f(110,160);
	glVertex2f(-110,160);
    glVertex2f(-100,195);
	glVertex2f(100,195);

	glEnd();
//clock
	Circle(0, 220, 13,130, 75, 1);

	glLineWidth(4);
	glBegin(GL_LINES);
    glColor3ub(0, 0, 0);

    glVertex2f(0,220);
	glVertex2f(9,217);

	glVertex2f(0,220);
	glVertex2f(-3,210);

	glVertex2f(0,220);
	glVertex2f(-6,227);

    glEnd();

	//textbox
	glBegin(GL_QUADS);
    glColor3ub(242, 228, 184);

    glVertex2f(-55,185);
	glVertex2f(-55,170);
    glVertex2f(55,170);
    glVertex2f(55,185);

    glEnd();

	glBegin(GL_QUADS);
//B2 door

glColor3ub(130, 75, 1);
    glVertex2f(-20,110);
	glVertex2f(20,110);
    glVertex2f(20,140);
    glVertex2f(-20,140);
glEnd();

Circle(0, 140, 20,130, 75, 1);


}

void St_Building_3(){ //B18

    glBegin(GL_QUADS);
     //B3

glColor3ub(242, 228, 184);
    glVertex2f(110,155);
	glVertex2f(110,110);
    glVertex2f(190,110);
    glVertex2f(190,155);


 //R3

	glColor3ub(130, 75, 1);
    glVertex2f(100,155);
	glVertex2f(110,185);
    glVertex2f(190,185);
    glVertex2f(200,155);

//B3 door

glColor3ub(130, 75, 1);
    glVertex2f(138,140);
	glVertex2f(162,140);
	glVertex2f(162,110);
    glVertex2f(138,110);

glEnd();

Circle(150, 140, 12,130, 75, 1);


}

void St_Building_4(){ //B19

     glBegin(GL_QUADS);

    //B4
    glColor3ub(242, 228, 184);
    glVertex2f(-205,110);
	glVertex2f(-205,155);
    glVertex2f(-120,155);
    glVertex2f(-120,110);


    //R4
    glColor3ub(130, 75, 1);
    glVertex2f(-215,155);
	glVertex2f(-110,155);
    glVertex2f(-125,185);
    glVertex2f(-200,185);

//B4 door

glColor3ub(130, 75, 1);
    glVertex2f(-175,140);
	glVertex2f(-175,110);
    glVertex2f(-150,110);
    glVertex2f(-150,140);


 glEnd();
 Circle(-162.5, 140, 12,130, 75, 1);

}
//trees
void tree1(){ //B20

    glLineWidth(15);
  glBegin(GL_LINES);
  glColor3ub(103, 40, 31);

    glVertex2f(-300,220);
	glVertex2f(-300,100);
    glEnd();



     Circle(-300, 225, 40,76, 128, 1);
    Circle(-320, 200, 35,88, 144, 19);
    Circle(-275, 200, 35,88, 144, 19);


}

void tree2(){ //B21

    glLineWidth(15);
  glBegin(GL_LINES);
  glColor3ub(103, 40, 31);

  glVertex2f(320,220);
	glVertex2f(320,100);

    glEnd();

     Circle(320, 240, 40,76, 128, 1);
    Circle(350, 210, 35,88, 144, 19);
    Circle(300, 210, 35,88, 144, 19);

}
//wheel
void Wheel_Structure(float xl2, float yl2, float r1 ,float L,GLubyte R,GLubyte G,GLubyte B,float WheelAngle){

    float pi = 3.1416f;
    glPushMatrix();
    glTranslatef(xl2, yl2, 0.0f);             // move to wheel center
    glRotatef(WheelAngle, 0.0f, 0.0f, 1.0f); // rotate spokes
    glColor3ub(R, G, B);

    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
    float A = (i * 2 * pi) / 200;
    float x = r1 * cos(A);
    float y = r1 * sin(A);
    glVertex2f(x, y);
    }
    glEnd();

                                        // Spoke design
    glLineWidth(2.5f);
    glColor3ub(255, 255, 255);
    glBegin(GL_LINES);
    for (int i = 0; i < 6; i++) {
        float A = (i * 2 * pi) / 6;
        float x = r1 * cos(A)*L;
        float y = r1 *sin(A)*L;
        glVertex2f(0, 0);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();
}
//train
void Train(float trainX,float trainY,float wheeltAngle){ //B22

    glPushMatrix();
    glTranslatef(trainX, trainY, 0.0f);

    glBegin(GL_QUADS);
    //   Body
//head
	glColor3ub(168, 35, 24); //red

	glVertex2f(420,155);
	glVertex2f(420,110);
	glVertex2f(460,110);
	glVertex2f(460,155);

	glVertex2f(420,140);
	glVertex2f(395,140);
	glVertex2f(395,110);
	glVertex2f(420,110);

	glVertex2f(360,115);
	glVertex2f(360,135);
	glVertex2f(390,135);
	glVertex2f(390,115);


	glColor3ub(79, 2, 0);

	glVertex2f(420,130);
	glVertex2f(420,105);
	glVertex2f(460,105);
	glVertex2f(460,130);


glColor3ub(51, 24, 23);//black

	glVertex2f(390,135);
	glVertex2f(390,115);
	glVertex2f(395,110);
	glVertex2f(395,140);


	//body

	glColor3ub(168, 35, 24); //red

	glVertex2f(475,150);
	glVertex2f(610,150);
	glVertex2f(610,105);
	glVertex2f(475,105);

	glVertex2f(620,150);
	glVertex2f(755,150);
	glVertex2f(755,105);
	glVertex2f(620,105);

	glVertex2f(765,150);
	glVertex2f(900,150);
	glVertex2f(900,105);
	glVertex2f(765,105);


	glEnd();


    glColor3ub(0,0,0);
    glLineWidth(6.0f);
    glBegin(GL_LINES);

    glColor3ub(51, 24, 23); //black

	glVertex2f(417,158);
	glVertex2f(463,158);

	glVertex2f(360,115);
	glVertex2f(360,135);

	glEnd();

	glLineWidth(15);
	glBegin(GL_LINES);
	glColor3ub(51, 24, 23); //black

	glVertex2f(375,135);
	glVertex2f(375,155);

	glVertex2f(405,140);
	glVertex2f(405,167);

	glEnd();


    //windows

	glLineWidth(20);

    glBegin(GL_LINES);
	glColor3ub(84, 175, 227); //blue

	glVertex2f(433,130);
	glVertex2f(433,150);

	glVertex2f(450,130);
	glVertex2f(450,150);

	glVertex2f(504,138);
	glVertex2f(504,125);

	glVertex2f(520,138);
	glVertex2f(520,125);

	glVertex2f(536,138);
	glVertex2f(536,125);

	glVertex2f(552,138);
	glVertex2f(552,125);

	glVertex2f(568,138);
	glVertex2f(568,125);


	glVertex2f(584,138);
	glVertex2f(584,125);

	glVertex2f(652,138);
	glVertex2f(652,125);

	glVertex2f(668,138);
	glVertex2f(668,125);

	glVertex2f(684,138);
	glVertex2f(684,125);

	glVertex2f(700,138);
	glVertex2f(700,125);

	glVertex2f(716,138);
	glVertex2f(716,125);

	glVertex2f(732,138);
	glVertex2f(732,125);

	glVertex2f(794,138);
	glVertex2f(794,125);

	glVertex2f(810,138);
	glVertex2f(810,125);

	glVertex2f(826,138);
	glVertex2f(826,125);

	glVertex2f(842,138);
	glVertex2f(842,125);

	glVertex2f(858,138);
	glVertex2f(858,125);

	glVertex2f(874,138);
	glVertex2f(874,125);

	glEnd();

glLineWidth(15);
	glBegin(GL_LINES);
	glColor3ub(51, 24, 23);

	glVertex2f(420,105);
	glVertex2f(900,105);
	glEnd();

    glColor3ub(0,0,0);
    Wheel_Structure(454,105,10,0.8,0,0,0,wheeltAngle);
    Wheel_Structure(425,105,10,0.8,0,0,0,wheeltAngle);
    Wheel_Structure(495,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(593,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(546,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(692,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(644,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(740,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(834,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(786,105,10,0.8,0,0,0,wheeltAngle) ;
    Wheel_Structure(884,105,10,0.8,0,0,0,wheeltAngle) ;
    glPopMatrix();
}

void trainLine(){ //B23
    glBegin(GL_QUADS);
    glColor3ub(186, 161, 97);
    glVertex2f(-350,110);
    glVertex2f(-350,95);
    glVertex2f(350,95);
    glVertex2f(350,110);

glEnd();
glLineWidth(10);
glBegin(GL_LINES);
    glColor3ub(79,62,15);


    glVertex2f(-300,95);
     glVertex2f(350,95);

      glVertex2f(-350,110);
    glVertex2f(350,110);


    glVertex2f(-320,95);
    glVertex2f(-300,110);

    glVertex2f(-280,95);
    glVertex2f(-260,110);

    glVertex2f(-240,95);
    glVertex2f(-220,110);

    glVertex2f(-200,95);
    glVertex2f(-180,110);

    glVertex2f(-160,95);
    glVertex2f(-140,110);


    glVertex2f(-120,95);
    glVertex2f(-100,110);

    glVertex2f(-80,95);
    glVertex2f(-60,110);

    glVertex2f(-40,95);
    glVertex2f(-20,110);

    glVertex2f(0,95);
    glVertex2f(20,110);

    glVertex2f(40,95);
    glVertex2f(60,110);

     glVertex2f(80,95);
    glVertex2f(100,110);

     glVertex2f(120,95);
    glVertex2f(140,110);

     glVertex2f(160,95);
    glVertex2f(180,110);

     glVertex2f(200,95);
    glVertex2f(220,110);

     glVertex2f(240,95);
    glVertex2f(260,110);

     glVertex2f(280,95);
    glVertex2f(300,110);

     glVertex2f(320,95);
    glVertex2f(340,110);

glEnd();


}

void Grass() { //B24

     Circle(-89, 100, 11,76, 128, 1);
    Circle(-108, 102, 14,88, 144, 19);
    Circle(-127, 100, 12,88, 144, 19);

    Circle(-173, 106, 15,76, 128, 1);
    Circle(-155, 100, 18,88, 144, 19);
    Circle(-191, 100, 10,88, 144, 19);

    Circle(57, 104, 16,76, 128, 1);
    Circle(112, 101,20,88, 144, 19);
    Circle(176, 102, 12,88, 144, 19);

    Circle(141, 100, 15,76, 128, 1);
    Circle(83, 101,15,88, 144, 19);
    Circle(165, 94, 15,88, 144, 19);

    Circle(36, 101,11,76, 128, 1);
    Circle(260, 100,12,88, 144, 19);
    Circle(278, 103,14,88, 144, 19);

    Circle(294, 98,10,76, 128, 1);
    Circle(340, 100,15,88, 144, 19);
    Circle(321, 96,12,88, 144, 19);

    Circle(-340, 99,18,76, 128, 1);
    Circle(-315, 97,12,88, 144, 19);
    Circle(-265, 102,14,88, 144, 19);
    Circle(-294, 96,17,76, 128, 1);
   Circle(-250, 16,17,76, 128, 1);

}

void ground(){ //B25

 glBegin(GL_QUADS);

	glColor3ub(164, 191, 50);
    glVertex2f(-350,0);
	glVertex2f(350,0);

    glColor3ub(215, 226, 98);
    glVertex2f(350,95);
	glVertex2f(-350,95);

	// walkway

	glColor3ub(194,189, 188);
    glVertex2f(-75,95);
	glVertex2f(75,95);


    glVertex2f(150,0);
	glVertex2f(-150,0);

glEnd();

      glLineWidth(10);
      glBegin(GL_LINES);

      glColor3ub(120, 66, 4);

      glVertex2f(-75,95);
      glVertex2f(-150,0);

      glVertex2f(75,95);
      glVertex2f(150,0);


 glEnd();

}

void lamplight1(){ ////B26

     glLineWidth(7);
      glBegin(GL_LINES);

      glColor3ub(54, 11, 0);

      glVertex2f(-100,75);
      glVertex2f(-100,160);


      glVertex2f(-95,75);
      glVertex2f(-105,75);

      glVertex2f(-85,155);
      glVertex2f(-100,155);

      glVertex2f(-85,160);
      glVertex2f(-85,150);

glEnd();

 Circle(-85, 145, 5,255, 245, 244);

glBegin(GL_QUADS);

glColor3ub(84, 91, 112);

      glVertex2f(-80,150);
      glVertex2f(-90,150);
      glVertex2f(-95,145);
      glVertex2f(-75,145);

glEnd();


}

void lamplight2(){ //B27

     glLineWidth(7);
      glBegin(GL_LINES);

      glColor3ub(54, 11, 0);

      glVertex2f(-140,25);
      glVertex2f(-140,130);

      glVertex2f(-145,25);
      glVertex2f(-135,25);

      glVertex2f(-140,125);
      glVertex2f(-125,125);

      glVertex2f(-125,120);
      glVertex2f(-125,130);

glEnd();

 Circle(-125, 115, 5,255, 248, 244);

glBegin(GL_QUADS);

glColor3ub(84, 91, 112);

      glVertex2f(-130,120);
      glVertex2f(-120,120);
      glVertex2f(-115,115);
      glVertex2f(-135,115);

glEnd();

}
void lamplight3(){ //B28

     glLineWidth(7);
      glBegin(GL_LINES);

      glColor3ub(54, 11, 0);

      glVertex2f(100,75);
      glVertex2f(100,160);

      glVertex2f(95,75);
      glVertex2f(105,75);

      glVertex2f(85,155);
      glVertex2f(100,155);

      glVertex2f(85,160);
      glVertex2f(85,150);

glEnd();
Circle(85, 145, 5,255, 245, 244);

glBegin(GL_QUADS);

glColor3ub(84, 91, 112);

      glVertex2f(80,150);
      glVertex2f(90,150);
      glVertex2f(95,145);
      glVertex2f(75,145);

glEnd();

}

void lamplight4(){ //B29

     glLineWidth(7);
      glBegin(GL_LINES);

      glColor3ub(54, 11, 0);

      glVertex2f(140,25);
      glVertex2f(140,130);

      glVertex2f(145,25);
      glVertex2f(135,25);

      glVertex2f(140,125);
      glVertex2f(125,125);

      glVertex2f(125,120);
      glVertex2f(125,130);

glEnd();

Circle(125, 115, 5,255, 248, 244);

glBegin(GL_QUADS);

glColor3ub(84, 91, 112);

      glVertex2f(130,120);
      glVertex2f(120,120);
      glVertex2f(115,115);
      glVertex2f(135,115);

glEnd();

}

// Animations

void update_aircraft(int value){
    _move_aircraft+=speed_AC;

    if(_move_aircraft>=1050.0f){

        _move_aircraft=-350.0f;
    }
     glutPostRedisplay();
    glutTimerFunc(20, update_aircraft, 0);
}


void update_Train(int value){ //F1

    if(mt){



    _move_Train -= 1.8f;
    if(_move_Train<-1400)
    {
        _move_Train=350;
    }
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_Train, 0);

}

void update_angle_wheel(int value) { //F2
      // Anti-Clockwise
      if(rotation){
        angle += 2.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
}
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_wheel, 0);
}

void update_cloud(int value) { //F3
    _move_Cloud += 0.2f;
    if (_move_Cloud > 800.0f) { // adjusted reset for wide clouds
        _move_Cloud = -800.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_cloud, 0);
}



//  Functions from scene2


void circle(float xl, float yl, float r ,GLubyte R,GLubyte G,GLubyte B){
    glColor3ub(R,G,B);
    glBegin(GL_POLYGON);

     for (int i = 0; i <200; i++) {
        float A = 2.0f * 3.1416f * float(i) / 200;
        float x = r * cos(A);
        float y = r * sinf(A);
        glVertex2f(x + xl, y + yl);
    }
    glEnd();
}
void moon(){ //a2
    circle(290, 320, 20, 255, 255, 200);
}
void lamp1(){ //a8
glLineWidth(7.5);
glColor3ub(71, 53, 49);
glBegin(GL_LINES);
glVertex2f(310,180);
glVertex2f(310,250);
glEnd();
circle(310, 250, 5, 255, 255, 255);
}
void lamp2(){ //a9
glLineWidth(7.5);
glColor3ub(71, 53, 49);
glBegin(GL_LINES);
glVertex2f(0,180);
glVertex2f(0,250);
glEnd();
circle(0, 250, 5, 255, 255, 255);
}
void lamp3(){ //a10
glLineWidth(7.5);
glColor3ub(71, 53, 49);
glBegin(GL_LINES);
glVertex2f(-335,180);
glVertex2f(-335,250);
glEnd();
circle(-335, 250, 5, 255, 255, 255);
}

void Tree1(){
    glLineWidth(10.5f);
    glBegin(GL_LINES);
    glColor3ub(117, 68, 55);

    glVertex2f(320,220);
    glVertex2f(320,260);

    glEnd();
    circle(320,290,22,30, 150, 70);
    circle(305,250,20,30, 150, 70);
    circle(335,250,20,30, 150, 70);
    circle(310,270,22,39, 171, 82);
    circle(330,270,22,39, 171, 82);


}

void sun(){ //a1

    circle(290, 320, 20, 240, 210, 38);
}


void cloud_1() { //a3
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    circle(-380.0f, 330.0f, 10.05f,255, 255, 255);
    circle(-390.0f, 330.0f, 8.0f,255, 255, 255);
    circle(-370.0f, 330.0f, 8.0f,255, 255, 255);
    glPopMatrix();
}

void cloud_2(){ //a4
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    circle(-280.0f, 330.0f, 10.05f,255, 255, 255);
    circle(-290.0f, 330.0f, 8.0f,255, 255, 255);
    circle(-270.0f, 330.0f, 8.0f,255, 255, 255);
    glPopMatrix();
}

void cloud_3(){ //a5
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    circle(-10.0f, 338.0f, 8.05f,255, 255, 255);
    circle(10.0f, 338.0f, 8.0f,255, 255, 255);
    circle(0.0f, 338.0f, 10.0f,255, 255, 255);
    glPopMatrix();
}

void cloud_4(){ //a6
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    circle(-160.0f, 335.0f, 8.05f,255, 255, 255);
    circle(-140.0f, 335.0f, 8.0f,255, 255, 255);
    circle(-150.0f, 335.0f, 10.0f,255, 255, 255);
    glPopMatrix();
}

void cloud_5(){ //a7
    glPushMatrix();
    glTranslatef(_move_cloud, 0.0f, 0.0f);
    circle(230.0f, 335.0f, 8.05f,255, 255, 255);
    circle(210.0f, 335.0f, 8.0f,255, 255, 255);
    circle(220.0f, 335.0f, 10.0f,255, 255, 255);
    glPopMatrix();
}

void nightScene(){
glClearColor(0.0f, 0.0f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Moon
    moon();

    // Stars
    circle(-280, 330, 1, 255, 255, 255);
    circle(-150, 335, 1, 255, 255, 255);
    circle(220, 335, 1, 255, 255, 255);
    circle(-340, 345, 1, 255, 255, 255);
    circle(-300, 330, 1, 255, 255, 255);
    circle(-250, 340, 1, 255, 255, 255);
    circle(-200, 320, 1, 255, 255, 255);
    circle(-150, 335, 1, 255, 255, 255);
    circle(-100, 345, 1, 255, 255, 255);
    circle(-50, 310, 1, 255, 255, 255);
    circle(0, 340, 1, 255, 255, 255);
    circle(50, 320, 1, 255, 255, 255);
    circle(100, 330, 1, 255, 255, 255);
    circle(150, 345, 1, 255, 255, 255);
    circle(200, 310, 1, 255, 255, 255);
    circle(250, 335, 1, 255, 255, 255);
    circle(300, 340, 1, 255, 255, 255);
    circle(340, 320, 1, 255, 255, 255);

        cloud_1();
    	cloud_2();
    	cloud_3();
    	cloud_4();
    	cloud_5();

}

void dayScene(){
    	glClearColor(0.50f, 0.88f, 0.93f, 1.0f);
    	glClear(GL_COLOR_BUFFER_BIT);
    	sun();
    	cloud_1();
    	cloud_2();
    	cloud_3();
    	cloud_4();
    	cloud_5();
}

void Wheel_structure(float xl2, float yl2, float r1 ,float L,GLubyte R,GLubyte G,GLubyte B,float WheelAngle){

    float pi = 3.1416f;
    glPushMatrix();
    glTranslatef(xl2, yl2, 0.0f);             // move to wheel center
    glRotatef(WheelAngle, 0.0f, 0.0f, 1.0f); // rotate spokes
    glColor3ub(R, G, B);

    glBegin(GL_POLYGON);
    for (int i = 0; i < 200; i++) {
    float A = (i * 2 * pi) / 200;
    float x = r1 * cos(A);
    float y = r1 * sin(A);
    glVertex2f(x, y);
    }
    glEnd();

                                        // Spoke design
    glLineWidth(2.5f);
    glColor3ub(255, 255, 255);
    glBegin(GL_LINES);
    for (int i = 0; i < 6; i++) {
        float A = (i * 2 * pi) / 6;
        float x = r1 * cos(A)*L;
        float y = r1 * sin(A)*L;
        glVertex2f(0, 0);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();
}

void Building_1(){ //a11
    glBegin(GL_QUADS);

    //   Building 1
	glColor3ub(97, 106, 120);

	glVertex2f(-320, 200);
	glVertex2f(-320, 280);
	glVertex2f(-260, 280);
	glVertex2f(-260, 200);

	//   Windows
	glColor3ub(121, 155, 252);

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

void Building_2(){ //a12
    glBegin(GL_QUADS);

    //   Building 2
	glColor3ub(91, 98, 110);

	glVertex2f(-260, 300);
	glVertex2f(-170, 300);
	glVertex2f(-170, 200);
	glVertex2f(-260, 200);

	//   Windows
	glColor3ub(171, 194, 204);

	glVertex2f(-250, 290);
	glVertex2f(-245, 290);
	glVertex2f(-245, 270);
	glVertex2f(-250, 270);

	glVertex2f(-250, 250);
	glVertex2f(-245, 250);
	glVertex2f(-245, 230);
	glVertex2f(-250, 230);

	glColor3ub(121, 155, 252);
	glVertex2f(-235, 290);
	glVertex2f(-230, 290);
	glVertex2f(-230, 270);
	glVertex2f(-235, 270);

	glVertex2f(-235, 250);
	glVertex2f(-230, 250);
	glVertex2f(-230, 230);
	glVertex2f(-235, 230);
	glColor3ub(171, 194, 204);

	glVertex2f(-220, 290);
	glVertex2f(-215, 290);
	glVertex2f(-215, 270);
	glVertex2f(-220, 270);

	glVertex2f(-220, 250);
	glVertex2f(-215, 250);
	glVertex2f(-215, 230);
	glVertex2f(-220, 230);

	glColor3ub(121, 155, 252);

	glVertex2f(-200, 290);
	glVertex2f(-185, 290);
	glVertex2f(-185, 230);
	glVertex2f(-200, 230);

    glEnd();
}

void Building_3(){ //a13
    glBegin(GL_QUADS);


    //   Building 3
    glColor3ub(97, 106, 120);

	glVertex2f(-160, 200);
	glVertex2f(-160, 280);
	glVertex2f(-100, 280);
	glVertex2f(-100, 200);
	//  Windows
	glColor3ub(121, 155, 252);
	glVertex2f(-150, 265);
	glVertex2f(-145, 265);
	glVertex2f(-145, 255);
	glVertex2f(-150, 255);

	glColor3ub(171, 194, 204);

	glVertex2f(-150, 245);
	glVertex2f(-145, 245);
	glVertex2f(-145, 235);
	glVertex2f(-150, 235);

    glColor3ub(121, 155, 252);

	glVertex2f(-150, 225);
	glVertex2f(-145, 225);
	glVertex2f(-145, 215);
	glVertex2f(-150, 215);

	glVertex2f(-115, 265);
	glVertex2f(-110, 265);
	glVertex2f(-110, 255);
	glVertex2f(-115, 255);

    glColor3ub(171, 194, 204);

	glVertex2f(-115, 245);
	glVertex2f(-110, 245);
	glVertex2f(-110, 235);
	glVertex2f(-115, 235);

    glColor3ub(121, 155, 252);
	glVertex2f(-115, 225);
	glVertex2f(-110, 225);
	glVertex2f(-110, 215);
	glVertex2f(-115, 215);

    glEnd();
}

void Building_4(){ //a14
    glBegin(GL_QUADS);

    //   Building 4
	glColor3ub(91, 98, 110);

	glVertex2f(-100, 200);
	glVertex2f(-100, 310);
	glVertex2f(-20, 310);
	glVertex2f(-20, 200);

	//Windows
	glColor3ub(121, 155, 252);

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

	glColor3ub(171, 194, 204);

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

void Building_5(){ //a15
    glBegin(GL_QUADS);

    //   Building 5
	glColor3ub(97, 106, 120);

	glVertex2f(-20, 200);
	glVertex2f(-20, 260);
	glVertex2f(40, 260);
	glVertex2f(40, 200);

	//  Windows
	glColor3ub(121, 155, 252);
	glVertex2f(-10, 250);
	glVertex2f(0, 250);
	glVertex2f(0, 240);
	glVertex2f(-10, 240);

	glVertex2f(20, 250);
	glVertex2f(30, 250);
	glVertex2f(30, 240);
	glVertex2f(20, 240);

	glColor3ub(171, 194, 204);
	glVertex2f(-10, 220);
	glVertex2f(0, 220);
	glVertex2f(0, 210);
	glVertex2f(-10,210);

	glVertex2f(20, 220);
	glVertex2f(30, 220);
	glVertex2f(30, 210);
	glVertex2f(20, 210);
    glEnd();
}

void Building_6(){ //a16
    glBegin(GL_QUADS);

    //   Building 6
    glColor3ub(97, 106, 120);

	glVertex2f(40, 200);
	glVertex2f(40, 300);
	glVertex2f(100, 300);
	glVertex2f(100, 200);
	//  Windows
	glColor3ub(121, 155, 252);
	glVertex2f(65, 290);
	glVertex2f(75, 290);
	glVertex2f(75, 270);
	glVertex2f(65, 270);

	glColor3ub(171, 194, 204);
	glVertex2f(65, 255);
	glVertex2f(75, 255);
	glVertex2f(75, 235);
	glVertex2f(65, 235);

	glColor3ub(121, 155, 252);
	glVertex2f(65, 220);
	glVertex2f(75, 220);
	glVertex2f(75, 200);
	glVertex2f(65, 200);

    glEnd();
}

void Building_7(){ //a17
    glBegin(GL_QUADS);

    //   Building 7
	glColor3ub(91, 98, 110);

	glVertex2f(100, 200);
	glVertex2f(100, 320);
	glVertex2f(180, 320);
	glVertex2f(180, 200);

	//  Windows
	glColor3ub(121, 155, 252);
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

	glColor3ub(171, 194, 204);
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

void Building_8(){ //a18
    glBegin(GL_QUADS);


	//   Building 8
    glColor3ub(97, 106, 120);

	glVertex2f(180, 200);
	glVertex2f(180, 300);
	glVertex2f(260, 300);
	glVertex2f(260, 200);
	//  Windows
	glColor3ub(121, 155, 252);
	glVertex2f(190, 280);
	glVertex2f(200, 280);
	glVertex2f(200, 260);
	glVertex2f(190, 260);

	glVertex2f(240, 280);
	glVertex2f(250, 280);
	glVertex2f(250, 260);
	glVertex2f(240, 260);

	glColor3ub(171, 194, 204);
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
void car1(float carX,float carY,float wheelAngle){ //a19

    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(carX, carY, 0.0f);
    glColor3ub(255, 165, 0);
    glBegin(GL_QUADS);

        glVertex2f(-325, 120);
        glVertex2f(-310, 125);
        glVertex2f(-270, 125);
        glVertex2f(-255, 120);

        glVertex2f(-325, 110);
        glVertex2f(-325, 120);
        glVertex2f(-255, 120);
        glVertex2f(-255, 110);

        glColor3ub(0,0,0);

        glVertex2f(-310, 125);
        glVertex2f(-305, 135);
        glVertex2f(-275, 135);
        glVertex2f(-270, 125);
        glEnd();

        glColor3ub(255, 165, 0);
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

    glColor3ub(0,0,0);
    Wheel_structure(-310,110,7,0.5,0,0,0,wheelAngle);//left wheel
    Wheel_structure(-275,110,7,0.5,0,0,0,wheelAngle) ;  // right wheel
     glPopMatrix();
}

void car2(float car2X,float car2Y,float wheel2Angle){ //a20

    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(car2X, car2Y, 0.0f);
    glColor3ub(245, 39, 39);
    glBegin(GL_QUADS);

        glVertex2f(-115, 130);
        glVertex2f(-115, 140);
        glVertex2f(-40, 140);
        glVertex2f(-40, 130);

        glVertex2f(-115, 140);
        glVertex2f(-105, 145);
        glVertex2f(-55, 145);
        glVertex2f(-40, 140);

        glColor3ub(0,0,0);

        glVertex2f(-105, 145);
        glVertex2f(-95, 155);
        glVertex2f(-65, 155);
        glVertex2f(-55, 145);
        glEnd();

        glColor3ub(245, 39, 39);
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

    glColor3ub(0,0,0);
    Wheel_structure(-100,130,7,0.5,0,0,0,wheel2Angle);   //left wheel
    Wheel_structure(-60,130,7,0.5,0,0,0,wheel2Angle) ;  // right wheel
     glPopMatrix();
}

void car3(float car3X,float car3Y,float wheel3Angle){ //a21

    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(car3X, car3Y, 0.0f);
    glColor3ub(49, 82, 204);
    glBegin(GL_QUADS);

        glVertex2f(-455, 135);
        glVertex2f(-455, 145);
        glVertex2f(-375, 145);
        glVertex2f(-375, 135);

        glVertex2f(-455, 145);
        glVertex2f(-440, 150);
        glVertex2f(-390, 150);
        glVertex2f(-375, 145);

        glColor3ub(0,0,0);

        glVertex2f(-440, 150);
        glVertex2f(-430, 160);
        glVertex2f(-405, 160);
        glVertex2f(-390, 150);
        glEnd();

        glColor3ub(49, 82, 204);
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

    glColor3ub(0,0,0);
    Wheel_structure(-440,135,7,0.5,0,0,0,wheel3Angle);   //left wheel
    Wheel_structure(-390,135,7,0.5,0,0,0,wheel3Angle) ;  // right wheel
     glPopMatrix();
}

void car4(float car4X,float car4Y,float wheel4Angle){ //a22

    glPushMatrix();
    glLineWidth(4.0);
    glTranslatef(car4X, car4Y, 0.0f);
    glColor3ub(150, 3, 161);
    glBegin(GL_QUADS);

        glVertex2f(145, 40);
        glVertex2f(140, 50);
        glVertex2f(230, 55);
        glVertex2f(230, 40);

        glVertex2f(140, 50);
        glVertex2f(165, 55);
        glVertex2f(210, 55);
        glVertex2f(230, 55);

        glColor3ub(0,0,0);

        glVertex2f(165, 55);
        glVertex2f(175, 65);
        glVertex2f(200, 65);
        glVertex2f(210, 55);
        glEnd();

        glColor3ub(49, 82, 204);
        glBegin(GL_LINES);

        glVertex2f(165, 55);
        glVertex2f(175, 65);

        glVertex2f(175, 65);
        glVertex2f(200, 65);

        glVertex2f(200, 65);
        glVertex2f(210, 55);

    glEnd();

    glColor3ub(0,0,0);
    Wheel_structure(170,40,7,0.5,0,0,0,wheel4Angle);   //left wheel
    Wheel_structure(210,40,7,0.5,0,0,0,wheel4Angle) ;  // right wheel
     glPopMatrix();
}

//   BUS
void car5(float car5X,float car5Y,float wheel5Angle){ //a23

    glPushMatrix();
    glLineWidth(2.0);
    glTranslatef(car5X, car5Y, 0.0f);
    glColor3ub(211, 227, 227);
    glBegin(GL_QUADS);

        glVertex2f(-170, 12);
        glVertex2f(-170, 60);
        glVertex2f(-50, 60);
        glVertex2f(-50, 12);

        glColor3ub(0,0,0);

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
        glVertex2f(-140,40);
        glVertex2f(-140, 25);

        glVertex2f(-127, 25);
        glVertex2f(-127,40);
        glVertex2f(-55, 40);
        glVertex2f(-55,25);
        glEnd();

        glColor3ub(211, 227, 227);
        glBegin(GL_LINES);

        glVertex2f(-127,40);
        glVertex2f(-127,25);

        glVertex2f(-110,40);
        glVertex2f(-110,25);

        glVertex2f(-90,40);
        glVertex2f(-90,25);

        glVertex2f(-72,40);
        glVertex2f(-72,25);

        glVertex2f(-55,40);
        glVertex2f(-55,25);

        glVertex2f(-170,40);
        glVertex2f(-170,25);

        glVertex2f(-140,40);
        glVertex2f(-140,25);

    glEnd();

    glColor3ub(0,0,0);
    Wheel_structure(-155,11,9,0.5,0,0,0,wheel5Angle);   //left wheel
    Wheel_structure(-92,12,9,0.5,0,0,0,wheel5Angle) ;  // right wheel
     glPopMatrix();
}

void car6(float car6X,float car6Y,float wheel6Angle){ //a24

    glPushMatrix();
    glLineWidth(4.0);
    glTranslatef(car6X, car6Y, 0.0f);
    glColor3ub(18, 15, 79);
    glBegin(GL_QUADS);

        glVertex2f(450, 40);
        glVertex2f(450, 50);
        glVertex2f(570, 50);
        glVertex2f(570, 40);

        glVertex2f(450, 50);
        glVertex2f(467, 55);
        glVertex2f(555, 55);
        glVertex2f(570, 50);

        glColor3ub(0,0,0);

        glVertex2f(467, 55);
        glVertex2f(480, 70);
        glVertex2f(540, 70);
        glVertex2f(555, 55);

        //  Police Light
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

        glEnd();

        glColor3ub(255, 255, 255);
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

    glColor3ub(0,0,0);
    Wheel_structure(480,40,9,0.5,0,0,0,wheel6Angle);   //left wheel
    Wheel_structure(545,40,9,0.5,0,0,0,wheel6Angle) ;  // right wheel
     glPopMatrix();
}

//   Train
void train(float trainX,float trainY,float wheeltAngle){ //a25

    glPushMatrix();
    glTranslatef(trainX, trainY, 0.0f);
    glColor3ub(168, 35, 24);
    glBegin(GL_QUADS);
    //   Body
        glVertex2f(352, 175);
        glVertex2f(352, 205);
        glVertex2f(650, 205);
        glVertex2f(650, 175);

        glVertex2f(655, 175);
        glVertex2f(655, 205);
        glVertex2f(880, 205);
        glVertex2f(880, 175);

        glColor3ub(0,0,0);
//       Windows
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
    glColor3ub(0,0,0);
    glLineWidth(6.0f);
    glBegin(GL_LINES);
    glVertex2f(355,175);
    glVertex2f(880,175);
    glEnd();

    glColor3ub(0,0,0);
    Wheel_structure(360,175,4,1.0,0,0,0,wheeltAngle);
    Wheel_structure(375,175,4,1.0,0,0,0,wheeltAngle);
    Wheel_structure(410,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(430,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(460,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(485,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(510,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(560,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(580,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(640,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(680,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(700,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(820,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(840,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(780,175,4,1.0,0,0,0,wheeltAngle) ;
    Wheel_structure(800,175,4,1.0,0,0,0,wheeltAngle) ;

    glPopMatrix();
}
void rail_track(){ //a26

    glBegin(GL_LINES);
	glColor3ub(69, 62, 15);
	for (int x1 = -350; x1 <= 341; x1 += 10) {
    int x2 = x1 + 5;
    glVertex2f(x1, 171);
    glVertex2f(x2, 179);
    }
	glVertex2f(-350, 180);
	glVertex2f(350, 180);

	glVertex2f(-350, 170);
	glVertex2f(350, 170);

    glEnd();
}
void road(){ //a28
    //   Road

    glBegin(GL_QUADS);
	glColor3ub(55, 63, 66);

	glVertex2f(-350, 170);
	glVertex2f(-350, 0);
	glVertex2f(350, 0);
	glVertex2f(350, 170);

	glEnd();
}
void lane_marks(){ //a29


	//  Lane Marks

    glBegin(GL_QUADS);
	glColor3ub(255, 255, 255);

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
void grass(){ //a30
    glBegin(GL_QUADS);
    //   Grass
	glColor3ub(121, 224, 126);

	glVertex2f(-350, 180);
	glVertex2f(-350, 220);
	glVertex2f(350, 220);
	glVertex2f(350, 180);
	glEnd();
}
void railCross(){ //a27
    glBegin(GL_QUADS);
    //   Rail Cross
	glColor3ub(186, 161, 97);

    glVertex2f(-350, 180);
	glVertex2f(350, 180);
	glVertex2f(350, 170);
	glVertex2f(-350, 170);
	glEnd();
}
void update_Clouds(int value) { //z1
    _move_cloud += 0.1f;
    if (_move_cloud > 750.0f) {
        _move_cloud = -350.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_Clouds, 0);
}
void update_car_1(int value){ //z2
    _move_car_1+=speedC1;
     if (_move_car_1 > 1050.0f) {
        _move_car_1 = -350.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_car_1, 0);

}
void update_car_2(int value){ //z3
    _move_car_2+=speedC2;
     if (_move_car_2 > 1050.0f) {
        _move_car_2 = -350.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_car_2, 0);

}
void update_car_3(int value){ //z4
    _move_car_3+=speedC3;
     if (_move_car_3> 1050.0f) {
        _move_car_3 = -350.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_car_3, 0);

}
void update_car_4(int value){ //z5
    _move_car_4-=speedC4;
     if (_move_car_4 <-1050.0f) {
        _move_car_4 = 750.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_car_4, 0);
}
void update_car_5(int value){ //z6
    _move_car_5-=speedC5;
     if (_move_car_5 <-1050.0f) {
        _move_car_5 = 750.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_car_5, 0);
}
void update_car_6(int value){ //z7
    _move_car_6-=speedC6;
     if (_move_car_6 <-1050.0f) {
        _move_car_6 = 750.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_car_6, 0);
}
void update_train(int value){ //z8
    if (moveTrain) {
        _move_train -= 1.8f;
        if (_move_train < -1250.0f) {
            _move_train = 750.0f;
        }
}
glutPostRedisplay();
glutTimerFunc(20, update_train, 0);
}
void mouse(int button, int state, int x, int y) { //z19
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        isDay = !isDay;
    }

    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        Day = !Day;
        glutPostRedisplay();
    }


}
void update_angle_c1(int value) { // Clockwise  //z9
    if (rotateC1) {
        angleC1 -= 2.0f;
        if (angleC1 <= -360.0f) {
            angleC1 += 360.0f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c1, 0);  // always reschedule!
}
void update_angle_c2(int value) { //  Clockwise //z10
    if (rotateC2){
    angleC2 -= 2.0f;
    if (angleC2 <=- 360.0f) {
        angleC2 += 360.0f;
    }
}
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c2, 0);
}
void update_angle_c3(int value) { //  Clockwise //z11
    if(rotateC3){
    angleC3 -= 2.0f;
    if (angleC3 <=- 360.0f) {
        angleC3 += 360.0f;
    }
}
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c3, 0);
}
void update_angle_c4(int value) {  // Anti-Clockwise //z12
    if(rotateC4){
    angleC4 += 2.0f;
    if (angleC4 >= 360.0f) {
        angleC4 -= 360.0f;
    }
}
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c4, 0);
}
void update_angle_c5(int value) {  // Anti-Clockwise //z13
    if(rotateC5){
    angleC5 += 2.0f;
    if (angleC5 >= 360.0f) {
        angleC5 -= 360.0f;
    }
    }
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c5, 0);
}
void update_angle_c6(int value) {  // Anti-Clockwise //z14
    if(rotateC6){
    angleC6 += 2.0f;
    if (angleC6 >= 360.0f) {
        angleC6 -= 360.0f;
    }
}
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_c6, 0);
    }
void update_angle_train(int value) { //z15
    if (rotateWheel) {  // Anti-Clockwise
        angle_Train += 2.0f;
        if (angle_Train >= 360.0f) {
            angle_Train -= 360.0f;
}
}
    glutPostRedisplay();
    glutTimerFunc(20, update_angle_train, 0);
}
//  Display
void Scene1() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (Day) {
        DayScene();
    } else {
        NightScene();
    }

    // Foreground
    //mountain
mountain();

trainLine();

//air
aircraft(_move_aircraft,0,0);

//background buildings;
building1();
building2();
building3();
building4();
building5();

//station buildings
St_Building_1();
St_Building_2();
St_Building_3();
St_Building_4();

//train
Train(_move_Train,0,angle);
tree1();
tree2();
Grass();
ground();

lamplight1();
lamplight2();
lamplight3();
lamplight4();
renderText(-35,174,"Railway Station");
    glutSwapBuffers();
    glutTimerFunc(250000, callScene2, 0);
}

void Scene2() {


	glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();


    if (isDay) {
        dayScene(); // Render the day scene
    } else {
        nightScene(); // Render the night scene
    }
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
    lamp1();
    lamp2();
    lamp3();






    car3(_move_car_3,10,angleC3);
    car2(_move_car_2,7,angleC2);
    car1(_move_car_1,5,angleC1);
    car4(_move_car_4,5,angleC4);
    car6(_move_car_6,-4,angleC6);
    car5(_move_car_5,-4,angleC5);

    train(_move_train,1,angle_Train);

    glutSwapBuffers();

}

void keyboard(unsigned char key, int x, int y) { //z18
    switch(key) {
        //Scene1
            case 'x':  // Toggle train movement
            case 'X':
            mt = !mt;  // Stop if moving, resume if stopped
            break;

            // Toggle wheel rotation
            case 'N':
            case 'n':

            rotation = !rotation;
            break;

           //air
            case 'O':
                speed_AC+=0.5;
                if (speed_AC>10.0f)

                speed_AC=10.0f;
                break;

                case 'o':
                    speed_AC-=0.5;
                if (speed_AC<0.0f)

                speed_AC=0.0f;
                break;


            //Scene 2

            case 't':  // Toggle train movement
            case 'T':
            moveTrain = !moveTrain;  // Stop if moving, resume if stopped
            break;

            // Toggle wheel rotation
            case '8':
            rotateWheel = !rotateWheel;
            break;

            //Yellow Car
            case 'Y':
            speedC1+=0.5f;
            if(speedC1>10.0f)speedC1=10.0f;
            break;

            case'y':
            speedC1-=0.5f;
            if(speedC1<0.0f)speedC1=0.0f;
            break;

            case '2':  // Toggle wheel rotation
            rotateC1 = !rotateC1;
            break;

            //Red Car

            case 'R':
            speedC2+=0.5f;
            if(speedC2>10.0f)speedC2=10.0f;
            break;

            case'r':
            speedC2-=0.5f;
            if(speedC2<0.0f)speedC2=0.0f;
            break;

            case '1':  // Toggle wheel rotation
            rotateC2 = !rotateC2;
            break;

            // Blue Car


            case 'B':
            speedC3+=0.5f;
            if(speedC3>10.0f)speedC3=10.0f;
            break;

            case'b':
            speedC3-=0.5f;
            if(speedC3<0.0f)speedC3=0.0f;
            break;

            case '3':  // Toggle wheel rotation
            rotateC3 = !rotateC3;
            break;

            //Purple Car

            case 'P':
            speedC4+=0.5f;
            if(speedC4>10.0f)speedC4=10.0f;
            break;

            case'p':
            speedC4-=0.5f;
            if(speedC4<0.0f)speedC4=0.0f;
            break;

            case '4':  // Toggle wheel rotation
            rotateC4 = !rotateC4;
            break;

            //Bus

            case 'W':
            speedC5+=0.5f;
            if(speedC5>10.0f)speedC5=10.0f;
            break;

            case'w':
            speedC5-=0.5f;
            if(speedC5<0.0f)speedC5=0.0f;
            break;

            case '5':  // Toggle wheel rotation
            rotateC5 = !rotateC5;
            break;

            // Cop car

            case 'C':
            speedC6+=0.5f;
            if(speedC6>10.0f)speedC6=10.0f;
            break;

            case'c':
            speedC6-=0.5f;
            if(speedC6<0.0f)speedC6=0.0f;
            break;

            case '6':  // Toggle wheel rotation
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

            case 27:   // ESC key to exit
            exit(0);
            break;
            glutPostRedisplay();
}
}
void inIt() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-350.0f, 350.0f,0.0f, 350.0f);
    glMatrixMode(GL_MODELVIEW);
}
int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowSize(320, 320);
        glutInitWindowPosition(100,100);
	glutCreateWindow("Transition Animation");
	inIt();

	glutDisplayFunc(Scene1);
	//Update from Scene1
	glutTimerFunc(20, update_cloud, 0);
    glutTimerFunc(20, update_Train, 0);
    glutTimerFunc(20, update_angle_wheel, 0);
    glutTimerFunc(20, update_aircraft, 0);

    //Update from Scene2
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

	glutKeyboardFunc(keyboard);
	glutMouseFunc(mouse);


	glutMainLoop();
	return 0;
}

