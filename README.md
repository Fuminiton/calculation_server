# Calculation Server

`GET /calc?query=2+10 HTTP/1.1`に対して、計算結果を返す HTTP Server

## 前提

- 計算は2つの自然数の加減乗除にのみに対応し、結果が少数になる場合は対応しない
- サーバーは1リクエストごとに終了する
- ポート番号は 1024～49151 の範囲で指定する

## ファイル構造

```
project/
├── include/
│   ├── utils.h          # ログ・メモリユーティリティ
│   ├── http_request.h   # HTTPRequest 構造体と操作関数
│   ├── http_response.h  # レスポンス生成関数
│   └── calculation.h    # 計算機能
├── src/
│   ├── utils/
│   │   └── utils.c
│   ├── core/
│   │   ├── http_request.c
│   │   ├── http_response.c
│   │   ├── calculation.c
│   │   └── server.c     # ネットワーク・シグナル・ループ
│   └── main.c
├── tests/
│   ├── client.c         # テスト用クライアント
│   └── test.sh
└── Makefile
```

## 使用方法

### サーバー起動

```bash
./http_server 8080
```

### クライアント起動

```bash
./http_client 127.0.0.1 8080
```

## テスト

```bash
make test
```


## TODO

### 必須

- [x] clientからの接続を受け入れるserverを作成する
- [x] serverに接続できるclientを作成する
- [x] serverから文字列を送信して、clientが文字列を受け取れるようにする
- [x] clientがserverから受け取った文字列をserverに返せるようにする
- [x] 文字列"1+1"のような2つの文字の四則演算の結果を返す
- [x] serverがHTTPリクエスト情報をパースできるようにする
- [x] 計算結果をHTTPレスポンスで返却する

### 任意

- [ ] IPv4+v6 両対応
- [ ] non-blocking 化
- [ ] マルチスレッド化
- [ ] 通信タイムアウトの設定
- [x] signal を受け取ったら、全コネクションが正常終了して終了
- [ ] SSL化
