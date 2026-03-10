/*
 * STEP 4 完成形: URLによるルーティング
 * /       → トップページ
 * /about  → Aboutページ
 * /hello  → クエリパラメータを読んで挨拶（?name=Taro）
 * それ以外 → 404
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 5
#define BUF_SIZE 8192

void send_response(int fd, int code, const char *status,
                   const char *ctype, const char *body) {
    char header[1024];
    snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n",
        code, status, ctype, strlen(body));
    send(fd, header, strlen(header), 0);
    send(fd, body, strlen(body), 0);
}

/* リクエストからメソッドとパスを取り出す */
void parse_request_line(const char *buf, char *method, char *path) {
    sscanf(buf, "%15s %255s", method, path);
}

/* クエリ文字列から指定キーの値を取り出す */
int get_query_param(const char *path, const char *key, char *value, int value_len) {
    const char *q = strchr(path, '?');
    if (!q) return 0;
    q++; /* '?' の次から */

    char search[128];
    snprintf(search, sizeof(search), "%s=", key);

    const char *p = strstr(q, search);
    if (!p) return 0;
    p += strlen(search);

    int i = 0;
    while (*p && *p != '&' && i < value_len - 1) {
        value[i++] = *p++;
    }
    value[i] = '\0';
    return 1;
}

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    char buf[BUF_SIZE];
    char method[16], path[256];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(PORT);

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, BACKLOG);
    printf("ルーティング対応サーバー起動！ http://localhost:%d\n", PORT);
    printf("試してみよう:\n");
    printf("  http://localhost:%d/\n", PORT);
    printf("  http://localhost:%d/about\n", PORT);
    printf("  http://localhost:%d/hello?name=Taro\n\n", PORT);

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        ssize_t n = recv(client_fd, buf, BUF_SIZE - 1, 0);
        if (n <= 0) { close(client_fd); continue; }
        buf[n] = '\0';

        parse_request_line(buf, method, path);
        printf("[%s] %s\n", method, path);

        /* パスの '?' より前だけをルーティングに使う */
        char route[256];
        strncpy(route, path, sizeof(route));
        char *q = strchr(route, '?');
        if (q) *q = '\0';

        /* ルーティング */
        if (strcmp(route, "/") == 0) {
            send_response(client_fd, 200, "OK", "text/html; charset=UTF-8",
                "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
                "<title>トップ</title>"
                "<style>body{font-family:sans-serif;max-width:600px;margin:50px auto;}"
                "nav a{margin-right:16px;}</style></head><body>"
                "<h1>🏠 トップページ</h1>"
                "<nav><a href='/'>Home</a><a href='/about'>About</a><a href='/hello?name=Taro'>Hello</a></nav>"
                "<p>C言語製HTTPサーバーへようこそ！</p>"
                "</body></html>");

        } else if (strcmp(route, "/about") == 0) {
            send_response(client_fd, 200, "OK", "text/html; charset=UTF-8",
                "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
                "<title>About</title>"
                "<style>body{font-family:sans-serif;max-width:600px;margin:50px auto;}"
                "nav a{margin-right:16px;}</style></head><body>"
                "<h1>📖 About</h1>"
                "<nav><a href='/'>Home</a><a href='/about'>About</a><a href='/hello?name=Taro'>Hello</a></nav>"
                "<p>このサーバーはC言語のソケットAPIだけで書かれています。</p>"
                "<ul><li>フレームワーク: なし</li><li>ライブラリ: なし（標準ライブラリのみ）</li></ul>"
                "</body></html>");

        } else if (strcmp(route, "/hello") == 0) {
            char name[64] = "名無し";
            get_query_param(path, "name", name, sizeof(name));

            char body[1024];
            snprintf(body, sizeof(body),
                "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
                "<title>Hello</title>"
                "<style>body{font-family:sans-serif;max-width:600px;margin:50px auto;}"
                "nav a{margin-right:16px;}.greeting{font-size:2em;color:#4CAF50;}</style></head><body>"
                "<h1>👋 Hello</h1>"
                "<nav><a href='/'>Home</a><a href='/about'>About</a><a href='/hello?name=Taro'>Hello</a></nav>"
                "<p class='greeting'>こんにちは、%s さん！</p>"
                "<p><a href='/hello?name=Hanako'>Hanakoさんに切り替える</a></p>"
                "</body></html>",
                name);
            send_response(client_fd, 200, "OK", "text/html; charset=UTF-8", body);

        } else {
            send_response(client_fd, 404, "Not Found", "text/html; charset=UTF-8",
                "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
                "<title>404</title>"
                "<style>body{font-family:sans-serif;max-width:600px;margin:50px auto;color:#999;}</style>"
                "</head><body>"
                "<h1>404 Not Found</h1>"
                "<p>そのページは存在しません。</p>"
                "<a href='/'>トップへ戻る</a>"
                "</body></html>");
        }

        close(client_fd);
    }

    close(server_fd);
    return 0;
}
