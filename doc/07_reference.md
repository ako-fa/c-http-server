# 📎 よく使うコマンド

```bash
# コンテナに入る
docker compose exec c-server bash

# コンパイル & 実行
gcc -Wall -o server server.c && ./server

# 別ターミナルから動作確認
curl -v http://localhost:8080/
curl -v http://localhost:8080/hello?name=World

# プロセス確認
ps aux | grep server

# ポート確認
ss -tlnp | grep 8080
```

---

# 🔖 参考: Cのポインタとアドレスの読み方

```c
// PHPでいう &$var（参照渡し）に相当するのが C のポインタ
void func(int *p) {
    *p = 42;  // ポインタが指す先の値を変更
}

int x = 0;
func(&x);   // &x = x のアドレスを渡す
printf("%d\n", x);  // 42
```

ソケット関数で `&server_addr` のように `&` を使うのは、  
「この変数のアドレスを教える（関数に書き込んでもらうため）」という意味。

---

[教材トップに戻る](../README.md)
