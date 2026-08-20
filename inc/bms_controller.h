#ifndef BMS_CONTROLLER_H
#define BMS_CONTROLLER_H

#include <iostream>

class BmsController
{
public:
    BmsController();

    void hucre_dengele();
    void reset_bms();
    void fet_start();
    void fet_close();
    void sleep_mode();
    void close_sleep();
    void reset_alarm();
};

#endif
