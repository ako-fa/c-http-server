# 📚 STEP 1: TCP接続を受け付ける（45分）

## このステップでやること

「接続が来た！」とターミナルに表示するだけのサーバーを作る。  
ブラウザにはまだ何も返さなくてOK。

## 知識: ソケットとは

**ソケット** = ネットワーク通信のための「窓口」。  
PHPでいうところの `stream_socket_server()` が内部でやっていること、その仕組みそのものだ。

```
socket()  → 窓口を作る
bind()    → 窓口に住所（ポート番号）を割り当てる
listen()  → 「接続を受け付けるよ」と宣言する
accept()  → 実際に来た接続を受け入れる（ここで処理が止まる）
```

## コード

`server.c` に以下を書いてみよう:

```c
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

    /* ポートの再利用を許可（開発中に何度も起動し直すため） */
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    /* ② アドレスとポートを紐付け */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family      = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port        = htons(PORT);  // ← htons() に注目！

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }
    printf("[OK] ポート %d にバインド完了\n", PORT);

    /* ③ 接続待ち */
    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen");
        exit(1);
    }
    printf("[OK] 接続待機中... http://localhost:%d にアクセスしてみよう\n\n", PORT);

    /* ④ メインループ */
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        printf("接続が来た！ クライアントIP: %s\n", client_ip);

        close(client_fd);
    }

    close(server_fd);
    return 0;
}
```

## コンパイル・実行

```bash
gcc -Wall -o server server.c && ./server
```

ブラウザで `http://localhost:8080` を開く。ターミナルに何が表示されるか確認しよう。

## 🔍 解説: `htons()` とはなにか

`htons` = **H**ost **TO** **N**etwork **S**hort  
CPUはリトルエンディアン（小さいバイトが先）だが、ネットワークはビッグエンディアン（大きいバイトが先）。  
`8080` という数値を正しいバイト順序に変換している。これを忘れるとポート番号がめちゃくちゃになる。

```
8080 (10進数) = 0x1F90 (16進数)
リトルエンディアン: 90 1F  ← CPUのメモリ上
ビッグエンディアン: 1F 90  ← ネットワーク上
```

## ✅ チェックポイント

- [ ] `接続が来た！` がターミナルに表示される
- [ ] ブラウザのアドレスバーで2〜3回リロードすると複数回表示される
- [ ] `Ctrl+C` でサーバーを止め、もう一度起動できる

---

前のステップ: [環境セットアップ](00_setup.md) | 次のステップ: [STEP 2: HTTPリクエストを読む](02_step2_request.md)
