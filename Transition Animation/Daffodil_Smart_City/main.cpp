#include "globals.h"

// --- Global Variable Instantiations ---
float _move_Cloud = 0.0f, _move_Train = 0.0f, angle = 0.0f, _move_aircraft = 0.0f, speed_AC = 1.0f;
bool Day = true, mt = true, rotation = true, isDay = true;
float _move_cloud = 0.0f, _move_car_1 = 0.0f, _move_car_2 = 0.0f, _move_car_3 = 0.0f, _move_car_4 = 0.0f, _move_car_5 = 0.0f, _move_car_6 = 0.0f, _move_train = 0.0f;
float _move_Pedestrian = -350.0f, ped_leg_angle = 0.0f;
float _move_Pedestrian_RtoL = 400.0f, ped_leg_angle_RtoL = 0.0f;
float celestial_angle = 0.0f;
bool fastForward = false;
float angle_Train = 0.0f, angleC1 = 0.0f, angleC2 = 0.0f, angleC3 = 0.0f, angleC4 = 0.0f, angleC5 = 0.0f, angleC6 = 0.0f;
bool moveTrain = true, rotateWheel = true;
bool rotateC1 = true, rotateC2 = true, rotateC3 = true, rotateC4 = true, rotateC5 = true, rotateC6 = true;
float speedC1 = 1.0f, speedC2 = 1.0f, speedC3 = 1.0f, speedC4 = 1.0f, speedC5 = 1.0f, speedC6 = 1.0f;
float fadeS1 = 0.0f, fadeS2 = 0.0f, currentFade = 0.0f;

void callScene2(int x) { glutDisplayFunc(Scene2); }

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
    grass();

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
    tree1();

    float px1 = _move_Pedestrian;
    float px2 = _move_Pedestrian + 300.0f;
    if (px2 > 450.0f)
        px2 -= 900.0f;
    float px3 = _move_Pedestrian + 600.0f;
    if (px3 > 450.0f)
        px3 -= 900.0f;

    drawPedestrian(px1, 185.0f, 50, 50, 200, 0.0f);
    drawPedestrian(px2, 195.0f, 200, 50, 50, 1.5f);
    drawPedestrian(px3, 190.0f, 50, 200, 50, 3.0f);
    drawPedestrian(_move_Pedestrian_RtoL, 192.0f, 0, 0, 0, ped_leg_angle_RtoL);

    renderCityLamp(310);
    renderCityLamp(0);
    renderCityLamp(-335);

    trainS2(_move_train, 1, angle_Train);
    car3(_move_car_3, 10, angleC3);
    car2(_move_car_2, 7, angleC2);
    car1(_move_car_1, 5, angleC1);
    car4(_move_car_4, 5, angleC4);
    car6(_move_car_6, -4, angleC6);
    car5(_move_car_5, -4, angleC5);

    glutSwapBuffers();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Daffodil Smart City - Final Architecture");
    inIt();

    glutDisplayFunc(Scene1);

    glutTimerFunc(30, update_fades, 0);
    glutTimerFunc(30, update_celestial, 0);
    glutTimerFunc(20, update_pedestrian_RtoL, 0);
    glutTimerFunc(20, update_cloud, 0);
    glutTimerFunc(20, update_Train, 0);
    glutTimerFunc(20, update_angle_wheel, 0);
    glutTimerFunc(20, update_aircraft, 0);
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
    glutTimerFunc(20, update_pedestrian, 0);

    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);

    glutMainLoop();
    return 0;
}