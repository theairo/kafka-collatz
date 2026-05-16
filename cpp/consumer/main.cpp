#include <chrono>
#include <iostream>
#include <string>
#include <librdkafka/rdkafkacpp.h>

const std::string BOOTSTRAP_SERVERS = "kafka:29092";
const std::string REQUEST_TOPIC     = "demo-requests";
const std::string RESPONSE_TOPIC    = "demo-responses";
const std::string GROUP_ID          = "demo-responder-group";

static long long computeCollatzSteps(long long n) {
    long long steps = 0;
    while (n != 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
        ++steps;
    }
    return steps;
}

static double avgCollatzSteps(int start, int finish) {
    long long total = 0;
    for (int i = start; i <= finish; ++i)
        total += computeCollatzSteps(static_cast<long long>(i));
    return static_cast<double>(total) / (finish - start + 1);
}

int main() {
    std::string errstr;

    std::cout << "Топіки '" << REQUEST_TOPIC << "' та '" << RESPONSE_TOPIC
              << "' буде створено автоматично брокером при першому зверненні."
              << std::endl;

    RdKafka::Conf *cConf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);
    cConf->set("bootstrap.servers", BOOTSTRAP_SERVERS, errstr);
    cConf->set("group.id",          GROUP_ID,           errstr);
    cConf->set("auto.offset.reset", "earliest",         errstr);

    RdKafka::KafkaConsumer *consumer = RdKafka::KafkaConsumer::create(cConf, errstr);
    delete cConf;

    if (!consumer) {
        std::cerr << "Не можу створити споживача: " << errstr << std::endl;
        return 1;
    }

    RdKafka::Conf *pConf = RdKafka::Conf::create(RdKafka::Conf::CONF_GLOBAL);
    pConf->set("bootstrap.servers", BOOTSTRAP_SERVERS, errstr);

    RdKafka::Producer *producer = RdKafka::Producer::create(pConf, errstr);
    delete pConf;

    if (!producer) {
        std::cerr << "Не можу створити продюсера: " << errstr << std::endl;
        return 1;
    }

    consumer->subscribe({REQUEST_TOPIC});
    std::cout << "Чекаю запитів у '" << REQUEST_TOPIC
              << "'..." << std::endl;

    while (true) {
        RdKafka::Message *msg = consumer->consume(1000);

        if (msg->err() != RdKafka::ERR_NO_ERROR) {
            delete msg;
            continue;
        }

        std::string value((const char *)msg->payload(), msg->len());
        size_t comma = value.find(',');
        if (comma == std::string::npos) {
            std::cerr << "Помилка " << value << std::endl;
            delete msg;
            continue;
        }
        int start  = std::stoi(value.substr(0, comma));
        int finish = std::stoi(value.substr(comma + 1));

        std::cout << "<- Отримано запит: start=" << start
                  << " finish=" << finish << std::endl;

        double avg = avgCollatzSteps(start, finish);
        std::string response = std::to_string(avg);

        RdKafka::Headers *replyHdrs = RdKafka::Headers::create();
        RdKafka::Headers *reqHdrs   = msg->headers();
        if (reqHdrs) {
            auto list = reqHdrs->get("correlation-id");
            if (!list.empty())
                replyHdrs->add("correlation-id",
                               list.back().value(),
                               (int64_t)list.back().value_size());
        }

        producer->produce(
            RESPONSE_TOPIC,
            RdKafka::Topic::PARTITION_UA,
            RdKafka::Producer::RK_MSG_COPY,
            (void *)response.c_str(), response.size(),
            nullptr, 0,
            0, replyHdrs, nullptr);
        producer->flush(5000);

        std::cout << "-> Надіслано відповідь: avgSteps=" << avg << std::endl;

        delete msg;
    }

    consumer->close();
    delete consumer;
    delete producer;

    return 0;
}
