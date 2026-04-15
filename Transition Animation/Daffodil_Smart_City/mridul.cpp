#include "globals.h"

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

void update_Clouds(int value)
{
    _move_cloud += 0.5f;
    if (_move_cloud >= 250.0f)
        _move_cloud -= 250.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_Clouds, 0);
}
void update_cloud(int value)
{
    _move_Cloud += 0.2f;
    if (_move_Cloud > 800.0f)
        _move_Cloud = -800.0f;
    glutPostRedisplay();
    glutTimerFunc(20, update_cloud, 0);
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
    if (_move_Pedestrian >= 450.0f)
        _move_Pedestrian -= 900.0f;
    ped_leg_angle += 0.15f;
    glutPostRedisplay();
    glutTimerFunc(20, update_pedestrian, 0);
}

void update_pedestrian_RtoL(int value)
{
    _move_Pedestrian_RtoL -= 1.2f;
    if (_move_Pedestrian_RtoL <= -450.0f)
        _move_Pedestrian_RtoL += 900.0f;
    ped_leg_angle_RtoL += 0.25f;
    glutPostRedisplay();
    glutTimerFunc(20, update_pedestrian_RtoL, 0);
}

void update_celestial(int value)
{
    float speed = fastForward ? 0.025f : 0.0015f;
    celestial_angle += speed;
    if (celestial_angle >= 6.28318f)
        celestial_angle -= 6.28318f;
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
        angle_Train += (1.8f / 4.0f) * 57.295f;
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