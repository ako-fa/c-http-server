/*
 * STEP 5 完成形: fork() でマルチプロセス対応した本格HTTPサーバー
 * 複数のブラウザタブから同時アクセスしても処理できる
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <signal.h>
#include <time.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 8192

/* ゾンビプロセスを防ぐシグナルハンドラ */
void sigchld_handler(int sig) {
    (void)sig;
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void send_response(int fd, int code, const char *status,
                   const char *ctype, const char *body) {
    char header[1024];
    /* 現在時刻をHTTP-dateフォーマットで */
    time_t now = time(NULL);
    struct tm *t = gmtime(&now);
    char date_str[64];
    strftime(date_str, sizeof(date_str), "%a, %d %b %Y %H:%M:%S GMT", t);

    snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Date: %s\r\n"
        "Server: MyCServer/1.0\r\n"
        "Connection: close\r\n"
        "\r\n",
        code, status, ctype, strlen(body), date_str);
    send(fd, header, strlen(header), 0);
    send(fd, body, strlen(body), 0);
}

void parse_request_line(const char *buf, char *method, char *path) {
    sscanf(buf, "%15s %255s", method, path);
}

int get_query_param(const char *path, const char *key, char *value, int vlen) {
    const char *q = strchr(path, '?');
    if (!q) return 0;
    q++;
    char search[128];
    snprintf(search, sizeof(search), "%s=", key);
    const char *p = strstr(q, search);
    if (!p) return 0;
    p += strlen(search);
    int i = 0;
    while (*p && *p != '&' && i < vlen - 1) value[i++] = *p++;
    value[i] = '\0';
    return 1;
}

