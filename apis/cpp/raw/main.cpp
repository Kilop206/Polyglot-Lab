#include <cstring>  // strings no estilo C
#include <iostream> // input/output
#include <sstream>  // escrever e ler dados usando uma string
#include <string>   // permite usar strings

#ifdef _WIN32 // se o SO for Windows
    #include <winsock2.h>   // permite trabalhar com sockets
    #include <ws2tcpip.h>   // extensões específicas para TCP/IP

    #pragma comment(lb, "ws2_32.lib") // faz o MSVC usar automaticamente a biblioteca ws2_32

    using SocketType = SOCKET;                          // SocketType vira apenas SOCKET para o código
    constexpr SocketType INVALID_SOCK = INVALID_SOCKET; // INVALID_SOCK vira INVALID_SOCKET, para facilitar compreensão

    inline void closeSocket(SocketType s) {
        closesocket(s);
    }

#else
    // Cabeçalhos padrão POSIX (Linux, macOS, BSD, etc)
    #include <netinet/in.h> // estruturas de endereços de internet
    #include <sys/socket.h> // funções de socket
    #include <unistd.h>     // fechar descritores de socket

    using SocketType = int; // SocketType é apenas um número inteiro
    constexpr SocketType INVALID_SOCK = -1; // funções POSIX retornam -1 quando ocorreme erros
    inline void closeSocket(SocketType s) {
        close(s);
    }
#endif

int main() {

#ifdef _WIN32
    WSADATA wsaData; // receberá os detalhes da implementação

    // inicializa o DLL do Windoskc na versão 2.2, senão, qualquer Windows falha
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Falha ao inicializar o Winsock" << std::endl;
        return 1;
    }
#endif

    SocketType server_fd = socket(AF_INET, SOCK_STREAM, 0); // IPv4, socket TCP, protocolo padrão para o SOCK_STREAM

    if (server_fd == INVALID_SOCK) {
        std::cerr << "Erro ao criar socket" << std::endl;
        return 1;
    }

    /* Configura o SO_REUSERADDR no socket, 
     * que permite reniciar o servidor imediatamente,
     * sem esperar o SO liberar conexões antigas que ficaram em estado TIME_WAIT
     */
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
                reinterpret_cast<const char*>(&opt), sizeof(opt));

    // perpara a estrutura com o endereço IP  e a porta onde o servidor vai escutar
    sockaddr_in addr{};                 // inicializa todos os campos em 0
    addr.sin_family = AF_INET;          // IPv4
    addr.sin_addr.s_addr = INADDR_ANY;  // Aceita conexões de qualquer placa de rede (0.0.0.0, localhost)

    /* htons ("Host TO Network Short") converte 80808 de bytes do processador
     * (geralmente Little Endian) para a ordem padrão de rede (Big Endian)
     */
    addr.sin_port = htons(8080);

    // vincula o socket ao endereço IP e à porta configurada
    if(bind(server_fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "Erro no bind (a porta 80808 pode já estar em uso)" << std::endl;
        closeSocket(server_fd);
        return 1;
    }

    // coloca o socket para escutar
    // 10 é o número máximo de conexões pendentes
    if (listen(server_fd, 10) < 0) {
        std::cerr << "Erro no listen" << std::endl;
        closeSocket(server_fd);
        return 1;
    }

    std::cout << "API rodando" << std::endl;

    // loop principal (aceitar -> let -> responder)
    while (true) {
        /* Bloqueia a execução até que um cliente se conecte
         * Quando conecta, retorna um novo socket exclusivo para conversar
         */
        SocketType client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd == INVALID_SOCK) continue; // se falhar, aguarda o próximo

        char buffer[4096] = {0}; // buffer de 4 KB inicializado com 0 para armazenar o texto bruto da requisição HTTP

        /* lê os bytes enviados pelo cliente, deixando 1 byte livre
         * para que a string termine com '\0' (caractere nulo) e seja segura para leitura
         */
        int bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);

        // bytes > 0 significa que o cliente enviou dados válidos
        if (bytes > 0) {
            // a primeira linha de uma requisição HTTP segue o padrão "METODO /caminho HTTP/1.1"
            // usamos istringstream para extrari as duas primeiras palavras separadas por espaço
            std::istringstream req(buffer);
            std::string method, path;
            req >> method >> path;

            std::string body;
            std::string status = "200 OK";

            if (method == "GET" && path == "/api/ping") {
                body = R"({"message":"pong","platform":")"
                #ifdef _WIN32
                       "windows"
                #elif __APPLE__
                       "macos"
                #else
                       "linux"
                #endif
                       R"("})";
            } else {
                // Qualquer outra rota ou método retorna erro HTTP 404
                status = "404 Not Found";
                body = R"({"error":"not found"})";
            }
            
            // O protocolo HTTP exige cabeçalhos separados por "\r\n" e uma linha em branco
            // ("\r\n\r\n") antes de começar o corpo (body) da mensagem.
            std::string response =
                "HTTP/1.1 " + status + "\r\n"
                "Content-Type: application/json\r\n"                         // Avisa o cliente que é JSON
                "Content-Length: " + std::to_string(body.size()) + "\r\n"    // Tamanho exato do JSON em bytes
                "Connection: close\r\n\r\n" +                                // Indica que a conexão será fechada
                body;                                                        // Conteúdo JSON

            // Envia a string completa da resposta HTTP de volta para o cliente através do socket
            send(client_fd, response.c_str(), static_cast<int>(response.size()), 0);
        }

        // Encerra a conexão com este cliente específico (o server_fd continua aberto no loop)
        closeSocket(client_fd);

    }

    closeSocket(server_fd);

#ifdef _WIN32
    // Libera os recursos alocados pela DLL do Winsock no Windows
    WSACleanup();
#endif
    return 0;
}