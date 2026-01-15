FROM ubuntu:22.04

RUN apt update && apt install -y g++ make

WORKDIR /service
COPY . .

RUN make

ENTRYPOINT ["./realtime_logger"]

