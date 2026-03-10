# 📚 STEP 4: URLルーティングを実装する（60分）

## このステップでやること

- `/`       → トップページ
- `/about`  → Aboutページ  
- `/hello`  → `?name=Taro` クエリパラメータを読んで挨拶
- それ以外  → 404

## リクエストラインのパース

```c
void parse_request_line(const char *buf, char *method, char *path) {
    // "GET /hello?name=Taro HTTP/1.1\r\n..." から
    // method = "GET", path = "/hello?name=Taro" を取り出す
    sscanf(buf, "%15s %255s", method, path);
}
```

## ルーティング

```c
char method[16], path[256];
parse_request_line(buf, method, path);

// パスから '?' より前だけを取り出す
char route[256];
strncpy(route, path, sizeof(route));
char *q = strchr(route, '?');
if (q) *q = '\0';  // '?' で文字列を切る

if (strcmp(route, "/") == 0) {
    send_response(client_fd, 200, "OK", "text/html; charset=UTF-8", "...トップページHTML...");

} else if (strcmp(route, "/about") == 0) {
    send_response(client_fd, 200, "OK", "text/html; charset=UTF-8", "...AboutページHTML...");

} else if (strcmp(route, "/hello") == 0) {
    char name[64] = "名無し";
    get_query_param(path, "name", name, sizeof(name));
    // name を埋め込んだHTMLを返す...

} else {
    send_response(client_fd, 404, "Not Found", "text/html; charset=UTF-8", "...404HTML...");
}
```

## クエリパラメータのパース

```c
int get_query_param(const char *path, const char *key, char *value, int value_len) {
    const char *q = strchr(path, '?');
    if (!q) return 0;
    q++; /* '?' の次から */

    char search[128];
    snprintf(search, sizeof(search), "%s=", key);  // "name=" を探す

    const char *p = strstr(q, search);
    if (!p) return 0;
    p += strlen(search);  // "Taro" の先頭まで進む

    int i = 0;
    while (*p && *p != '&' && i < value_len - 1) {
        value[i++] = *p++;  // '&' か終端まで1文字ずつコピー
    }
    value[i] = '\0';
    return 1;
}
```

## 試してみよう

```
http://localhost:8080/
http://localhost:8080/about
http://localhost:8080/hello?name=Taro
http://localhost:8080/hello?name=山田
http://localhost:8080/notfound  ← 404になる
```

## ✅ チェックポイント

- [ ] 各URLで異なるHTMLが表示される
- [ ] `?name=` の値がページに反映される
- [ ] 存在しないURLで404が返る
- [ ] 開発者ツールでステータスコードが確認できる

---

前のステップ: [STEP 3: HTTPレスポンスを返す](03_step3_response.md) | 次のステップ: [STEP 5: fork()でマルチプロセス対応](05_step5_fork.md)
