# 📚 STEP 5: fork() でマルチプロセス対応（60分）

## このステップでやること

**問題**: 今のサーバーは一度に1人しかさばけない。  
`accept()` → 処理 → `close()` という順番なので、処理中は他の接続を待たせてしまう。

**解決策**: `fork()` でリクエストごとに子プロセスを作る。

## 知識: fork() とは

```
親プロセス
│
├─ accept() で接続を受け付ける
│
└─ fork() を呼ぶ
   ├── 親プロセス (pid > 0): client_fd を閉じて、次の accept() へ
   └── 子プロセス (pid == 0): server_fd を閉じて、リクエストを処理して exit()
```

`fork()` を呼ぶと**プロセスが2つに分裂する**。  
同じコードの同じ場所から実行が継続されるが、`fork()` の戻り値が異なる:
- 親プロセス: 子のPID（正の整数）
- 子プロセス: `0`
- エラー: `-1`

## コード

```c
#include <sys/wait.h>
#include <signal.h>

/* ゾンビプロセスを防ぐ（重要！） */
void sigchld_handler(int sig) {
    (void)sig;
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(void) {
    // ...省略...

    signal(SIGCHLD, sigchld_handler);  // ← main() の最初に追加

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork");
            close(client_fd);

        } else if (pid == 0) {
            /* 子プロセス */
            close(server_fd);      // 子はserver_fdを使わない
            handle_client(client_fd);
            close(client_fd);
            exit(0);               // 処理したら終了

        } else {
            /* 親プロセス */
            close(client_fd);      // 親はclient_fdを使わない
            // 次の accept() へ戻る
        }
    }
}
```

## 🔍 解説: ゾンビプロセスとは

子プロセスが `exit()` しても、親が `wait()` で回収しないと  
プロセステーブルに死骸（ゾンビ）として残り続ける。  
`SIGCHLD` シグナルを使って非同期に回収することで、ゾンビを防ぐ。

## 動作確認

```bash
# 別ターミナルから複数の curl を同時に投げる
curl http://localhost:8080/ &
curl http://localhost:8080/about &
curl http://localhost:8080/hello?name=Test &
wait
```

ログに異なる `PID` が表示されれば、別プロセスで処理されている証拠。

## ✅ チェックポイント

- [ ] ログに `[PID:xxx]` が表示される
- [ ] 複数の `curl` を同時に投げてもちゃんと応答が返る
- [ ] `ps aux | grep server` でプロセスを確認できる

---

前のステップ: [STEP 4: URLルーティングを実装する](04_step4_routing.md) | 次のステップ: [完成・動作確認](06_final.md)
