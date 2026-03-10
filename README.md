# 🔧 C言語ハンズオン: 自作HTTPサーバーを作ろう

> **対象者**: PHP / HTML / CSS / JS / TS の経験者  
> **所要時間**: 約 4〜5時間  
> **ゴール**: ブラウザからアクセスできる、ルーティング・クエリパラメータ・JSON API を持つ本格的なHTTPサーバーをC言語で作る

---

## 📁 ファイル構成

```bash
c-http-server/
├── compose.yml
├── docker/
│   └── Dockerfile
├── src/
│   ├── Makefile
│   ├── server.c          ← あなたが書くファイル（最初は空）
│   ├── step1_answer.c    ← STEP1の答え
│   ├── step2_answer.c    ← STEP2の答え
│   ├── step3_answer.c    ← STEP3の答え
│   ├── step4_answer.c    ← STEP4の答え
│   └── step5_answer.c    ← STEP5（最終完成形）の答え
├── doc/
│   ├── 00_setup.md       ← 環境セットアップ & PHPとCの対比
│   ├── 01_step1_tcp.md   ← STEP1: TCP接続を受け付ける
│   ├── 02_step2_request.md ← STEP2: HTTPリクエストを読む
│   ├── 03_step3_response.md ← STEP3: HTTPレスポンスを返す
│   ├── 04_step4_routing.md ← STEP4: URLルーティングを実装する
│   ├── 05_step5_fork.md  ← STEP5: fork()でマルチプロセス対応
│   ├── 06_final.md       ← 完成・動作確認 & チャレンジ課題
│   └── 07_reference.md   ← よく使うコマンド & ポインタ参考
└── README.md             ← このファイル（概要）
```

---

## 📖 教材の進め方

`doc/` フォルダ内のファイルを番号順に読み進めてください。

| ファイル                                         | 内容                              | 目安時間 |
| ------------------------------------------------ | --------------------------------- | -------- |
| [00_setup.md](doc/00_setup.md)                   | 環境セットアップ & PHPとCの対比   | 10分     |
| [01_step1_tcp.md](doc/01_step1_tcp.md)           | STEP1: TCP接続を受け付ける        | 45分     |
| [02_step2_request.md](doc/02_step2_request.md)   | STEP2: HTTPリクエストを読む       | 45分     |
| [03_step3_response.md](doc/03_step3_response.md) | STEP3: HTTPレスポンスを返す       | 60分     |
| [04_step4_routing.md](doc/04_step4_routing.md)   | STEP4: URLルーティングを実装する  | 60分     |
| [05_step5_fork.md](doc/05_step5_fork.md)         | STEP5: fork()でマルチプロセス対応 | 60分     |
| [06_final.md](doc/06_final.md)                   | 完成・動作確認 & チャレンジ課題   | -        |
| [07_reference.md](doc/07_reference.md)           | よく使うコマンド & ポインタ参考   | -        |

---

*教材バージョン 1.0 | C言語ハンズオン: 自作HTTPサーバー*
