# 📚 STEP 2: HTTPリクエストを読む（45分）

## このステップでやること

ブラウザが送ってくる「HTTPリクエスト」を受け取って、ターミナルに表示する。

## 知識: HTTPリクエストの正体

ブラウザがサーバーに送ってくるのは、ただの**テキスト**だ。  
`recv()` で受け取ってそのまま `printf` で表示してみよう。

```
GET / HTTP/1.1\r\n
Host: localhost:8080\r\n
User-Agent: Mozilla/5.0 ...\r\n
Accept: text/html,...\r\n
\r\n
```

1行目が「リクエストライン」: `メソッド パス HTTPバージョン`

## コードに追加する部分

```c
#define BUF_SIZE 4096

// while ループの中、accept() の後に追加:
char buf[BUF_SIZE];
ssize_t n = recv(client_fd, buf, BUF_SIZE - 1, 0);
if (n > 0) {
    buf[n] = '\0';  // ← 文字列の終端を必ずつける！
    printf("===== 受信したHTTPリクエスト =====\n");
    printf("%s", buf);
    printf("==================================\n\n");
}
```

## コンパイル・実行して確認

ブラウザで `http://localhost:8080/hello?name=Taro` にアクセスしよう。  
ターミナルに表示される内容をじっくり読む。

## 🔍 解説: `ssize_t` と戻り値チェック

`recv()` は**受信したバイト数**を返す。  
- 正の数: 受信成功、その数だけ `buf` に書き込まれた
- `0`: 接続が切れた
- `-1`: エラー

`buf[n] = '\0'` は必須。C言語に「文字列の終わり」を教えるため。

## ✅ チェックポイント

- [ ] HTTPリクエストが表示される
- [ ] `/hello?name=Taro` にアクセスしたとき `GET /hello?name=Taro HTTP/1.1` が見える
- [ ] ブラウザが自動で `/favicon.ico` も要求していることに気づく

---

前のステップ: [STEP 1: TCP接続を受け付ける](01_step1_tcp.md) | 次のステップ: [STEP 3: HTTPレスポンスを返す](03_step3_response.md)
