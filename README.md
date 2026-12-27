# sensor-flow

[![CI](https://github.com/wgpark2577-dev/sensor-flow/actions/workflows/ci.yml/badge.svg)](https://github.com/wgpark2577-dev/sensor-flow/actions/workflows/ci.yml)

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

## 설정

환경변수로 바꿀 수 있습니다. 잘못된 값이면 `WARN`을 출력하고 기본값을 씁니다.

| 환경변수 | 뜻 | 기본값 | 허용 범위 |
|---|---|---|---|
| `SENSOR_PORT` | 포트 | 8080 | 1~65535 |
| `SENSOR_INTERVAL_SECONDS` | 측정 주기(초) | 1 | 1~3600 |
| `SENSOR_TEMP_WARNING` | 경고 기준 온도(섭씨) | 35 | -40~125 |

```bash
SENSOR_PORT=9090 SENSOR_TEMP_WARNING=30 ./build/sensor-flow
```

온도가 기준을 넘으면 `WARN temperature=43.1 limit=35` 같은 로그가 나옵니다.

## 정적분석

```bash
sudo apt install -y cppcheck clang-tidy
make lint
```

PR마다 자동으로 검사하며, 문제가 나오면 실패합니다. 검사 규칙은 `.clang-tidy`에 있습니다.
