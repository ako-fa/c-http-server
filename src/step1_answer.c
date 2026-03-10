/*
 * STEP 1 完成形: TCPソケットで接続を受け付けるだけのサーバー
 * ブラウザから接続すると、ターミナルに「接続が来た！」と表示される
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5

int main(void) {
    int server_fd;
    int client_fd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    /* ① ソケット作成 */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }
    printf("[OK] ソケット作成完了 (fd=%d)\n", server_fd);

    /* ポートの再利用を許可（開発中に便利） */
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    /* ② アドレスとポートを紐付け（bind） */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family      = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;  /* 全インターフェースで受け付ける */
    server_addr.sin_port        = htons(PORT); /* ホストバイトオーダー→ネットワークバイトオーダー */

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }
    printf("[OK] ポート %d にバインド完了\n", PORT);

    /* ③ 接続待ち状態にする（listen） */
    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }
    printf("[OK] 接続待機中... http://localhost:%d にアクセスしてみよう\n\n", PORT);

    /* ④ メインループ: 接続が来るたびに受け付ける */
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        /* 接続元のIPアドレスを表示 */
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        printf("接続が来た！ クライアントIP: %s\n", client_ip);

        /* この段階ではまだ何も返さずに接続を閉じる */
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
