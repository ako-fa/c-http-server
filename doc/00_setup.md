# 🚀 環境セットアップ（10分）

## 1. コンテナを起動してシェルに入る

```bash
# このディレクトリで実行
docker compose up -d
docker compose exec c-server bash
```

## 2. 作業ファイルを作成

```bash
# コンテナ内で
touch server.c
```

## 3. コンパイルと実行の流れを確認

```bash
# コンパイル
gcc -Wall -o server server.c

# 実行
./server

# ブラウザで http://localhost:8080 にアクセス
```

> **Makefile を使う場合:**
> ```bash
> make        # コンパイル
> make clean  # バイナリ削除
> ```

---

# 🧠 最初に読む: PHPとCの対比

あなたはPHPでWebを書いてきた。PHPの場合、Apacheやnginxがよしなにやってくれていた部分を、今回はすべて自分で書く。

| PHPの場合（Apacheが担当）      | C言語（自分で書く）                |
| ------------------------------ | ---------------------------------- |
| ポートのオープン               | `socket()` + `bind()` + `listen()` |
| クライアントからの接続受け入れ | `accept()`                         |
| リクエスト文字列の受信         | `recv()`                           |
| レスポンス送信                 | `send()`                           |
| 同時接続のハンドリング         | `fork()`                           |

---

次のステップ: [STEP 1: TCP接続を受け付ける](01_step1_tcp.md)
