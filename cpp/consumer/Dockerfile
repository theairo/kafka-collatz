# syntax=docker/dockerfile:1
# Build context must be the repo root (kafka-collatz/).
# docker build -t kafka-demo-consumer -f cpp/consumer/Dockerfile .

FROM ubuntu:24.04 AS build
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
        cmake g++ make librdkafka-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /build
COPY cpp/consumer/CMakeLists.txt cpp/consumer/main.cpp ./
RUN cmake -DCMAKE_BUILD_TYPE=Release . && make -j"$(nproc)"

FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
        librdkafka1 librdkafka++1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY --from=build /build/consumer .
ENTRYPOINT ["./consumer"]
