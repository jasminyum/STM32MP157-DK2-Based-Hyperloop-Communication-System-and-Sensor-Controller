#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <iostream>

#include "SCServo.h"


class MotorController
{
public:
    MotorController();
    void initialize(int baudRate, const char *serialPort);
    void setStepperMotorMode(u8 id);
    void setMotorPosition(int lev_mesafe);
    void lev_baslat();
    void dev_lev(int duty_cycle) const;
    void forward();
    void back();
    void start_datalink();
    void setFren();
    void cancelFren();
    void kontaktor_ac();
    void kontaktor_kapat();
    void acil();
    SMS_STS &getSmSt();

private:
    SMS_STS sm_st;
    u8 ID[6] = {1, 2, 3, 4, 5, 6};
    u16 Speed[6] = {1000, 1000, 1000, 1000, 1000, 1000};
    u8 ACC[6] = {0, 0, 0, 0, 0, 0};
    bool is_levitasyon = false;
    bool is_geri = false;
};

#endif // MOTOR_CONTROLLER_H
