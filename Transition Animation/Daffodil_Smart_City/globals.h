#ifndef GLOBALS_H
#define GLOBALS_H

#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <cmath>
#include <ctime>

// --- Global Variables (Extern Declarations) ---
extern float _move_Cloud, _move_Train, angle, _move_aircraft, speed_AC;
extern bool Day, mt, rotation, isDay;
extern float _move_cloud, _move_car_1, _move_car_2, _move_car_3, _move_car_4, _move_car_5, _move_car_6, _move_train;
extern float _move_Pedestrian, ped_leg_angle, _move_Pedestrian_RtoL, ped_leg_angle_RtoL;
extern float celestial_angle;
extern bool fastForward;
extern float angle_Train, angleC1, angleC2, angleC3, angleC4, angleC5, angleC6;
extern bool moveTrain, rotateWheel;
extern bool rotateC1, rotateC2, rotateC3, rotateC4, rotateC5, rotateC6;
extern float speedC1, speedC2, speedC3, speedC4, speedC5, speedC6;
extern float fadeS1, fadeS2, currentFade;

// --- Function Prototypes ---
void Scene1();
void Scene2();
void callScene2(int x);

// rocky.cpp
void inIt();
void renderText(float x, float y, const char *text);
void Circle(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B);
void dimCircle(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B);

// shuvo.cpp
void drawSkyGradient();
void stars();
void cloud1();
void cloud2();
void cloud3();
void cloud4();
void cloud5();
void cloud6();
void cloud_1();
void cloud_2();
void cloud_3();
void cloud_4();
void cloud_5();
void mountain();
void building1();
void building2();
void building3();
void building4();
void building5();
void Building_1();
void Building_2();
void Building_3();
void Building_4();
void Building_5();
void Building_6();
void Building_7();
void Building_8();
void St_Building_1();
void St_Building_3();
void St_Building_4();
void tree1();
void tree2();
void trainLine();
void road();
void lane_marks();
void grass();
void railCross();

// saad.cpp
void aircraft(float x, float y, float z);
void car1(float carX, float carY, float wheelAngle);
void car2(float car2X, float car2Y, float wheel2Angle);
void car3(float car3X, float car3Y, float wheel3Angle);
void car4(float car4X, float car4Y, float wheel4Angle);
void car5(float car5X, float car5Y, float wheel5Angle);
void car6(float car6X, float car6Y, float wheel6Angle);
void Train(float trainX, float trainY, float wheeltAngle);
void trainS2(float trainX, float trainY, float wheeltAngle);
void Wheel_Structure(float xl2, float yl2, float r1, float L, GLubyte R, GLubyte G, GLubyte B, float WheelAngle);
void rail_track();

// mridul.cpp
void drawPedestrian(float x, float y, GLubyte r, GLubyte g, GLubyte b, float leg_offset);
void Sun();
void Moon();
void sun();
void moon();
void update_fades(int value);
void update_Clouds(int value);
void update_cloud(int value);
void update_car_1(int value);
void update_car_2(int value);
void update_car_3(int value);
void update_car_4(int value);
void update_car_5(int value);
void update_car_6(int value);
void update_train(int value);
void update_Train(int value);
void update_pedestrian(int value);
void update_pedestrian_RtoL(int value);
void update_aircraft(int value);
void update_celestial(int value);
void update_angle_c1(int value);
void update_angle_c2(int value);
void update_angle_c3(int value);
void update_angle_c4(int value);
void update_angle_c5(int value);
void update_angle_c6(int value);
void update_angle_train(int value);
void update_angle_wheel(int value);

// opu.cpp
void dimColor(GLubyte r, GLubyte g, GLubyte b);
void drawHeadlight(float startX, float startY, float length, float spread, bool pointingRight);
void CircleGlow(float xl, float yl, float r, GLubyte R, GLubyte G, GLubyte B);
void renderStationLamp(float x);
void renderStationLampLeft(float x);
void renderCityLamp(float x);
void St_Building_2();
void keyboard(unsigned char key, int x, int y);
void mouse(int button, int state, int x, int y);

#endif