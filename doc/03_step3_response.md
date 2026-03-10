# 📚 STEP 3: HTTPレスポンスを返す（60分）

## このステップでやること

ブラウザにちゃんとHTMLを返す。初めてブラウザにページが表示される瞬間！

## 知識: HTTPレスポンスの構造

```
HTTP/1.1 200 OK\r\n          ← ステータス行
Content-Type: text/html\r\n  ← ヘッダー
Content-Length: 42\r\n       ← ヘッダー
\r\n                          ← 空行（必須！）
<html>...</html>              ← ボディ
```

**ポイント**: ヘッダーとボディの区切りは `\r\n\r\n`（空行）。これを忘れるとブラウザが解釈できない。

## レスポンス送信関数を書く

```c
void send_response(int client_fd, int status_code, const char *status_text,
                   const char *content_type, const char *body) {
    char header[4096];
    int body_len = strlen(body);

    snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n",                  // ← この空行が超重要！
        status_code, status_text, content_type, body_len
    );

    send(client_fd, header, strlen(header), 0);
    send(client_fd, body, body_len, 0);
}
```

## メインループで呼び出す

```c
// recv() の後に追加:
const char *html =
    "<!DOCTYPE html>\n"
    "<html lang='ja'><head><meta charset='UTF-8'><title>自作サーバー</title></head>\n"
    "<body><h1>🎉 動いた！</h1><p>C言語製HTTPサーバーです。</p></body>\n"
    "</html>\n";

send_response(client_fd, 200, "OK", "text/html; charset=UTF-8", html);
```

## コンパイル・実行

ブラウザで `http://localhost:8080` を開く。HTMLが表示されたら成功！

## 🔍 解説: `Content-Length` の重要性

なぜボディのバイト数を事前に伝える必要があるか？  
→ ブラウザは「どこまで読めばいいか」を知らないから。  
`Content-Length` がないと、ブラウザはずっと待ち続ける（タイムアウトまで）。

## 🔍 解説: PHPヘッダーとの対比

```php
// PHPでのヘッダー送信
header('Content-Type: text/html; charset=UTF-8');
header('X-Custom: value');
echo "<html>...</html>";
```

PHPの `header()` は、内部でこの `\r\n` 区切りのテキストを組み立てて送っていた。

## ✅ チェックポイント

- [ ] ブラウザにHTMLが表示される
- [ ] ブラウザの開発者ツール（Network タブ）でステータス200が確認できる
- [ ] レスポンスヘッダーに `Content-Type` が表示される

---

前のステップ: [STEP 2: HTTPリクエストを読む](02_step2_request.md) | 次のステップ: [STEP 4: URLルーティングを実装する](04_step4_routing.md)
