FROM debian:bookworm-slim AS builder
WORKDIR /build
RUN apt-get update && apt-get install -y gcc make build-essential libcurl4-openssl-dev && rm -rf /var/lib/apt/lists/*
RUN mkdir ./src
COPY src/* ./src/
COPY Makefile .
RUN make

FROM debian:bookworm-slim
WORKDIR /app
RUN apt-get update && apt-get install -y libcurl4 ca-certificates && rm -rf /var/lib/apt/lists/*
COPY --from=builder /build/discovery ./discovery
COPY .env .

EXPOSE 8080

CMD ["./discovery"]
