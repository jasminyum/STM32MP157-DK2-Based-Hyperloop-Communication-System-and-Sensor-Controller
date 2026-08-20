#include "../inc/command_handler.h"

CommandHandler::CommandHandler(MotorController& motorController, BmsController& bmsController)
    : motorController(motorController), bmsController(bmsController) {}


void CommandHandler::handle_command(const std::string &data, MotorController& motorController, BmsController& bmsController)
{
    if (data.compare(0, 12, "CMD+CONTOPEN") == 0)
    {
        motorController.kontaktor_ac();
    }
    else if (data.compare(0, 10, "CMD+SETBRK") == 0)
    {
        motorController.setFren();
    }
    else if (data.compare(0, 10, "CMD+RSTBRK") == 0)
    {
        motorController.cancelFren();
    }
    else if (data.compare(0, 13, "CMD+CONTCLOSE") == 0)
    {
        motorController.kontaktor_kapat();
    }
    else if (data.compare(0, 9, "CMD+EMERG") == 0)
    {
        motorController.acil();
    }
    else if (data.compare(0, 9, "CMD+LEVST") == 0)
    {
        motorController.lev_baslat();
    }
    else if (data.compare(0, 10, "CMD+MTRSTP") == 0)
    {
        motorController.dev_lev(0);
    }
    else if (data.compare(0, 7, "CMD+MTR") == 0)
    {
        motorController.start_datalink();
    }
    else if (data.compare(0, 9, "CMD+CRNT=") == 0)
    {
        try
        {
            const std::regex pattern("CMD\\+CRNT=([-]?\\d+)");

            if (std::smatch match; std::regex_search(data, match, pattern))
            {
                const int current = std::stoi(match[1].str());

                if (current <= 10)
                {
                    motorController.dev_lev(0);
                } 
                else if (current >= 20) 
                {
                    motorController.dev_lev(30);
                } 
                else
                {
                    motorController.dev_lev(47);
                }
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    else if (data.compare(0, 8, "CMD+LEV=") == 0)
    {
        try
        {
            const std::regex pattern("CMD\\+LEV=([-]?\\d+)");

            if (std::smatch match; std::regex_search(data, match, pattern))
            {
                const int lev_mesafe = std::stoi(match[1].str());
                motorController.setMotorPosition(lev_mesafe);
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    else if (data.compare(0, 8, "CMD+DEV=") == 0)
    {
        try
        {
            const std::regex pattern("CMD\\+DEV=([-]?\\d+)");
    
            if (std::smatch match; std::regex_search(data, match, pattern))
            {
                const int duty_cycle = std::stoi(match[1].str());
                
                if (duty_cycle < 0)
                {
                    motorController.back();
                    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); // 3s bekle
                }
                else if (duty_cycle > 0)
                {
                    motorController.forward();
                    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); // 3s bekle
                }
                
                motorController.dev_lev(std::abs(duty_cycle));
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    else if (data.compare(0, 8, "CMD+RPM=") == 0)
    {
        try
        {
            const std::regex pattern("CMD\\+RPM=([-]?\\d+)");

            if (std::smatch match; std::regex_search(data, match, pattern))
            {
                const int rpm = std::stoi(match[1].str());
                
                if (rpm < 0)
                {
                    motorController.back();
                    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); // 3s bekle
                }
                else if (rpm > 0)
                {
                    motorController.forward();
                    std::this_thread::sleep_for(std::chrono::milliseconds(3000)); // 3s bekle
                }
                
                const int rpm_new = rpm / 90;
                motorController.dev_lev(std::abs(rpm_new));
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what() << std::endl;
        }
    }
    // BMS komutlari
    else if (data.compare(0, 14, "CMD+HUCREDENGL") == 0)
    {
        bmsController.hucre_dengele();
    }
    else if (data.compare(0, 13, "CMD+RESETBMS") == 0)
    {
        bmsController.reset_bms();
    }
    else if (data.compare(0, 11, "CMD+FETSTART") == 0)
    {
        bmsController.fet_start();
    }
    else if (data.compare(0, 10, "CMD+FETCLOSE") == 0)
    {
        bmsController.fet_close();
    }
    else if (data.compare(0, 12, "CMD+SLEEPMODE") == 0)
    {
        bmsController.sleep_mode();
    }
    else if (data.compare(0, 12, "CMD+CLOSESLEEP") == 0)
    {
        bmsController.close_sleep();
    }
    else if (data.compare(0, 13, "CMD+RESETALARM") == 0)
    {
        bmsController.reset_alarm();
    }
}