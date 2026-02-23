#!/bin/bash

PORT=8080
IP_ADDRESS="127.0.0.1"
SERVER_BIN="./http_server"
CLIENT_BIN="./http_client"

assert() {
    local expected="$1"
    local request="$2"
    
    actual=$(printf "%s\r\n\r\n" "$request" | $CLIENT_BIN $IP_ADDRESS $PORT 2>/dev/null)

    if [ "$expected" == "$actual" ]; then
        echo "PASS: $request"
    else
        echo "FAILED: $request"
        echo "--- Expected ---"
        echo "$expected"
        echo "--- Actual ---"
        echo "$actual"
        exit 1
    fi
}

echo "--- Starting Server on port $PORT ---"

$SERVER_BIN $PORT &
SERVER_PID=$!
trap "echo '--- Killing Server (PID: $SERVER_PID) ---'; kill $SERVER_PID" EXIT
sleep 1

# -----------------------------------------------------------------------
# 正常系: 基本的な四則演算
# -----------------------------------------------------------------------
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 2"$'\r\n\r\n'"12" "GET /calc?query=10+2 HTTP/1.1"
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 1"$'\r\n\r\n'"8" "GET /calc?query=10-2 HTTP/1.1"
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 2"$'\r\n\r\n'"24" "GET /calc?query=3*8 HTTP/1.1"
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 2"$'\r\n\r\n'"50" "GET /calc?query=100/2 HTTP/1.1"

# -----------------------------------------------------------------------
# 正常系: 境界値
# -----------------------------------------------------------------------
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 1"$'\r\n\r\n'"0"  "GET /calc?query=5-5 HTTP/1.1"
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 2"$'\r\n\r\n'"-7" "GET /calc?query=3-10 HTTP/1.1"
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 2"$'\r\n\r\n'"12" "GET /calc?query=-3*-4 HTTP/1.1"
assert "HTTP/1.1 200 OK"$'\r\n'"Content-Length: 1"$'\r\n\r\n'"3"  "GET /calc?query=7/2 HTTP/1.1"

# -----------------------------------------------------------------------
# エラー系: 400 Bad Request
# -----------------------------------------------------------------------
assert "HTTP/1.1 400 Bad Request"$'\r\n'"Content-Length: 28"$'\r\n\r\n'"Only GET method is supported" \
    "POST /calc?query=10+2 HTTP/1.1"
assert "HTTP/1.1 400 Bad Request"$'\r\n'"Content-Length: 16"$'\r\n\r\n'"Division by zero" \
    "GET /calc?query=10/0 HTTP/1.1"
assert "HTTP/1.1 400 Bad Request"$'\r\n'"Content-Length: 53"$'\r\n\r\n'"Invalid query format. Use: /calc?query=<num><op><num>" \
    "GET /calc?query=abc HTTP/1.1"
assert "HTTP/1.1 400 Bad Request"$'\r\n'"Content-Length: 53"$'\r\n\r\n'"Invalid query format. Use: /calc?query=<num><op><num>" \
    "GET /calc?query=10^2 HTTP/1.1"

# -----------------------------------------------------------------------
# エラー系: 404 Not Found
# -----------------------------------------------------------------------
assert "HTTP/1.1 404 Not Found"$'\r\n'"Content-Length: 42"$'\r\n\r\n'"Not Found. Use: /calc?query=<num><op><num>" \
    "GET /invalid HTTP/1.1"

# -----------------------------------------------------------------------
# エラー系: 500 Internal Server Error
# -----------------------------------------------------------------------
assert "HTTP/1.1 500 Internal Server Error"$'\r\n'"Content-Length: 16"$'\r\n\r\n'"Integer overflow" \
    "GET /calc?query=2147483647+1 HTTP/1.1"
assert "HTTP/1.1 500 Internal Server Error"$'\r\n'"Content-Length: 16"$'\r\n\r\n'"Integer overflow" \
    "GET /calc?query=2147483647*2 HTTP/1.1"
assert "HTTP/1.1 500 Internal Server Error"$'\r\n'"Content-Length: 16"$'\r\n\r\n'"Integer overflow" \
    "GET /calc?query=-2147483648/-1 HTTP/1.1"

echo "All tests passed!"