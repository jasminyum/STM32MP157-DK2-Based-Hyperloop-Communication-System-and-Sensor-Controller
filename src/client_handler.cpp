#include "../inc/client_handler.h"

ClientHandler::ClientHandler(MotorController& motorController, BmsController& bmsController)
    : motorController(motorController), bmsController(bmsController) {}

void ClientHandler::start_server(const int port)
{
    int server_socket;
    sockaddr_in server_address = {}, client_address = {};
    socklen_t client_address_len = sizeof(client_address);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        std::cerr << "Socket creation error" << std::endl;
        return;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(port);

    if (bind(server_socket, reinterpret_cast<struct sockaddr *>(&server_address), sizeof(server_address)) < 0)
    {
        std::cerr << "Bind failed" << std::endl;
        return;
    }
    std::cout << "Socket bind complete." << std::endl;

    if (listen(server_socket, 3) < 0)
    {
        std::cerr << "Listen failed" << std::endl;
        return;
    }
    std::cout << "Waiting for connections..." << std::endl;

    while (true)
    {
        int client_socket = accept(server_socket, reinterpret_cast<struct sockaddr *>(&client_address),
                                   &client_address_len);
        if (client_socket < 0)
        {
            std::cerr << "Accept failed" << std::endl;
            continue;
        }

        std::cout << "Connected to client." << std::endl;

        std::thread client_thread(&ClientHandler::handle_client, this, client_socket);
        client_thread.detach();
    }
}

void ClientHandler::handle_client(const int client_socket) const
{
    char buffer[1024] = {0};

    while (true)
    {
        const int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0)
        {
            std::cout << "Client disconnected or error occurred." << std::endl;
            break;
        }

        buffer[bytes_received] = '\0';
        std::string data(buffer);
        std::cout << "Received: " << data << std::endl;

        CommandHandler::handle_command(data, motorController, bmsController);
    }

    close(client_socket);
}
