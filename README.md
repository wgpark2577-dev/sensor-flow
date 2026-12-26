# sensor-flow

C++17/CMake로 만드는 가짜 온습도 센서 HTTP 서버입니다.
`GET /health`는 서버 상태를, `GET /metrics`는 1초마다 바뀌는 온도와 습도를 알려 줍니다.

## 준비 (Ubuntu / WSL2)

CMake 3.25 이상이 필요합니다. 첫 빌드 때는 라이브러리를 받으므로 인터넷도 필요합니다.

```bash
sudo apt install -y build-essential cmake git curl
```

## 빌드와 실행

```bash
make
make run
```

다른 터미널에서 확인합니다. 서버는 Ctrl+C로 끕니다.

```bash
curl -i http://127.0.0.1:8080/health
curl http://127.0.0.1:8080/metrics
curl http://127.0.0.1:8080/metrics
```

`/health`는 `200 OK`와 `{"status":"ok"}`, `/metrics`는 온도와 습도가 나오면 정상입니다.

## 테스트

```bash
make test
```
