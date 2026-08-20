#include "../inc/bms_controller.h"

BmsController::BmsController() = default;

void BmsController::hucre_dengele()
{
    std::cout << "Hucre dengeleme islemi baslatildi." << std::endl;
}

void BmsController::reset_bms()
{
    std::cout << "BMS sifirlaniyor..." << std::endl;
}

void BmsController::fet_start()
{
    std::cout << "FET baslatildi." << std::endl;
}

void BmsController::fet_close()
{
    std::cout << "FET kapatildi." << std::endl;
}

void BmsController::sleep_mode()
{
    std::cout << "BMS uyku moduna gecti." << std::endl;
}

void BmsController::close_sleep()
{
    std::cout << "BMS uyku modundan cikti." << std::endl;
}

void BmsController::reset_alarm()
{
    std::cout << "Alarm sıfırlanıyor..." << std::endl;
}
