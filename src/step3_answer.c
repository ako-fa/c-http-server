/*
 * STEP 3 完成形: ブラウザにちゃんとHTMLを返す
 * HTTPレスポンスの構造: ステータス行 + ヘッダー + 空行 + ボディ
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 5
#define BUF_SIZE 4096

/* HTTPレスポンスを送信する関数 */
void send_response(int client_fd, int status_code, const char *status_text,
                   const char *content_type, const char *body) {
    char header[BUF_SIZE];
    int body_len = strlen(body);

    /* ステータス行 + ヘッダー + 空行 */
    snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n",
        status_code, status_text, content_type, body_len
    );

    send(client_fd, header, strlen(header), 0);
    send(client_fd, body, body_len, 0);
}

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in server_addr;
    char buf[BUF_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family      = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port        = htons(PORT);

    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_fd, BACKLOG);

    printf("サーバー起動！ http://localhost:%d にアクセスしよう\n", PORT);

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        ssize_t n = recv(client_fd, buf, BUF_SIZE - 1, 0);
        if (n > 0) {
            buf[n] = '\0';
            printf("リクエスト受信:\n%.80s...\n\n", buf);
        }

        /* HTMLを返す */
        const char *html =
            "<!DOCTYPE html>\n"
            "<html lang='ja'>\n"
            "<head>\n"
            "  <meta charset='UTF-8'>\n"
            "  <title>自作HTTPサーバー</title>\n"
            "  <style>\n"
            "    body { font-family: sans-serif; max-width: 600px; margin: 50px auto; }\n"
            "    h1 { color: #333; }\n"
            "    .badge { background: #4CAF50; color: white; padding: 4px 12px; border-radius: 4px; }\n"
            "  </style>\n"
            "</head>\n"
            "<body>\n"
            "  <h1>🎉 自作HTTPサーバー</h1>\n"
            "  <p><span class='badge'>動いた！</span></p>\n"
            "  <p>このHTMLはC言語で書かれたサーバーが返しています。</p>\n"
            "</body>\n"
            "</html>\n";

        send_response(client_fd, 200, "OK", "text/html; charset=UTF-8", html);
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
