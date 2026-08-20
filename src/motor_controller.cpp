#include "../inc/motor_controller.h"


MotorController::MotorController() = default;

void MotorController::initialize(const int baudRate, const char *serialPort) // /dev/ttyACM0
{
    std::cout << "serial: " << serialPort << std::endl;
    if (!sm_st.begin(baudRate, serialPort))
    {
        std::cerr << "Failed to init sms/sts motor!" << std::endl;
        exit(1);
    }

    for (const unsigned char i: ID)
    {
        setStepperMotorMode(i);
    }
}

void MotorController::setStepperMotorMode(const u8 id)
{
    sm_st.unLockEprom(id);
    sm_st.writeByte(id, SMS_STS_MODE, 3);
    sm_st.writeWord(id, 11, 0);
    sm_st.LockEprom(id);
}

void MotorController::setMotorPosition(const int lev_mesafe)
{
    const s16 position = static_cast<s16>((lev_mesafe / 360.0) * 4095);
    s16 Position[6] = {position, position, position, position, position, position};

    sm_st.SyncWritePosEx(ID, sizeof(ID), Position, Speed, ACC);
    std::cout << "Motor pozisyonu ayarlandi: " << position << " pozisyon birimi" << std::endl;
}

void MotorController::lev_baslat()
{
    is_levitasyon = true;
    std::cout << "Levitasyon motorlari hazir..." << std::endl;
}

void MotorController::start_datalink()
{
    std::cout << "Datalink baglantisi ok..." << std::endl;
}

void MotorController::back()
{
    std::cout << "Arac geri gelmek icin ayarlandi." << std::endl;
}

void MotorController::forward()
{
    std::cout << "Arac ileri gitmek icin ayarlandi." << std::endl;
}

void MotorController::dev_lev(const int duty_cycle) const
{
    if (is_levitasyon)
    {
        std::cout << "Duty: " << duty_cycle << std::endl;
    }
}

void MotorController::setFren()
{
    std::cout << "Fren yapildi." << std::endl;
}

void MotorController::cancelFren()
{
    std::cout << "Fren geri cekildi." << std::endl;
}

void MotorController::kontaktor_ac()
{
    std::cout << "Kontaktor acildi." << std::endl;
}

void MotorController::kontaktor_kapat()
{
    std::cout << "Kontaktor kapatildi." << std::endl;
}

void MotorController::acil()
{
    std::cout << "Acil durdurma yapildi." << std::endl;
}

SMS_STS &MotorController::getSmSt()
{
    return sm_st;
}