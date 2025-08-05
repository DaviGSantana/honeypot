#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 2222
#define BUFFER_SIZE 1024
#define LOG_FILE "logs/log.txt"

void log_attempt(const char *ip, const char *username, const char *password) {
    FILE *log = fopen(LOG_FILE, "a");
    if (!log) {
        perror("Erro ao abrir o arquivo de log");
        return;
    }

    time_t now = time(NULL);
    char *timestamp = ctime(&now);
    timestamp[strlen(timestamp) - 1] = '\0';

    fprintf(log, "[%s] Tentativa de login - IP: %s | Usuário: %s | Senha: %s\n", timestamp, ip, username, password);
    fclose(log);
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    mkdir("logs", 0755);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Erro ao criar socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Erro ao fazer bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Erro ao escutar");
        exit(EXIT_FAILURE);
    }

    printf("[*] Honeypot ativo na porta %d...\n", PORT);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen);
        if (client_fd < 0) {
            perror("Erro ao aceitar conexão");
            continue;
        }

        char *ip = inet_ntoa(client_addr.sin_addr);
        printf("[+] Conexão recebida de %s\n", ip);

        send(client_fd, "login: ", 7, 0);
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        buffer[strcspn(buffer, "\r\n")] = 0;
        char username[BUFFER_SIZE];
        strncpy(username, buffer, BUFFER_SIZE);

        send(client_fd, "password: ", 10, 0);
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        buffer[strcspn(buffer, "\r\n")] = 0;
        char password[BUFFER_SIZE];
        strncpy(password, buffer, BUFFER_SIZE);

        log_attempt(ip, username, password);

        send(client_fd, "Login incorreto.\n", 17, 0);
        close(client_fd);
    }

    return 0;
}