/* 子プロセスでリクエストを処理 */
void handle_client(int client_fd) {
    char buf[BUF_SIZE];
    char method[16], path[256], route[256];

    ssize_t n = recv(client_fd, buf, BUF_SIZE - 1, 0);
    if (n <= 0) return;
    buf[n] = '\0';

    parse_request_line(buf, method, path);

    strncpy(route, path, sizeof(route));
    char *q = strchr(route, '?');
    if (q) *q = '\0';

    printf("[PID:%d] [%s] %s\n", getpid(), method, path);

    if (strcmp(route, "/") == 0) {
        send_response(client_fd, 200, "OK", "text/html; charset=UTF-8",
            "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
            "<title>自作サーバー</title>"
            "<style>"
            "body{font-family:sans-serif;max-width:700px;margin:50px auto;line-height:1.6;}"
            "h1{color:#2c3e50;border-bottom:3px solid #3498db;padding-bottom:8px;}"
            "nav{background:#f8f9fa;padding:12px 20px;border-radius:8px;margin:20px 0;}"
            "nav a{margin-right:20px;color:#3498db;text-decoration:none;font-weight:bold;}"
            "nav a:hover{text-decoration:underline;}"
            ".card{background:#fff;border:1px solid #ddd;border-radius:8px;padding:20px;margin:12px 0;"
            "box-shadow:0 2px 4px rgba(0,0,0,0.1);}"
            ".tag{background:#3498db;color:#fff;padding:2px 8px;border-radius:4px;font-size:0.85em;}"
            "</style></head><body>"
            "<h1>🚀 自作 HTTP サーバー</h1>"
            "<nav><a href='/'>Home</a><a href='/about'>About</a>"
            "<a href='/hello?name=World'>Hello</a><a href='/api/time'>API</a></nav>"
            "<div class='card'><span class='tag'>C言語製</span>"
            "<p>このページはC言語のソケットAPIだけで動いています。</p>"
            "<p>フレームワーク・ライブラリ一切なし！</p></div>"
            "<div class='card'><h3>📚 このサーバーの機能</h3><ul>"
            "<li>TCPソケット通信</li><li>HTTPリクエスト解析</li>"
            "<li>URLルーティング</li><li>クエリパラメータ</li>"
            "<li>fork()マルチプロセス</li><li>JSON API</li></ul></div>"
            "</body></html>");

    } else if (strcmp(route, "/about") == 0) {
        send_response(client_fd, 200, "OK", "text/html; charset=UTF-8",
            "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
            "<title>About</title>"
            "<style>body{font-family:sans-serif;max-width:700px;margin:50px auto;line-height:1.6;}"
            "nav{background:#f8f9fa;padding:12px 20px;border-radius:8px;margin:20px 0;}"
            "nav a{margin-right:20px;color:#3498db;text-decoration:none;font-weight:bold;}"
            "table{width:100%;border-collapse:collapse;}"
            "th,td{border:1px solid #ddd;padding:10px;text-align:left;}"
            "th{background:#3498db;color:#fff;}"
            "tr:nth-child(even){background:#f8f9fa;}</style>"
            "</head><body>"
            "<h1>📖 About</h1>"
            "<nav><a href='/'>Home</a><a href='/about'>About</a>"
            "<a href='/hello?name=World'>Hello</a><a href='/api/time'>API</a></nav>"
            "<h2>使用技術</h2>"
            "<table><tr><th>項目</th><th>内容</th></tr>"
            "<tr><td>言語</td><td>C言語 (C99)</td></tr>"
            "<tr><td>ソケット</td><td>POSIX Socket API</td></tr>"
            "<tr><td>並行処理</td><td>fork() マルチプロセス</td></tr>"
            "<tr><td>プロトコル</td><td>HTTP/1.1</td></tr>"
            "<tr><td>ライブラリ</td><td>標準ライブラリのみ</td></tr>"
            "</table></body></html>");

    } else if (strcmp(route, "/hello") == 0) {
        char name[64] = "World";
        get_query_param(path, "name", name, sizeof(name));
        char body[2048];
        snprintf(body, sizeof(body),
            "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
            "<title>Hello</title>"
            "<style>body{font-family:sans-serif;max-width:700px;margin:50px auto;}"
            "nav{background:#f8f9fa;padding:12px 20px;border-radius:8px;margin:20px 0;}"
            "nav a{margin-right:20px;color:#3498db;text-decoration:none;font-weight:bold;}"
            ".big{font-size:3em;color:#27ae60;margin:30px 0;}"
            "form{margin:20px 0;} input{padding:8px;font-size:1em;border:1px solid #ddd;border-radius:4px;}"
            "button{padding:8px 20px;background:#3498db;color:#fff;border:none;border-radius:4px;"
            "cursor:pointer;font-size:1em;}</style></head><body>"
            "<h1>👋 Hello!</h1>"
            "<nav><a href='/'>Home</a><a href='/about'>About</a>"
            "<a href='/hello?name=World'>Hello</a><a href='/api/time'>API</a></nav>"
            "<p class='big'>こんにちは、%s さん！</p>"
            "<form action='/hello' method='get'>"
            "  <input type='text' name='name' placeholder='名前を入力' value='%s'>"
            "  <button type='submit'>送信</button>"
            "</form>"
            "</body></html>",
            name, name);
        send_response(client_fd, 200, "OK", "text/html; charset=UTF-8", body);

    } else if (strcmp(route, "/api/time") == 0) {
        /* JSON APIエンドポイント */
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        char json[512];
        snprintf(json, sizeof(json),
            "{\n"
            "  \"status\": \"ok\",\n"
            "  \"server\": \"MyCServer/1.0\",\n"
            "  \"pid\": %d,\n"
            "  \"timestamp\": %ld,\n"
            "  \"datetime\": \"%04d-%02d-%02d %02d:%02d:%02d\"\n"
            "}",
            getpid(), now,
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec);
        send_response(client_fd, 200, "OK", "application/json", json);

    } else {
        send_response(client_fd, 404, "Not Found", "text/html; charset=UTF-8",
            "<!DOCTYPE html><html lang='ja'><head><meta charset='UTF-8'>"
            "<title>404</title>"
            "<style>body{font-family:sans-serif;max-width:700px;margin:50px auto;text-align:center;}"
            ".code{font-size:8em;color:#e74c3c;margin:0;}"
            "a{color:#3498db;}</style></head><body>"
            "<p class='code'>404</p>"
            "<h2>ページが見つかりません</h2>"
            "<a href='/'>← トップへ戻る</a>"
            "</body></html>");
    }
}

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in addr;

    /* SIGCHLDハンドラ登録（ゾンビプロセス防止） */
    signal(SIGCHLD, sigchld_handler);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(PORT);

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, BACKLOG);

    printf("====================================\n");
    printf("  MyCServer/1.0 起動！\n");
    printf("  http://localhost:%d\n", PORT);
    printf("====================================\n\n");

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) { perror("accept"); continue; }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            close(client_fd);
        } else if (pid == 0) {
            /* 子プロセス: リクエスト処理して終了 */
            close(server_fd);
            handle_client(client_fd);
            close(client_fd);
            exit(0);
        } else {
            /* 親プロセス: client_fdを閉じて次の接続を待つ */
            close(client_fd);
        }
    }

    close(server_fd);
    return 0;
}
