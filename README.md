# kafka-collatz

Producer надсилає діапазон чисел `[start, finish]`, Consumer обчислює середню кількість кроків послідовності Колатца для цього діапазону і відповідає.

Мова: **C++17** · Kafka-клієнт: **librdkafka**

---

## Запуск

Усі команди виконуються з кореня репозиторію (`kafka-collatz/`).

### 1. Створити мережу

```bash
docker network create kafka-net
```

### 2. Запустити Kafka-брокер

```bash
docker run -d --name kafka --network kafka-net -p 9092:9092 `
  -e KAFKA_NODE_ID=1 `
  -e KAFKA_PROCESS_ROLES=broker,controller `
  -e KAFKA_CONTROLLER_QUORUM_VOTERS=1@kafka:9093 `
  -e KAFKA_CONTROLLER_LISTENER_NAMES=CONTROLLER `
  -e KAFKA_LISTENERS=PLAINTEXT://0.0.0.0:29092,CONTROLLER://0.0.0.0:9093,PLAINTEXT_HOST://0.0.0.0:9092 `
  -e KAFKA_ADVERTISED_LISTENERS=PLAINTEXT://kafka:29092,PLAINTEXT_HOST://localhost:9092 `
  -e KAFKA_LISTENER_SECURITY_PROTOCOL_MAP=CONTROLLER:PLAINTEXT,PLAINTEXT:PLAINTEXT,PLAINTEXT_HOST:PLAINTEXT `
  -e KAFKA_INTER_BROKER_LISTENER_NAME=PLAINTEXT `
  -e KAFKA_OFFSETS_TOPIC_REPLICATION_FACTOR=1 `
  -e KAFKA_TRANSACTION_STATE_LOG_REPLICATION_FACTOR=1 `
  -e KAFKA_TRANSACTION_STATE_LOG_MIN_ISR=1 `
  -e KAFKA_GROUP_INITIAL_REBALANCE_DELAY_MS=0 `
  -e KAFKA_AUTO_CREATE_TOPICS_ENABLE=true `
  -e CLUSTER_ID=MkU3OEVBNTcwNTJENDM2Qk `
  -v kafka-data:/var/lib/kafka/data `
  confluentinc/cp-kafka:7.7.1
```

### 3. Зібрати образи

```bash
docker build -t kafka-demo-consumer -f cpp/consumer/Dockerfile .
docker build -t kafka-demo-producer -f cpp/producer/Dockerfile .
```

### 4. Запустити сервіси

```bash
docker run -d --name kafka-consumer --network kafka-net kafka-demo-consumer
docker run -d --name kafka-producer --network kafka-net kafka-demo-producer
```

### 5. Перевірити логи

```bash
docker logs kafka-consumer
docker logs kafka-producer
```

### 6. Зупинити все

```bash
docker stop kafka-producer kafka-consumer kafka
docker rm kafka-producer kafka-consumer kafka
docker volume rm kafka-data
```
