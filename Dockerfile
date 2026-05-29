FROM ubuntu:25.04

WORKDIR /

COPY poc.c /poc.c

RUN apt-get update && apt-get install -y socat gcc cowsay && gcc poc.c -o poc && chmod +x poc

EXPOSE 1337

CMD ["socat", "tcp-l:1337,reuseaddr,fork", "EXEC:/poc,pty,echo=0,raw,stderr"]
