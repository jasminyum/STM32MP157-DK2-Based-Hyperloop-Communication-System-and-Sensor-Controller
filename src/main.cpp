#include <iostream>

#include "../inc/client_handler.h"
#include "../inc/motor_controller.h"
#include "../inc/bms_controller.h"

int main()
{
    MotorController motorController;
    motorController.initialize(1000000, "/dev/ttyACM0");

    BmsController bmsController;

    ClientHandler clientHandler(motorController, bmsController);
    clientHandler.start_server(5562);

    // This will never be reached
    motorController.getSmSt().end();
    std::cout << "Server stopped." << std::endl;
}