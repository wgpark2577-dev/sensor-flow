# sensor-flow

C++17/CMake로 만드는 가짜 온습도 센서 HTTP 서버입니다.
지금은 서버 상태를 알려 주는 `GET /health`만 있습니다.

## 준비 (Ubuntu / WSL2)

CMake 3.25 이상이 필요합니다. 첫 빌드 때는 라이브러리를 받으므로 인터넷도 필요합니다.

```bash
sudo apt install -y build-essential cmake git curl
```

## 빌드와 실행

```bash
cmake -S . -B build
cmake --build build
./build/sensor-flow
```

다른 터미널에서 확인합니다. 서버는 Ctrl+C로 끕니다.

```bash
curl -i http://127.0.0.1:8080/health
```

`200 OK`와 `{"status":"ok"}`가 나오면 정상입니다.

## 테스트

```bash
ctest --test-dir build --output-on-failure
```
