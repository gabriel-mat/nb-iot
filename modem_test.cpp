#include <iostream>
#include <fcntl.h>   // open()
#include <unistd.h>  // read(), write(), close()
#include <termios.h> // termios, tcgetattr(), tcsetattr()
#include <cstring>   // memset()

int main()
{
    int fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY); // posteriormente, a porta serial deveria ser identificada

    std::string final = "\r\n";

    if (fd == -1)
    {
        perror("Error");
        return 1;
    }

    struct termios opt;  // variável de configuração
    tcgetattr(fd, &opt); // armazena o fd na config

    // definição do baud rate (fixo do modem)
    cfsetispeed(&opt, B115200);
    cfsetospeed(&opt, B115200);

    opt.c_cflag |= (CLOCAL | CREAD); // ignora controle de modem (handshake) | habilita leitura/escrita
    opt.c_cflag &= ~PARENB;          // sem paridade, padrão
    opt.c_cflag &= ~CSTOPB;          // 1 stop bit, padrão moderno
    opt.c_cflag &= ~CSIZE;
    opt.c_cflag |= CS8;           // 8 bits
    tcsetattr(fd, TCSANOW, &opt); // aplica as configurações NOW

    // configuração análoga a "picocom -b 115200 /dev/ttyUSB0"
    // padrão 115200 8N1

    // comando AT + finalização da string (\r\n)
    std::string cmd = "AT" + final;

    // enviando comando - note que write é em C, string é char pointer
    write(fd, cmd.c_str(), cmd.size());

    char buffer[256];
    int n = read(fd, buffer, sizeof(buffer)); // retorna a qtd de bytes
    std::string ans;

    if (n > 0)
    {
        ans.assign(buffer, n); // pega só os n bytes válidos
        std::cout << "Resposta: " << ans << std::endl;
    }

    close(fd);
    return 0;
}