#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <iostream>
#include <regex>
#include <string>
#include <chrono>
#include <thread>

#include "motor_controller.h"
#include "bms_controller.h"

class CommandHandler
{
public:
    explicit CommandHandler(MotorController& motorController, BmsController& bmsController);
    static void handle_command(const std::string& data, MotorController& motorController, BmsController& bmsController);

private:
    MotorController& motorController;
    BmsController& bmsController;
};

#endif // COMMAND_HANDLER_H
