#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <iostream>
#include <regex>
#include <string>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>

#include "motor_controller.h"
#include "bms_controller.h"
#include "command_handler.h"

class ClientHandler
{
public:
    explicit ClientHandler(MotorController& motorController, BmsController& bmsController);
    void start_server(int port);

private:
    void handle_client(int client_socket) const;
    MotorController &motorController;
    BmsController& bmsController;
};

#endif //CLIENT_HANDLER_H
