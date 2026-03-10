# 🎉 完成！ 動作確認まとめ

最終的なサーバーが持つ機能:

| URL                                     | 内容                      |
| --------------------------------------- | ------------------------- |
| `http://localhost:8080/`                | トップページ              |
| `http://localhost:8080/about`           | Aboutページ（スペック表） |
| `http://localhost:8080/hello?name=Taro` | 名前付き挨拶              |
| `http://localhost:8080/api/time`        | JSON API（現在時刻）      |
| その他                                  | 404ページ                 |

```bash
# JSONの確認
curl -s http://localhost:8080/api/time | python3 -m json.tool
```

---

# 🧩 チャレンジ課題（余裕があれば）

## Easy
- `/api/time` に加えて `/api/echo?msg=hello` を作る（メッセージをJSONで返す）
- HTMLのスタイルを改善する

## Medium
- POSTメソッドを受け付けてリクエストボディを読む
- ファイルシステムから静的ファイル（HTML/CSS）を読んで返す
- アクセスログをファイルに書き出す

## Hard
- `select()` または `epoll()` を使ってシングルプロセス・マルチ対応に書き換える
- Keep-Alive接続対応（`Connection: keep-alive`）
- Basic認証を実装する

---

前のステップ: [STEP 5: fork()でマルチプロセス対応](05_step5_fork.md) | 参考: [よく使うコマンド & ポインタ](07_reference.md)
