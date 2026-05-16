FROM gcc:latest
WORKDIR /app

COPY . /app
RUN g++ -o collatz collatz.cpp

CMD ["./collatz"]
